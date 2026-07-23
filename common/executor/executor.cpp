#include "executor.h"

#include <photon/common/alog.h>
#include <photon/common/event-loop.h>
#include <photon/common/executor/executor.h>
#include <photon/common/lockfree_queue.h>
#include <photon/common/utility.h>
#include <photon/io/fd-events.h>
#include <photon/thread/thread-pool.h>
#include <photon/thread/thread11.h>

#include <atomic>
#include <thread>

namespace photon {

class Executor::ExecutorImpl {
public:
    using CBList =
        common::RingChannel<LockfreeMPMCRingQueue<Delegate<void>, 32UL * 1024>>;
    std::unique_ptr<std::thread> th;
    std::atomic<bool> running{false};
    photon::thread *pth = nullptr;
    CBList queue;
    photon::ThreadPoolBase *pool;

    ExecutorImpl(int init_ev, int init_io, const PhotonOptions& options,
                 const ExecutorQueueOption& queue_options)
        : queue(queue_options.max_yield_turn, queue_options.max_yield_usec) { __builtin_trap() /* STUB: not implemented */; }

    ExecutorImpl() { __builtin_trap() /* STUB: not implemented */; }

    ~ExecutorImpl() { __builtin_trap() /* STUB: not implemented */; }

    struct CallArg {
        Delegate<void> task;
        photon::thread *backth;
    };

    static void *do_event(void *arg) { __builtin_trap() /* STUB: not implemented */; }

    void main_loop() { __builtin_trap() /* STUB: not implemented */; }

    void do_loop() { __builtin_trap() /* STUB: not implemented */; }

    void launch(int init_ev, int init_io, const PhotonOptions& options) { __builtin_trap() /* STUB: not implemented */; }
};

Executor::Executor(int init_ev, int init_io, const PhotonOptions& options,
                   const ExecutorQueueOption& queue_options)
    : e(new Executor::ExecutorImpl(init_ev, init_io, options, queue_options)) { __builtin_trap() /* STUB: not implemented */; }

Executor::Executor(create_on_current_vcpu) : e(new Executor::ExecutorImpl()) { __builtin_trap() /* STUB: not implemented */; }

Executor::~Executor() { __builtin_trap() /* STUB: not implemented */; }

void Executor::_issue(ExecutorImpl *e, Delegate<void> act) { __builtin_trap() /* STUB: not implemented */; }

Executor *Executor::export_as_executor() { __builtin_trap() /* STUB: not implemented */; }

}  // namespace photon