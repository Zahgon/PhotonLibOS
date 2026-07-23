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

#include "iouring-wrapper.h"

#include <unistd.h>
#include <sys/eventfd.h>
#include <sys/resource.h>
#include <fcntl.h>
#include <cstdint>
#include <limits>
#include <atomic>
#include <unordered_map>

#include <liburing.h>
#include <photon/common/alog.h>
#include <photon/thread/thread11.h>
#include <photon/io/fd-events.h>
#include "events_map.h"
#include "reset_handle.h"

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#define container_of(ptr, type, member) \
    ((type*)((char*)static_cast<const decltype(((type*)0)->member)*>(ptr) - offsetof(type,member)))

namespace photon {

constexpr static EventsMap<EVUnderlay<POLLIN | POLLRDHUP, POLLOUT, POLLERR>> evmap;

class iouringEngine : public MasterEventEngine, public CascadingEventEngine, public ResetHandle {
public:
    ~iouringEngine() { __builtin_trap() /* STUB: not implemented */; }

    int reset() override { __builtin_trap() /* STUB: not implemented */; }

    int fini() { __builtin_trap() /* STUB: not implemented */; }

    int init() { __builtin_trap() /* STUB: not implemented */; }
    int init(iouring_args args) { __builtin_trap() /* STUB: not implemented */; }


    template<typename T, typename...Ts>
    bool check_required_features(const io_uring_params& params, T f, Ts...fs) { __builtin_trap() /* STUB: not implemented */; }
    bool check_required_features(const io_uring_params& params) { __builtin_trap() /* STUB: not implemented */; }

    /**
     * @brief Get a SQE from ring, prepare IO, and wait for completion. Note all the SQEs are batch submitted
     *     later in the `wait_and_fire_events`.
     * @param timeout Timeout in usec. It could be 0 (immediate cancel), and -1 (most efficient way, no linked SQE).
     *     Note that the cancelling has no guarantee to succeed, it's just an attempt.
     * @param ring_flags The lowest 8 bits is for sqe.flags. The rest is reserved.
     * @retval Non negative integers for success, -1 for failure. If failed with timeout, errno will
     *     be set to ETIMEDOUT. If failed because of external interruption, errno will also be set accordingly.
     */
    template<typename Prep, typename... Args>
    int32_t async_io(Prep prep, Timeout timeout, uint32_t ring_flags, Args... args) { __builtin_trap() /* STUB: not implemented */; }

    int32_t _async_io(io_uring_sqe* sqe, Timeout timeout, uint32_t ring_flags) { __builtin_trap() /* STUB: not implemented */; }

    int try_submit() { __builtin_trap() /* STUB: not implemented */; }

    int wait_for_fd(int fd, uint32_t interests, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }
    int add_interest(Event e) override { __builtin_trap() /* STUB: not implemented */; }

    int rm_interest(Event e) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t wait_for_events(void** data, size_t count, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t reap_events(void** data = 0, size_t count = 0) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t wait_and_fire_events(uint64_t timeout) override { __builtin_trap() /* STUB: not implemented */; }

    int cancel_wait() override { __builtin_trap() /* STUB: not implemented */; }

    static bool register_files_enabled() { __builtin_trap() /* STUB: not implemented */; }

    int register_unregister_files(int fd, bool direction) { __builtin_trap() /* STUB: not implemented */; }

private:
    struct ioCtx {
        ioCtx(bool canceller, bool event) : is_canceller(canceller), is_event(event) { __builtin_trap() /* STUB: not implemented */; }
        photon::thread* th_id = photon::CURRENT;
        int32_t res = -1;
        bool is_canceller;
        bool is_event;
    };

    struct eventCtx {
        Event event;
        bool one_shot;
        ioCtx io_ctx;
    };

    struct fdInterest {
        int fd;
        uint32_t interest;

        bool operator==(const fdInterest& fi) const { __builtin_trap() /* STUB: not implemented */; }
    };

    struct fdInterestHasher {
        size_t operator()(const fdInterest& key) const { __builtin_trap() /* STUB: not implemented */; }
    };

    io_uring_sqe* _get_sqe() { __builtin_trap() /* STUB: not implemented */; }

    static int submit_wait_by_timer(io_uring* ring, __kernel_timespec* ts) { __builtin_trap() /* STUB: not implemented */; }

    static int submit_wait_by_api(io_uring* ring, __kernel_timespec* ts) { __builtin_trap() /* STUB: not implemented */; }

    using SubmitWaitFunc = int (*)(io_uring* ring, __kernel_timespec* ts);
    static SubmitWaitFunc m_submit_wait_func;

    static void set_submit_wait_function() { __builtin_trap() /* STUB: not implemented */; }

    static void check_register_file_support() { __builtin_trap() /* STUB: not implemented */; }

    static void check_cooperative_task_support() { __builtin_trap() /* STUB: not implemented */; }

    __kernel_timespec usec_to_timespec(int64_t usec) { __builtin_trap() /* STUB: not implemented */; }

    static const int QUEUE_DEPTH = 16384;
    static const int REGISTER_FILES_SPARSE_FD = -1;
    static const int REGISTER_FILES_MAX_NUM = 10000;
    iouring_args m_args;
    io_uring* m_ring = nullptr;
    int m_eventfd = -1;
    std::unordered_map<fdInterest, eventCtx, fdInterestHasher> m_event_contexts;
    static int m_register_files_flag;
    static int m_cooperative_task_flag;
};

int iouringEngine::m_register_files_flag = -1;

int iouringEngine::m_cooperative_task_flag = -1;

iouringEngine::SubmitWaitFunc iouringEngine::m_submit_wait_func = nullptr;

inline iouringEngine* get_ring(CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iouring_splice(int fd_in, int64_t off_in, int fd_out, int64_t off_out, unsigned int nbytes, uint64_t flags, Timeout timeout, CascadingEventEngine *cee) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iouring_pread(int fd, void* buf, size_t count, off_t offset, uint64_t flags, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iouring_pwrite(int fd, const void* buf, size_t count, off_t offset, uint64_t flags, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iouring_preadv(int fd, const iovec* iov, int iovcnt, off_t offset, uint64_t flags, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iouring_pwritev(int fd, const iovec* iov, int iovcnt, off_t offset, uint64_t flags, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iouring_send(int fd, const void* buf, size_t len, uint64_t flags, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iouring_send_zc(int fd, const void* buf, size_t len, uint64_t flags, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iouring_sendmsg(int fd, const msghdr* msg, uint64_t flags, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iouring_sendmsg_zc(int fd, const msghdr* msg, uint64_t flags, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iouring_recv(int fd, void* buf, size_t len, uint64_t flags, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

ssize_t iouring_recvmsg(int fd, msghdr* msg, uint64_t flags, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

int iouring_connect(int fd, const sockaddr* addr, socklen_t addrlen, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

int iouring_accept(int fd, sockaddr* addr, socklen_t* addrlen, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

int iouring_fsync(int fd, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

int iouring_fdatasync(int fd, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

int iouring_open(const char* path, int flags, mode_t mode, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

int iouring_mkdir(const char* path, mode_t mode, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

int iouring_close(int fd, Timeout timeout, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

bool iouring_register_files_enabled() { __builtin_trap() /* STUB: not implemented */; }

int iouring_register_files(int fd, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

int iouring_unregister_files(int fd, CascadingEventEngine* cee) { __builtin_trap() /* STUB: not implemented */; }

void* new_iouring_event_engine(iouring_args args) { __builtin_trap() /* STUB: not implemented */; }


}
