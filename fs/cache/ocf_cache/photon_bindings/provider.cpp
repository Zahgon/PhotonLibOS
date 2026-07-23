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

/*
 * Note: Some OCF APIs are not being used under current circumstances, for example:
 *      ocf_mngt_cache_lock
 *      ocf_mngt_cache_unlock
 *      ocf_mngt_cache_flush
 *      ocf_mngt_core_flush
 *      ocf_mngt_cache_remove_core
 * They might be added in the future, for advanced usages.
 */

#include "provider.h"

#include <photon/common/alog.h>


extern IOAlloc *g_io_alloc;

/* Callbacks - Start */

struct simple_context {
    int error = 0;
    photon::semaphore sem;
};

static void simple_complete(ocf_cache_t cache, void *priv, int error) { __builtin_trap() /* STUB: not implemented */; }

struct add_core_context : public simple_context {
    ocf_core_t core = nullptr;
};

static void add_core_complete(ocf_cache_t cache, ocf_core_t core, void *priv, int error) { __builtin_trap() /* STUB: not implemented */; }

static void read_complete(ocf_io *io, int error) { __builtin_trap() /* STUB: not implemented */; }

/* Callbacks - End */

const size_t ease_ocf_provider::SectorSize = 512;

int ease_ocf_provider::start(bool reload_media) { __builtin_trap() /* STUB: not implemented */; }

int ease_ocf_provider::stop() { __builtin_trap() /* STUB: not implemented */; }

void ease_ocf_provider::prepare_aligned_iov(size_t count, off_t offset, alignment &a, IOVector &iov,
                                            const void *buf, void *padding_buf) { __builtin_trap() /* STUB: not implemented */; }

void ease_ocf_provider::copy_aligned_iov(size_t count, alignment &a, IOVector &iov, void *buf) { __builtin_trap() /* STUB: not implemented */; }

ssize_t ease_ocf_provider::ocf_pread(void *buf, size_t count, off_t offset, size_t blk_addr,
                                     OcfSrcFileCtx *ctx, bool prefetch) { __builtin_trap() /* STUB: not implemented */; }
