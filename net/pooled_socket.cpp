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
#include <netinet/tcp.h>
#include <vector>
#include <unordered_set>
#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/string_view.h>
#include <photon/io/fd-events.h>
#include <photon/thread/thread11.h>
#include <photon/thread/timer.h>
#include <photon/net/basic_socket.h>
#include <photon/net/utils.h>
#include "base_socket.h"

namespace photon {
namespace net {

class TCPSocketPool;
struct StreamListHead;

class PooledTCPSocketStream : public ForwardSocketStream {
public:
    TCPSocketPool* pool;
    StreamListHead* head;
    bool drop = false;

    PooledTCPSocketStream(ISocketStream* stream, TCPSocketPool* pool, StreamListHead* head)
            : ForwardSocketStream(stream, false), pool(pool), head(head) { __builtin_trap() /* STUB: not implemented */; }
    // release socket back to pool when dtor
    ~PooledTCPSocketStream() override;
    // forwarding all actions
    int shutdown(ShutdownHow how) override { __builtin_trap() /* STUB: not implemented */; }

#define FORWARD_SOCK_ACT(pred, action, count) \
    if (count == 0) return 0;                 \
    auto ret = m_underlay->action;            \
    drop = std::pred<ssize_t>()(ret, 0);      \
    return ret

    int close() override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t read(void* buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t write(const void* buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t readv(const struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t readv_mutable(struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t writev(const struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t writev_mutable(struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t recv(void* buf, size_t count, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t recv(const struct iovec* iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(const void* buf, size_t count, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(const struct iovec* iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t sendfile(int in_fd, off_t offset, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

#undef FORWARD_SOCK_ACT
};

struct StreamListNode : public intrusive_list_node<StreamListNode> {
    std::unique_ptr<ISocketStream> stream;
    StreamListHead* head;
    Timeout timeout;
    StreamListNode(ISocketStream* stream, StreamListHead* head, uint64_t TTL_us) :
        stream(stream), head(head), timeout(TTL_us) { __builtin_trap() /* STUB: not implemented */; }
};

struct StreamListHead : public StreamListNode {
    StreamListHead* _key_next = this;
    // total # of sockets, including those in use, not including the head
    uint32_t _refcnt = 0;
    uint16_t _key_len;
    char _key[0];

    StreamListHead(std::string_view k) : StreamListNode(0, 0, 0) { __builtin_trap() /* STUB: not implemented */; }
    std::string_view key() const { __builtin_trap() /* STUB: not implemented */; }
    static StreamListHead* create(std::string_view key) { __builtin_trap() /* STUB: not implemented */; }
    void destroy() { __builtin_trap() /* STUB: not implemented */; }
};

struct StreamList : intrusive_list<StreamListNode> {
    StreamList(const StreamList&) = delete;
    StreamList(StreamList&& rhs) { __builtin_trap() /* STUB: not implemented */; }
    StreamList(std::string_view key)  { __builtin_trap() /* STUB: not implemented */; }
    ~StreamList() { __builtin_trap() /* STUB: not implemented */; }
    StreamListHead* head() const { __builtin_trap() /* STUB: not implemented */; }
    void operator=(const StreamList&) = delete;
    void operator=(StreamList&& rhs) { __builtin_trap() /* STUB: not implemented */; }
};

struct Hash {
    size_t operator()(const StreamList& list) const { __builtin_trap() /* STUB: not implemented */; }
};

struct Equal {
    bool operator()(const StreamList& a, const StreamList& b) const { __builtin_trap() /* STUB: not implemented */; }
    bool operator()(const StreamList& a, std::string_view b) const { __builtin_trap() /* STUB: not implemented */; }
};

class TCPSocketPool : public ISocketPool {
public:
    SocketPoolArgs args;
    std::unordered_set<StreamList, Hash, Equal> sockmap;
    StreamListHead *_key_head = nullptr;
    CascadingEventEngine* ev = new_default_cascading_engine();
    join_handle* collector = thread_enable_join(
        thread_create11(&TCPSocketPool::collect, this));

    TCPSocketPool(const SocketPoolArgs& args) : args(args) { __builtin_trap() /* STUB: not implemented */; }

    ~TCPSocketPool() override { __builtin_trap() /* STUB: not implemented */; }

    __attribute__((noinline))
    static void logerr_no_client() { __builtin_trap() /* STUB: not implemented */; }
    int setsockopt(int level, int option_name, const void* option_value, socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }
    int getsockopt(int level, int option_name, void* option_value, socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }
    uint64_t timeout() const override { __builtin_trap() /* STUB: not implemented */; }
    void timeout(uint64_t tm) override { __builtin_trap() /* STUB: not implemented */; }
    Object* get_underlay_object(uint64_t recursion = 0) override { __builtin_trap() /* STUB: not implemented */; }

    // all fd < 0 treated as socket not based on fd
    // and always reuseable. Using such socket needs user
    // to check if connected socket is still usable.
    // if there still have unread bytes in stream, it should be closed.
    bool stream_reusable(int fd) { __builtin_trap() /* STUB: not implemented */; }

    void add_watch(int fd, StreamListNode* node) { __builtin_trap() /* STUB: not implemented */; }

    int rm_watch(StreamListNode* node) { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* connect(const char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    ISocketStream* connect(const EndPoint& remote,
                           const EndPoint* local) override { __builtin_trap() /* STUB: not implemented */; }
    ISocketStream* connect(std::string_view key, const EndPoint& remote, const EndPoint* local = nullptr) override { __builtin_trap() /* STUB: not implemented */; }
    ISocketStream* connect(std::string_view domain_name, uint16_t port, const EndPoint* local = nullptr) override { __builtin_trap() /* STUB: not implemented */; }
    ISocketStream* connect(std::string_view key, std::string_view domain_name, uint16_t port, const EndPoint* local = nullptr) override { __builtin_trap() /* STUB: not implemented */; }
    ISocketStream* connect(std::string_view key, TempDelegate<ISocketStream*> connector) override { __builtin_trap() /* STUB: not implemented */; }

    void set_keepalive(ISocketStream* stream) { __builtin_trap() /* STUB: not implemented */; }

    void release(StreamListHead* head, ISocketStream* stream) { __builtin_trap() /* STUB: not implemented */; }

    Timeout check_expire_heartbeat() { __builtin_trap() /* STUB: not implemented */; }

    void check_fd_state(Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    void collect() { __builtin_trap() /* STUB: not implemented */; }
};

inline PooledTCPSocketStream::~PooledTCPSocketStream() { __builtin_trap() /* STUB: not implemented */; }

extern "C" ISocketPool* new_tcp_socket_pool(const SocketPoolArgs& args) { __builtin_trap() /* STUB: not implemented */; }

}
}
