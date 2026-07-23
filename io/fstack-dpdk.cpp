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

#include "fstack-dpdk.h"

#include <unistd.h>
#include <sys/ioctl.h>
#include <netinet/tcp.h>
#include <vector>

#include <ff_api.h>

#include "fd-events.h"
#include "events_map.h"
#include "../thread/thread11.h"
#include "../common/alog.h"
#include "../net/basic_socket.h"
#include "reset_handle.h"

#ifndef EVFILT_EXCEPT
#define EVFILT_EXCEPT (-15)
#endif

namespace photon {

constexpr static EventsMap<EVUnderlay<EVFILT_READ, EVFILT_WRITE, EVFILT_EXCEPT>>
    evmap;

class FstackDpdkEngine : public MasterEventEngine, public CascadingEventEngine, public ResetHandle {
public:
    struct InFlightEvent {
        uint32_t interests = 0;
        void* reader_data;
        void* writer_data;
        void* error_data;
    };
    struct kevent _events[32];
    int _kq = -1;
    uint32_t _n = 0;    // # of events to submit
    struct timespec _tm = {0, 0};  // used for poll

    int init() { __builtin_trap() /* STUB: not implemented */; }

    int reset() override { __builtin_trap() /* STUB: not implemented */; }

    ~FstackDpdkEngine() override { __builtin_trap() /* STUB: not implemented */; }

    int enqueue(int fd, short event, uint16_t action, uint32_t event_flags, void* udata, bool immediate = false) { __builtin_trap() /* STUB: not implemented */; }

    int wait_for_fd(int fd, uint32_t interests, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t wait_and_fire_events(uint64_t timeout) override { __builtin_trap() /* STUB: not implemented */; }

    int cancel_wait() override { __builtin_trap() /* STUB: not implemented */; }

    // This vector is used to filter invalid add/rm_interest requests which may affect kevent's
    // functionality.
    std::vector<InFlightEvent> _inflight_events;
    int add_interest(Event e) override { __builtin_trap() /* STUB: not implemented */; }

    int rm_interest(Event e) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t wait_for_events(void** data,
            size_t count, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }
};

static thread_local MasterEventEngine* g_engine = nullptr;

static int poll_engine(void* arg) { __builtin_trap() /* STUB: not implemented */; }

int fstack_dpdk_init() { __builtin_trap() /* STUB: not implemented */; }

int fstack_dpdk_fini() { __builtin_trap() /* STUB: not implemented */; }

int fstack_socket(int domain, int type, int protocol) { __builtin_trap() /* STUB: not implemented */; }

// linux_sockaddr is required by f-stack api, and has the same layout to sockaddr
static_assert(sizeof(linux_sockaddr) == sizeof(sockaddr));

int fstack_connect(int sockfd, const struct sockaddr* addr, socklen_t addrlen, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

int fstack_listen(int sockfd, int backlog) { __builtin_trap() /* STUB: not implemented */; }

int fstack_bind(int sockfd, const struct sockaddr* addr, socklen_t addrlen) { __builtin_trap() /* STUB: not implemented */; }

int fstack_accept(int sockfd, struct sockaddr* addr, socklen_t* addrlen, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

int fstack_close(int fd) { __builtin_trap() /* STUB: not implemented */; }

int fstack_shutdown(int sockfd, int how) { __builtin_trap() /* STUB: not implemented */; }

ssize_t fstack_send(int sockfd, const void* buf, size_t count, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t fstack_sendmsg(int sockfd, const struct msghdr* message, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t fstack_recv(int sockfd, void* buf, size_t count, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t fstack_recvmsg(int sockfd, struct msghdr* message, int flags, Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

int fstack_setsockopt(int socket, int level, int option_name, const void* option_value, socklen_t option_len) { __builtin_trap() /* STUB: not implemented */; }

int fstack_getsockopt(int socket, int level, int option_name, void* option_value, socklen_t* option_len) { __builtin_trap() /* STUB: not implemented */; }

} // namespace photon
