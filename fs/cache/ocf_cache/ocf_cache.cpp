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

#include <sys/stat.h>

#include <photon/common/estring.h>
#include <photon/common/io-alloc.h>
#include <photon/common/iovector.h>
#include <photon/common/string-keyed.h>
#include <photon/common/expirecontainer.h>
#include <photon/fs/aligned-file.h>
#include <photon/fs/forwardfs.h>
#include <photon/fs/virtual-file.h>
#include <photon/common/alog-stdstring.h>
#include <photon/fs/cache/cache.h>
#include "ocf_namespace.h"
#include "photon_bindings/provider.h"


extern IOAlloc *g_io_alloc;


namespace photon {
namespace fs {

class OcfTruncateFile : public ForwardFile_Ownership {
public:
    OcfTruncateFile(IFile *file, size_t file_size)
        : ForwardFile_Ownership(file, true), m_file_size(file_size) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t pread(void *buf, size_t count, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t preadv(const iovec *iov, int iovcnt, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }

private:
    int truncate_iov(IOVector &iv, off_t offset) const { __builtin_trap() /* STUB: not implemented */; }

    size_t m_file_size;
};

class OcfCachedFs;

class OcfCachedFile : public VirtualFile {
public:
    OcfCachedFile(OcfCachedFs *fs, OcfSrcFileCtx *ctx);

    ~OcfCachedFile();

    ssize_t pread(void *buf, size_t count, off_t offset) override;

    int fadvise(off_t offset, off_t len, int advice) override;

    inline estring get_pathname() { __builtin_trap() /* STUB: not implemented */; };

    inline void set_pathname(const estring &pathname) { __builtin_trap() /* STUB: not implemented */; }

    int fstat(struct stat *buf) override { __builtin_trap() /* STUB: not implemented */; }

    int vioctl(int request, va_list args) override { __builtin_trap() /* STUB: not implemented */; }

    UNIMPLEMENTED_POINTER(IFileSystem *filesystem() override);
    UNIMPLEMENTED(off_t lseek(off_t offset, int whence) override);
    UNIMPLEMENTED(int fsync() override);
    UNIMPLEMENTED(int fdatasync() override);
    UNIMPLEMENTED(int fchmod(mode_t mode) override);
    UNIMPLEMENTED(int fchown(uid_t owner, gid_t group) override);
    UNIMPLEMENTED(int ftruncate(off_t length) override);
    UNIMPLEMENTED(int close() override);

private:
    OcfCachedFs *m_fs;    // owned by external class
    OcfSrcFileCtx *m_ctx; // owned by external class
    estring m_path_name;
};

class OcfCachedFs : public IFileSystem {
public:
    OcfCachedFs(IFileSystem *src_fs, size_t prefetch_unit, OcfNamespace *ocf_ns,
                IFile *media_file, bool reload_media, IOAlloc *io_alloc);

    ~OcfCachedFs();

    int init();

    ssize_t ocf_pread(void *buf, size_t count, off_t offset, OcfSrcFileCtx *ctx);

    inline void pooled_release(OcfCachedFile *file) { __builtin_trap() /* STUB: not implemented */; }

    inline IOAlloc *get_io_alloc() const { __builtin_trap() /* STUB: not implemented */; }

    IFile *open(const char *pathname, int flags, mode_t mode) override;

    IFile *open(const char *pathname, int flags) override { __builtin_trap() /* STUB: not implemented */; }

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

private:
    IFileSystem *m_src_fs; // owned by external class
    size_t m_prefetch_unit;
    OcfNamespace *m_ocf_ns;          // owned by self
    IFile *m_media_file; // owned by external class
    bool m_reload_media;
    IOAlloc *m_io_alloc; // owned by external class

    ObjectCache<std::string, OcfSrcFileCtx *> m_src_file_pool;

    ease_ocf_volume_params *m_volume_params = nullptr; // owned by self
    ease_ocf_provider *m_provider = nullptr;           // owned by self
};

OcfCachedFile::OcfCachedFile(OcfCachedFs *fs, OcfSrcFileCtx *ctx) : m_fs(fs), m_ctx(ctx) { __builtin_trap() /* STUB: not implemented */; }

OcfCachedFile::~OcfCachedFile() { __builtin_trap() /* STUB: not implemented */; }

ssize_t OcfCachedFile::pread(void *buf, size_t count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

int OcfCachedFile::fadvise(off_t offset, off_t len, int advice) { __builtin_trap() /* STUB: not implemented */; }

OcfCachedFs::OcfCachedFs(IFileSystem *src_fs, size_t prefetch_unit,
                         OcfNamespace *ocf_ns, IFile *media_file, bool reload_media,
                         IOAlloc *io_alloc)
    : m_src_fs(src_fs), m_prefetch_unit(prefetch_unit), m_ocf_ns(ocf_ns), m_media_file(media_file),
      m_reload_media(reload_media), m_io_alloc(io_alloc), m_src_file_pool(1 * 1000 * 1000) { __builtin_trap() /* STUB: not implemented */; }

OcfCachedFs::~OcfCachedFs() { __builtin_trap() /* STUB: not implemented */; }

int OcfCachedFs::init() { __builtin_trap() /* STUB: not implemented */; }

ssize_t OcfCachedFs::ocf_pread(void *buf, size_t count, off_t offset, OcfSrcFileCtx *ctx) { __builtin_trap() /* STUB: not implemented */; }

IFile *OcfCachedFs::open(const char *pathname, int flags, mode_t mode) { __builtin_trap() /* STUB: not implemented */; }


IFileSystem *new_ocf_cached_fs(IFileSystem *src_fs, IFileSystem *namespace_fs, size_t blk_size,
                               size_t prefetch_unit, IFile *media_file, bool reload_media,
                               IOAlloc *io_alloc) { __builtin_trap() /* STUB: not implemented */; }

} 
} /* namespace photon::fs */
