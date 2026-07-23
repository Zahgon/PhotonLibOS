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
#include <sys/epoll.h>
#include <sys/eventfd.h>
#include <unistd.h>

#include <vector>

#include <photon/common/alog.h>
#include <photon/common/utility.h>
#include <photon/thread/thread.h>
#include <photon/io/fd-events.h>
#include "events_map.h"
#include "reset_handle.h"

namespace photon {
#ifndef EPOLLRDHUP
#define EPOLLRDHUP 0
#endif

// maps interface event(s) to epoll defined events
using EVMAP = EventsMap<EVUnderlay<EPOLLIN | EPOLLRDHUP, EPOLLOUT, EPOLLERR>>;
constexpr static EVMAP evmap;
constexpr static uint32_t ERRBIT = EVMAP::UNDERLAY_EVENT_ERROR;
constexpr static uint32_t READBITS =
    EVMAP::UNDERLAY_EVENT_READ | ERRBIT | EPOLLHUP;
constexpr static uint32_t WRITEBITS =
    EVMAP::UNDERLAY_EVENT_WRITE | ERRBIT | EPOLLHUP;

struct InFlightEvent {
    uint32_t interests = 0, _;
    void* reader_data;
    void* writer_data;
    void* error_data;
};

const static uint32_t EVENT_RWEO = EVENT_RWE | ONE_SHOT;

class EventEngineEPoll : public MasterEventEngine, public CascadingEventEngine, public ResetHandle {
public:
    int _evfd = -1;
    int _engine_fd = -1;
    int init() { __builtin_trap() /* STUB: not implemented */; }
    int reset() override { __builtin_trap() /* STUB: not implemented */; }
    virtual ~EventEngineEPoll() override { __builtin_trap() /* STUB: not implemented */; }
    int if_close_fd(int& fd) { __builtin_trap() /* STUB: not implemented */; }
    int ctl(int fd, int op, uint32_t events,
            int ignore_error_1 = 0, int ignore_error_2 = 0) { __builtin_trap() /* STUB: not implemented */; }

    std::vector<InFlightEvent> _inflight_events;
    virtual int add_interest(Event e) override { __builtin_trap() /* STUB: not implemented */; }

    virtual int rm_interest(Event e) override { __builtin_trap() /* STUB: not implemented */; }

    epoll_event _events[16];
    uint16_t _events_remain = 0;
    int do_epoll_wait(uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }
    template <typename DataCB, typename FDCB>
    void wait_for_events(uint64_t timeout, const DataCB& datacb,
                         const FDCB& fdcb) { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t wait_for_events(void** data, size_t count,
                                    Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t wait_and_fire_events(uint64_t timeout) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int cancel_wait() override { __builtin_trap() /* STUB: not implemented */; }

    int wait_for_fd(int fd, uint32_t interest, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }
};

__attribute__((noinline)) static
EventEngineEPoll* new_epoll_engine(ALogStringL role) { __builtin_trap() /* STUB: not implemented */; }

MasterEventEngine* new_epoll_master_engine() { __builtin_trap() /* STUB: not implemented */; }

CascadingEventEngine* new_epoll_cascading_engine() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace photon
