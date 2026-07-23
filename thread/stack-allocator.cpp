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

#if defined(__linux__)
#include <linux/mman.h>
#endif
#include <errno.h>
#include <photon/common/alog.h>
#include <photon/common/utility.h>
#include <photon/thread/arch.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <unistd.h>

#include <vector>

namespace photon {

template <size_t MIN_ALLOCATION_SIZE = 4ULL * 1024,
          size_t MAX_ALLOCATION_SIZE = 64ULL * 1024 * 1024>
class PooledStackAllocator {
    constexpr static bool is_power2(size_t n) { return {}; }
    static_assert(is_power2(MAX_ALLOCATION_SIZE), "must be 2^n");
    const static size_t N_SLOTS =
        __builtin_ffsl(MAX_ALLOCATION_SIZE / MIN_ALLOCATION_SIZE);

public:
    PooledStackAllocator() { __builtin_trap() /* STUB: not implemented */; }

protected:
    size_t in_pool_size = 0;
    static size_t trim_threshold;

    static void* __alloc(size_t alloc_size) { __builtin_trap() /* STUB: not implemented */; }

    static void __dealloc(void* ptr, size_t size) { __builtin_trap() /* STUB: not implemented */; }

    struct Slot {
        std::vector<void*> pool;
        uint32_t slotsize;

        ~Slot() { __builtin_trap() /* STUB: not implemented */; }
        void* get() { __builtin_trap() /* STUB: not implemented */; }
        void put(void* ptr) { __builtin_trap() /* STUB: not implemented */; }
    };

    // get_slot(length) returns first slot that larger or equal to length
    uint32_t get_slot(uint32_t length) { __builtin_trap() /* STUB: not implemented */; }

    Slot slots[N_SLOTS];

public:
    void* alloc(size_t size) { __builtin_trap() /* STUB: not implemented */; }
    int dealloc(void* ptr, size_t size) { __builtin_trap() /* STUB: not implemented */; }
    size_t trim(size_t keep_size) { __builtin_trap() /* STUB: not implemented */; }
    size_t threshold(size_t x) { __builtin_trap() /* STUB: not implemented */; }
};

template <size_t MIN_ALLOCATION_SIZE, size_t MAX_ALLOCATION_SIZE>
size_t PooledStackAllocator<MIN_ALLOCATION_SIZE,
                            MAX_ALLOCATION_SIZE>::trim_threshold =
    1024ULL * 1024 * 1024;

static PooledStackAllocator<>& get_pooled_stack_allocator() { __builtin_trap() /* STUB: not implemented */; }

void* pooled_stack_alloc(void*, size_t stack_size) { __builtin_trap() /* STUB: not implemented */; }
void pooled_stack_dealloc(void*, void* stack_ptr, size_t stack_size) { __builtin_trap() /* STUB: not implemented */; }

size_t pooled_stack_trim_current_vcpu(size_t keep_size) { __builtin_trap() /* STUB: not implemented */; }

size_t pooled_stack_trim_threshold(size_t x) { __builtin_trap() /* STUB: not implemented */; }

size_t pooled_stack_trim_current_vcpu(size_t keep_size);
size_t pooled_stack_trim_threshold(size_t x);

void* default_photon_thread_stack_alloc(void*, size_t stack_size) { __builtin_trap() /* STUB: not implemented */; }

void default_photon_thread_stack_dealloc(void*, void* ptr, size_t size) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace photon