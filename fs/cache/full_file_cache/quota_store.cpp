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

#include "quota_store.h"

#include <sys/stat.h>
#include <sys/uio.h>

#include <photon/common/alog.h>
#include <photon/fs/filesystem.h>

#include "quota_pool.h"



namespace photon {
namespace fs {

const uint64_t kDiskBlockSize = 512; // stat(2)

QuotaFileStore::QuotaFileStore(photon::fs::ICachePool* cachePool, IFile* localFile,
  uint64_t refillUnit, FileIterator iterator)
 : FileCacheStore(cachePool, localFile, refillUnit, iterator) { __builtin_trap() /* STUB: not implemented */; }

ssize_t QuotaFileStore::do_preadv2(const struct iovec *iov, int iovcnt, off_t offset, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t QuotaFileStore::do_pwritev2(const struct iovec *iov, int iovcnt, off_t offset, int flags) { __builtin_trap() /* STUB: not implemented */; }

int QuotaFileStore::set_quota(size_t quota) { __builtin_trap() /* STUB: not implemented */; }

int QuotaFileStore::stat(CacheStat* stat) { __builtin_trap() /* STUB: not implemented */; }

}
}
