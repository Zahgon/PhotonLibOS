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

#include "volume.h"

#include <string>

#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/alog-audit.h>
#include <photon/fs/localfs.h>
#include <photon/common/io-alloc.h>
#include <photon/common/iovector.h>
#include <photon/thread/thread11.h>

#include "provider.h"
#include "ctx.h"

extern IOAlloc *g_io_alloc;

struct ease_ocf_volume_io {
    ease_ocf_io_data *data;
    off_t offset;
};

// Cache volume and core volume share the same struct, uuid string may be cache or core.
// Cache volume has extra parameters used in `volume_open`.
struct ease_ocf_volume {
    ocf_volume_uuid uuid;
    ease_ocf_volume_params *cache_params;
};

static int prefetch_read(OcfSrcFileCtx *src_file_ctx, size_t count, off_t offset, off_t blk_addr) { __builtin_trap() /* STUB: not implemented */; }

static int volume_open(ocf_volume_t volume, void *volume_params) { __builtin_trap() /* STUB: not implemented */; }

// Do noting here. Let the upper caller to release resources
static void volume_close(ocf_volume_t volume) { __builtin_trap() /* STUB: not implemented */; }

static void volume_submit_io(struct ocf_io *io) { __builtin_trap() /* STUB: not implemented */; }

/*
 * We don't need to implement submit_flush(). Just complete io with success.
 */
static void volume_submit_flush(struct ocf_io *io) { __builtin_trap() /* STUB: not implemented */; }

/*
 * We don't need to implement submit_discard(). Just complete io with success.
 */
static void volume_submit_discard(struct ocf_io *io) { __builtin_trap() /* STUB: not implemented */; }

static unsigned int volume_get_max_io_size(ocf_volume_t volume) { __builtin_trap() /* STUB: not implemented */; }

static uint64_t volume_get_length(ocf_volume_t volume) { __builtin_trap() /* STUB: not implemented */; }

static int volume_io_set_data(ocf_io *io, ctx_data_t *data, uint32_t offset) { __builtin_trap() /* STUB: not implemented */; }

static ctx_data_t *volume_io_get_data(ocf_io *io) { __builtin_trap() /* STUB: not implemented */; }

/*
 * OCF uses a volume interface for accessing BOTH backend storage and cache storage
 */
const struct ocf_volume_properties volume_properties = {
    .name = "OCF Volume",
    .io_priv_size = sizeof(ease_ocf_volume_io),
    .volume_priv_size = sizeof(struct ease_ocf_volume),
    .caps =
        {
            .atomic_writes = 0,
        },
    .io_ops =
        {
            .set_data = volume_io_set_data,
            .get_data = volume_io_get_data,
        },
    .deinit = nullptr,
    .ops =
        {
            .submit_io = volume_submit_io,
            .submit_flush = volume_submit_flush,
            .submit_metadata = nullptr,
            .submit_discard = volume_submit_discard,
            .submit_write_zeroes = nullptr,
            .open = volume_open,
            .close = volume_close,
            .get_length = volume_get_length,
            .get_max_io_size = volume_get_max_io_size,
        },
};

int volume_init(ocf_ctx_t ocf_ctx) { __builtin_trap() /* STUB: not implemented */; }

void volume_cleanup(ocf_ctx_t ocf_ctx) { __builtin_trap() /* STUB: not implemented */; }
