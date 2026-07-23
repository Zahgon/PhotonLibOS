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

#include "basic_socket.h"

#include <errno.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/socket.h>
#ifdef __linux__
#include <linux/errqueue.h>
#include <sys/sendfile.h>
#endif
#ifdef _WIN32
#include <photon/io/iocp.h>
#endif
#include <sys/uio.h>
#include <photon/io/fd-events.h>
#include <photon/net/socket.h>
#include <photon/thread/thread.h>
#include <photon/common/alog.h>
#include <photon/common/iovector.h>
#include <photon/common/utility.h>
#include "base_socket.h"

#ifndef MSG_ZEROCOPY
#define MSG_ZEROCOPY    0x4000000
#endif

#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0
#endif

#ifndef MSG_ERRQUEUE
#define MSG_ERRQUEUE 0
#endif

#ifndef SO_EE_ORIGIN_ZEROCOPY
#define SO_EE_ORIGIN_ZEROCOPY		5
#endif

#ifndef SO_EE_CODE_ZEROCOPY_COPIED
#define SO_EE_CODE_ZEROCOPY_COPIED	1
#endif

namespace photon {
namespace net {
// POSIX standard
int set_fd_nonblocking(int fd) { __builtin_trap() /* STUB: not implemented */; }

int set_socket_nonblocking(int fd) { __builtin_trap() /* STUB: not implemented */; }

int connect(int fd, const struct sockaddr *addr, socklen_t addrlen,
            Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

int accept(int fd, struct sockaddr *addr, socklen_t *addrlen,
           Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t read(int fd, void *buf, size_t count, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t readv(int fd, const struct iovec *iov, int iovcnt, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t sendfile(int out_fd, int in_fd, off_t *offset, size_t count,
                 Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t read_n(int fd, void *buf, size_t count, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t sendfile_n(int out_fd, int in_fd, off_t *offset, size_t count,
                   Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t readv_n(int fd, struct iovec *iov, int iovcnt, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t send(int fd, const void *buf, size_t count, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t sendmsg(int fd, const struct msghdr* msg, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t recv(int fd, void* buf, size_t count, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t recvmsg(int fd, struct msghdr* msg, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t sendv(int fd, const struct iovec *iov, int iovcnt, int flag, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t send_n(int fd, const void *buf, size_t count, int flag, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t sendv_n(int fd, struct iovec *iov, int iovcnt, int flag, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t write(int fd, const void *buf, size_t count, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t writev(int fd, const struct iovec *iov, int iovcnt, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t write_n(int fd, const void *buf, size_t count, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t writev_n(int fd, struct iovec *iov, int iovcnt, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t sendfile_n(ISocketStream* out_stream,
            int in_fd, off_t offset, size_t count, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

bool ISocketStream::skip_read(size_t count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t ISocketStream::recv_at_least(void* buf, size_t count, size_t least, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t ISocketStream::recv_at_least_mutable(struct iovec *iov, int iovcnt,
                                             size_t least, int flags /*=0*/) { __builtin_trap() /* STUB: not implemented */; }

int do_get_name(int fd, Getter getter, EndPoint& addr) { __builtin_trap() /* STUB: not implemented */; }

int do_get_name(int fd, Getter getter, char* path, size_t count) { __builtin_trap() /* STUB: not implemented */; }

int fill_uds_path(struct sockaddr_un& name, const char* path, size_t count) { __builtin_trap() /* STUB: not implemented */; }

#ifdef __linux__
static int recv_errqueue(int fd, uint32_t &ret_counter) { __builtin_trap() /* STUB: not implemented */; }

inline bool is_counter_less_than(uint32_t left, uint32_t right) { __builtin_trap() /* STUB: not implemented */; }

int zerocopy_confirm(int fd, uint32_t num_calls, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }
#endif // __linux__

}  // namespace net
}  // namespace photon
