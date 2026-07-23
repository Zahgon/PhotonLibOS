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

#include <photon/fs/cache/cache.h>
#include <photon/common/alog.h>
#include <photon/common/io-alloc.h>
#include <photon/common/iovector.h>
#include <photon/common/string_view.h>
#include <photon/fs/filesystem.h>
#include <photon/fs/range-split.h>
#include <photon/fs/cache/pool_store.h>

namespace photon {
namespace fs {

class CachedFs : public ICachedFileSystem, public IFileSystemXAttr {
public:
    CachedFs(IFileSystem *srcFs, ICachePool *fileCachePool,
        size_t pageSize, IOAlloc *allocator, CacheFnTransFunc fn_trans_func)
        : srcFs_(srcFs),
          fileCachePool_(fileCachePool),
          pageSize_(pageSize),
          allocator_(allocator),
          xattrFs_(dynamic_cast<IFileSystemXAttr *>(srcFs)) { __builtin_trap() /* STUB: not implemented */; }

    ~CachedFs() { __builtin_trap() /* STUB: not implemented */; }

    IFile *open(const char *pathname, int flags, mode_t mode) override { __builtin_trap() /* STUB: not implemented */; }

    IFile *open(const char *pathname, int flags) override { __builtin_trap() /* STUB: not implemented */; }

    int mkdir(const char *pathname, mode_t mode) override { __builtin_trap() /* STUB: not implemented */; }

    int rmdir(const char *pathname) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t readlink(const char *path, char *buf, size_t bufsiz) override { __builtin_trap() /* STUB: not implemented */; }

    int rename(const char *oldname, const char *newname) override { __builtin_trap() /* STUB: not implemented */; }

    int unlink(const char *filename) override { __builtin_trap() /* STUB: not implemented */; }

    int statfs(const char *path, struct statfs *buf) override { __builtin_trap() /* STUB: not implemented */; }
    int statvfs(const char *path, struct statvfs *buf) override { __builtin_trap() /* STUB: not implemented */; }
    int stat(const char *path, struct stat *buf) override { __builtin_trap() /* STUB: not implemented */; }
    int lstat(const char *path, struct stat *buf) override { __builtin_trap() /* STUB: not implemented */; }

    int access(const char *pathname, int mode) override { __builtin_trap() /* STUB: not implemented */; }

    DIR *opendir(const char *name) override { __builtin_trap() /* STUB: not implemented */; }

    IFileSystem *get_source() override { __builtin_trap() /* STUB: not implemented */; }

    int set_source(IFileSystem *src) override { __builtin_trap() /* STUB: not implemented */; }

    ICachePool *get_pool() override { __builtin_trap() /* STUB: not implemented */; }

    int set_pool(ICachePool* pool) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t getxattr(const char *path, const char *name, void *value, size_t size) override { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t lgetxattr(const char *path, const char *name, void *value,
                              size_t size) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t listxattr(const char *path, char *list, size_t size) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t llistxattr(const char *path, char *list, size_t size) override { __builtin_trap() /* STUB: not implemented */; }

    int setxattr(const char *path, const char *name, const void *value, size_t size,
                 int flags) override { __builtin_trap() /* STUB: not implemented */; }

    int lsetxattr(const char *path, const char *name, const void *value, size_t size,
                  int flags) override { __builtin_trap() /* STUB: not implemented */; }

    int removexattr(const char *path, const char *name) override { __builtin_trap() /* STUB: not implemented */; }

    int lremovexattr(const char *path, const char *name) override { __builtin_trap() /* STUB: not implemented */; }

    UNIMPLEMENTED_POINTER(IFile *creat(const char *pathname, mode_t mode));
    UNIMPLEMENTED(int symlink(const char *oldname, const char *newname));
    UNIMPLEMENTED(int link(const char *oldname, const char *newname));
    UNIMPLEMENTED(int chmod(const char *pathname, mode_t mode));
    UNIMPLEMENTED(int chown(const char *pathname, uid_t owner, gid_t group));
    UNIMPLEMENTED(int lchown(const char *pathname, uid_t owner, gid_t group));
    UNIMPLEMENTED(int truncate(const char *path, off_t length));
    UNIMPLEMENTED(int utime(const char *path, const struct utimbuf *file_times));
    UNIMPLEMENTED(int utimes(const char *path, const struct timeval times[2]));
    UNIMPLEMENTED(int lutimes(const char *path, const struct timeval times[2]));
    UNIMPLEMENTED(int mknod(const char *path, mode_t mode, dev_t dev));
    UNIMPLEMENTED(int syncfs());

private:
    IFileSystem *srcFs_;         // owned by extern
    ICachePool *fileCachePool_;  //  owned by current class
    size_t pageSize_;

    IOAlloc *allocator_;
    IFileSystemXAttr *xattrFs_;
};

/*
 *  the procedures of pread are as follows:
 *  1. check that the cache is hit(contain unaligned block).
 *  2. if hit, just read from cache.
 *  3. if not, merge all holes into one read request(offset, size),
 *     then read missing data from source of file and write it into cache,
 *     after that read cache' data into user's buffer.
 */
class CachedFile : public ICachedFile, public IFileXAttr {
public:
    CachedFile(ICacheStore *cache_store, size_t pageSize, IFileSystem *fs)
        : cache_store_(cache_store),
          pageSize_(pageSize),
          fs_(fs) { __builtin_trap() /* STUB: not implemented */; }

    ~CachedFile() { __builtin_trap() /* STUB: not implemented */; }

    IFileSystem *filesystem() override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t pread(void *buf, size_t count, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t preadv(const struct iovec *iov, int iovcnt, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t preadv2(const struct iovec *iov, int iovcnt, off_t offset, int flags) override { __builtin_trap() /* STUB: not implemented */; }

    //  pwrite* need to be aligned to 4KB for avoiding write padding.
    ssize_t pwrite(const void *buf, size_t count, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t pwritev(const struct iovec *iov, int iovcnt, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t pwritev2(const struct iovec *iov, int iovcnt, off_t offset, int flags) override { __builtin_trap() /* STUB: not implemented */; }

    int fstat(struct stat *buf) override { __builtin_trap() /* STUB: not implemented */; }

    int close() override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t read(void *buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t readv(const struct iovec *iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t write(const void *buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t writev(const struct iovec *iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

    int query(off_t offset, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    //  offset and len must be aligned 4k, otherwise it's useless.
    //  !!! need ensure no other read operation, otherwise read may read hole data(zero).
    int fallocate(int mode, off_t offset, off_t len) override { __builtin_trap() /* STUB: not implemented */; }

    int fadvise(off_t offset, off_t len, int advice) override { __builtin_trap() /* STUB: not implemented */; }

    IFile *get_source() override { __builtin_trap() /* STUB: not implemented */; }

    inline void get_source_filexattr() { __builtin_trap() /* STUB: not implemented */; }

    // set the source file system, and enable `auto_refill`
    int set_source(IFile *src) override { __builtin_trap() /* STUB: not implemented */; }

    ICacheStore *get_store() override { __builtin_trap() /* STUB: not implemented */; }

    int ftruncate(off_t length) override { __builtin_trap() /* STUB: not implemented */; }

    std::string_view get_pathname() { __builtin_trap() /* STUB: not implemented */; }

    ssize_t fgetxattr(const char *name, void *value, size_t size) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t flistxattr(char *list, size_t size) override { __builtin_trap() /* STUB: not implemented */; }

    int fsetxattr(const char *name, const void *value, size_t size, int flags) override { __builtin_trap() /* STUB: not implemented */; }

    int fremovexattr(const char *name) override { __builtin_trap() /* STUB: not implemented */; }

    int fsync() override { __builtin_trap() /* STUB: not implemented */; }

    int fdatasync() override { __builtin_trap() /* STUB: not implemented */; }

    int vioctl(int request, va_list args) override { __builtin_trap() /* STUB: not implemented */; }

    UNIMPLEMENTED(off_t lseek(off_t offset, int whence));
    UNIMPLEMENTED(int fchmod(mode_t mode));
    UNIMPLEMENTED(int fchown(uid_t owner, gid_t group));
    UNIMPLEMENTED(int fiemap(photon::fs::fiemap *map));

protected:
    ICacheStore *cache_store_;
    size_t pageSize_;
    IFileSystem *fs_;

    off_t readOffset_ = 0;
    off_t writeOffset_ = 0;
    IFileXAttr *source_filexattr_ = nullptr;
};

ICachedFileSystem *new_cached_fs(IFileSystem *src, ICachePool *pool, uint64_t pageSize,
                                 IOAlloc *allocator, CacheFnTransFunc fn_trans_func) { __builtin_trap() /* STUB: not implemented */; }

ICachedFile *new_cached_file(ICacheStore *store, uint64_t pageSize, IFileSystem *fs) { __builtin_trap() /* STUB: not implemented */; }
}  
}//  namespace photon::fs

