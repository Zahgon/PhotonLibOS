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

#include "localfs.h"
#include <string.h>
#include <stdio.h>
#include <limits.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <utime.h>
#include <sys/uio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <sys/xattr.h>
#include <sys/time.h>
#include <dirent.h>
#include <sys/statvfs.h>
#include <sys/vfs.h>
#ifdef __linux__
#include <linux/fs.h>
#include <linux/fiemap.h>
#ifndef FALLOC_FL_KEEP_SIZE
#define FALLOC_FL_KEEP_SIZE     0x01 /* default is extend size */
#endif
#ifndef FALLOC_FL_PUNCH_HOLE
#define FALLOC_FL_PUNCH_HOLE    0x02 /* de-allocates range */
#endif
#endif //__linux__
#ifdef __APPLE__
#include <sys/param.h>
#include <sys/mount.h>
#endif
#include "virtual-file.h"
#include "fiemap.h"
#include "subfs.h"
#include <photon/io/aio-wrapper.h>
#include <photon/common/alog.h>
#include <photon/common/utility.h>
#include <photon/thread/thread.h>
#ifdef PHOTON_URING
#include <photon/io/iouring-wrapper.h>
#endif
#ifdef _WIN32
#include <photon/io/iocp.h>
#endif


// UN-interrupted syscall
#define UISysCall(call) ([&](){     \
    while(true) {                   \
        auto ret = (call);          \
        if (ret >= 0)               \
            return ret;             \
        auto e = errno;             \
        thread_usleep(10*1000);     \
        if (e == EINTR) {           \
            continue;               \
        } else {                    \
            errno = e;              \
            return ret;             \
        }                           \
    }})()

#undef UISysCall    // no longer needed
#define UISysCall(call) call

namespace photon {
namespace fs
{
    class BaseFileAdaptor : public VirtualFile, public IFileXAttr
    {
    public:
        int fd;
        IFileSystem* fs;
        BaseFileAdaptor(int _fd, IFileSystem* _fs) : fd(_fd), fs(_fs) { __builtin_trap() /* STUB: not implemented */; }
        virtual ~BaseFileAdaptor()
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int close() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFileSystem* filesystem() override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fchmod(mode_t mode) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fchown(uid_t owner, gid_t group) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fstat(struct stat *buf) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int ftruncate(off_t length) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int sync_file_range(off_t offset, off_t nbytes, unsigned int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
#ifdef __linux__
        virtual int fiemap(struct fiemap* map) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fallocate(int mode, off_t offset, off_t len) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fadvise(off_t offset, off_t len, int advice) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t fgetxattr(const char *name, void *value, size_t size) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t flistxattr(char *list, size_t size) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fsetxattr(const char *name, const void *value, size_t size, int flags) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fremovexattr(const char *name) override final
        { __builtin_trap() /* STUB: not implemented */; }
#elif defined(__APPLE__)
        virtual ssize_t fgetxattr(const char *name, void *value, size_t size) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t flistxattr(char *list, size_t size) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fsetxattr(const char *name, const void *value, size_t size, int flags) override final
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fremovexattr(const char *name) override final
        { __builtin_trap() /* STUB: not implemented */; }
#elif defined(_WIN32)
        UNIMPLEMENTED(ssize_t fgetxattr(const char *name, void *value, size_t size) override);
        UNIMPLEMENTED(ssize_t flistxattr(char *list, size_t size) override);
        UNIMPLEMENTED(int fsetxattr(const char *name, const void *value, size_t size, int flags) override);
        UNIMPLEMENTED(int fremovexattr(const char *name) override);
#endif
        UNIMPLEMENTED(int fsync() override);
        UNIMPLEMENTED(int fdatasync() override);
        Object* get_underlay_object(int i = 0) final { __builtin_trap() /* STUB: not implemented */; }
    };

    class PsyncFileAdaptor final : public BaseFileAdaptor
    {
    public:
        using BaseFileAdaptor::BaseFileAdaptor;
        virtual off_t lseek(off_t offset, int whence) override
        { __builtin_trap() /* STUB: not implemented */; }

        virtual int fsync() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t read(void *buf, size_t count) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t readv(const struct iovec *iov, int iovcnt) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t write(const void *buf, size_t count) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t writev(const struct iovec *iov, int iovcnt) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pread(void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwrite(const void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
#ifdef _GNU_SOURCE
        virtual int sync_file_range(off_t offset, off_t nbytes, unsigned int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
#endif
        virtual ssize_t preadv(const struct iovec *iov, int iovcnt, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwritev(const struct iovec *iov, int iovcnt, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
#ifdef __APPLE__
        virtual int fdatasync() override
        { __builtin_trap() /* STUB: not implemented */; }
#else
        virtual int fdatasync() override
        { __builtin_trap() /* STUB: not implemented */; }
#endif
    };

    template<typename AIOEngine>
    class AioFileAdaptor final : public BaseFileAdaptor
    {
    public:
        using BaseFileAdaptor::BaseFileAdaptor;
        virtual ssize_t pread(void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t preadv(const struct iovec *iov, int iovcnt, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwrite(const void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwritev(const struct iovec *iov, int iovcnt, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fsync() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fdatasync() override
        { __builtin_trap() /* STUB: not implemented */; }
#ifdef __linux__
        virtual off_t lseek(off_t offset, int whence) override
        { __builtin_trap() /* STUB: not implemented */; }
#endif
        virtual int close() override
        { __builtin_trap() /* STUB: not implemented */; }
    };
    class LocalDIR : public DIR
    {
    public:
        ::DIR* dirp;
        ::dirent* direntp;
        long long loc;
        ::dirent m_dirent;

        LocalDIR(::DIR* dirp) : dirp(dirp)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ~LocalDIR() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int closedir() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual dirent* get() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int next() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual void rewinddir() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual void seekdir(long long loc) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual long long telldir() override
        { __builtin_trap() /* STUB: not implemented */; }
    };
    class psync{};
    template<typename T> static
    IFile* file_ctor(int fd, IFileSystem* fs)
    { __builtin_trap() /* STUB: not implemented */; }
    template<> // static (explicit specialization cannot have a storage class)
    IFile* file_ctor<psync>(int fd, IFileSystem* fs)
    { __builtin_trap() /* STUB: not implemented */; }

    class FileCtor
    {
        IFile* (*_ctor)(int fd, IFileSystem* fs);
    public:
        FileCtor(int ioengine_type)
        { __builtin_trap() /* STUB: not implemented */; }
#ifdef __linux__
        bool is_libaio() { __builtin_trap() /* STUB: not implemented */; }
#endif
#ifdef _WIN32
        bool is_iocp() { __builtin_trap() /* STUB: not implemented */; }
#endif
        IFile* operator()(int fd, IFileSystem* fs) { __builtin_trap() /* STUB: not implemented */; }
    };

    class LocalFileSystemAdaptor : public IFileSystem, public IFileSystemXAttr
    {
    public:
        FileCtor _file_ctor;
        LocalFileSystemAdaptor(int ioengine_type) : _file_ctor(ioengine_type) { __builtin_trap() /* STUB: not implemented */; }
        IFile* new_local_file(int fd, const char* pathname)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* open(const char *pathname, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* open(const char *pathname, int flags, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* creat(const char *pathname, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int mkdir (const char *pathname, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int rmdir(const char *pathname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int symlink (const char *oldname, const char *newname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t readlink(const char *pathname, char *buf, size_t bufsiz) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int link(const char *oldname, const char *newname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int rename (const char *oldname, const char *newname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int unlink (const char *pathname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int chmod(const char *pathname, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int chown(const char *pathname, uid_t owner, gid_t group) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lchown(const char *pathname, uid_t owner, gid_t group) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual DIR* opendir(const char *pathname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int stat(const char *path, struct stat *buf) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lstat(const char *path, struct stat *buf) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int access(const char *path, int mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int truncate(const char *path, off_t length) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int syncfs() override
        { __builtin_trap() /* STUB: not implemented */; }
#ifdef _WIN32
        // Windows lacks POSIX utime / utimes / lutimes / mknod / statfs / statvfs.
        // The virtual interface is shared with Linux / macOS, so we stub here.
        virtual int utime(const char *, const struct utimbuf *) override { __builtin_trap() /* STUB: not implemented */; }
        virtual int utimes(const char *, const struct timeval[2]) override { __builtin_trap() /* STUB: not implemented */; }
        virtual int lutimes(const char *, const struct timeval[2]) override { __builtin_trap() /* STUB: not implemented */; }
        virtual int mknod(const char *, mode_t, dev_t) override { __builtin_trap() /* STUB: not implemented */; }
        virtual int statfs(const char *, struct statfs *) override { __builtin_trap() /* STUB: not implemented */; }
        virtual int statvfs(const char *, struct statvfs *) override { __builtin_trap() /* STUB: not implemented */; }
#else
        virtual int utime(const char *path, const struct utimbuf *file_times) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int utimes(const char *path, const struct timeval times[2]) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lutimes(const char *path, const struct timeval times[2]) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int mknod(const char *path, mode_t mode, dev_t dev) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int statfs(const char *path, struct statfs *buf) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int statvfs(const char *path, struct statvfs *buf) override
        { __builtin_trap() /* STUB: not implemented */; }
#endif
#ifdef __linux__
        virtual ssize_t getxattr(const char *path, const char *name, void *value, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t lgetxattr(const char *path, const char *name, void *value, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t listxattr(const char *path, char *list, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t llistxattr(const char *path, char *list, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int setxattr(const char *path, const char *name, const void *value, size_t size, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lsetxattr(const char *path, const char *name, const void *value, size_t size, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int removexattr(const char *path, const char *name) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lremovexattr(const char *path, const char *name) override
        { __builtin_trap() /* STUB: not implemented */; }
#elif defined(__APPLE__)
        virtual ssize_t getxattr(const char *path, const char *name, void *value, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t lgetxattr(const char *path, const char *name, void *value, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t listxattr(const char *path, char *list, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t llistxattr(const char *path, char *list, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int setxattr(const char *path, const char *name, const void *value, size_t size, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lsetxattr(const char *path, const char *name, const void *value, size_t size, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int removexattr(const char *path, const char *name) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lremovexattr(const char *path, const char *name) override
        { __builtin_trap() /* STUB: not implemented */; }
#elif defined(_WIN32)
        UNIMPLEMENTED(ssize_t getxattr(const char *path, const char *name, void *value, size_t size) override);
        UNIMPLEMENTED(ssize_t lgetxattr(const char *path, const char *name, void *value, size_t size) override);
        UNIMPLEMENTED(ssize_t listxattr(const char *path, char *list, size_t size) override);
        UNIMPLEMENTED(ssize_t llistxattr(const char *path, char *list, size_t size) override);
        UNIMPLEMENTED(int setxattr(const char *path, const char *name, const void *value, size_t size, int flags) override);
        UNIMPLEMENTED(int lsetxattr(const char *path, const char *name, const void *value, size_t size, int flags) override);
        UNIMPLEMENTED(int removexattr(const char *path, const char *name) override);
        UNIMPLEMENTED(int lremovexattr(const char *path, const char *name) override);
#endif
    };

    class IouringFileSystem : public LocalFileSystemAdaptor {
    public:
        explicit IouringFileSystem(int io_engine) : LocalFileSystemAdaptor(io_engine) { __builtin_trap() /* STUB: not implemented */; }

#if defined(__linux__) && defined(PHOTON_URING)
        IFile* open(const char* pathname, int flags) override { __builtin_trap() /* STUB: not implemented */; }

        IFile* open(const char* pathname, int flags, mode_t mode) override { __builtin_trap() /* STUB: not implemented */; }

        int mkdir(const char* pathname, mode_t mode) override { __builtin_trap() /* STUB: not implemented */; }
#endif
    };

    IFileSystem* new_localfs_adaptor(const char* root_path, int io_engine_type)
    { __builtin_trap() /* STUB: not implemented */; }

    IFile* new_localfile_adaptor(int fd, int io_engine_type)
    { __builtin_trap() /* STUB: not implemented */; }

    IFile* open_localfile_adaptor(const char* filename, int flags,
                                  mode_t mode, int io_engine_type)
    { __builtin_trap() /* STUB: not implemented */; }
}
}
