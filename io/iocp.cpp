/*
Copyright 2022 The Photon Authors

Licensed under the Apache License, Version 2.0 (the "License");
you may not use this file except in compliance with the License.
You may obtain a copy of the License at

    http://www.apache.org/licenses/LICENSE-2.0

Unless required by applicable law or agreed to in writing, software
distributed under the License is distributed on an "AS IS" BASIS,
WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
See the License for the specific language governing permissions and
limitations under the License.
*/

// AFD + IOCP event engine.
//
// Uses the Windows Ancillary Function Driver (AFD) poll API via IOCTL_AFD_POLL
// to get socket readiness notifications delivered through an IOCP.
//
// This mirrors the epoll model: AFD provides kernel-side readiness tracking
// (push, not poll), and IOCP serves as the completion queue for waking
// GetQueuedCompletionStatus(). The combination avoids the O(N) copy cost of
// WSAPoll, scales to many fds, and gives us true event-driven behaviour.
//
// A TCP loopback socket pair is kept solely for cascading wait_for_events
// wakeup, matching the epoll engine's self-fd trick.
//
// Type note — int vs HANDLE vs SOCKET:
// Photon uses int for all file descriptors and sockets.  On Windows HANDLE
// and SOCKET are pointer-sized (UINT_PTR).  This int representation is safe
// specifically for CRT file descriptors and Winsock SOCKET values, because
// both the CRT and Winsock allocate them as small table indices (well below
// 2^31) rather than real kernel pointers.  Raw kernel HANDLEs (CreateFile,
// etc.) do NOT share this property and cannot be represented as int.
//
// In the AFD poll path below, the Handle field is typed as HANDLE per the
// Windows SDK definition.  The value we store in it is a socket fd (int).
// This is safe because fd values from the CRT and Winsock are small table
// indices, not real kernel pointers; see type note above.

#include <errno.h>
#include <vector>
#include <cstring>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <mswsock.h>
#include <winternl.h>
#include <io.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/socket.h>   // struct msghdr, WSAMSG
#include <malloc.h>       // _malloca / _freea
#endif

#include <photon/common/alog.h>
#include <photon/common/utility.h>
#include <photon/thread/thread.h>
#include <photon/io/fd-events.h>
#include <photon/net/basic_socket.h>
#include "events_map.h"
#include "reset_handle.h"
#include "iocp.h"

namespace photon {

using ::msghdr;  // bring global msghdr (from sys/socket.h) into photon namespace

// ---------------------------------------------------------------------------
// AFD poll constants (undocumented Windows internal API, stable since Vista)
// ---------------------------------------------------------------------------

#ifndef IOCTL_AFD_POLL
#define IOCTL_AFD_POLL 0x00012024
#endif

#ifndef AFD_POLL_RECEIVE
#define AFD_POLL_RECEIVE           0x0001
#define AFD_POLL_RECEIVE_EXPEDITED 0x0002
#define AFD_POLL_SEND              0x0004
#define AFD_POLL_DISCONNECT        0x0010
#define AFD_POLL_ABORT             0x0040
#define AFD_POLL_LOCAL_CLOSE       0x0080
#endif

#pragma pack(push, 1)
typedef struct _AFD_POLL_HANDLE_INFO {
    HANDLE   Handle;
    ULONG    Events;
    NTSTATUS Status;
} AFD_POLL_HANDLE_INFO;

typedef struct _AFD_POLL_INFO {
    LARGE_INTEGER        Timeout;
    ULONG                NumberOfHandles;
    ULONG                Exclusive;
    AFD_POLL_HANDLE_INFO Handles[1];
} AFD_POLL_INFO;
#pragma pack(pop)

// ---------------------------------------------------------------------------
// Per-operation context for overlapped I/O
// ---------------------------------------------------------------------------

// Stored in OVERLAPPED::hEvent (unused by IOCP; the field is free for user data).
// The struct must outlive the I/O operation (typically stack-allocated in the
// calling wrapper function, which sleeps until the operation completes).
struct iocp_io_op {
    OVERLAPPED     ov;
    photon::thread* th;         // sleeping thread to wake on completion
    ssize_t        result;      // bytes transferred, or -errno on failure
};

// ---------------------------------------------------------------------------
// AFD → Photon event translation
// ---------------------------------------------------------------------------

// Photon EVENT_READ  → AFD_POLL_RECEIVE | DISCONNECT | ABORT
// Photon EVENT_WRITE → AFD_POLL_SEND    | ABORT
// Photon EVENT_ERROR → AFD_POLL_DISCONNECT | ABORT
static constexpr ULONG AFD_READ  = AFD_POLL_RECEIVE | AFD_POLL_DISCONNECT | AFD_POLL_ABORT;
static constexpr ULONG AFD_WRITE = AFD_POLL_SEND    | AFD_POLL_ABORT;
static constexpr ULONG AFD_ERROR = AFD_POLL_DISCONNECT | AFD_POLL_ABORT;

const static uint32_t EVENT_RWEO = EVENT_RWE | ONE_SHOT;

// ---------------------------------------------------------------------------
// InFlightEvent: per-fd tracking (same as epoll)
// ---------------------------------------------------------------------------

struct InFlightEvent {
    uint32_t interests = 0;
    void* reader_data = nullptr;
    void* writer_data = nullptr;
    void* error_data  = nullptr;
};

// ---------------------------------------------------------------------------
// TCP loopback socket pair — used only for cascading wait_for_events wakeup
// ---------------------------------------------------------------------------

const static ::SOCKET INVALID_SOCK = (::SOCKET)(~0);

static int create_wakeup_pair(::SOCKET socks[2]) { __builtin_trap() /* STUB: not implemented */; }

// ---------------------------------------------------------------------------
// EventEngineIOCP
// ---------------------------------------------------------------------------

class EventEngineIOCP : public MasterEventEngine,
                        public CascadingEventEngine,
                        public ResetHandle {
public:
    // ---- IOCP & AFD handles ----
    HANDLE  _iocp = nullptr;
    HANDLE  _afd  = nullptr;

    // ---- Wakeup socket pair (cascading wait only) ----
    ::SOCKET _wakeup_reader = INVALID_SOCK;
    ::SOCKET _wakeup_writer = INVALID_SOCK;

    // ---- Per-fd tracking ----
    std::vector<InFlightEvent> _inflight_events;

    // ---- AFD poll state ----
    OVERLAPPED _ov = {};
    bool       _ov_pending = false;
    bool       _needs_resubmit = true;
    uint64_t   _ov_seq = 0;              // bumped on every submit
    std::vector<uint8_t> _poll_buf;   // AFD_POLL_INFO buffer

    // ---- Completion key constants ----
    static constexpr ULONG_PTR IOCP_KEY_AFD   = 1;  // AFD poll completion
    static constexpr ULONG_PTR IOCP_KEY_WAKE  = 2;  // cancel_wait
    static constexpr ULONG_PTR IOCP_KEY_IO    = 3;  // overlapped I/O completion

    // ---- Lifetime ----

    int init() { __builtin_trap() /* STUB: not implemented */; }

    int reset() override { __builtin_trap() /* STUB: not implemented */; }

    virtual ~EventEngineIOCP() override { __builtin_trap() /* STUB: not implemented */; }

    // ---- AFD poll helpers ----

    // Cancel any in-flight AFD poll and clear pending state.
    void cancel_afd_poll() { __builtin_trap() /* STUB: not implemented */; }

    // Build AFD_POLL_INFO from current _inflight_events and submit it.
    int submit_afd_poll() { __builtin_trap() /* STUB: not implemented */; }

    // ---- CascadingEventEngine ----

    virtual int add_interest(Event e) override { __builtin_trap() /* STUB: not implemented */; }

    virtual int rm_interest(Event e) override { __builtin_trap() /* STUB: not implemented */; }

    // ---- MasterEventEngine ----

    // Drain wakeup bytes from the loopback reader socket.
    void drain_wakeup() { __builtin_trap() /* STUB: not implemented */; }

    // Drain any spurious IOCP wake completions (from PostQueuedCompletionStatus).
    void drain_iocp_wake() { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t wait_and_fire_events(uint64_t timeout) override { __builtin_trap() /* STUB: not implemented */; }

    virtual int cancel_wait() override { __builtin_trap() /* STUB: not implemented */; }

    virtual int wait_for_fd(int fd, uint32_t interest, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    // ---- CascadingEventEngine (advanced multi-fd wait) ----

    virtual ssize_t wait_for_events(void** data, size_t count, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    // ---- Async I/O wrappers (iouring-equivalent) ----

    // Associate a file/socket with the IOCP for overlapped I/O.
    // Returns the underlying HANDLE for direct use with ReadFile/WriteFile.
    // On failure, returns INVALID_HANDLE_VALUE and sets errno.
    HANDLE _get_iocp_handle(int fd) { __builtin_trap() /* STUB: not implemented */; }

    // Common async I/O loop: submit an overlapped operation, sleep until
    // completion or timeout, cancel on timeout.
    ssize_t _wait_io(HANDLE h, iocp_io_op& op, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

public:
    ssize_t pread(int fd, void* buf, size_t count, off_t offset, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t pwrite(int fd, const void* buf, size_t count, off_t offset, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    int fsync(int fd, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    int fdatasync(int fd, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t send(int fd, const void* buf, size_t count, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t recv(int fd, void* buf, size_t count, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t sendfile(int out_fd, int in_fd, off_t* offset, size_t count,
                     Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t preadv(int fd, const struct iovec* iov, int iovcnt, off_t offset,
                   Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t pwritev(int fd, const struct iovec* iov, int iovcnt, off_t offset,
                    Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t sendmsg(int fd, const struct msghdr* msg, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t recvmsg(int fd, struct msghdr* msg, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    int close(int fd, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }
};

// ---- Factory functions ----

__attribute__((noinline)) static
EventEngineIOCP* new_iocp_engine(ALogStringL role) { __builtin_trap() /* STUB: not implemented */; }

MasterEventEngine* new_iocp_master_engine() { __builtin_trap() /* STUB: not implemented */; }

CascadingEventEngine* new_iocp_cascading_engine() { __builtin_trap() /* STUB: not implemented */; }

// ---- Free wrapper functions (call into the master engine) ----

static EventEngineIOCP* _get_iocp_engine(CascadingEventEngine* engine = nullptr) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iocp_pread(int fd, void* buf, size_t count, off_t offset, Timeout timeout,
                   CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iocp_pwrite(int fd, const void* buf, size_t count, off_t offset, Timeout timeout,
                    CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iocp_preadv(int fd, const struct iovec* iov, int iovcnt, off_t offset,
                    Timeout timeout, CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iocp_pwritev(int fd, const struct iovec* iov, int iovcnt, off_t offset,
                     Timeout timeout, CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

int iocp_fsync(int fd, Timeout timeout, CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

int iocp_fdatasync(int fd, Timeout timeout, CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

int iocp_close(int fd, Timeout timeout, CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iocp_send(int fd, const void* buf, size_t count, int flags, Timeout timeout,
                  CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iocp_recv(int fd, void* buf, size_t count, int flags, Timeout timeout,
                  CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iocp_sendmsg(int fd, const struct msghdr* msg, int flags, Timeout timeout,
                     CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iocp_recvmsg(int fd, struct msghdr* msg, int flags, Timeout timeout,
                     CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iocp_sendfile(int out_fd, int in_fd, off_t* offset, size_t count,
                      Timeout timeout, CascadingEventEngine* engine) { __builtin_trap() /* STUB: not implemented */; }

int iocp_open(const char* pathname, int flags, mode_t mode) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace photon
