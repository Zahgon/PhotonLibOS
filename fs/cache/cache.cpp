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

#include "cache.h"
#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/io-alloc.h>
#include <photon/common/iovector.h>
#include <photon/common/expirecontainer.h>
#include <photon/thread/thread-pool.h>

#include "full_file_cache/cache_pool.h"

namespace photon {
namespace fs{

ICachedFileSystem *new_full_file_cached_fs(IFileSystem *srcFs, IFileSystem *mediaFs,
                                           uint64_t refillUnit, uint64_t capacityInGB,
                                           uint64_t periodInUs, uint64_t diskAvailInBytes,
                                           IOAlloc *allocator, int quotaDirLevel,
                                           CacheFnTransFunc fn_trans_func,
                                           uint64_t storeCacheTTLUsecs) { __builtin_trap() /* STUB: not implemented */; }

using OC = ObjectCache<std::string, ICacheStore*>;
ICachePool::ICachePool(uint32_t pool_size, uint32_t max_refilling, 
                       uint32_t refilling_threshold, bool pin_write, 
                       uint64_t store_cache_ttl_usecs)
    : m_stores(new OC(store_cache_ttl_usecs)),
      m_max_refilling(max_refilling),
      m_refilling_threshold(refilling_threshold),
      m_pin_write(pin_write) { __builtin_trap() /* STUB: not implemented */; }

#define cast(x) static_cast<OC*>(x)
ICachePool::~ICachePool() { __builtin_trap() /* STUB: not implemented */; }

void ICachePool::stores_clear()
{ __builtin_trap() /* STUB: not implemented */; }

ICacheStore* ICachePool::open(std::string_view filename, int flags, mode_t mode){ __builtin_trap() /* STUB: not implemented */; }

void ICachePool::set_trans_func(CacheFnTransFunc fn_trans_func) { __builtin_trap() /* STUB: not implemented */; }

int ICachePool::store_release(ICacheStore* store, bool detach) { __builtin_trap() /* STUB: not implemented */; }
}
} // namespace photon::fs
