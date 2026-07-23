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

#include "datagram_socket.h"

#include <sys/fcntl.h>
#include <sys/un.h>
#include <unistd.h>
#include <photon/common/alog.h>
#include <photon/common/utility.h>
#include <photon/io/fd-events.h>
#include <photon/net/basic_socket.h>
#include <photon/net/socket.h>
#include "base_socket.h"

namespace photon {
namespace net {

constexpr static size_t MAX_UDP_MESSAGE_SIZE = 65507ULL;
constexpr static size_t MAX_UDS_MESSAGE_SIZE = 207ULL * 1024;

class DatagramSocketBase : public IDatagramSocket {
protected:
    uint64_t m_timeout = -1;
    int fd;
    const size_t m_max_msg_size;

    int set_fd_nonblocking(int fd) { __builtin_trap() /* STUB: not implemented */; }

public:
    DatagramSocketBase(int AF, size_t maxsize)
        : fd(AF), m_max_msg_size(maxsize) { __builtin_trap() /* STUB: not implemented */; }

    int init(int nfd) { __builtin_trap() /* STUB: not implemented */; }

    ~DatagramSocketBase() override { __builtin_trap() /* STUB: not implemented */; }

    virtual uint64_t flags() override { __builtin_trap() /* STUB: not implemented */; }

    virtual uint64_t max_message_size() override { __builtin_trap() /* STUB: not implemented */; }

    int do_connect(const sockaddr_storage* s) { __builtin_trap() /* STUB: not implemented */; }

    int do_bind(const sockaddr_storage* s) { __builtin_trap() /* STUB: not implemented */; }
    ssize_t do_send(const iovec* iov, int iovcnt, sockaddr* addr,
                    size_t addrlen, int flags = 0) { __builtin_trap() /* STUB: not implemented */; }
    ssize_t do_recv(const iovec* iov, int iovcnt, sockaddr* addr,
                    size_t* addrlen, int flags) { __builtin_trap() /* STUB: not implemented */; }
    virtual Object* get_underlay_object(uint64_t recursion) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int setsockopt(int level, int option_name, const void* option_value,
                           socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; };
    virtual int getsockopt(int level, int option_name, void* option_value,
                           socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }
    // get/set timeout, in us, (default +∞)
    virtual uint64_t timeout() const override { __builtin_trap() /* STUB: not implemented */; }
    virtual void timeout(uint64_t tm) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int getsockname(EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int getpeername(EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int getsockname(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int getpeername(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
};

class UDP : public DatagramSocketBase {
public:
    using DatagramSocketBase::DatagramSocketBase;
    virtual int connect(const Addr* addr, size_t addr_len) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int bind(const Addr* addr, size_t addr_len) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t send(const struct iovec* iov, int iovcnt, const Addr* addr,
                         size_t addr_len, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t recv(const struct iovec* iov, int iovcnt, Addr* addr,
                         size_t* addr_len, int flags) override { __builtin_trap() /* STUB: not implemented */; }
};

// UNIX-domain socket for datagram
class UDS : public DatagramSocketBase {
public:
    using DatagramSocketBase::DatagramSocketBase;
    struct sockaddr_un to_addr_un(const void* addr, size_t addr_len) { __builtin_trap() /* STUB: not implemented */; }
    virtual int connect(const Addr* addr, size_t addr_len) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int bind(const Addr* addr, size_t addr_len) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t send(const struct iovec* iov, int iovcnt, const Addr* addr,
                         size_t addr_len, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t recv(const struct iovec* iov, int iovcnt, Addr* addr,
                         size_t* addr_len, int flags) override { __builtin_trap() /* STUB: not implemented */; }
};

UDPSocket* new_udp_socket(int fd) { __builtin_trap() /* STUB: not implemented */; }

UDS_DatagramSocket* new_uds_datagram_socket(int fd) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace net
}  // namespace photon