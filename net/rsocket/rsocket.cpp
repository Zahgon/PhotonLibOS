#include "rsocket.h"

#include <fcntl.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/alog.h>
#include <photon/common/iovector.h>
#include <photon/common/timeout.h>
#include <photon/net/basic_socket.h>
#include <photon/net/socket.h>
#include <photon/thread/thread11.h>
#include <rdma/rsocket.h>
#include <netinet/tcp.h>

#include <vector>

namespace photon {
namespace net {

struct tmp_msg_hdr : public ::msghdr {
    tmp_msg_hdr(const iovec* iov, int iovcnt) : ::msghdr{} { __builtin_trap() /* STUB: not implemented */; }

    explicit tmp_msg_hdr(iovector_view& view)
        : tmp_msg_hdr(view.iov, view.iovcnt) { __builtin_trap() /* STUB: not implemented */; }

    operator ::msghdr*() { __builtin_trap() /* STUB: not implemented */; }
};

struct RSockFD {
    int fd = -1;

    explicit RSockFD(int fd) : fd(fd) { __builtin_trap() /* STUB: not implemented */; }
    RSockFD() { __builtin_trap() /* STUB: not implemented */; }
    ~RSockFD() { __builtin_trap() /* STUB: not implemented */; }
    RSockFD(const RSockFD&) = delete;
    RSockFD& operator=(const RSockFD&) = delete;
    RSockFD(RSockFD&& o) { __builtin_trap() /* STUB: not implemented */; }
    RSockFD& operator=(RSockFD&& o) { __builtin_trap() /* STUB: not implemented */; }

    operator bool() const { __builtin_trap() /* STUB: not implemented */; }

    int close() { __builtin_trap() /* STUB: not implemented */; }

    Object* get_underlay_object(uint64_t) { __builtin_trap() /* STUB: not implemented */; }

    int setsockopt(int level, int option_name, const void* option_value,
                   socklen_t option_len) { __builtin_trap() /* STUB: not implemented */; }
    int getsockopt(int level, int option_name, void* option_value,
                   socklen_t* option_len) { __builtin_trap() /* STUB: not implemented */; }

    int do_get_name(int fd, Getter getter, EndPoint& addr) { __builtin_trap() /* STUB: not implemented */; }

    int getsockname(photon::net::EndPoint& addr) { __builtin_trap() /* STUB: not implemented */; }
    int getpeername(photon::net::EndPoint& addr) { __builtin_trap() /* STUB: not implemented */; }
    int do_poll(int events, uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }

    template <int EVENT, typename FUNC, typename... ARGS>
    ssize_t do_io_action(uint64_t t, FUNC f, ARGS... args) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t recv(uint64_t timeout, void* buf, size_t count, int flags = 0) { __builtin_trap() /* STUB: not implemented */; }
    ssize_t recv(uint64_t timeout, const struct iovec* iov, int iovcnt,
                 int flags = 0) { __builtin_trap() /* STUB: not implemented */; }
    ssize_t read(uint64_t timeout, void* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }
    ssize_t readv(uint64_t timeout, const struct iovec* iov, int iovcnt) { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(uint64_t timeout, const void* buf, size_t count,
                 int flags = 0) { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(uint64_t timeout, const struct iovec* iov, int iovcnt,
                 int flags = 0) { __builtin_trap() /* STUB: not implemented */; }
    ssize_t write(uint64_t timeout, const void* buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }
    ssize_t writev(uint64_t timeout, const struct iovec* iov, int iovcnt) { __builtin_trap() /* STUB: not implemented */; }
    int shutdown(ShutdownHow how) { __builtin_trap() /* STUB: not implemented */; }
    int bind(const photon::net::EndPoint& addr) { __builtin_trap() /* STUB: not implemented */; }

    int listen(int backlog) { __builtin_trap() /* STUB: not implemented */; }

    template <typename Func>
    RSockFD accept(uint64_t timeout, photon::net::EndPoint* remote_endpoint,
                   Func&& interrupt) { __builtin_trap() /* STUB: not implemented */; }

    int connect(uint64_t timeout,
                const photon::net::EndPoint& remote_endpoint) { __builtin_trap() /* STUB: not implemented */; }
};

class RSocketStream : public photon::net::ISocketStream {
public:
    RSockFD rfd;
    uint64_t m_timeout = -1ULL;

    explicit RSocketStream(RSockFD&& fd) : rfd(std::move(fd)) { __builtin_trap() /* STUB: not implemented */; }

    uint64_t timeout() const override { __builtin_trap() /* STUB: not implemented */; }
    void timeout(uint64_t tm) override { __builtin_trap() /* STUB: not implemented */; }
    Object* get_underlay_object(uint64_t) override { __builtin_trap() /* STUB: not implemented */; }
    int setsockopt(int level, int option_name, const void* option_value,
                   socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }
    int getsockopt(int level, int option_name, void* option_value,
                   socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }
    int getsockname(photon::net::EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    int getpeername(photon::net::EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    int getsockname(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    int getpeername(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t sendfile(int in_fd, off_t offset, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    int close() override { __builtin_trap() /* STUB: not implemented */; }

    int shutdown(ShutdownHow how) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t recv(void* buf, size_t count, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t recv(const struct iovec* iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(const void* buf, size_t count, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(const struct iovec* iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t read(void* buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t readv(const struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t write(const void* buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t writev(const struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }
};

struct SocketOpt {
    int level;
    int opt_name;
    void* opt_val;
    socklen_t opt_len;
};

class SockOptBuffer : public std::vector<SocketOpt> {
protected:
    static constexpr uint64_t BUFFERSIZE = 4096;
    char buffer[BUFFERSIZE];
    char* ptr = buffer;

public:
    int put_opt(int level, int name, const void* val, socklen_t len) { __builtin_trap() /* STUB: not implemented */; }

    int get_opt(int level, int name, void* val, socklen_t* len) { __builtin_trap() /* STUB: not implemented */; }

    virtual int setsockopt(RSockFD& rfd) { __builtin_trap() /* STUB: not implemented */; }
};

class RSocketClient : public photon::net::ISocketClient {
public:
    uint64_t m_timeout = -1ULL;
    SockOptBuffer m_opts;

    photon::net::ISocketStream* connect(const char* path,
                                        size_t count = 0) override { __builtin_trap() /* STUB: not implemented */; }

    photon::net::ISocketStream* connect(
        const photon::net::EndPoint& remote,
        const photon::net::EndPoint* local) override { __builtin_trap() /* STUB: not implemented */; }

    ~RSocketClient() override { __builtin_trap() /* STUB: not implemented */; }

    Object* get_underlay_object(uint64_t) override { __builtin_trap() /* STUB: not implemented */; }

    int setsockopt(int level, int option_name, const void* option_value,
                   socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }

    int getsockopt(int level, int option_name, void* option_value,
                   socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }

    uint64_t timeout() const override { __builtin_trap() /* STUB: not implemented */; }

    void timeout(uint64_t tm) override { __builtin_trap() /* STUB: not implemented */; }
};

class RSocketServer : public photon::net::ISocketServer {
public:
    RSockFD rfd;
    bool m_block_serv = false;
    bool waiting = false;
    Handler m_handler;
    std::atomic<photon::thread*> workth{};
    uint64_t m_timeout = -1ULL;
    ~RSocketServer() override { __builtin_trap() /* STUB: not implemented */; }
    int bind(const EndPoint& ep) override { __builtin_trap() /* STUB: not implemented */; }
    int bind(const char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    int listen(int backlog = 1024) override { __builtin_trap() /* STUB: not implemented */; }
    photon::net::ISocketStream* accept(
        photon::net::EndPoint* remote_endpoint = nullptr) override { __builtin_trap() /* STUB: not implemented */; }

    ISocketServer* set_handler(Handler handler) override { __builtin_trap() /* STUB: not implemented */; }
    static void handler(Handler m_handler, photon::net::ISocketStream* sess) { __builtin_trap() /* STUB: not implemented */; }
    bool check_running() { __builtin_trap() /* STUB: not implemented */; }
    int accept_loop() { __builtin_trap() /* STUB: not implemented */; }

    int start_loop(bool block) override { __builtin_trap() /* STUB: not implemented */; }
    void terminate() final { __builtin_trap() /* STUB: not implemented */; }
    Object* get_underlay_object(uint64_t) override { __builtin_trap() /* STUB: not implemented */; }

    int setsockopt(int level, int option_name, const void* option_value,
                   socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }
    int getsockopt(int level, int option_name, void* option_value,
                   socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }

    uint64_t timeout() const override { __builtin_trap() /* STUB: not implemented */; }
    void timeout(uint64_t tm) override { __builtin_trap() /* STUB: not implemented */; }
    int getsockname(photon::net::EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    int getpeername(photon::net::EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    int getsockname(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    int getpeername(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
};

extern "C" photon::net::ISocketClient* new_rsocket_client() { __builtin_trap() /* STUB: not implemented */; }

extern "C" photon::net::ISocketServer* new_rsocket_server() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace net
}  // namespace photon