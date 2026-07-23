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

#define protected public
#include <photon/thread/thread.h>
#include <photon/thread/timer.h>
#include <photon/common/intrusive_list.h>
#undef protected

#include <memory.h>
#include <sys/time.h>
#include <unistd.h>
#include <cstddef>
#include <cassert>
#include <cerrno>
#include <vector>
#include <new>
#include <thread>
#include <mutex>
#include <condition_variable>

#ifdef _WIN64
#include <processthreadsapi.h>
#include <stdlib.h>
#else
#include <sys/mman.h>
#endif

#include <photon/io/fd-events.h>
#include <photon/common/timeout.h>
#include <photon/common/alog.h>
#include <photon/common/alog-functionptr.h>
#include <photon/thread/thread-key.h>
#include <photon/thread/arch.h>

/* notes on the scheduler:

1. runq (denoted by CURRENT) and sleepq are compeltely private,
   i.e. they are *not* accessed by other vcpus;

2. accessing runq and sleepq doesn't need locking, but a thread
   needs locking in order to get in / out of runq, so as to prevent
   racing among thread_usleep() and thread_interrupt()s;

3. always lock struct thread before waitq, so as to avoid deadlock;

4. standbyq, all waitqs, and struct thread *may* be accessed by
   other vcpus at anytime;

5. for thread_interrupt()s that crosses vcpus, threads are pushed
   to standbyq (with locking, of course) of target vcpu, setting to
   state READY; they will be moved to runq (and popped from sleepq)
   by target vcpu in resume_thread(), when its runq becomes empty;
*/

// Define assembly section header for clang and gcc
#if defined(__APPLE__)
#define DEF_ASM_FUNC(name) ".text\n" \
                           #name": "
#elif defined(_WIN64)
#define DEF_ASM_FUNC(name) ".text\n .p2align 4\n" \
                           ".def "#name"; .scl 3; .type 32; .endef\n" \
                           #name": "
#else
#define DEF_ASM_FUNC(name) ".section .text."#name",\"axG\",@progbits,"#name",comdat\n" \
                           ".type "#name", @function\n" \
                           #name": "
#endif

namespace photon
{
    inline uint64_t min(uint64_t a, uint64_t b) { __builtin_trap() /* STUB: not implemented */; }
    class NullEventEngine : public MasterEventEngine {
    public:
        std::mutex _mutex;
        std::condition_variable _cvar;
        std::atomic_bool notify{false};

        __attribute__((noinline))
        int wait_for_fd(int fd, uint32_t interests, Timeout timeout) override { __builtin_trap() /* STUB: not implemented */; }

        __attribute__((noinline))
        int cancel_wait() override { __builtin_trap() /* STUB: not implemented */; }

        __attribute__((noinline))
        ssize_t wait_and_fire_events(uint64_t timeout) override { __builtin_trap() /* STUB: not implemented */; }
    };

    static Delegate<void*, size_t> photon_thread_alloc(
        &default_photon_thread_stack_alloc, nullptr);
    static Delegate<void, void*, size_t> photon_thread_dealloc(
        &default_photon_thread_stack_dealloc, nullptr);

    struct vcpu_t;
    struct thread;
    class Stack
    {
    public:
        template<typename F>
        void init(void* ptr, F ret2func, thread* th)
        { __builtin_trap() /* STUB: not implemented */; }
        void** pointer_ref()
        { __builtin_trap() /* STUB: not implemented */; }
        void push(uint64_t x)
        { __builtin_trap() /* STUB: not implemented */; }
        template<typename T>
        void push(const T& x)
        { __builtin_trap() /* STUB: not implemented */; }
        uint64_t pop()
        { __builtin_trap() /* STUB: not implemented */; }
        uint64_t& operator[](int i)
        { __builtin_trap() /* STUB: not implemented */; }
        void* _ptr;
    };

    struct thread_list;
    struct thread : public intrusive_list_node<thread> {
        volatile vcpu_t* vcpu;
        Stack stack;
// offset 32B
        int idx = -1;                       /* index in the sleep queue array */
        int error_number = 0;
        thread_list* waitq = nullptr;       /* the q if WAITING in a queue */
        uint32_t flags = 0;
        uint16_t state = states::READY;
        spinlock lock, _;                   // Current usage of thread.lock:
                                            //  interrupt()
                                            //  die()
                                            //  resume_threads()
                                            //  prepare_usleep()
                                            //  thread_join()
                                            //  ScopedLockHead
                                            //  try_work_stealing()?
        uint64_t ts_wakeup = 0;             /* Wakeup time when thread is sleeping */
// offset 64B
        union {
            void* arg = nullptr;            /* will be reused as thread local */
            void* tls;                      /* storage after thread started  */
        };
        union {
            thread_entry start;
            uint64_t semaphore_count;
            uint64_t rwlock_mark;
            void* retval;
        };
        char* buf = nullptr;
        char* stackful_alloc_top;
        size_t stack_size;
// offset 96B
        condition_variable cond;            /* used for join */

        enum shift {
            joinable = 0,
            enable_work_stealing = 1,
            pause_work_stealing = 2,
            shutting_down = 3,              // the thread should cancel what is doing, and quit
        };                                  // current job ASAP; not allowed to sleep or block more
                                            // than 10ms, otherwise -1 will be returned and errno == EPERM
        bool is_bit(int i) { __builtin_trap() /* STUB: not implemented */; }
        void clear_bit(int i) { __builtin_trap() /* STUB: not implemented */; }
        void set_bit(int i) { __builtin_trap() /* STUB: not implemented */; }
        void set_bit(int i, bool flag) { __builtin_trap() /* STUB: not implemented */; }
        bool is_joinable() { __builtin_trap() /* STUB: not implemented */; }
        void set_joinable(bool flag = true) { __builtin_trap() /* STUB: not implemented */; }
        bool is_shutting_down() { __builtin_trap() /* STUB: not implemented */; }
        void set_shutting_down(bool flag = true) { __builtin_trap() /* STUB: not implemented */; }
        bool allow_work_stealing() { __builtin_trap() /* STUB: not implemented */; }
        int set_error_number() { __builtin_trap() /* STUB: not implemented */; }

        struct stack_alloc_header {
            uint32_t size;
            uint32_t reserved;
        };

        static_assert(sizeof(stack_alloc_header) == sizeof(uint64_t),
                      "stack_alloc_header size not fit");

        void* stackful_malloc(size_t size) { __builtin_trap() /* STUB: not implemented */; }

        void stackful_free(void* ptr) { __builtin_trap() /* STUB: not implemented */; }

        void init_main_thread_stack() { __builtin_trap() /* STUB: not implemented */; }

        void die() __attribute__((always_inline));
        void dequeue_ready_atomic(states newstat = states::READY);
        vcpu_t* get_vcpu() { __builtin_trap() /* STUB: not implemented */; }
        bool operator < (const thread &rhs) { __builtin_trap() /* STUB: not implemented */; }
        void dispose() { __builtin_trap() /* STUB: not implemented */; }
    };

#if defined(__has_feature)
#   if __has_feature(address_sanitizer) // for clang
#       ifndef __SANITIZE_ADDRESS__
#           define __SANITIZE_ADDRESS__ // GCC already sets this
#       endif
#   endif
#endif

#ifdef __SANITIZE_ADDRESS__
    extern "C" {
    // Check out sanitizer/asan-interface.h in compiler-rt for documentation.
    void __sanitizer_start_switch_fiber(void** fake_stack_save, const void* bottom,
                                        size_t size);
    void __sanitizer_finish_switch_fiber(void* fake_stack_save,
                                         const void** bottom_old, size_t* size_old);
    }

    static void asan_start(void** save, thread* to) { __builtin_trap() /* STUB: not implemented */; }

    static void asan_finish(void* save) { __builtin_trap() /* STUB: not implemented */; }

#define ASAN_START() asan_finish((void*)nullptr);

#define ASAN_SWITCH(to)      \
        void* __save;                  \
        asan_start(&__save, to);       \
        DEFER({ asan_finish(__save); });

#define ASAN_DIE_SWITCH(to)  \
        asan_start(nullptr, to);

#else
#define ASAN_START(ptr)
#define ASAN_SWITCH(to)
#define ASAN_DIE_SWITCH(to)
#endif

    static void _asan_start() asm("_asan_start");

    __attribute__((used)) static void _asan_start() { __builtin_trap() /* STUB: not implemented */; }

    #pragma GCC diagnostic ignored "-Winvalid-offsetof"
    static_assert(offsetof(thread, vcpu) == offsetof(partial_thread, vcpu), "...");
    static_assert(offsetof(thread,  tls) == offsetof(partial_thread,  tls), "...");
    static_assert(offsetof(thread,flags) == offsetof(partial_thread,flags), "...");

    struct thread_list : public intrusive_list<thread>
    {
        spinlock lock;
        thread_list() = default;
        thread_list(thread* head) { __builtin_trap() /* STUB: not implemented */; }
        thread* eject_whole_atomic() { __builtin_trap() /* STUB: not implemented */; }
        thread* eject_whole() { __builtin_trap() /* STUB: not implemented */; }
    };

    class SleepQueue
    {
    public:
        std::vector<thread *> q;
        thread* front() const
        { __builtin_trap() /* STUB: not implemented */; }
        bool empty() const
        { __builtin_trap() /* STUB: not implemented */; }

        int push(thread *obj)
        { __builtin_trap() /* STUB: not implemented */; }

        thread* pop_front()
        { __builtin_trap() /* STUB: not implemented */; }

        int pop(thread *obj)
        { __builtin_trap() /* STUB: not implemented */; }

        void update_node(int idx, thread *&obj)
        { __builtin_trap() /* STUB: not implemented */; }

        // compare m_nodes[idx] with parent node.
        bool up(int idx)
        { __builtin_trap() /* STUB: not implemented */; }

        // compare m_nodes[idx] with child node.
        bool down(int idx)
        { __builtin_trap() /* STUB: not implemented */; }
    };

    // A special spinlock that distinguishes a foreground vCPU among
    // background vCPUs, and makes the foreground as fast as possible.
    // Generic spinlock uses atomic exchange to obtain the lock, which
    // depends on bus lock and costs much CPU cycles than this design.
    class asymmetric_spinLock {
        // TODO: better place the two atomics in separate cache line?
        std::atomic_bool foreground_locked {false},
                         background_locked {false};

        void wait_while(std::atomic_bool& x) { __builtin_trap() /* STUB: not implemented */; }

    public:
        void foreground_lock() { __builtin_trap() /* STUB: not implemented */; }
        bool background_try_lock() { __builtin_trap() /* STUB: not implemented */; }
        void foreground_unlock() { __builtin_trap() /* STUB: not implemented */; }
        void background_unlock() { __builtin_trap() /* STUB: not implemented */; }
    };

    struct vcpu_t0 : public vcpu_base {
// offset 16B
        SleepQueue sleepq;  // sizeof(sleepq) should be 24: ptr, size and capcity
// offset 40B
        asymmetric_spinLock runq_lock;
        uint8_t flags = 0;
        uint8_t state = states::RUNNING;
        std::atomic<uint32_t> nthreads{1};
// offset 48B
        thread* idle_worker;
        // threads scheduled by other vCPUs are added to standbyq by those vCPUs,
        // then moved to runq later by this vCPU at some proper occasion.
        thread_list standbyq;
    };
    // the should locate in a same cache line, to
    // ensure consistent access from another vcpu
    static_assert(offsetof(vcpu_t0, sleepq) / 64 ==
                  offsetof(vcpu_t0, nthreads) / 64, "");
    struct vcpu_t : public vcpu_t0, intrusive_list_node<vcpu_t> {
// offset 64B
        // vcpu_t *prev, *next;  // embedded in intrusive_list_node
        template<typename T>
        void move_to_standbyq_atomic(T x)
        { __builtin_trap() /* STUB: not implemented */; }
        void _move_to_standbyq_atomic(thread_list* lst)
        { __builtin_trap() /* STUB: not implemented */; }
        void _move_to_standbyq_atomic(thread* th)
        { __builtin_trap() /* STUB: not implemented */; }

        NullEventEngine _default_event_engine;
        bool is_master_event_engine_default() { __builtin_trap() /* STUB: not implemented */; }
        void reset_master_event_engine_default() { __builtin_trap() /* STUB: not implemented */; }

        static spinlock vcpu_list_lock;    // lock when add, remove, iterate next
        static rwlock vcpu_list_rwlock;    // rlock when iterate, wlock when remove
        static intrusive_list<vcpu_t, false> pvcpu;
        vcpu_t(uint8_t flags_) { __builtin_trap() /* STUB: not implemented */; }
        void go_offline() { __builtin_trap() /* STUB: not implemented */; }
    };
    spinlock vcpu_t::vcpu_list_lock;
    rwlock vcpu_t::vcpu_list_rwlock;
    intrusive_list<vcpu_t, false> vcpu_t::pvcpu;

    class RunQ {
    public:
        thread** pc = &CURRENT;
        mutable thread* current;
        RunQ() { __builtin_trap() /* STUB: not implemented */; }
    };

    struct Switch { thread *from, *to; };

    class AtomicRunQ : public RunQ {
    public:
        vcpu_t* vcpu;
        mutable asymmetric_spinLock* plock;
        AtomicRunQ(const RunQ& runq = RunQ()) : RunQ(runq) { __builtin_trap() /* STUB: not implemented */; }
        mutable bool update_current = false;
        void set_current(thread* th) const { __builtin_trap() /* STUB: not implemented */; }
        ~AtomicRunQ() { __builtin_trap() /* STUB: not implemented */; }
        static void prefetch_context(thread* from, thread* to)
        { __builtin_trap() /* STUB: not implemented */; }
        Switch remove_current(states new_state) const { __builtin_trap() /* STUB: not implemented */; }
        Switch _do_goto(thread* to) const { __builtin_trap() /* STUB: not implemented */; }
        Switch goto_next() const { __builtin_trap() /* STUB: not implemented */; }
        Switch try_goto(thread* th) const { __builtin_trap() /* STUB: not implemented */; }
        bool single() const { __builtin_trap() /* STUB: not implemented */; }
        bool size_1or2() const { __builtin_trap() /* STUB: not implemented */; }
        void insert_tail(thread* th) const { __builtin_trap() /* STUB: not implemented */; }
        void insert_list_before(thread* th) const { __builtin_trap() /* STUB: not implemented */; }
        void insert_list_before(thread_list& list) const { __builtin_trap() /* STUB: not implemented */; }
        void remove_from_list(thread* th) const { __builtin_trap() /* STUB: not implemented */; }
        bool defer_to_new_thread() const { __builtin_trap() /* STUB: not implemented */; }
    };

    inline void thread::dequeue_ready_atomic(states newstat)
    { __builtin_trap() /* STUB: not implemented */; }

    __thread thread* CURRENT;

    static void spinlock_unlock(void* m_);

    inline void prepare_switch(thread* from, thread* to) { __builtin_trap() /* STUB: not implemented */; }

    // the offsets are used in _photon_thread_stub() assembly code
    static_assert(offsetof(thread, arg)   == 0x40, "...");
    static_assert(offsetof(thread, start) == 0x48, "...");

#if defined(__x86_64__)
#if !defined(_WIN64)
    asm(
DEF_ASM_FUNC(_photon_switch_context) // (void** rdi_to, void** rsi_from)
R"(
        push    %rbp
        mov     %rsp, (%rsi)
        mov     (%rdi), %rsp
        pop     %rbp
        ret
)"

DEF_ASM_FUNC(_photon_switch_context_defer) // (void* rdi_arg, void (*rsi_defer)(void*), void** rdx_to, void** rcx_from)
R"(
        push    %rbp
        mov     %rsp, (%rcx)
)"

DEF_ASM_FUNC(_photon_switch_context_defer_die) // (void* rdi_arg, void (*rsi_defer)(void*), void** rdx_to_th)
R"(
        mov     (%rdx), %rsp
        pop     %rbp
        jmp     *%rsi
)"

DEF_ASM_FUNC(_photon_thread_stub)
R"(
        mov     %rbp, %rbx
        xor     %rbp, %rbp
)"
#ifdef __SANITIZE_ADDRESS__
R"(
        call _asan_start
)"
#endif
R"(
        mov     0x40(%rbx), %rdi
        movq    %rbp, 0x40(%rbx)
        call    *0x48(%rbx)
        mov     %rax, 0x48(%rbx)
        mov     %rbx, %rdi
        call    _photon_thread_die
)"
    );

    inline void switch_context(thread* from, thread* to) { __builtin_trap() /* STUB: not implemented */; }

    inline void switch_context_defer(thread* from, thread* to,
                                     void (*defer)(void*), void* arg) { __builtin_trap() /* STUB: not implemented */; }
#else // _WIN64
    asm(
DEF_ASM_FUNC(_photon_switch_context) // (void** rcx_to, void** rdx_from)
R"(
        push    %rbp
        mov     %rsp, (%rdx)
        mov     (%rcx), %rsp
        pop     %rbp
        ret
)"

DEF_ASM_FUNC(_photon_switch_context_defer) // (void* rcx_arg, void (*rdx_defer)(void*), void** r8_to, void** r9_from)
R"(
        push    %rbp
        mov     %rsp, (%r9)
)"

DEF_ASM_FUNC(_photon_switch_context_defer_die) // (void* rcx_arg, void (*rdx_defer)(void*), void** r8_to)
R"(
        mov     (%r8), %rsp
        pop     %rbp
        jmp     *%rdx
)"

DEF_ASM_FUNC(_photon_thread_stub)
R"(
        mov     0x40(%rbp), %rcx
        movq    $0, 0x40(%rbp)
        call    *0x48(%rbp)
        mov     %rax, 0x48(%rbp)
        mov     %rbp, %rcx
        call    _photon_thread_die
)"
    );

    inline void switch_context(thread* from, thread* to) { __builtin_trap() /* STUB: not implemented */; }

    inline void switch_context_defer(thread* from, thread* to,
                                     void (*defer)(void*), void* arg) { __builtin_trap() /* STUB: not implemented */; }
#endif // _WIN64

#elif defined(__aarch64__) || defined(__arm64__)

    asm(
DEF_ASM_FUNC(_photon_switch_context) // (void** x0_from, void** x1_to)
R"(
        stp x29, x30, [sp, #-16]!
        mov x29, sp
        str x29, [x0]
        ldr x29, [x1]
        mov sp, x29
        ldp x29, x30, [sp], #16
        ret
)"

DEF_ASM_FUNC(_photon_switch_context_defer) // (void* x0_arg, void (*x1_defer)(void*), void** x2_to, void** x3_from)
R"(
        stp x29, x30, [sp, #-16]!
        mov x29, sp
        str x29, [x3]
)"

DEF_ASM_FUNC(_photon_switch_context_defer_die) // (void* x0_arg, void (*x1_defer)(void*), void** x2_to_th)
R"(
        ldr x29, [x2]
        mov sp, x29
        ldp x29, x30, [sp], #16
        br x1
)"

DEF_ASM_FUNC(_photon_thread_stub)
R"(
        mov x28, x29
        mov x29, xzr
)"
#ifdef __SANITIZE_ADDRESS__
R"(
        bl _asan_start           //; asan_start()
)"
#endif
R"(
        ldp x0, x1, [x28, #0x40] //; load arg, start into x0, x1
        str xzr, [x28, #0x40]    //; set arg as 0
        blr x1                   //; start(x0)
        str x0, [x28, #0x48]     //; retval = result
        mov x0, x28              //; move th to x0
        b _photon_thread_die     //; _photon_thread_die(th)
)"
    );

#ifdef __clang__
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Winline-asm"
#endif

    inline void switch_context(thread* from, thread* to) { __builtin_trap() /* STUB: not implemented */; }

    inline void switch_context_defer(thread* from, thread* to,
                                     void (*defer)(void*), void* arg) { __builtin_trap() /* STUB: not implemented */; }
#ifdef __clang__
#pragma GCC diagnostic pop
#endif

#endif  // x86 or arm

    extern "C" __attribute__((noreturn))
    void _photon_switch_context_defer_die(void* arg, uint64_t defer_func_addr, void** to)
    asm("_photon_switch_context_defer_die");

    __attribute__((noreturn))
    inline void thread::die() { __builtin_trap() /* STUB: not implemented */; }

    extern "C" __attribute__((noreturn))
    void _photon_thread_die(thread* th) asm("_photon_thread_die");
    void _photon_thread_die(thread* th) { __builtin_trap() /* STUB: not implemented */; }

    // the function is written in assembly to make use of the fact
    // that CURRENT is passed in via rbp/x29 as the first argument,
    // eliminating a TLS access.
    extern "C" __attribute__((noreturn))
    void _photon_thread_stub() asm("_photon_thread_stub");

    thread* thread_create(thread_entry start, void* arg, uint64_t stack_size,
                uint32_t reserved_space, uint64_t flags) { __builtin_trap() /* STUB: not implemented */; }

#if defined(__x86_64__) && defined(__linux__) && defined(ENABLE_MIMIC_VDSO)
#include <sys/auxv.h>
    struct MimicVDSOTimeX86 {
        static constexpr size_t BASETIME_MAX = 12;
        static constexpr size_t REALTIME_CLOCK = 2;
        static constexpr size_t US_PER_SEC = 1ULL * 1000 * 1000;
        static constexpr size_t NS_PER_US = 1ULL * 1000;

        struct vgtod_ts {
            volatile uint64_t sec;
            volatile uint64_t nsec;
        };

        struct vgtod_data {
            unsigned int seq;

            int vclock_mode;
            volatile uint64_t cycle_last;
            uint64_t mask;
            uint32_t mult;
            uint32_t shift;

            struct vgtod_ts basetime[BASETIME_MAX];

            int tz_minuteswest;
            int tz_dsttime;
        };

        vgtod_data* vp = nullptr;
        uint64_t last_now = 0;

        MimicVDSOTimeX86() { __builtin_trap() /* STUB: not implemented */; }

        static vgtod_data* get_vvar_addr() { __builtin_trap() /* STUB: not implemented */; }

        __attribute__((always_inline)) static inline uint64_t rdtsc64() { __builtin_trap() /* STUB: not implemented */; }

        operator bool() const { __builtin_trap() /* STUB: not implemented */; }

        uint64_t get_now(bool accurate = false) { __builtin_trap() /* STUB: not implemented */; }
    } __mimic_vdso_time_x86;
#endif

    volatile uint64_t now;
    static std::atomic<pthread_t> ts_updater(0);
    static inline uint64_t update_now()
    { __builtin_trap() /* STUB: not implemented */; }
    __attribute__((always_inline))
    static inline uint32_t _rdtsc()
    { __builtin_trap() /* STUB: not implemented */; }
    static uint32_t last_tsc = 0;
    static inline bool if_update_now(bool accurate = false) { __builtin_trap() /* STUB: not implemented */; }
    uint64_t __update_now() { __builtin_trap() /* STUB: not implemented */; }
    int timestamp_updater_init() { __builtin_trap() /* STUB: not implemented */; }
    int timestamp_updater_fini() { __builtin_trap() /* STUB: not implemented */; }

    inline __attribute__((always_inline))
    int resume_threads_inlined(vcpu_t* vcpu, const RunQ& runq)
    { __builtin_trap() /* STUB: not implemented */; }
    __attribute__((noinline))
    static int resume_threads(vcpu_t* vcpu, const RunQ& runq) { __builtin_trap() /* STUB: not implemented */; }

    states thread_stat(thread* th)
    { __builtin_trap() /* STUB: not implemented */; }

    int thread_yield()
    { __builtin_trap() /* STUB: not implemented */; }

    __attribute__((noinline))
    void thread_yield_fast() { __builtin_trap() /* STUB: not implemented */; }

    int thread_yield_to(thread* th) { __builtin_trap() /* STUB: not implemented */; }

    __attribute__((always_inline)) inline
    Switch prepare_usleep(Timeout timeout, thread_list* waitq, RunQ rq = {})
    { __builtin_trap() /* STUB: not implemented */; }
    inline int yield_as_sleep() { __builtin_trap() /* STUB: not implemented */; }
    // returns 0 if slept well (at lease `useconds`), -1 otherwise
    static int thread_usleep(Timeout timeout, thread_list* waitq)
    { __builtin_trap() /* STUB: not implemented */; }

    static int thread_usleep_defer(Timeout timeout,
        thread_list* waitq, defer_func defer, void* defer_arg)
    { __builtin_trap() /* STUB: not implemented */; }

    __attribute__((noinline))
    static int do_thread_usleep_defer(Timeout timeout,
            defer_func defer, void* defer_arg, RunQ rq) { __builtin_trap() /* STUB: not implemented */; }
    static int do_shutdown_usleep_defer(Timeout timeout,
                defer_func defer, void* defer_arg, RunQ rq) { __builtin_trap() /* STUB: not implemented */; }
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstrict-aliasing"
    int thread_usleep_defer(Timeout timeout, defer_func defer, void* defer_arg) { __builtin_trap() /* STUB: not implemented */; }
#pragma GCC diagnostic pop

    __attribute__((noinline))
    static int do_thread_usleep(Timeout timeout, RunQ rq) { __builtin_trap() /* STUB: not implemented */; }
    static int do_shutdown_usleep(Timeout timeout, RunQ rq) { __builtin_trap() /* STUB: not implemented */; }
    int thread_usleep(Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    static void prelocked_thread_interrupt(thread* th, int error_number)
    { __builtin_trap() /* STUB: not implemented */; }
    void thread_interrupt(thread* th, int error_number)
    { __builtin_trap() /* STUB: not implemented */; }

    static void do_stack_pages_gc(void* arg) { __builtin_trap() /* STUB: not implemented */; }

    int stack_pages_gc(thread* th) { __builtin_trap() /* STUB: not implemented */; }

    template<typename T, typename PT = T*> inline
    T* indirect_lock(volatile PT* ppt, T* end)
    { __builtin_trap() /* STUB: not implemented */; }
    inline thread* indirect_lock(thread** ppt)
    { __builtin_trap() /* STUB: not implemented */; }
    join_handle* thread_enable_join(thread* th, bool flag)
    { __builtin_trap() /* STUB: not implemented */; }

    void* thread_join(join_handle* jh) { __builtin_trap() /* STUB: not implemented */; }
    inline void thread_join(thread* th)
    { __builtin_trap() /* STUB: not implemented */; }
    void thread_exit(void* retval) { __builtin_trap() /* STUB: not implemented */; }

    int thread_shutdown(thread* th, bool flag)
    { __builtin_trap() /* STUB: not implemented */; }

    uint64_t threads_create_join(uint64_t n,
        thread_entry start, void* arg, uint64_t stack_size)
    { __builtin_trap() /* STUB: not implemented */; }

    void Timer::stub()
    { __builtin_trap() /* STUB: not implemented */; }
    void* Timer::_stub(void* _this)
    { __builtin_trap() /* STUB: not implemented */; }

    int ticket_spinlock::lock() { __builtin_trap() /* STUB: not implemented */; }

    void ticket_spinlock::unlock() { __builtin_trap() /* STUB: not implemented */; }

    struct qspinlock::holder {
        std::atomic<holder*> next { nullptr };
        std::atomic<bool> got_lock { false };
    };
    static thread_local qspinlock::holder qslholder;
    int qspinlock::try_lock() { __builtin_trap() /* STUB: not implemented */; }
    int qspinlock::lock() { __builtin_trap() /* STUB: not implemented */; }
    void qspinlock::unlock() { __builtin_trap() /* STUB: not implemented */; }

    inline int waitq_translate_errno(int ret)
    { __builtin_trap() /* STUB: not implemented */; }
    int waitq::wait(Timeout timeout)
    { __builtin_trap() /* STUB: not implemented */; }
    int waitq::wait_defer(Timeout timeout, void(*defer)(void*), void* arg) { __builtin_trap() /* STUB: not implemented */; }

/*
    void waitq::resume(thread* th, int error_number)
    {
        auto lst = (thread_list*)&q;
        assert(th->waitq == lst);
        if (!th || !q || th->waitq != lst)
            LOG_ERROR_RETURN(EINVAL, , " invalid arguement ", VALUE(th));

        thread_interrupt(th, error_number); // may update q
    }
*/
    struct ScopedLockHead
    {
        thread* _th;
        ScopedLockHead(waitq* waitq) :
            _th(indirect_lock(&waitq->q.th)) { __builtin_trap() /* STUB: not implemented */; }
        operator thread*()   { __builtin_trap() /* STUB: not implemented */; }
        thread* operator->() { __builtin_trap() /* STUB: not implemented */; }
        ~ScopedLockHead()    { __builtin_trap() /* STUB: not implemented */; }
    };
    thread* waitq::resume_one(int error_number)
    { __builtin_trap() /* STUB: not implemented */; }
    int waitq::resume_all(int error_number)
    { __builtin_trap() /* STUB: not implemented */; }
    static void spinlock_unlock(void* s_)
    { __builtin_trap() /* STUB: not implemented */; }
    int mutex::lock(Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }
    int mutex::try_lock()
    { __builtin_trap() /* STUB: not implemented */; }
    inline void do_mutex_unlock(mutex* m)
    { __builtin_trap() /* STUB: not implemented */; }
    static void mutex_unlock(void* m_)
    { __builtin_trap() /* STUB: not implemented */; }
    void mutex::unlock()
    { __builtin_trap() /* STUB: not implemented */; }

    int recursive_mutex::lock(Timeout timeout) { __builtin_trap() /* STUB: not implemented */; }

    int recursive_mutex::try_lock() { __builtin_trap() /* STUB: not implemented */; }

    void recursive_mutex::unlock() { __builtin_trap() /* STUB: not implemented */; }
    int mutex_lock(void* arg) { __builtin_trap() /* STUB: not implemented */; }
    int spinlock_lock(void* arg) { __builtin_trap() /* STUB: not implemented */; }
    static int cvar_do_wait(thread_list* q, void* m, Timeout timeout, int(*lock)(void*), void(*unlock)(void*)) { __builtin_trap() /* STUB: not implemented */; }
    int condition_variable::wait(mutex* m, Timeout timeout)
    { __builtin_trap() /* STUB: not implemented */; }
    int condition_variable::wait(spinlock* m, Timeout timeout)
    { __builtin_trap() /* STUB: not implemented */; }
    int semaphore::wait_interruptible(uint64_t count, Timeout timeout)
    { __builtin_trap() /* STUB: not implemented */; }
    void semaphore::try_resume(uint64_t cnt) { __builtin_trap() /* STUB: not implemented */; }
    inline bool semaphore::try_subtract(uint64_t count) { __builtin_trap() /* STUB: not implemented */; }
    int rwlock::lock(int mode, Timeout timeout)
    { __builtin_trap() /* STUB: not implemented */; }
    int rwlock::unlock()
    { __builtin_trap() /* STUB: not implemented */; }
    void disposable_semaphore::defer(void* arg) { __builtin_trap() /* STUB: not implemented */; }
    bool is_master_event_engine_default() { __builtin_trap() /* STUB: not implemented */; }
    void reset_master_event_engine_default() { __builtin_trap() /* STUB: not implemented */; }
    inline __attribute__((always_inline))
    thread* ws_scan_q(vcpu_t* v, thread* first, bool possibly_running) { __builtin_trap() /* STUB: not implemented */; }
    inline __attribute__((always_inline))
    thread* ws_scan_standbyq(vcpu_t* v, vcpu_t* u) { __builtin_trap() /* STUB: not implemented */; }
    inline __attribute__((always_inline))
    thread* ws_scan_runq(vcpu_t* v, vcpu_t* u) { __builtin_trap() /* STUB: not implemented */; }
    static bool try_work_stealing(vcpu_t* vcpu) { __builtin_trap() /* STUB: not implemented */; }
    static void* idler(void*) { __builtin_trap() /* STUB: not implemented */; }
    /**
     * Waiting for all current vcpu photon threads finish
     * @return 0 for all done, -1 for failure
     */
    static int wait_all(RunQ rq, vcpu_t* vcpu) { __builtin_trap() /* STUB: not implemented */; }

    int wait_all() { __builtin_trap() /* STUB: not implemented */; }

    struct migrate_args {thread* th; vcpu_base* v;};
    static int do_thread_migrate(thread* th, vcpu_base* v);
    static void do_defer_migrate(void* m_) { __builtin_trap() /* STUB: not implemented */; }
    static int defer_migrate_current(vcpu_base* v) { __builtin_trap() /* STUB: not implemented */; }
    int thread_migrate(thread* th, vcpu_base* v) { __builtin_trap() /* STUB: not implemented */; }
    static int do_thread_migrate(thread* th, vcpu_base* vb) { __builtin_trap() /* STUB: not implemented */; }

    static std::atomic<uint32_t> _n_vcpu{0};
    uint64_t get_info(uint64_t type, vcpu_base* v) { __builtin_trap() /* STUB: not implemented */; }

    int vcpu_init(uint64_t flags) { __builtin_trap() /* STUB: not implemented */; }

    int vcpu_fini() { __builtin_trap() /* STUB: not implemented */; }

    void* stackful_malloc(size_t size) { __builtin_trap() /* STUB: not implemented */; }

    void stackful_free(void* ptr) { __builtin_trap() /* STUB: not implemented */; }

    void set_photon_thread_stack_allocator(
        Delegate<void *, size_t> _photon_thread_alloc,
        Delegate<void, void *, size_t> _photon_thread_dealloc) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace photon

// =========================================================================
// GDB Offset Export - Global Symbols
// These symbols are directly readable by GDB, no separate tool needed.
// GDB Python script reads: gdb.parse_and_eval("gdb_offsets")
// =========================================================================

extern "C" const struct {
    // Version number for compatibility checking
    // Increment when adding/removing/modifying/reordering offset fields
    uint32_t version = 1;
    uint32_t _reserved = 0;  // Padding for alignment

    // Thread structure
    size_t thread_size = sizeof(photon::thread);
    size_t thread_offset_prev = 0;
    size_t thread_offset_next = sizeof(void*);
    size_t thread_offset_vcpu = offsetof(photon::thread, vcpu);
    size_t thread_offset_stack_ptr = offsetof(photon::thread, stack);
    size_t thread_offset_idx = offsetof(photon::thread, idx);
    size_t thread_offset_error_number = offsetof(photon::thread, error_number);
    size_t thread_offset_waitq = offsetof(photon::thread, waitq);
    size_t thread_offset_flags = offsetof(photon::thread, flags);
    size_t thread_offset_state = offsetof(photon::thread, state);
    size_t thread_offset_ts_wakeup = offsetof(photon::thread, ts_wakeup);
    size_t thread_offset_tls = offsetof(photon::thread, tls);
    size_t thread_offset_buf = offsetof(photon::thread, buf);
    size_t thread_offset_stack_size = offsetof(photon::thread, stack_size);

    // vCPU structure
    size_t vcpu_size = sizeof(photon::vcpu_t);
    size_t vcpu_offset_sleepq = offsetof(photon::vcpu_t, sleepq);
    size_t vcpu_offset_nthreads = offsetof(photon::vcpu_t, nthreads);
    size_t vcpu_offset_idle_worker = offsetof(photon::vcpu_t, idle_worker);
    size_t vcpu_offset_standbyq = offsetof(photon::vcpu_t, standbyq);
    size_t vcpu_offset_list_node_prev = offsetof(photon::vcpu_t, __prev_ptr);
    size_t vcpu_offset_list_node_next = offsetof(photon::vcpu_t, __next_ptr);
} gdb_offsets;
