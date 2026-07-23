/*
   Copyright The Overlaybd Authors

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
#include <string>
#include <photon/common/alog.h>
#include <photon/common/alog-audit.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/iovector.h>
#include <photon/fs/range-split.h>
#include <photon/fs/localfs.h>
#include <photon/fs/virtual-file.h>
#include <photon/fs/forwardfs.h>
#include <photon/fs/fiemap.h>
#include <photon/thread/thread.h>
#include <photon/common/io-alloc.h>
#include <photon/common/expirecontainer.h>
#include <photon/common/range-lock.h>
#include <photon/fs/cache/cache.h>

#define SET_LOCAL_DIR 118
#define SET_SIZE 119

namespace photon {
namespace fs {

class PersistentCacheFs;

class PersistentCacheStore : public ForwardFile_Ownership {
public:
    PersistentCacheStore(IFile *file, PersistentCacheFs *fs)
        : ForwardFile_Ownership(file, true), m_fs(fs) { __builtin_trap() /* STUB: not implemented */; }

    using ForwardFile_Ownership::ftruncate;
    using ForwardFile_Ownership::preadv;
    using ForwardFile_Ownership::pwritev;

    int fallocate(int mode, off_t offset, off_t len) override { __builtin_trap() /* STUB: not implemented */; }
    int ftruncate(off_t length) override { __builtin_trap() /* STUB: not implemented */; }

    std::pair<off_t, size_t> query_refill_range(off_t offset, size_t size);

    int try_lock_wait(uint64_t offset, uint64_t length) { __builtin_trap() /* STUB: not implemented */; }
    void lock(uint64_t offset, uint64_t length) { __builtin_trap() /* STUB: not implemented */; }
    void unlock(uint64_t offset, uint64_t length) { __builtin_trap() /* STUB: not implemented */; }

private:
    RangeLock m_range_lock;
    PersistentCacheFs *m_fs;
};

class PersistentCacheFile : public VirtualFile {
public:
    PersistentCacheFile(IFile *file, const char *pathname, PersistentCacheFs *fs)
        : m_file(file), m_name(pathname), m_fs(fs) { __builtin_trap() /* STUB: not implemented */; }
    ~PersistentCacheFile();

    ssize_t preadv(const struct iovec *iov, int iovcnt, off_t offset) override;
    int fstat(struct stat *buf) override;
    int vioctl(int request, va_list args) override;
    // used for evict
    int fallocate(int mode, off_t offset, off_t len);

    UNIMPLEMENTED_POINTER(IFileSystem *filesystem() override);
    UNIMPLEMENTED(off_t lseek(off_t offset, int whence) override);
    UNIMPLEMENTED(int fsync() override);
    UNIMPLEMENTED(int fdatasync() override);
    UNIMPLEMENTED(int fchmod(mode_t mode) override);
    UNIMPLEMENTED(int fchown(uid_t owner, gid_t group) override);
    UNIMPLEMENTED(int ftruncate(off_t length) override);
    UNIMPLEMENTED(int close() override);

private:
    std::string m_local_path;
    photon::fs::IFile *m_file = nullptr;
    PersistentCacheStore *m_local_file = nullptr;
    size_t m_size = 0;
    bool ready = false;
    std::string m_name;
    PersistentCacheFs *m_fs;
};

class PersistentCacheFs : public IFileSystem {
public:
    PersistentCacheFs(IFileSystem *fs, size_t bs, size_t rs, IOAlloc *io_alloc)
        : block_size(bs), refill_size(rs), io_alloc(io_alloc),
          m_file_pool(1 * 1000 * 1000), m_src_fs(fs){ __builtin_trap() /* STUB: not implemented */; }
    ~PersistentCacheFs() { __builtin_trap() /* STUB: not implemented */; }
    virtual IFile *open(const char *pathname, int flags) override { __builtin_trap() /* STUB: not implemented */; }
    IFile *open(const char *pathname, int flags, mode_t mode) { __builtin_trap() /* STUB: not implemented */; }

    UNIMPLEMENTED(int stat(const char *pathname, struct stat *buf) override);
    UNIMPLEMENTED(int lstat(const char *path, struct stat *buf) override);
    UNIMPLEMENTED_POINTER(IFile *creat(const char *, mode_t) override);
    UNIMPLEMENTED(int mkdir(const char *, mode_t) override);
    UNIMPLEMENTED(int rmdir(const char *) override);
    UNIMPLEMENTED(int link(const char *, const char *) override);
    UNIMPLEMENTED(int symlink(const char *, const char *) override);
    UNIMPLEMENTED(ssize_t readlink(const char *, char *, size_t) override);
    UNIMPLEMENTED(int rename(const char *, const char *) override);
    UNIMPLEMENTED(int chmod(const char *, mode_t) override);
    UNIMPLEMENTED(int chown(const char *, uid_t, gid_t) override);
    UNIMPLEMENTED(int statfs(const char *path, struct statfs *buf) override);
    UNIMPLEMENTED(int statvfs(const char *path, struct statvfs *buf) override);
    UNIMPLEMENTED(int access(const char *pathname, int mode) override);
    UNIMPLEMENTED(int truncate(const char *path, off_t length) override);
    UNIMPLEMENTED(int syncfs() override);
    UNIMPLEMENTED(int unlink(const char *filename) override);
    UNIMPLEMENTED(int lchown(const char *pathname, uid_t owner, gid_t group) override);
    UNIMPLEMENTED_POINTER(DIR *opendir(const char *) override);
    UNIMPLEMENTED(int utime(const char *path, const struct utimbuf *file_times) override);
    UNIMPLEMENTED(int utimes(const char *path, const struct timeval times[2]) override);
    UNIMPLEMENTED(int lutimes(const char *path, const struct timeval times[2]) override);
    UNIMPLEMENTED(int mknod(const char *path, mode_t mode, dev_t dev) override);

    size_t block_size;
    size_t refill_size;
    IOAlloc *io_alloc;
    ObjectCache<std::string, PersistentCacheStore *> m_file_pool;

private:
    photon::fs::IFileSystem *m_src_fs;
};

PersistentCacheFile::~PersistentCacheFile() { __builtin_trap() /* STUB: not implemented */; }

ssize_t PersistentCacheFile::preadv(const struct iovec *iov, int iovcnt, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

int PersistentCacheFile::fstat(struct stat *buf) { __builtin_trap() /* STUB: not implemented */; }

int PersistentCacheFile::vioctl(int request, va_list args) { __builtin_trap() /* STUB: not implemented */; }

int PersistentCacheFile::fallocate(int mode, off_t offset, off_t len) { __builtin_trap() /* STUB: not implemented */; }

std::pair<off_t, size_t> PersistentCacheStore::query_refill_range(off_t offset, size_t size) { __builtin_trap() /* STUB: not implemented */; }


IFileSystem *new_persistent_cached_fs(photon::fs::IFileSystem *src_fs, size_t blk_size,
                                    size_t refill_size, IOAlloc *io_alloc) { __builtin_trap() /* STUB: not implemented */; }
} 
} // namespace FileSystem
