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

#include "cache_pool.h"
#include <cassert>
#include <dirent.h>
#include <fcntl.h>
#include <sys/stat.h>

#include <algorithm>
#include <numeric>
#include <sys/statvfs.h>

#include "cache_store.h"
#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/enumerable.h>
#include <photon/common/utility.h>
#include <photon/fs/fiemap.h>
#include <photon/fs/path.h>

namespace photon {
namespace fs {

const uint64_t kGB = 1024 * 1024 * 1024;
const uint64_t kMaxFreeSpace = 50 * kGB;
const int64_t kEvictionMark = 5ll * kGB;

FileCachePool::FileCachePool(IFileSystem* mediaFs, uint64_t capacityInGB,
    uint64_t periodInUs, uint64_t diskAvailInBytes, uint64_t refillUnit,
    uint64_t storeCacheTTLUsecs)
    : ICachePool(0, 128, -1U, false, storeCacheTTLUsecs),
      mediaFs_(mediaFs),
      capacityInGB_(capacityInGB),
      periodInUs_(periodInUs),
      diskAvailInBytes_(diskAvailInBytes),
      refillUnit_(refillUnit),
      totalUsed_(0),
      timer_(nullptr),
      running_(false),
      exit_(false),
      isFull_(false) { __builtin_trap() /* STUB: not implemented */; }

FileCachePool::~FileCachePool() { __builtin_trap() /* STUB: not implemented */; }

void FileCachePool::Init() { __builtin_trap() /* STUB: not implemented */; }

void FileCachePool::probeFiemap() { __builtin_trap() /* STUB: not implemented */; }

ICacheStore* FileCachePool::do_open(std::string_view pathname, int flags, mode_t mode) { __builtin_trap() /* STUB: not implemented */; }

IFile* FileCachePool::openMedia(std::string_view name, int flags, int mode) { __builtin_trap() /* STUB: not implemented */; }

int FileCachePool::set_quota(std::string_view pathname, size_t quota) { __builtin_trap() /* STUB: not implemented */; }

int FileCachePool::stat(CacheStat* stat, std::string_view pathname) { __builtin_trap() /* STUB: not implemented */; }

// Opens `name`, truncates it, then finalizes eviction.
// MUST be called WITHOUT m_lock_ held.
bool FileCachePool::evictOpenedFile(const std::string& name) { __builtin_trap() /* STUB: not implemented */; }

// Acquires m_lock_ and finalizes eviction bookkeeping for `name`.
bool FileCachePool::finalizeEvicted(const std::string& name) { __builtin_trap() /* STUB: not implemented */; }

int FileCachePool::evict(std::string_view filename) { __builtin_trap() /* STUB: not implemented */; }

int FileCachePool::evict(size_t size) { __builtin_trap() /* STUB: not implemented */; }

int FileCachePool::rename(std::string_view oldname, std::string_view newname) { __builtin_trap() /* STUB: not implemented */; }

bool FileCachePool::isFull() { __builtin_trap() /* STUB: not implemented */; }

void FileCachePool::removeOpenFile(FileNameMap::iterator iter) { __builtin_trap() /* STUB: not implemented */; }

void FileCachePool::forceRecycle() { __builtin_trap() /* STUB: not implemented */; }

void FileCachePool::updateLru(FileNameMap::iterator iter) { __builtin_trap() /* STUB: not implemented */; }

//  currently, we exist duplicate pwrite
int64_t FileCachePool::updateSpace(FileNameMap::iterator iter, IFile* localFile) { __builtin_trap() /* STUB: not implemented */; }

bool FileCachePool::diskSpaceLow() { __builtin_trap() /* STUB: not implemented */; }

uint64_t FileCachePool::timerHandler(void* data) { __builtin_trap() /* STUB: not implemented */; }

void FileCachePool::eviction() { __builtin_trap() /* STUB: not implemented */; }

uint64_t FileCachePool::calcWaterMark(uint64_t capacity, uint64_t maxFreeSpace) { __builtin_trap() /* STUB: not implemented */; }

// With m_lock_ held.
bool FileCachePool::afterFtrucate(FileNameMap::iterator iter) { __builtin_trap() /* STUB: not implemented */; }

int FileCachePool::traverseDir(const std::string& root) { __builtin_trap() /* STUB: not implemented */; }

int FileCachePool::insertFile(std::string_view file) { __builtin_trap() /* STUB: not implemented */; }

void FileCachePool::adaptThresholds() { __builtin_trap() /* STUB: not implemented */; }

// With m_lock_ held.
void FileCachePool::demoteToCold() { __builtin_trap() /* STUB: not implemented */; }

// With m_lock_ held.
void FileCachePool::promoteToHot(std::string_view filename) { __builtin_trap() /* STUB: not implemented */; }

// With m_lock_ held.
ssize_t FileCachePool::evictColdVictim(ColdCacheTier* tier, std::string_view name) { __builtin_trap() /* STUB: not implemented */; }

// I/O only: does NOT touch totalUsed_ and does NOT require m_lock_.
ssize_t FileCachePool::truncateAndUnlink(std::string_view filename) { __builtin_trap() /* STUB: not implemented */; }

// --- InactiveCacheTier ---
bool InactiveCacheTier::contains(std::string_view name) { __builtin_trap() /* STUB: not implemented */; }

void InactiveCacheTier::remove(std::string_view name) { __builtin_trap() /* STUB: not implemented */; }

void InactiveCacheTier::insert(std::string_view name) { __builtin_trap() /* STUB: not implemented */; }

size_t InactiveCacheTier::size() { __builtin_trap() /* STUB: not implemented */; }
bool InactiveCacheTier::empty() { __builtin_trap() /* STUB: not implemented */; }
std::string_view InactiveCacheTier::victim() { __builtin_trap() /* STUB: not implemented */; }

// --- IdleCacheTier ---
bool IdleCacheTier::contains(std::string_view name) { __builtin_trap() /* STUB: not implemented */; }

void IdleCacheTier::remove(std::string_view name) { __builtin_trap() /* STUB: not implemented */; }

void IdleCacheTier::insert(std::string_view name) { __builtin_trap() /* STUB: not implemented */; }

size_t IdleCacheTier::size() { __builtin_trap() /* STUB: not implemented */; }
bool IdleCacheTier::empty() { __builtin_trap() /* STUB: not implemented */; }
std::string_view IdleCacheTier::victim() { __builtin_trap() /* STUB: not implemented */; }

}
}
