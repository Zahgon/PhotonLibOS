/*
Copyright 2023 The Photon Authors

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
#include "extfs.h"
#include <ext2fs/ext2fs.h>
#include <utime.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <string>
#include <sstream>
#include <sys/types.h>
#include <unistd.h>
#include <algorithm>
#include <vector>
#include <sys/sysmacros.h>
#include <sys/statvfs.h>
#include <sys/vfs.h>
#include <photon/photon.h>
#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/estring.h>
#include <photon/common/expirecontainer.h>
#include <photon/fs/filesystem.h>
#include <photon/fs/localfs.h>
#include <photon/fs/virtual-file.h>
#include <photon/fs/fiemap.h>
#include "extfs_utils.i"
#include "buffer_file.h"

// add for debug
static uint64_t total_read_cnt = 0;
static uint64_t total_write_cnt = 0;

static ext2_filsys do_ext2fs_open(io_manager extfs_manager) { __builtin_trap() /* STUB: not implemented */; }

static ext2_file_t do_ext2fs_open_file(ext2_filsys fs, const char *path, unsigned int flags, unsigned int mode) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_file_close(ext2_file_t file) { __builtin_trap() /* STUB: not implemented */; }

static ssize_t do_ext2fs_read(
    ext2_file_t file,
    int flags,
    char *buffer,
    size_t count,  // requested count
    off_t offset  // offset in file, -1 for current offset
) { __builtin_trap() /* STUB: not implemented */; }

static ssize_t do_ext2fs_write(
    ext2_file_t file,
    int flags,
    const char *buffer,
    size_t count,  // requested count
    off_t offset  // offset in file, -1 for current offset
) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_chmod(ext2_filsys fs, ext2_ino_t ino, int mode) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_chmod(ext2_filsys fs, const char *path, int mode) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_chown(ext2_filsys fs, ext2_ino_t ino, int uid, int gid) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_chown(ext2_filsys fs, const char *path, int uid, int gid, int follow) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_utimes(ext2_filsys fs, ext2_ino_t ino, const struct timeval tv[2]) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_utimes(ext2_filsys fs, const char *path, const struct timeval tv[2], int follow) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_unlink(ext2_filsys fs, const char *path) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_mkdir(ext2_filsys fs, const char *path, int mode) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_rmdir(ext2_filsys fs, const char *path) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_rename(ext2_filsys fs, const char *from, const char *to) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_link(ext2_filsys fs, const char *src, const char *dest) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_symlink(ext2_filsys fs, const char *src, const char *dest) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_mknod(ext2_filsys fs, const char *path, unsigned int st_mode, unsigned int st_rdev) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_stat(ext2_filsys fs, ext2_ino_t ino, struct stat *statbuf) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_stat(ext2_filsys fs, const char *path, struct stat *statbuf, int follow) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_readdir(ext2_filsys fs, const char *path, std::vector<::dirent> *dirs) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_truncate(ext2_filsys fs, const char *path, off_t length) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_ftruncate(ext2_file_t file, int flags, off_t length) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_access(ext2_filsys fs, const char *path, int mode) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_statvfs(ext2_filsys fs, const char *path, struct statvfs *buf) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_statfs(ext2_filsys fs, const char *path, struct statfs *buf) { __builtin_trap() /* STUB: not implemented */; }

static ssize_t do_ext2fs_readlink(ext2_filsys fs, const char *path, char *buf, size_t bufsize) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_fallocate(ext2_filsys fs, ext2_ino_t ino, off_t offset, off_t len) { __builtin_trap() /* STUB: not implemented */; }

static int ino_iter_extents(ext2_filsys fs, ext2_ino_t ino,
                            ext2_extent_handle_t extents,
                            std::vector<std::pair<off_t, size_t>> &blocks) { __builtin_trap() /* STUB: not implemented */; }

// TODO make ino_iter_blocks() compatible with ext2/3
static int ino_iter_blocks(ext2_filsys fs, ext2_ino_t ino,
                           std::vector<std::pair<off_t, size_t>> &blocks) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_fiemap(ext2_filsys fs, ext2_ino_t ino, struct photon::fs::fiemap* map) { __builtin_trap() /* STUB: not implemented */; }

static ssize_t do_ext2fs_getxattr(ext2_filsys fs, ext2_ino_t ino, const char *name, void *value,
                                  size_t size) { __builtin_trap() /* STUB: not implemented */; }

static ssize_t do_ext2fs_getxattr(ext2_filsys fs, const char *path, const char *name,
                                  void *value, size_t size, int follow) { __builtin_trap() /* STUB: not implemented */; }

static int count_buffer_space(char *name, char *value EXT2FS_ATTR((unused)),
                              size_t value_len EXT2FS_ATTR((unused)), void *data) { __builtin_trap() /* STUB: not implemented */; }

static int copy_names(char *name, char *value EXT2FS_ATTR((unused)),
                      size_t value_len EXT2FS_ATTR((unused)), void *data) { __builtin_trap() /* STUB: not implemented */; }

static ssize_t do_ext2fs_listxattr(ext2_filsys fs, ext2_ino_t ino, char *list, size_t size) { __builtin_trap() /* STUB: not implemented */; }

static ssize_t do_ext2fs_listxattr(ext2_filsys fs, const char *path, char *list, size_t size, int follow) { __builtin_trap() /* STUB: not implemented */; }

static bool check_namespace(const char *name) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_setxattr(ext2_filsys fs, ext2_ino_t ino, const char *name,
                              const void *value, size_t size, int flags) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_setxattr(ext2_filsys fs, const char *path, const char *name,
                              const void *value, size_t size, int flags, int follow) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_removexattr(ext2_filsys fs, ext2_ino_t ino, const char *name) { __builtin_trap() /* STUB: not implemented */; }

static int do_ext2fs_removexattr(ext2_filsys fs, const char *path, const char *name, int follow) { __builtin_trap() /* STUB: not implemented */; }

#define DO_EXT2FS(func) \
    auto ret = func;    \
    if (ret < 0) {      \
        errno = -ret;   \
        return -1;      \
    }                   \
    return ret;

namespace photon {
namespace fs {

extern io_manager new_io_manager(photon::fs::IFile *file);

class ExtFileSystem;
class ExtFile : public photon::fs::VirtualFile, public photon::fs::IFileXAttr {
public:
    ExtFile(ext2_file_t _file, int _flags, ExtFileSystem *_fs) :
        file(_file), flags(_flags), m_fs(_fs) { __builtin_trap() /* STUB: not implemented */; }

    ~ExtFile() { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t pread(void *buf, size_t count, off_t offset) override {
        DO_EXT2FS(do_ext2fs_read(file, flags, (char *)buf, count, offset))
    }
    virtual ssize_t pwrite(const void *buf, size_t count, off_t offset) override {
        DO_EXT2FS(do_ext2fs_write(file, flags, (const char *)buf, count, offset))
    }
    virtual int fchmod(mode_t mode) override {
        DO_EXT2FS(do_ext2fs_chmod(fs, ino, mode))
    }
    virtual int fchown(uid_t owner, gid_t group) override {
        DO_EXT2FS(do_ext2fs_chown(fs, ino, owner, group))
    }
    virtual int futimes(const struct timeval tv[2]) {
        DO_EXT2FS(do_ext2fs_utimes(fs, ino, tv))
    }
    virtual int fstat(struct stat *buf) override {
        DO_EXT2FS(do_ext2fs_stat(fs, ino, buf))
    }
    virtual int close() override {
        DO_EXT2FS(do_ext2fs_file_close(file))
    }
    virtual int fsync() override { __builtin_trap() /* STUB: not implemented */; }
    virtual int fdatasync() override { __builtin_trap() /* STUB: not implemented */; }
    virtual int ftruncate(off_t length) override {
        DO_EXT2FS(do_ext2fs_ftruncate(file, flags, length))
    }
    // mode is not used
    virtual int fallocate(int mode, off_t o_offset, off_t len) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int fiemap(struct photon::fs::fiemap* map) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t fgetxattr(const char *name, void *value, size_t size) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t flistxattr(char *list, size_t size) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int fsetxattr(const char *name, const void *value, size_t size, int flags) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int fremovexattr(const char *name) override { __builtin_trap() /* STUB: not implemented */; }

    virtual photon::fs::IFileSystem *filesystem() override;

    int flush_buffer();

private:
    ext2_file_t file;
    ext2_filsys fs;
    ext2_ino_t ino;
    int flags;
    ExtFileSystem *m_fs;
};

class ExtDIR : public photon::fs::DIR {
public:
    std::vector<::dirent> m_dirs;
    ::dirent *direntp = nullptr;
    int64_t loc;
    ExtDIR(std::vector<::dirent> &dirs) : loc(0) { __builtin_trap() /* STUB: not implemented */; }
    virtual ~ExtDIR() override { __builtin_trap() /* STUB: not implemented */; }
    virtual int closedir() override { __builtin_trap() /* STUB: not implemented */; }
    virtual dirent *get() override { __builtin_trap() /* STUB: not implemented */; }
    virtual int next() override { __builtin_trap() /* STUB: not implemented */; }
    virtual void rewinddir() override { __builtin_trap() /* STUB: not implemented */; }
    virtual void seekdir(long long loc) override { __builtin_trap() /* STUB: not implemented */; }
    virtual long long telldir() override { __builtin_trap() /* STUB: not implemented */; }
};

static const uint64_t kMinimalInoLife = 1ULL * 1000 * 1000; // ino lives at least 1s
class ExtFileSystem : public photon::fs::IFileSystem, public photon::fs::IFileSystemXAttr {
public:
    ext2_filsys fs;
    io_manager extfs_io_manager;
    ExtFileSystem(photon::fs::IFile *_image_file, bool buffer = true) : ino_cache(kMinimalInoLife), base_file(_image_file) { __builtin_trap() /* STUB: not implemented */; }
    ~ExtFileSystem() { __builtin_trap() /* STUB: not implemented */; }
    photon::fs::IFile *open(const char *path, int flags, mode_t mode) override { __builtin_trap() /* STUB: not implemented */; }
    photon::fs::IFile *open(const char *path, int flags) override { __builtin_trap() /* STUB: not implemented */; }
    photon::fs::IFile *creat(const char *path, mode_t mode) override { __builtin_trap() /* STUB: not implemented */; }
    int mkdir(const char *path, mode_t mode) override {
        DO_EXT2FS(do_ext2fs_mkdir(fs, path, mode))
    }
    int rmdir(const char *path) override {
        DO_EXT2FS(do_ext2fs_rmdir(fs, path))
    }
    int symlink(const char *oldname, const char *newname) override {
        DO_EXT2FS(do_ext2fs_symlink(fs, oldname, newname))
    }
    int link(const char *oldname, const char *newname) override {
        DO_EXT2FS(do_ext2fs_link(fs, oldname, newname))
    }
    int rename(const char *oldname, const char *newname) override {
        DO_EXT2FS(do_ext2fs_rename(fs, oldname, newname))
    }
    int unlink(const char *path) override {
        DO_EXT2FS(do_ext2fs_unlink(fs, path))
    }
    int mknod(const char *path, mode_t mode, dev_t dev) override {
        DO_EXT2FS(do_ext2fs_mknod(fs, path, mode, dev))
    }
    int utime(const char *path, const struct utimbuf *file_times) override { __builtin_trap() /* STUB: not implemented */; }
    int utimes(const char *path, const struct timeval tv[2]) override { __builtin_trap() /* STUB: not implemented */; }
    int lutimes(const char *path, const struct timeval tv[2]) override { __builtin_trap() /* STUB: not implemented */; }
    int chown(const char *path, uid_t owner, gid_t group) override {
        DO_EXT2FS(do_ext2fs_chown(fs, path, owner, group, 1))
    }
    int lchown(const char *path, uid_t owner, gid_t group) override {
        DO_EXT2FS(do_ext2fs_chown(fs, path, owner, group, 0))
    }
    int chmod(const char *path, mode_t mode) override {
        DO_EXT2FS(do_ext2fs_chmod(fs, path, mode))
    }
    int stat(const char *path, struct stat *buf) override {
        DO_EXT2FS(do_ext2fs_stat(fs, path, buf, 1))
    }
    int lstat(const char *path, struct stat *buf) override {
        DO_EXT2FS(do_ext2fs_stat(fs, path, buf, 0))
    }
    ssize_t readlink(const char *path, char *buf, size_t bufsize) override {
        DO_EXT2FS(do_ext2fs_readlink(fs, path, buf, bufsize))
    }
    int statfs(const char *path, struct statfs *buf) override {
        DO_EXT2FS(do_ext2fs_statfs(fs, path, buf))
    }
    int statvfs(const char *path, struct statvfs *buf) override {
        DO_EXT2FS(do_ext2fs_statvfs(fs, path, buf))
    }
    int access(const char *path, int mode) override {
        DO_EXT2FS(do_ext2fs_access(fs, path, mode))
    }
    int truncate(const char *path, off_t length) override {
        DO_EXT2FS(do_ext2fs_truncate(fs, path, length))
    }
    int syncfs() override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t getxattr(const char *path, const char *name, void *value, size_t size) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t lgetxattr(const char *path, const char *name, void *value, size_t size) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t listxattr(const char *path, char *list, size_t size) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t llistxattr(const char *path, char *list, size_t size) override { __builtin_trap() /* STUB: not implemented */; }
    int setxattr(const char *path, const char *name, const void *value, size_t size, int flags) override { __builtin_trap() /* STUB: not implemented */; }
    int lsetxattr(const char *path, const char *name, const void *value, size_t size, int flags) override { __builtin_trap() /* STUB: not implemented */; }
    int removexattr(const char *path, const char *name) override { __builtin_trap() /* STUB: not implemented */; }
    int lremovexattr(const char *path, const char *name) override { __builtin_trap() /* STUB: not implemented */; }

    photon::fs::DIR *opendir(const char *path) override { __builtin_trap() /* STUB: not implemented */; }

    IFileSystem *filesystem() { __builtin_trap() /* STUB: not implemented */; }

    ext2_ino_t get_inode(const char *str, int follow, bool release) { __builtin_trap() /* STUB: not implemented */; }
    int flush_buffer() { __builtin_trap() /* STUB: not implemented */; }

    Object* get_underlay_object(int i = 0) override { __builtin_trap() /* STUB: not implemented */; }

private:
    ObjectCache<estring, ext2_ino_t *> ino_cache;
    photon::fs::IFile *buffer_file = nullptr;
    photon::fs::IFile *base_file = nullptr;

    static photon::mutex mutex; // lock from init io_manager to ext2fs_open
};
// Initialize the static member.
photon::mutex ExtFileSystem::mutex;

photon::fs::IFileSystem *ExtFile::filesystem() { __builtin_trap() /* STUB: not implemented */; }
int ExtFile::flush_buffer() { __builtin_trap() /* STUB: not implemented */; }


photon::fs::IFileSystem *new_extfs(photon::fs::IFile *file, bool buffer) { __builtin_trap() /* STUB: not implemented */; }

}
}

static ext2_ino_t string_to_inode(ext2_filsys fs, const char *str, int follow, bool release) { __builtin_trap() /* STUB: not implemented */; }
