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

#include "subfs.h"
#include <sys/stat.h>
#include <limits.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
//#include <linux/limits.h>
#include "filesystem.h"
#include "forwardfs.h"
#include "path.h"
#include <photon/common/iovector.h>
#include <photon/common/alog.h>

namespace photon {
namespace fs
{
    // Sub tree of a file system
    class SubFileSystem : public IFileSystem, public IFileSystemXAttr
    {
    public:
        IFileSystem* underlayfs = nullptr;
        IFileSystemXAttr* underlay_xattrfs = nullptr;
        char base_path[PATH_MAX];
        uint32_t base_path_len = 0;
        bool ownership = false;

        int init(IFileSystem* _underlayfs, const char* _base_path, bool _ownership)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ~SubFileSystem() override
        { __builtin_trap() /* STUB: not implemented */; }

        class PathCat
        {
        public:
            char buf[PATH_MAX];
            PathCat(const SubFileSystem* subfs, const char*& path)
            { __builtin_trap() /* STUB: not implemented */; }
        };

        virtual IFile* open(const char *path, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* open(const char *path, int flags, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* creat(const char *path, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int mkdir(const char *path, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int rmdir(const char *path) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int symlink(const char *oldname, const char *newname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t readlink(const char *path, char *buf, size_t bufsiz) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int link(const char *oldname, const char *newname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int rename(const char *oldname, const char *newname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int unlink(const char *path) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int chmod(const char *path, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int chown(const char *path, uid_t owner, gid_t group) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lchown(const char *path, uid_t owner, gid_t group) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual DIR* opendir(const char *path) override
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
        virtual int statfs(const char *path, struct statfs *buf) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int statvfs(const char *path, struct statvfs *buf) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int utime(const char *path, const struct utimbuf *file_times) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int utimes(const char *path, const struct timeval times[2]) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lutimes(const char *path, const struct timeval times[2]) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int mknod(const char *path, mode_t mode, dev_t dev) override
        { __builtin_trap() /* STUB: not implemented */; }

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
    };
    class SubFile : public ForwardFile_Ownership
    {
    public:
        off_t m_offset;
        size_t m_length;
        bool m_ownership;
        SubFile(IFile* file, off_t offset, size_t length, bool ownership) :
            ForwardFile_Ownership(file, ownership), m_offset(offset), m_length(length)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pread(void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwrite(const void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t preadv(const struct iovec *iov, int iovcnt, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwritev(const struct iovec *iov, int iovcnt, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
    };

    IFileSystem* new_subfs(IFileSystem* underlayfs, const char* base_path, bool ownership)
    { __builtin_trap() /* STUB: not implemented */; }

    IFile* new_subfile(IFile* underlay_file, off_t offset, size_t length, bool ownership)
    { __builtin_trap() /* STUB: not implemented */; }
}
}
