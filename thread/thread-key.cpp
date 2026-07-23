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

#include "thread-key.h"
#include <string.h>
#include <photon/thread/thread.h>

namespace photon {

constexpr size_t THREAD_KEY_2NDLEVEL_SIZE = 32;
constexpr size_t THREAD_KEY_1STLEVEL_SIZE = (THREAD_KEYS_MAX + THREAD_KEY_2NDLEVEL_SIZE - 1) / THREAD_KEY_2NDLEVEL_SIZE;
constexpr size_t THREAD_DESTRUCTOR_ITERATIONS = 4;

/* An even sequence number means the key slot is unused */
static inline bool key_unused(uint64_t key) { __builtin_trap() /* STUB: not implemented */; }

/* A program would have to create and destroy a key 2^63 times to overflow the sequence */
static inline bool key_usable(uint64_t key) { __builtin_trap() /* STUB: not implemented */; }

struct thread_key_data {
    uint64_t seq;
    void* data;
};

// Per thread storage for key data
struct thread_local_storage {
    thread_local_storage() { __builtin_trap() /* STUB: not implemented */; }
    thread_key_data specific_1stblock[THREAD_KEY_2NDLEVEL_SIZE] = {};
    thread_key_data* specific[THREAD_KEY_1STLEVEL_SIZE] = {};
    bool specific_used = false;
};

struct thread_key_struct {
    uint64_t seq;
    void (* dtor)(void*);
};

// Global keys
static thread_key_struct thread_keys[THREAD_KEYS_MAX] = {};

int thread_key_create(thread_key_t* key, void (* destr)(void*)) { __builtin_trap() /* STUB: not implemented */; }

void* thread_getspecific(thread_key_t key) { __builtin_trap() /* STUB: not implemented */; }

int thread_setspecific(thread_key_t key, const void* value) { __builtin_trap() /* STUB: not implemented */; }

int thread_key_delete(thread_key_t key) { __builtin_trap() /* STUB: not implemented */; }

void deallocate_tls(void** tls_) { __builtin_trap() /* STUB: not implemented */; }

}