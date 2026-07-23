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

#include <photon/thread/thread.h>
#include <photon/common/alog.h>

#include <execinfo.h>
#include <sched.h>

extern "C" {
#include "ocf_env.h"
}

/* ALLOCATOR */
struct _env_allocator {
	/*!< Memory pool ID unique name */
	char *name;

	/*!< Size of specific item of memory pool */
	uint32_t item_size;

	/*!< Number of currently allocated items in pool */
	env_atomic count;
};

struct _env_allocator_item {
	uint32_t flags;
	uint32_t cpu;
	char data[];
};

void *env_allocator_new(env_allocator *allocator)
{ __builtin_trap() /* STUB: not implemented */; }

env_allocator *env_allocator_create(uint32_t size, const char *fmt_name, ...)
{ __builtin_trap() /* STUB: not implemented */; }

void env_allocator_del(env_allocator *allocator, void *obj)
{ __builtin_trap() /* STUB: not implemented */; }

void env_allocator_destroy(env_allocator *allocator)
{ __builtin_trap() /* STUB: not implemented */; }

/* DEBUGING */
#define ENV_TRACE_DEPTH	16

void env_stack_trace(void)
{ __builtin_trap() /* STUB: not implemented */; }

/* CRC */
uint32_t env_crc32(uint32_t crc, uint8_t const *data, size_t len)
{ __builtin_trap() /* STUB: not implemented */; }

/* EXECUTION CONTEXTS */
#ifdef EXECUTION_CONTEXTS

pthread_mutex_t *exec_context_mutex;

static void __attribute__((constructor)) init_execution_context(void)
{ __builtin_trap() /* STUB: not implemented */; }

static void __attribute__((destructor)) deinit_execution_context(void)
{ __builtin_trap() /* STUB: not implemented */; }

/* get_execuction_context must assure that after the call finishes, the caller
 * will not get preempted from current execution context. For userspace env
 * we simulate this behavior by acquiring per execution context mutex. As a
 * result the caller might actually get preempted, but no other thread will
 * execute in this context by the time the caller puts current execution ctx. */
unsigned env_get_execution_context(void)
{ __builtin_trap() /* STUB: not implemented */; }

void env_put_execution_context(unsigned ctx)
{ __builtin_trap() /* STUB: not implemented */; }

unsigned env_get_execution_context_count(void)
{ __builtin_trap() /* STUB: not implemented */; }

#endif

void env_rwlock_init(env_rwlock *l) { __builtin_trap() /* STUB: not implemented */; }

void env_rwlock_read_lock(env_rwlock *l) { __builtin_trap() /* STUB: not implemented */; }

void env_rwlock_read_unlock(env_rwlock *l) { __builtin_trap() /* STUB: not implemented */; }

void env_rwlock_write_lock(env_rwlock *l) { __builtin_trap() /* STUB: not implemented */; }

void env_rwlock_write_unlock(env_rwlock *l) { __builtin_trap() /* STUB: not implemented */; }

void env_rwlock_destroy(env_rwlock *l) { __builtin_trap() /* STUB: not implemented */; }

void env_msleep(uint64_t n) { __builtin_trap() /* STUB: not implemented */; }

int env_mutex_init(env_mutex* mutex) { __builtin_trap() /* STUB: not implemented */; }

void env_mutex_lock(env_mutex* mutex) { __builtin_trap() /* STUB: not implemented */; }

int env_mutex_trylock(env_mutex* mutex) { __builtin_trap() /* STUB: not implemented */; }

void env_mutex_unlock(env_mutex* mutex) { __builtin_trap() /* STUB: not implemented */; }

int env_mutex_destroy(env_mutex* mutex) { __builtin_trap() /* STUB: not implemented */; }

void env_completion_init(env_completion* completion) { __builtin_trap() /* STUB: not implemented */; }

void env_completion_wait(env_completion* completion) { __builtin_trap() /* STUB: not implemented */; }

void env_completion_complete(env_completion* completion) { __builtin_trap() /* STUB: not implemented */; }

void env_completion_destroy(env_completion* completion) { __builtin_trap() /* STUB: not implemented */; }

int env_rmutex_init(env_rmutex* rmutex) { __builtin_trap() /* STUB: not implemented */; }

void env_rmutex_lock(env_rmutex* rmutex) { __builtin_trap() /* STUB: not implemented */; }

void env_rmutex_unlock(env_rmutex* rmutex) { __builtin_trap() /* STUB: not implemented */; }

int env_rmutex_destroy(env_rmutex* rmutex) { __builtin_trap() /* STUB: not implemented */; }

int env_spinlock_init(env_spinlock* l) { __builtin_trap() /* STUB: not implemented */; }

int env_spinlock_trylock(env_spinlock* l) { __builtin_trap() /* STUB: not implemented */; }

void env_spinlock_lock(env_spinlock* l) { __builtin_trap() /* STUB: not implemented */; }

void env_spinlock_unlock(env_spinlock* l) { __builtin_trap() /* STUB: not implemented */; }

void env_spinlock_destroy(env_spinlock* l) { __builtin_trap() /* STUB: not implemented */; }

int env_rwsem_init(env_rwsem* s) { __builtin_trap() /* STUB: not implemented */; }

void env_rwsem_up_read(env_rwsem* s) { __builtin_trap() /* STUB: not implemented */; }

void env_rwsem_down_read(env_rwsem* s) { __builtin_trap() /* STUB: not implemented */; }

int env_rwsem_down_read_trylock(env_rwsem* s) { __builtin_trap() /* STUB: not implemented */; }

void env_rwsem_up_write(env_rwsem* s) { __builtin_trap() /* STUB: not implemented */; }

void env_rwsem_down_write(env_rwsem* s) { __builtin_trap() /* STUB: not implemented */; }

int env_rwsem_down_write_trylock(env_rwsem* s) { __builtin_trap() /* STUB: not implemented */; }

int env_rwsem_destroy(env_rwsem* s) { __builtin_trap() /* STUB: not implemented */; }