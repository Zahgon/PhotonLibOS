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

#include "quota_pool.h"

#include <dirent.h>
#include <sys/stat.h>

#include <list>

#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/fs/path.h>

#include "quota_store.h"



namespace photon {
namespace fs {

const int64_t kGB = 1024ll * 1024 * 1024;
const int64_t kMaxDirFreeSpace = 15ll * kGB;
const int64_t kEvictionMark = 2ll * kGB;
const int64_t kDefaultQuota = 16ll * 1024 * kGB; //正常默认值

void QuotaFilePool::DirInfo::calcMark(QuotaFilePool* pool) { __builtin_trap() /* STUB: not implemented */; }

QuotaFilePool::QuotaFilePool(IFileSystem* mediaFs, uint64_t capacityInGB,
  uint64_t periodInUs, uint64_t diskAvailInBytes, uint64_t refillUnit, int quotaDirLevel)
  : FileCachePool(mediaFs, capacityInGB, periodInUs, diskAvailInBytes, refillUnit),
    quotaDirLevel_(quotaDirLevel) { __builtin_trap() /* STUB: not implemented */; }

ICacheStore* QuotaFilePool::do_open(std::string_view pathname, int flags, mode_t mode) { __builtin_trap() /* STUB: not implemented */; }

const char* QuotaFilePool::getQuotaCtrlPos(const char* pathname) { __builtin_trap() /* STUB: not implemented */; }

std::pair<QuotaFilePool::FileIterator, QuotaFilePool::DirIter> QuotaFilePool::insertNewFile(
    DirIter dir, std::string&& dirName, std::string_view file) { __builtin_trap() /* STUB: not implemented */; }

void QuotaFilePool::updateDirLru(FileIterator iter) { __builtin_trap() /* STUB: not implemented */; }

bool QuotaFilePool::dirSpaceIsFull(FileIterator iter) { __builtin_trap() /* STUB: not implemented */; }

//  currently, we exist duplicate pwrite
void QuotaFilePool::updateDirSpace(FileIterator iter, int64_t diff) { __builtin_trap() /* STUB: not implemented */; }

void QuotaFilePool::updateDirQuota(FileIterator iter, size_t quota) { __builtin_trap() /* STUB: not implemented */; }

int QuotaFilePool::set_quota(std::string_view pathname, size_t quota) { __builtin_trap() /* STUB: not implemented */; }

int QuotaFilePool::stat(CacheStat* stat, std::string_view pathname) { __builtin_trap() /* STUB: not implemented */; }

int QuotaFilePool::evict(std::string_view filename) { __builtin_trap() /* STUB: not implemented */; }

void QuotaFilePool::dirEviction() { __builtin_trap() /* STUB: not implemented */; }

bool QuotaFilePool::afterFtrucate(FileIterator iter) { __builtin_trap() /* STUB: not implemented */; }

void QuotaFilePool::eviction() { __builtin_trap() /* STUB: not implemented */; }

int QuotaFilePool::insertFile(std::string_view file) { __builtin_trap() /* STUB: not implemented */; }

}
}