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

#include "socket.h"

#include <inttypes.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/un.h>
#ifdef __linux__
#include <sys/epoll.h>
#include <sys/sendfile.h>
#endif
#include <unistd.h>
#include <memory>
#include <unordered_map>

#include <photon/common/alog.h>
#include <photon/common/iovector.h>
#include <photon/io/fd-events.h>
#include <photon/thread/thread11.h>
#include <photon/common/intrusive_list.h>
#include <photon/thread/timer.h>
#include <photon/common/estring.h>
#include <photon/common/utility.h>
#include <photon/common/event-loop.h>
#include <photon/net/basic_socket.h>
#include <photon/net/utils.h>
#ifdef PHOTON_URING
#include <photon/io/iouring-wrapper.h>
#endif
#ifdef ENABLE_FSTACK_DPDK
#include <photon/io/fstack-dpdk.h>
#endif

#include "base_socket.h"
#include "../io/events_map.h"

#ifndef SO_ZEROCOPY
#define SO_ZEROCOPY 60
#endif

#ifndef AF_SMC
#define AF_SMC 43
#endif

namespace photon {
namespace net {

static int socket(int family, int protocol = 0,
            bool nonblocking = true, bool nodelay = true) { __builtin_trap() /* STUB: not implemented */; }

template<typename Stream> inline
Stream* new_stream(int family, int protocol = 0, bool nonblocking = true) { __builtin_trap() /* STUB: not implemented */; }

class KernelSocketStream : public SocketStreamBase {
public:
    using ISocketStream::setsockopt;
    using ISocketStream::getsockopt;
    int fd = -1;
    explicit KernelSocketStream(int fd) : fd(fd) { __builtin_trap() /* STUB: not implemented */; }
    ~KernelSocketStream() override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t read(void* buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t readv(const iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t write(const void* buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t writev(const iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t recv(void* buf, size_t count, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t recv(const iovec* iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(const void* buf, size_t count, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(const iovec* iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t sendfile(int in_fd, off_t offset, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    int shutdown(ShutdownHow how) final { __builtin_trap() /* STUB: not implemented */; }
    Object* get_underlay_object(uint64_t recursion = 0) override { __builtin_trap() /* STUB: not implemented */; }
    int close() final { __builtin_trap() /* STUB: not implemented */; }
    int getsockname(EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    int getpeername(EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    int getsockname(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    int getpeername(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    int setsockopt(int level, int option_name, const void* option_value, socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }
    int getsockopt(int level, int option_name, void* option_value, socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }
    uint64_t timeout() const override { __builtin_trap() /* STUB: not implemented */; }
    void timeout(uint64_t tm) override { __builtin_trap() /* STUB: not implemented */; }
protected:
    uint64_t m_timeout = -1;

    virtual ssize_t do_send(int sockfd, const void* buf, size_t count, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t do_sendmsg(int sockfd, const struct msghdr* message, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t do_recv(int sockfd, void* buf, size_t count, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t do_recvmsg(int sockfd, struct msghdr* message, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    struct tmp_msg_hdr : public ::msghdr {
        tmp_msg_hdr(const iovec* iov, int iovcnt) : ::msghdr{} { __builtin_trap() /* STUB: not implemented */; }

        explicit tmp_msg_hdr(iovector_view& view) :
            tmp_msg_hdr(view.iov, view.iovcnt) { __builtin_trap() /* STUB: not implemented */; }

        operator ::msghdr*() { __builtin_trap() /* STUB: not implemented */; }
    };
};

class KernelSocketClient : public SocketClientBase {
public:
    std::vector<sockaddr_storage> bind_ss;

    KernelSocketClient(IPAddr* bind_ip = nullptr, int bind_ip_n = 0) { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* connect(const char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* connect(const EndPoint& remote, const EndPoint* local) override { __builtin_trap() /* STUB: not implemented */; }

    virtual KernelSocketStream* create_stream(int socket_family) { __builtin_trap() /* STUB: not implemented */; }

    virtual int fd_connect(int fd, const sockaddr* remote, socklen_t addrlen) { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* do_connect(const sockaddr_storage* remote,
                              const sockaddr_storage* local = nullptr) { __builtin_trap() /* STUB: not implemented */; }
};

class KernelSocketServer : public SocketServerBase {
public:
    using ISocketServer::setsockopt;
    using ISocketServer::getsockopt;

    explicit KernelSocketServer(bool autoremove = false) : m_autoremove(autoremove) { __builtin_trap() /* STUB: not implemented */; }

    int init() { __builtin_trap() /* STUB: not implemented */; }

    ~KernelSocketServer() { __builtin_trap() /* STUB: not implemented */; }

    int start_loop(bool block) override { __builtin_trap() /* STUB: not implemented */; }

    void terminate() final { __builtin_trap() /* STUB: not implemented */; }

    ISocketServer* set_handler(Handler handler) override { __builtin_trap() /* STUB: not implemented */; }

    int bind(const EndPoint& ep) override { __builtin_trap() /* STUB: not implemented */; }

    int bind(const char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    int listen(int backlog) override { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* accept(EndPoint* remote_endpoint = nullptr) override { __builtin_trap() /* STUB: not implemented */; }

    Object* get_underlay_object(uint64_t recursion = 0) override { __builtin_trap() /* STUB: not implemented */; }

    int getsockname(EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }

    int getpeername(EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }

    int getsockname(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    int getpeername(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    
    int setsockopt(int level, int option_name, const void* option_value, socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }

    int getsockopt(int level, int option_name, void* option_value, socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }

protected:
    bool m_autoremove;
    bool m_nonblocking = true;
    bool m_block_serv = false;
    bool waiting = false;
    Handler m_handler;
    photon::thread* workth = nullptr;
    int m_listen_fd = -1;

    virtual KernelSocketStream* create_stream(int fd) { __builtin_trap() /* STUB: not implemented */; }

    virtual int do_accept(struct sockaddr *addr, socklen_t *addrlen) { __builtin_trap() /* STUB: not implemented */; }

    int do_accept() { __builtin_trap() /* STUB: not implemented */; }

    int do_accept(EndPoint& remote_endpoint) { __builtin_trap() /* STUB: not implemented */; }

    static bool is_socket(const char* path) { __builtin_trap() /* STUB: not implemented */; }

    int accept_loop() { __builtin_trap() /* STUB: not implemented */; }

    static void handler(Handler m_handler, ISocketStream* sess) { __builtin_trap() /* STUB: not implemented */; }
};

class SMCSocketClient : public KernelSocketClient {
public:
    virtual KernelSocketStream* create_stream(int socket_family) { __builtin_trap() /* STUB: not implemented */; }
};

class SMCSocketServer : public KernelSocketServer {
public:
    int bind(const EndPoint& ep) override { __builtin_trap() /* STUB: not implemented */; }

    UNIMPLEMENTED(int bind(const char* path, size_t count));
};

#ifdef __linux__
class ZeroCopySocketStream : public KernelSocketStream {
public:
    explicit ZeroCopySocketStream(int fd) : KernelSocketStream(fd) { __builtin_trap() /* STUB: not implemented */; }

protected:
    uint32_t m_num_calls = 0;

    ssize_t do_send(int sockfd, const void* buf, size_t count, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_sendmsg(int sockfd, const struct msghdr* message, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }
};

class ZeroCopySocketServer : public KernelSocketServer {
public:
    using KernelSocketServer::KernelSocketServer;

    int init() { __builtin_trap() /* STUB: not implemented */; }

protected:
    KernelSocketStream* create_stream(int fd) override { __builtin_trap() /* STUB: not implemented */; }
};

class ZeroCopySocketClient : public KernelSocketClient {
public:
    using KernelSocketClient::KernelSocketClient;

protected:
    KernelSocketStream* create_stream(int socket_family) override { __builtin_trap() /* STUB: not implemented */; }
};

#ifdef PHOTON_URING

class IouringSocketStream : public KernelSocketStream {
public:
    using KernelSocketStream::KernelSocketStream;

    ssize_t do_send(int sockfd, const void* buf, size_t count, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_sendmsg(int sockfd, const struct msghdr* message, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_recv(int sockfd, void* buf, size_t count, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_recvmsg(int sockfd, struct msghdr* message, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }
};

class IouringSocketClient : public KernelSocketClient {
public:
    using KernelSocketClient::KernelSocketClient;

    KernelSocketStream* create_stream(int socket_family) override { __builtin_trap() /* STUB: not implemented */; }

    int fd_connect(int fd, const sockaddr* remote, socklen_t addrlen) override { __builtin_trap() /* STUB: not implemented */; }
};

class IouringSocketServer : public KernelSocketServer {
public:
    using KernelSocketServer::KernelSocketServer;

    int init() { __builtin_trap() /* STUB: not implemented */; }

    KernelSocketStream* create_stream(int fd) override { __builtin_trap() /* STUB: not implemented */; }

    int do_accept(struct sockaddr* addr, socklen_t* addrlen) override { __builtin_trap() /* STUB: not implemented */; }
};

class IouringFixedFileSocketStream : public IouringSocketStream {
public:
    explicit IouringFixedFileSocketStream(int fd) :
            IouringSocketStream(fd) { __builtin_trap() /* STUB: not implemented */; }

    ~IouringFixedFileSocketStream() override { __builtin_trap() /* STUB: not implemented */; }

private:
    ssize_t do_send(int sockfd, const void* buf, size_t count, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_sendmsg(int sockfd, const struct msghdr* message, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_recv(int sockfd, void* buf, size_t count, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_recvmsg(int sockfd, struct msghdr* message, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }
};

class IouringFixedFileSocketClient : public IouringSocketClient {
protected:
    using IouringSocketClient::IouringSocketClient;

    KernelSocketStream* create_stream(int socket_family) override { __builtin_trap() /* STUB: not implemented */; }
};

class IouringFixedFileSocketServer : public IouringSocketServer {
protected:
    using IouringSocketServer::IouringSocketServer;

    KernelSocketStream* create_stream(int fd) override { __builtin_trap() /* STUB: not implemented */; }
};

#endif // PHOTON_URING

#ifdef ENABLE_FSTACK_DPDK

class FstackDpdkSocketStream : public KernelSocketStream {
public:
    using KernelSocketStream::KernelSocketStream;

    ~FstackDpdkSocketStream() override { __builtin_trap() /* STUB: not implemented */; }

protected:
    ssize_t do_send(int sockfd, const void* buf, size_t count, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_sendmsg(int sockfd, const struct msghdr* message, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_recv(int sockfd, void* buf, size_t count, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_recvmsg(int sockfd, struct msghdr* message, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    int setsockopt(int level, int option_name, const void* option_value, socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }

    int getsockopt(int level, int option_name, void* option_value, socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }
};

class FstackDpdkSocketClient : public KernelSocketClient {
protected:
    using KernelSocketClient::KernelSocketClient;

    KernelSocketStream* create_stream(int socket_family) override { __builtin_trap() /* STUB: not implemented */; }

    int fd_connect(int fd, const sockaddr* remote, socklen_t addrlen) override { __builtin_trap() /* STUB: not implemented */; }
};

class FstackDpdkSocketServer : public KernelSocketServer {
public:
    using KernelSocketServer::KernelSocketServer;

    ~FstackDpdkSocketServer() override { __builtin_trap() /* STUB: not implemented */; }

    int bind(const EndPoint& ep) override { __builtin_trap() /* STUB: not implemented */; }

    int bind(const char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    int listen(int backlog) override { __builtin_trap() /* STUB: not implemented */; }

    int setsockopt(int level, int option_name, const void* option_value, socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }

    int getsockopt(int level, int option_name, void* option_value, socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* accept(EndPoint* remote_endpoint = nullptr) override { __builtin_trap() /* STUB: not implemented */; }

protected:
    using KernelSocketServer::do_accept;

    KernelSocketStream* create_stream(int fd) override { __builtin_trap() /* STUB: not implemented */; }

    int do_accept(struct sockaddr* addr, socklen_t* addrlen) override { __builtin_trap() /* STUB: not implemented */; }
};

#endif // ENABLE_FSTACK_DPDK

/* ET Socket - Start */

constexpr static photon::EventsMap<
    EVUnderlay<EVENT_READ, EVENT_WRITE, EVENT_ERROR>,
    EVKey<EPOLLIN | EPOLLRDHUP, EPOLLOUT, EPOLLERR>>
    et_evmap;

struct NotifyContext {
    photon::thread* waiter[3] = {nullptr, nullptr, nullptr};

    int wait_for_state(uint32_t event, uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }

    void on_event(int ep_event) { __builtin_trap() /* STUB: not implemented */; }

    int wait_for_readable(uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }

    int wait_for_writable(uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }
};

struct ETPoller {
    int epfd = 0;
    EventLoop* loop = nullptr;

    int init() { __builtin_trap() /* STUB: not implemented */; }

    int fini() { __builtin_trap() /* STUB: not implemented */; }

    int waiter(EventLoop*) { __builtin_trap() /* STUB: not implemented */; }

    int notify(EventLoop*) { __builtin_trap() /* STUB: not implemented */; }

    int register_notifier(int fd, NotifyContext* context) { __builtin_trap() /* STUB: not implemented */; }

    int unregister_notifier(int fd) { __builtin_trap() /* STUB: not implemented */; }
};

thread_local ETPoller etpoller;

int et_poller_init() { __builtin_trap() /* STUB: not implemented */; }

int et_poller_fini() { __builtin_trap() /* STUB: not implemented */; }

template<typename IOCB, typename WAITCB>
static __FORCE_INLINE__ ssize_t etdoio(IOCB iocb, WAITCB waitcb) { __builtin_trap() /* STUB: not implemented */; }

class ETKernelSocketStream : public KernelSocketStream, public NotifyContext {
public:
    explicit ETKernelSocketStream(int fd) : KernelSocketStream(fd) { __builtin_trap() /* STUB: not implemented */; }

    ~ETKernelSocketStream() { __builtin_trap() /* STUB: not implemented */; }

    ssize_t sendfile(int in_fd, off_t offset, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

private:
    ssize_t do_send(int sockfd, const void* buf, size_t count, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_sendmsg(int sockfd, const struct msghdr* message, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_recv(int sockfd, void* buf, size_t count, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_recvmsg(int sockfd, struct msghdr* message, int flags, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_sendfile(int in_fd, off_t offset, size_t count) { __builtin_trap() /* STUB: not implemented */; }
};

class ETKernelSocketClient : public KernelSocketClient {
public:
    using KernelSocketClient::KernelSocketClient;

protected:
    KernelSocketStream* create_stream(int socket_family) override { __builtin_trap() /* STUB: not implemented */; }
};

class ETKernelSocketServer : public KernelSocketServer, public NotifyContext {
public:
    using KernelSocketServer::KernelSocketServer;

    ~ETKernelSocketServer() { __builtin_trap() /* STUB: not implemented */; }

    int bind(const EndPoint& ep) override { __builtin_trap() /* STUB: not implemented */; }

    int bind(const char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

protected:
    KernelSocketStream* create_stream(int fd) override { __builtin_trap() /* STUB: not implemented */; }

    int do_accept(struct sockaddr* addr, socklen_t* addrlen) override { __builtin_trap() /* STUB: not implemented */; }
};

#endif // __linux__

/* ET Socket - End */

extern "C" ISocketClient* new_tcp_socket_client(IPAddr* bind_ip, uint32_t bind_ip_n) { __builtin_trap() /* STUB: not implemented */; }
extern "C" ISocketServer* new_tcp_socket_server() { __builtin_trap() /* STUB: not implemented */; }
extern "C" ISocketClient* new_uds_client() { __builtin_trap() /* STUB: not implemented */; }
extern "C" ISocketServer* new_uds_server(bool autoremove) { __builtin_trap() /* STUB: not implemented */; }
#ifdef __linux__
extern "C" ISocketServer* new_zerocopy_tcp_server() { __builtin_trap() /* STUB: not implemented */; }
extern "C" ISocketClient* new_zerocopy_tcp_client() { __builtin_trap() /* STUB: not implemented */; }
#ifdef PHOTON_URING
extern "C" ISocketClient* new_iouring_tcp_client() { __builtin_trap() /* STUB: not implemented */; }
extern "C" ISocketServer* new_iouring_tcp_server() { __builtin_trap() /* STUB: not implemented */; }
#endif // PHOTON_URING
extern "C" ISocketClient* new_et_tcp_socket_client() { __builtin_trap() /* STUB: not implemented */; }
extern "C" ISocketServer* new_et_tcp_socket_server() { __builtin_trap() /* STUB: not implemented */; }
extern "C" ISocketClient* new_smc_socket_client() { __builtin_trap() /* STUB: not implemented */; }
extern "C" ISocketServer* new_smc_socket_server() { __builtin_trap() /* STUB: not implemented */; }
#ifdef ENABLE_FSTACK_DPDK
extern "C" ISocketClient* new_fstack_dpdk_socket_client() { __builtin_trap() /* STUB: not implemented */; }
extern "C" ISocketServer* new_fstack_dpdk_socket_server() { __builtin_trap() /* STUB: not implemented */; }
#endif // ENABLE_FSTACK_DPDK
#endif // __linux__

////////////////////////////////////////////////////////////////////////////////

/* Implementations in socket.h */

static int parse_port(estring_view& ep) { __builtin_trap() /* STUB: not implemented */; }

static void parse_addr(std::string_view s, IPAddr* addr) { __builtin_trap() /* STUB: not implemented */; }

EndPoint::EndPoint(const char* s_) { __builtin_trap() /* STUB: not implemented */; }

EndPoint EndPoint::parse(std::string_view s, uint16_t default_port) { __builtin_trap() /* STUB: not implemented */; }

LogBuffer& operator<<(LogBuffer& log, const IPAddr& addr) { __builtin_trap() /* STUB: not implemented */; }

LogBuffer& operator<<(LogBuffer& log, const EndPoint& ep) { __builtin_trap() /* STUB: not implemented */; }

}
}

LogBuffer& operator<<(LogBuffer& log, const in_addr& iaddr) { __builtin_trap() /* STUB: not implemented */; }
LogBuffer& operator<<(LogBuffer& log, const in6_addr& iaddr) { __builtin_trap() /* STUB: not implemented */; }
LogBuffer& operator<<(LogBuffer& log, const sockaddr_in& addr) { __builtin_trap() /* STUB: not implemented */; }
LogBuffer& operator<<(LogBuffer& log, const sockaddr_in6& addr) { __builtin_trap() /* STUB: not implemented */; }
