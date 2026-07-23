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

#include <photon/net/kcp.h>

#include <algorithm>
#include <atomic>
#include <cstring>
#include <queue>
#include <random>
#include <unordered_map>
#include <vector>
#include <unistd.h>

#include <ikcp.h>

#include <photon/common/alog.h>
#include <photon/common/utility.h>
#include <photon/net/datagram_socket.h>
#include <photon/net/socket.h>
#include "base_socket.h"
#include <photon/thread/thread.h>
#include <photon/thread/thread11.h>

namespace photon {
namespace net {

static const int KCP_DEFAULT_MTU = 1400;
static const int KCP_DEFAULT_SNDWND = 32;
static const int KCP_DEFAULT_RCVWND = 128;
static const int KCP_DEFAULT_INTERVAL = 100;
static const int KCP_RECV_BUF_SIZE = 65536;
static const int KCP_MSS_MAX = 1400;  // max segment size = MTU - 24 header
static const int KCP_HEADER_SIZE = 24;
static const uint8_t KCP_CMD_PUSH = 81;

// --------------------------------------------------------------------------- //
// KcpSocketStream                                                             //
// --------------------------------------------------------------------------- //

class KcpSocketBase;

class KcpSocketStream : public ISocketStream {
public:
    KcpSocketStream(UDPSocket* dgram, const EndPoint& remote, KcpSocketBase* base)
        : m_dgram(dgram), m_remote(remote), m_base(base) { __builtin_trap() /* STUB: not implemented */; }

    ~KcpSocketStream() override { __builtin_trap() /* STUB: not implemented */; }

    bool init(uint32_t conv, SockOptBuffer& opts, uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }

    uint32_t conv() const { __builtin_trap() /* STUB: not implemented */; }
    const EndPoint& remote() const { __builtin_trap() /* STUB: not implemented */; }
    bool closed() const { __builtin_trap() /* STUB: not implemented */; }

    int input(const char* data, int len) { __builtin_trap() /* STUB: not implemented */; }

    // ---- ISocketStream / IStream ----

    ssize_t recv(void* buf, size_t count, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t recv(const struct iovec* iov, int iovcnt, int flags) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t send(const void* buf, size_t count, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t send(const struct iovec* iov, int iovcnt, int flags) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t sendfile(int in_fd, off_t offset, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    int close() override { __builtin_trap() /* STUB: not implemented */; }

    int shutdown(ShutdownHow /*how*/) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t read(void* buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t readv(const struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t write(const void* buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t writev(const struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

    uint64_t timeout() const override { __builtin_trap() /* STUB: not implemented */; }
    void timeout(uint64_t tm) override { __builtin_trap() /* STUB: not implemented */; }

    // ---- ISocketBase ----

    int setsockopt(int level, int option_name, const void* option_value,
                   socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }

    int getsockopt(int level, int option_name, void* option_value,
                   socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }

    Object* get_underlay_object(uint64_t recursion) override { __builtin_trap() /* STUB: not implemented */; }

    // ---- ISocketName ----

    int getsockname(EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    int getpeername(EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    int getsockname(char* /*path*/, size_t /*count*/) override { __builtin_trap() /* STUB: not implemented */; }
    int getpeername(char* /*path*/, size_t /*count*/) override { __builtin_trap() /* STUB: not implemented */; }

    static int output_callback(const char* buf, int len, ikcpcb* /*kcp*/, void* user) { __builtin_trap() /* STUB: not implemented */; }

    void notify_base_closed();

    void update(uint32_t current) { __builtin_trap() /* STUB: not implemented */; }

    int set_kcp_opt(int option_name, const void* option_value, socklen_t option_len) { __builtin_trap() /* STUB: not implemented */; }

    int get_kcp_opt(int option_name, void* option_value, socklen_t* option_len) { __builtin_trap() /* STUB: not implemented */; }

    UDPSocket* m_dgram;
    ikcpcb* m_kcp = nullptr;
    uint64_t m_timeout = -1ULL;
    EndPoint m_remote;

    photon::mutex m_mutex;
    photon::condition_variable m_cv;
    std::atomic<bool> m_closed{false};
    bool m_flush = 0;

    char m_recv_buf[KCP_MSS_MAX];
    uint16_t m_recv_buf_size = 0;
    uint16_t m_recv_buf_off = 0;

    KcpSocketBase* const m_base;
};

// --------------------------------------------------------------------------- //
// KcpSocketBase                                                               //
// --------------------------------------------------------------------------- //
class KcpSocketBase {
public:
    KcpSocketBase(UDPSocket* dgram) : m_dgram(dgram) { __builtin_trap() /* STUB: not implemented */; }

    ~KcpSocketBase() { __builtin_trap() /* STUB: not implemented */; }

    void start_recv_thread(Delegate<void> loop) { __builtin_trap() /* STUB: not implemented */; }

    void stop_recv_thread() { __builtin_trap() /* STUB: not implemented */; }

    void update_all_streams() { __builtin_trap() /* STUB: not implemented */; }

    int set_update_interval(const void* option_value, socklen_t option_len) { __builtin_trap() /* STUB: not implemented */; }

    int get_update_interval(void* option_value, socklen_t* option_len) { __builtin_trap() /* STUB: not implemented */; }

    int kcp_setsockopt(SockOptBuffer& opts, int option_name,
                       const void* option_value, socklen_t option_len) { __builtin_trap() /* STUB: not implemented */; }

    int kcp_getsockopt(SockOptBuffer& opts, int option_name,
                       void* option_value, socklen_t* option_len) { __builtin_trap() /* STUB: not implemented */; }

    int setsockopt(SockOptBuffer& opts, int level, int option_name,
                   const void* option_value, socklen_t option_len) { __builtin_trap() /* STUB: not implemented */; }

    int getsockopt(SockOptBuffer& opts, int level, int option_name,
                   void* option_value, socklen_t* option_len) { __builtin_trap() /* STUB: not implemented */; }

    void on_stream_closed(KcpSocketStream* stream) { __builtin_trap() /* STUB: not implemented */; }

    void close_all_streams() { __builtin_trap() /* STUB: not implemented */; }

    KcpSocketStream* lookup_stream(uint32_t conv, const EndPoint& from) { __builtin_trap() /* STUB: not implemented */; }

    void erase_stream(KcpSocketStream* stream) { __builtin_trap() /* STUB: not implemented */; }

    struct StreamKey {
        uint32_t conv;
        EndPoint remote;
        bool operator==(const StreamKey& o) const { __builtin_trap() /* STUB: not implemented */; }
    };
    struct StreamKeyHash {
        size_t operator()(const StreamKey& k) const { __builtin_trap() /* STUB: not implemented */; }
    };
    std::unordered_map<StreamKey, KcpSocketStream*, StreamKeyHash> m_streams;

    photon::mutex m_streams_mutex;
    photon::condition_variable m_streams_cv;
    photon::thread* m_recv_th = nullptr;
    UDPSocket* m_dgram;
    uint32_t m_update_interval = KCP_DEFAULT_INTERVAL;  // ms, range [10, 100]
    uint32_t m_last_update = 0;
    std::atomic<bool> m_running{false};
};

// --------------------------------------------------------------------------- //
// KcpSocketClient                                                            //
// --------------------------------------------------------------------------- //

class KcpSocketClient : public SocketClientBase, public KcpSocketBase {
public:
    explicit KcpSocketClient(UDPSocket* dgram) : KcpSocketBase(dgram) { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* connect(const EndPoint& remote,
                           const EndPoint* local = nullptr) override { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* connect(const char* /*path*/, size_t /*count*/) override { __builtin_trap() /* STUB: not implemented */; }

    Object* get_underlay_object(uint64_t recursion) override { __builtin_trap() /* STUB: not implemented */; }

    int setsockopt(int level, int option_name, const void* option_value,
                   socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }

    int getsockopt(int level, int option_name, void* option_value,
                   socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }

    void recv_loop() { __builtin_trap() /* STUB: not implemented */; }
};

// --------------------------------------------------------------------------- //
// KcpSocketServer                                                            //
// --------------------------------------------------------------------------- //

class KcpSocketServer : public SocketServerBase, public KcpSocketBase {
public:
    explicit KcpSocketServer(UDPSocket* dgram) : KcpSocketBase(dgram) { __builtin_trap() /* STUB: not implemented */; }

    ~KcpSocketServer() override { __builtin_trap() /* STUB: not implemented */; }

    int bind(const EndPoint& ep) override { __builtin_trap() /* STUB: not implemented */; }

    int bind(const char* /*path*/, size_t /*count*/) override { __builtin_trap() /* STUB: not implemented */; }

    int listen(int /*backlog*/) override { __builtin_trap() /* STUB: not implemented */; }

    KcpSocketStream* accept_queue_pop() { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* accept(EndPoint* remote_endpoint = nullptr) override { __builtin_trap() /* STUB: not implemented */; }

    ISocketServer* set_handler(Handler handler) override { __builtin_trap() /* STUB: not implemented */; }

    int start_loop(bool /*block*/ = false) override { __builtin_trap() /* STUB: not implemented */; }

    void terminate() override { __builtin_trap() /* STUB: not implemented */; }

    int setsockopt(int level, int option_name, const void* option_value,
                   socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }

    int getsockopt(int level, int option_name, void* option_value,
                   socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }

    Object* get_underlay_object(uint64_t recursion) override { __builtin_trap() /* STUB: not implemented */; }

    int getsockname(EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    int getpeername(EndPoint& /*addr*/) override { __builtin_trap() /* STUB: not implemented */; }
    int getsockname(char* /*path*/, size_t /*count*/) override { __builtin_trap() /* STUB: not implemented */; }
    int getpeername(char* /*path*/, size_t /*count*/) override { __builtin_trap() /* STUB: not implemented */; }

    bool is_kcp_connect(const char* buf, int len) { __builtin_trap() /* STUB: not implemented */; }

    void recv_loop() { __builtin_trap() /* STUB: not implemented */; }

    std::queue<KcpSocketStream*> m_accept_queue;
    photon::mutex m_queue_mutex;
    photon::semaphore m_accept_sem{0};

    Handler m_handler;
    std::atomic<bool> m_started{false};
};

inline void KcpSocketStream::notify_base_closed() { __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------- //
// Factory functions                                                          //
// --------------------------------------------------------------------------- //

extern "C" ISocketClient* new_kcp_socket_client(UDPSocket* datagram_socket) { __builtin_trap() /* STUB: not implemented */; }

extern "C" ISocketServer* new_kcp_socket_server(UDPSocket* datagram_socket) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace net
}  // namespace photon
