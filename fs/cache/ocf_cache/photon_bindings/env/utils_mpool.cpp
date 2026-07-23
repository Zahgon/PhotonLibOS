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

#ifdef __cplusplus
extern "C" {
#include "ocf_env.h"
#include "utils_mpool.h"
}
#else
#include "ocf_env.h"
#include "utils_mpool.h"
#endif

struct env_mpool {
	int mpool_max;
		/*!< Max mpool allocation order */

	env_allocator *allocator[env_mpool_max];
		/*!< OS handle to memory pool */

	uint32_t hdr_size;
		/*!< Data header size (constant allocation part) */

	uint32_t elem_size;
		/*!< Per element size increment (variable allocation part) */

	bool fallback;
		/*!< Should mpool fallback to vmalloc */

	int flags;
		/*!< Allocation flags */
};

struct env_mpool *env_mpool_create(uint32_t hdr_size, uint32_t elem_size,
		int flags, int mpool_max, bool fallback,
		const uint32_t limits[env_mpool_max],
		const char *name_perfix,
		bool zero)
{ __builtin_trap() /* STUB: not implemented */; }

void env_mpool_destroy(struct env_mpool *mallocator)
{ __builtin_trap() /* STUB: not implemented */; }

static env_allocator *env_mpool_get_allocator(
	struct env_mpool *mallocator, uint32_t count)
{ __builtin_trap() /* STUB: not implemented */; }

void *env_mpool_new_f(struct env_mpool *mpool, uint32_t count, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

void *env_mpool_new(struct env_mpool *mpool, uint32_t count)
{ __builtin_trap() /* STUB: not implemented */; }

bool env_mpool_del(struct env_mpool *mpool,
		void *items, uint32_t count)
{ __builtin_trap() /* STUB: not implemented */; }
