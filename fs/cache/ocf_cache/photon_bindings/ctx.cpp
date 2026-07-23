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

#include "ctx.h"

#include <photon/common/alog.h>
#include <photon/fs/localfs.h>
#include <photon/common/io-alloc.h>

extern "C" {
#include "env/ocf_env.h"
}

IOAlloc *g_io_alloc = nullptr;

static size_t iovec_to_buf(iovec *iov, size_t iovcnt, void *buf, size_t size, size_t offset) { __builtin_trap() /* STUB: not implemented */; }

static size_t buf_to_iovec(const void *buf, size_t size, iovec *iov, size_t iovcnt, size_t offset) { __builtin_trap() /* STUB: not implemented */; }

static size_t iovset(iovec *iov, size_t iovcnt, int byte, size_t size, size_t offset) { __builtin_trap() /* STUB: not implemented */; }

/* Context config */

static ctx_data_t *ctx_data_alloc(uint32_t pages) { __builtin_trap() /* STUB: not implemented */; }

static void ctx_data_free(ctx_data_t *ctx_data) { __builtin_trap() /* STUB: not implemented */; }

static int ctx_data_mlock(ctx_data_t *ctx_data) { __builtin_trap() /* STUB: not implemented */; }

static void ctx_data_munlock(ctx_data_t *ctx_data) { __builtin_trap() /* STUB: not implemented */; }

static uint32_t ctx_data_read(void *dst, ctx_data_t *src, uint32_t size) { __builtin_trap() /* STUB: not implemented */; }

static uint32_t ctx_data_write(ctx_data_t *dst, const void *src, uint32_t size) { __builtin_trap() /* STUB: not implemented */; }

static uint32_t ctx_data_zero(ctx_data_t *dst, uint32_t size) { __builtin_trap() /* STUB: not implemented */; }

static uint32_t ctx_data_seek(ctx_data_t *dst, ctx_data_seek_t seek, uint32_t offset) { __builtin_trap() /* STUB: not implemented */; }

inline static uint64_t ctx_data_copy(ctx_data_t *dst, ctx_data_t *src, uint64_t to, uint64_t from,
                                     uint64_t bytes) { __builtin_trap() /* STUB: not implemented */; }

static void ctx_data_secure_erase(ctx_data_t *ctx_data) { __builtin_trap() /* STUB: not implemented */; }

static int ctx_cleaner_init(ocf_cleaner_t c) { __builtin_trap() /* STUB: not implemented */; }

static void ctx_cleaner_kick(ocf_cleaner_t c) { __builtin_trap() /* STUB: not implemented */; }

static void ctx_cleaner_stop(ocf_cleaner_t c) { __builtin_trap() /* STUB: not implemented */; }

static int ctx_logger_print(ocf_logger_t logger, ocf_logger_lvl_t lvl, const char *fmt,
                            va_list args) { __builtin_trap() /* STUB: not implemented */; }

static const ocf_ctx_config ctx_cfg = {
    .name = "Context Config",
    .ops =
        ocf_ctx_ops{
            .data =
                ocf_data_ops{
                    .alloc = ctx_data_alloc,
                    .free = ctx_data_free,
                    .mlock = ctx_data_mlock,
                    .munlock = ctx_data_munlock,
                    .read = ctx_data_read,
                    .write = ctx_data_write,
                    .zero = ctx_data_zero,
                    .seek = ctx_data_seek,
                    .copy = ctx_data_copy,
                    .secure_erase = ctx_data_secure_erase,
                },

            .cleaner =
                ocf_cleaner_ops{
                    .init = ctx_cleaner_init,
                    .kick = ctx_cleaner_kick,
                    .stop = ctx_cleaner_stop,
                },

            .logger =
                ocf_logger_ops{
                    .open = nullptr,
                    .close = nullptr,
                    .print = ctx_logger_print,
                    .print_rl = nullptr,
                    .dump_stack = nullptr,
                },
        },
    .logger_priv = nullptr,
};

const ocf_ctx_config *get_context_config() { __builtin_trap() /* STUB: not implemented */; }
