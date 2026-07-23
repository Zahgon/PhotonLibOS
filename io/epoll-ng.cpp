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

#include <errno.h>
#include <photon/common/alog.h>
#include <photon/common/timeout.h>
#include <photon/common/utility.h>
#include <photon/io/fd-events.h>
#include <photon/thread/thread.h>
#include <sys/epoll.h>
#include <sys/eventfd.h>
#include <unistd.h>

#include <vector>

#include "reset_handle.h"

namespace photon {
#ifndef EPOLLRDHUP
#define EPOLLRDHUP 0
#endif

class EventEngineEPollNG : public MasterEventEngine,
                           public CascadingEventEngine,
                           public ResetHandle {
public:
    static int if_close_fd(int& fd) { __builtin_trap() /* STUB: not implemented */; }

    struct Poller {
        epoll_event events[16];
        int epfd = -1;
        int remains = 0;

        int init() { __builtin_trap() /* STUB: not implemented */; }

        void fini() { __builtin_trap() /* STUB: not implemented */; }

        int ctl(int fd, int op, uint32_t events, epoll_data_t data) { __builtin_trap() /* STUB: not implemented */; }

        int add(int fd, uint32_t events, epoll_data_t data) { __builtin_trap() /* STUB: not implemented */; }

        int rm(int fd, uint32_t events, epoll_data_t data) { __builtin_trap() /* STUB: not implemented */; }

        template <typename DataCB, typename FDCB>
        int notify_one(const DataCB& datacb, const FDCB& fdcb) { __builtin_trap() /* STUB: not implemented */; }

        template <typename DataCB, typename FDCB>
        int notify_all(const DataCB& datacb, const FDCB& fdcb) { __builtin_trap() /* STUB: not implemented */; }

        void reap(uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }
    };

    enum class POLLERTYPE : int {
        ENGINE = 0,
        READER = 1,
        WRITER = 2,
        ERROR = 3,
        EVENT = 4,
    };

    Poller pl[4];

#define engine (pl[(int)POLLERTYPE::ENGINE])
#define rpoller (pl[(int)POLLERTYPE::READER])
#define wpoller (pl[(int)POLLERTYPE::WRITER])
#define epoller (pl[(int)POLLERTYPE::ERROR])
#define poller(x) (pl[(int)x])

    int evfd = -1;

    int init() { __builtin_trap() /* STUB: not implemented */; }
    int fini() { __builtin_trap() /* STUB: not implemented */; }
    int reset() override { __builtin_trap() /* STUB: not implemented */; }
    virtual ~EventEngineEPollNG() override { __builtin_trap() /* STUB: not implemented */; }

    virtual int add_interest(Event e) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int rm_interest(Event e) override { __builtin_trap() /* STUB: not implemented */; }

    template <typename DataCB, typename FDCB>
    void wait_for_events(uint64_t timeout, const DataCB& datacb,
                         const FDCB& fdcb) { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t wait_for_events(void** data, size_t count,
                                    Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t wait_and_fire_events(uint64_t timeout) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int cancel_wait() override { __builtin_trap() /* STUB: not implemented */; }

    int wait_for_fd(int fd, uint32_t interests, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }
};

__attribute__((noinline)) static EventEngineEPollNG* new_epoll_ng_engine() { __builtin_trap() /* STUB: not implemented */; }

MasterEventEngine* new_epoll_ng_master_engine() { __builtin_trap() /* STUB: not implemented */; }

CascadingEventEngine* new_epoll_ng_cascading_engine() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace photon
