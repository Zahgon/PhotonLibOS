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

#include <photon/fs/cache/pool_store.h>
#include <photon/fs/cache/cache.h>
#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/alog-audit.h>
#include <photon/common/io-alloc.h>
#include <photon/common/iovector.h>
#include <photon/common/expirecontainer.h>
#include <photon/thread/thread-pool.h>


namespace photon{
namespace fs {

static const uint32_t MAX_REFILLING = 128;

ICacheStore::~ICacheStore()
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t ICacheStore::preadv2(const struct iovec* iov, int iovcnt, off_t offset, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t ICacheStore::pwritev2(const struct iovec* iov, int iovcnt, off_t offset, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t ICacheStore::try_refill_range(off_t offset, size_t count) { __builtin_trap() /* STUB: not implemented */; }

struct RefillContext {
    ICacheStore* store;
    IOVector buffer;
    uint64_t refill_off;
    uint64_t refill_size;
    int flags;
    int pinRet;
    void* pin_wresult;
};

void* ICacheStore::async_refill(void* args) { __builtin_trap() /* STUB: not implemented */; }

ssize_t ICacheStore::do_refill_range(uint64_t refill_off, uint64_t refill_size, size_t count, off_t actual_size, IOVector* input, off_t offset, int flags) { __builtin_trap() /* STUB: not implemented */; }

void ICacheStore::set_cached_size(off_t cached_size, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

ICacheStore::try_preadv_result ICacheStore::try_preadv2(
    const struct iovec* iov, int iovcnt, off_t offset, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t ICacheStore::do_preadv2(const struct iovec* iov, int iovcnt, off_t offset, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t ICacheStore::do_preadv2_mutable(struct iovec* iov, int iovcnt, off_t offset, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t ICacheStore::do_pwritev2(const struct iovec* iov, int iovcnt, off_t offset, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t ICacheStore::do_pwritev2_mutable(struct iovec* iov, int iovcnt, off_t offset, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

int ICacheStore::open_src_file(IFile** src_file, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t ICacheStore::pwritev2_extend(const struct iovec *iov, int iovcnt, off_t offset, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

int ICacheStore::tryget_size()
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t ICacheStore::do_prefetch(size_t count, off_t offset, int flags, uint64_t batch_size) { __builtin_trap() /* STUB: not implemented */; }

}
} // namespace photon::fs
