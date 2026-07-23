/*
Copyright 2023 The Photon Authors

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
#include "extfs.h"
#include <ext2fs/ext2fs.h>
#include <sys/stat.h>
#include <photon/common/alog.h>
#include <photon/common/callback.h>
#include <photon/thread/thread.h>

static errcode_t extfs_open(const char *name, int flags, io_channel *channel);
static errcode_t extfs_close(io_channel channel);
static errcode_t extfs_set_blksize(io_channel channel, int blksize);
static errcode_t extfs_read_blk(io_channel channel, unsigned long block, int count, void *buf);
static errcode_t extfs_read_blk64(io_channel channel, unsigned long long block, int count, void *buf);
static errcode_t extfs_write_blk(io_channel channel, unsigned long block, int count, const void *buf);
static errcode_t extfs_write_blk64(io_channel channel, unsigned long long block, int count, const void *buf);
static errcode_t extfs_flush(io_channel channel);
static errcode_t extfs_discard(io_channel channel, unsigned long long block, unsigned long long count);
static errcode_t extfs_cache_readahead(io_channel channel, unsigned long long block, unsigned long long count);
static errcode_t extfs_zeroout(io_channel channel, unsigned long long block, unsigned long long count);

struct unix_private_data {
    int magic;
    int dev;
    int flags;
    int align;
    int access_time;
    ext2_loff_t offset;
    void *bounce;
    struct struct_io_stats io_stats;
};

static struct struct_io_manager extfs_io_manager = {
    .magic              = EXT2_ET_MAGIC_IO_MANAGER,
    .name               = "extfs I/O Manager",
    .open               = extfs_open,
    .close              = extfs_close,
    .set_blksize        = extfs_set_blksize,
    .read_blk           = extfs_read_blk,
    .write_blk          = extfs_write_blk,
    .flush              = extfs_flush,
    .write_byte         = nullptr,
    .set_option         = nullptr,
    .get_stats          = nullptr,
    .read_blk64         = extfs_read_blk64,
    .write_blk64        = extfs_write_blk64,
    .discard            = extfs_discard,
    .cache_readahead    = extfs_cache_readahead,
    .zeroout            = extfs_zeroout,
    .reserved           = {},
};

static photon::fs::IFile *backend_file;
// add for debug
static uint64_t total_read_cnt = 0;
static uint64_t total_write_cnt = 0;

static errcode_t extfs_open(const char *name, int flags, io_channel *channel) { __builtin_trap() /* STUB: not implemented */; }

static errcode_t extfs_close(io_channel channel) { __builtin_trap() /* STUB: not implemented */; }

static errcode_t extfs_set_blksize(io_channel channel, int blksize) { __builtin_trap() /* STUB: not implemented */; }

static errcode_t extfs_read_blk(io_channel channel, unsigned long block, int count, void *buf) { __builtin_trap() /* STUB: not implemented */; }

static errcode_t extfs_read_blk64(io_channel channel, unsigned long long block, int count, void *buf) { __builtin_trap() /* STUB: not implemented */; }

static errcode_t extfs_write_blk(io_channel channel, unsigned long block, int count, const void *buf) { __builtin_trap() /* STUB: not implemented */; }

static errcode_t extfs_write_blk64(io_channel channel, unsigned long long block, int count, const void *buf) { __builtin_trap() /* STUB: not implemented */; }

static errcode_t extfs_flush(io_channel channel) { __builtin_trap() /* STUB: not implemented */; }

static errcode_t extfs_discard(io_channel channel, unsigned long long block, unsigned long long count) { __builtin_trap() /* STUB: not implemented */; }

static errcode_t extfs_cache_readahead(io_channel channel, unsigned long long block, unsigned long long count) { __builtin_trap() /* STUB: not implemented */; }

static errcode_t extfs_zeroout(io_channel channel, unsigned long long block, unsigned long long count) { __builtin_trap() /* STUB: not implemented */; }

namespace photon {
namespace fs {

io_manager new_io_manager(photon::fs::IFile *file) { __builtin_trap() /* STUB: not implemented */; }

}
}
