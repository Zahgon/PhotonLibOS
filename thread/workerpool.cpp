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

#include "workerpool.h"

#include <photon/common/lockfree_queue.h>
#include <photon/photon.h>
#include <photon/thread/thread-pool.h>
#include <photon/thread/thread.h>

#include <algorithm>
#include <cassert>
#include <future>
#include <random>
#include <thread>
#include <atomic>

namespace photon {

class WorkPool::impl {
public:
    static constexpr uint64_t QUEUE_YIELD_COUNT = 256;
    static constexpr uint64_t QUEUE_YIELD_US = 1024;

    using FlexRing = FlexLockfreeMPMCRingQueue<Delegate<void>>;
    using FlexRingChannel = common::FlexRingChannel<FlexRing>;

    photon::spinlock worker_lock;
    std::vector<std::thread> owned_std_threads;
    std::vector<photon::vcpu_base *> vcpus;
    std::atomic<uint64_t> vcpu_index{0};
    FlexRingChannel* ring;
    int mode;

    impl(size_t vcpu_num, int ev_engine, int io_engine, int mode, size_t ring_size)
        : mode(mode) { __builtin_trap() /* STUB: not implemented */; }

    ~impl() { __builtin_trap() /* STUB: not implemented */; }

    void enqueue(Delegate<void> call, AutoContext = {}) { __builtin_trap() /* STUB: not implemented */; }
    void enqueue(Delegate<void> call, StdContext) { __builtin_trap() /* STUB: not implemented */; }
    void enqueue(Delegate<void> call, PhotonContext) { __builtin_trap() /* STUB: not implemented */; }
    template <typename Context>
    void do_call(Delegate<void> call) { __builtin_trap() /* STUB: not implemented */; }

    int get_vcpu_num() { __builtin_trap() /* STUB: not implemented */; }

    void worker_thread_routine(int ev_engine, int io_engine) { __builtin_trap() /* STUB: not implemented */; }

    void add_vcpu() { __builtin_trap() /* STUB: not implemented */; }

    void remove_vcpu() { __builtin_trap() /* STUB: not implemented */; }

    struct TaskLB {
        Delegate<void> task;
        volatile uint64_t* count;
    };

    void main_loop() { __builtin_trap() /* STUB: not implemented */; }

    static void *delegate_helper(void *arg) { __builtin_trap() /* STUB: not implemented */; }

    photon::vcpu_base *get_vcpu_in_pool(size_t index) { __builtin_trap() /* STUB: not implemented */; }

    int thread_migrate(photon::thread* th, size_t index) { __builtin_trap() /* STUB: not implemented */; }

    int join_current_vcpu_into_workpool() { __builtin_trap() /* STUB: not implemented */; }

private:
    class StdSemaphore {
    public:
        explicit StdSemaphore(size_t count = 0) : count_(count) { __builtin_trap() /* STUB: not implemented */; }

        void signal(size_t n = 1) { __builtin_trap() /* STUB: not implemented */; }

        void wait(size_t n = 1) { __builtin_trap() /* STUB: not implemented */; }

    private:
        std::mutex mutex_;
        std::condition_variable cv_;
        size_t count_;
    };

    StdSemaphore ready_vcpu;
};

WorkPool::WorkPool(size_t vcpu_num, int ev_engine, int io_engine, int mode, size_t ring_size)
    : pImpl(new impl(vcpu_num, ev_engine, io_engine, mode, ring_size)) { __builtin_trap() /* STUB: not implemented */; }

WorkPool::~WorkPool() { __builtin_trap() /* STUB: not implemented */; }

template <>
void WorkPool::do_call<AutoContext>(Delegate<void> call) { __builtin_trap() /* STUB: not implemented */; }
template <>
void WorkPool::do_call<StdContext>(Delegate<void> call) { __builtin_trap() /* STUB: not implemented */; }
template <>
void WorkPool::do_call<PhotonContext>(Delegate<void> call) { __builtin_trap() /* STUB: not implemented */; }

void WorkPool::enqueue(Delegate<void> call) { __builtin_trap() /* STUB: not implemented */; }
int WorkPool::thread_migrate(photon::thread* th, size_t index) { __builtin_trap() /* STUB: not implemented */; }
int WorkPool::join_current_vcpu_into_workpool() { __builtin_trap() /* STUB: not implemented */; }
int WorkPool::get_vcpu_num() { __builtin_trap() /* STUB: not implemented */; }
}  // namespace photon