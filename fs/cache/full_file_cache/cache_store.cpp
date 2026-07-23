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

#include "cache_store.h"

#include <sys/stat.h>
#include "sys/statvfs.h"
#include <sys/uio.h>
#include <unistd.h>

#include <photon/common/alog.h>
#include <photon/common/alog-audit.h>
#include <photon/fs/fiemap.h>
#include <photon/fs/filesystem.h>
#include <photon/common/iovector.h>
#include "cache_pool.h"



namespace photon {
namespace fs {

const uint64_t kDiskBlockSize = 512; // stat(2)
constexpr int kFieExtentSize = 1000;
const int kBlockSize = 4 * 1024;

FileCacheStore::FileCacheStore(photon::fs::ICachePool* cachePool, IFile* localFile,
  size_t refillUnit, FileIterator iterator)
    : cachePool_(static_cast<FileCachePool*>(cachePool)),
      localFile_(localFile),
      refillUnit_(refillUnit),
      iterator_(iterator),
      fiemapSupported_(cachePool_->fiemapSupported()) { __builtin_trap() /* STUB: not implemented */; }

FileCacheStore::~FileCacheStore() { __builtin_trap() /* STUB: not implemented */; }

ICacheStore::try_preadv_result FileCacheStore::try_preadv2(const struct iovec *iov, int iovcnt,
                                                           off_t offset, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t FileCacheStore::do_preadv2(const struct iovec *iov, int iovcnt, off_t offset, int flags) { __builtin_trap() /* STUB: not implemented */; }

ssize_t FileCacheStore::do_pwritev(const struct iovec *iov, int iovcnt, off_t offset)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t FileCacheStore::do_pwritev2(const struct iovec *iov, int iovcnt, off_t offset, int flags) { __builtin_trap() /* STUB: not implemented */; }

std::pair<off_t, size_t> FileCacheStore::queryRefillRange(off_t offset, size_t size) { __builtin_trap() /* STUB: not implemented */; }

int FileCacheStore::set_quota(size_t quota) { __builtin_trap() /* STUB: not implemented */; }

int FileCacheStore::stat(CacheStat* stat) { __builtin_trap() /* STUB: not implemented */; }

int FileCacheStore::evict(off_t offset, size_t count, int flags) { __builtin_trap() /* STUB: not implemented */; }

int FileCacheStore::fstat(struct stat *buf) { __builtin_trap() /* STUB: not implemented */; }

bool FileCacheStore::cacheIsFull() { __builtin_trap() /* STUB: not implemented */; }

std::pair<off_t, size_t> FileCacheStore::queryRefillRangeByMap(off_t offset, size_t size) { __builtin_trap() /* STUB: not implemented */; }

void FileCacheStore::addFilledRange(off_t offset, size_t size) { __builtin_trap() /* STUB: not implemented */; }

void FileCacheStore::removeFilledRange(off_t offset, size_t count) { __builtin_trap() /* STUB: not implemented */; }

void FileCacheStore::rebuildFilledRanges() { __builtin_trap() /* STUB: not implemented */; }

}
}
