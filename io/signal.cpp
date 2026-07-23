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

#include "signal.h"
#include <cstdlib>
#include <unistd.h>
#include <pthread.h>
#ifdef __APPLE__
#include <sys/event.h>
#else
#include <sys/signalfd.h>
#endif
#include <sys/types.h>
#include "fd-events.h"
#include "../common/event-loop.h"
#include "../common/alog.h"
#include "reset_handle.h"

namespace photon
{
    static constexpr int SIGNAL_MAX = 64;

    static int sgfd = -1;
    static vcpu_base* signal_vcpu = nullptr;
    static void* sighandlers[SIGNAL_MAX + 1];
    static sigset_t infoset = {0};
    static sigset_t sigset = {-1U};
    static EventLoop* eloop = nullptr;
    static photon::mutex init_mutex;
#ifdef __APPLE__
    struct kevent _events[32];
    struct timespec tm {0, 0};
#define WATCH_SIGNAL(signum, handler) { \
      struct kevent evt; \
      if (handler == SIG_IGN) { \
        EV_SET(&evt, signum, EVFILT_SIGNAL, EV_DELETE, 0, 0, nullptr); \
      } else { \
        EV_SET(&evt, signum, EVFILT_SIGNAL, EV_ADD | EV_CLEAR, 0, 0, nullptr); \
      } \
      int ret = kevent(sgfd, &evt, 1, nullptr, 0, nullptr); \
      if (ret < 0) LOG_WARN("failed to submit events with kevent()"); \
    }
#else
#define WATCH_SIGNAL(signum, handler)
#endif

    static int set_signal_mask()
    { __builtin_trap() /* STUB: not implemented */; }
    int block_all_signal() { __builtin_trap() /* STUB: not implemented */; }
    static int clear_signal_mask()
    { __builtin_trap() /* STUB: not implemented */; }
    static int update_signal_mask(int signum, void* oldh, void* newh)
    { __builtin_trap() /* STUB: not implemented */; }

    sighandler_t sync_signal(int signum, sighandler_t handler)
    { __builtin_trap() /* STUB: not implemented */; }

    int sync_sigaction(int signum, const struct sigaction *act, struct sigaction *oldact)
    { __builtin_trap() /* STUB: not implemented */; }

    static int wait_for_signal(void*, EventLoop*)
    { __builtin_trap() /* STUB: not implemented */; }

    static int fire_signal(void*, EventLoop*)
    { __builtin_trap() /* STUB: not implemented */; }

    class SignalResetHandle : public ResetHandle {
        int reset() override { __builtin_trap() /* STUB: not implemented */; }
    };
    static SignalResetHandle *reset_handler = nullptr;

    int sync_signal_init()
    { __builtin_trap() /* STUB: not implemented */; }

    int sync_signal_fini()
    { __builtin_trap() /* STUB: not implemented */; }
}
