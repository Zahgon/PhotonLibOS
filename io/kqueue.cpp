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

#include <photon/io/fd-events.h>
#include <inttypes.h>
#include <unistd.h>
#include <vector>
#include <sys/event.h>
#include <photon/common/alog.h>
#include <photon/thread/thread.h>
#include "events_map.h"
#include "reset_handle.h"

namespace photon {

constexpr static EventsMap<EVUnderlay<EVFILT_READ, EVFILT_WRITE, EVFILT_EXCEPT>>
    evmap;

constexpr static struct timespec tm00 = {0, 0};

class KQueue : public MasterEventEngine, public CascadingEventEngine, public ResetHandle {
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

    int init() { __builtin_trap() /* STUB: not implemented */; }

    int reset() override { __builtin_trap() /* STUB: not implemented */; }

    ~KQueue() override { __builtin_trap() /* STUB: not implemented */; }

    int do_kevent(const struct kevent *changelist, int nchanges,
                        struct kevent *eventlist,  int nevents,
                        const struct timespec *timeout, int ntry = 5) { __builtin_trap() /* STUB: not implemented */; }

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

__attribute__((noinline))
static KQueue* new_kqueue_engine(bool is_master) { __builtin_trap() /* STUB: not implemented */; }

MasterEventEngine* new_kqueue_master_engine() { __builtin_trap() /* STUB: not implemented */; }

CascadingEventEngine* new_kqueue_cascading_engine() { __builtin_trap() /* STUB: not implemented */; }


} // namespace photon
