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
// #include "fuse_adaptor.h"

#ifndef FUSE_USE_VERSION
#define FUSE_USE_VERSION 317
#endif

#if FUSE_USE_VERSION >= 30
#include <fuse3/fuse.h>
#include <fuse3/fuse_lowlevel.h>
#else
#include <fuse.h>
#include <fuse/fuse_lowlevel.h>
#endif

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#ifdef HAVE_SETXATTR
#undef HAVE_SETXATTR
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <dirent.h>
#include <errno.h>
#include <sys/time.h>
#ifdef HAVE_SETXATTR
#include <sys/xattr.h>
#endif
#include <sys/file.h> /* flock(2) */

#include <photon/common/alog.h>
#include <photon/fs/filesystem.h>
#include <photon/common/perf_counter.h>

REGISTER_PERF(xmp_getattr, TOTAL)
REGISTER_PERF(xmp_open, TOTAL)
REGISTER_PERF(xmp_read, TOTAL)
REGISTER_PERF(xmp_write, TOTAL)
REGISTER_PERF(xmp_statfs, TOTAL)
REGISTER_PERF(xmp_flush, TOTAL)
REGISTER_PERF(xmp_release, TOTAL)
REGISTER_PERF(xmp_fsync, TOTAL)
REGISTER_PERF(xmp_opendir, TOTAL)
REGISTER_PERF(xmp_readdir, TOTAL)
REGISTER_PERF(xmp_releasedir, TOTAL)
REGISTER_PERF(xmp_init, TOTAL)
REGISTER_PERF(xmp_destroy, TOTAL)
REGISTER_PERF(xmp_access, TOTAL)
REGISTER_PERF(xmp_create, TOTAL)

namespace photon {
namespace fs {

static IFileSystem* fs = nullptr;

#define CHECK_FS() if (!fs) return -EFAULT;

#if FUSE_USE_VERSION >= FUSE_MAKE_VERSION(3, 0)
static void* xmp_init(struct fuse_conn_info *conn, struct fuse_config *cfg)
{ __builtin_trap() /* STUB: not implemented */; }
#else
static void* xmp_init(struct fuse_conn_info *conn)
{ __builtin_trap() /* STUB: not implemented */; }
#endif

static void xmp_destroy(void *handle)
{
    REPORT_PERF(xmp_destroy, 1)
}

#if FUSE_USE_VERSION >= FUSE_MAKE_VERSION(3, 0)
static int xmp_getattr(const char *path, struct stat *stbuf, struct fuse_file_info *fi)
#else
static int xmp_getattr(const char *path, struct stat *stbuf)
#endif
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_access(const char *path, int mask)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_readlink(const char *path, char *buf, size_t size)
{ __builtin_trap() /* STUB: not implemented */; }

//struct xmp_dirp {
//    DIR *dp;
//    struct dirent *entry;
//    off_t offset;
//};

static int xmp_opendir(const char *path, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }

static inline fs::DIR* get_dirp(struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }

static inline fs::IFile* get_file(struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }

#if FUSE_USE_VERSION >= FUSE_MAKE_VERSION(3, 0)
static int xmp_readdir(const char *path, void *buf, fuse_fill_dir_t filler,
                       off_t offset, struct fuse_file_info *fi, enum fuse_readdir_flags)
#else
static int xmp_readdir(const char *path, void *buf, fuse_fill_dir_t filler,
                       off_t offset, struct fuse_file_info *fi)
#endif
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_releasedir(const char *path, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_fsyncdir(const char *path, int flag, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_mkdir(const char *path, mode_t mode)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_unlink(const char *path)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_rmdir(const char *path)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_symlink(const char *from, const char *to)
{ __builtin_trap() /* STUB: not implemented */; }

#if FUSE_USE_VERSION >= FUSE_MAKE_VERSION(3, 0)
static int xmp_rename(const char *from, const char *to, unsigned int flags)
#else
static int xmp_rename(const char *from, const char *to)
#endif
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_link(const char *from, const char *to)
{ __builtin_trap() /* STUB: not implemented */; }

#if FUSE_USE_VERSION >= FUSE_MAKE_VERSION(3, 0)
static int xmp_chmod(const char *path, mode_t mode, struct fuse_file_info *fi)
#else
static int xmp_chmod(const char *path, mode_t mode)
#endif
{ __builtin_trap() /* STUB: not implemented */; }

#if FUSE_USE_VERSION >= FUSE_MAKE_VERSION(3, 0)
static int xmp_chown(const char *path, uid_t uid, gid_t gid, struct fuse_file_info *fi)
#else
static int xmp_chown(const char *path, uid_t uid, gid_t gid)
#endif
{ __builtin_trap() /* STUB: not implemented */; }

#if FUSE_USE_VERSION >= FUSE_MAKE_VERSION(3, 0)
static int xmp_truncate(const char *path, off_t size, struct fuse_file_info *fi)
#else
static int xmp_truncate(const char *path, off_t size)
#endif
{ __builtin_trap() /* STUB: not implemented */; }

#if FUSE_USE_VERSION >= FUSE_MAKE_VERSION(3, 0)
static int xmp_utimens(const char *path, const struct timespec ts[2], struct fuse_file_info *fi)
#else
static int xmp_utimens(const char *path, const struct timespec ts[2])
#endif
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_create(const char *path, mode_t mode, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_open(const char *path, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_read(const char *path, char *buf, size_t size, off_t offset,
                    struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }

#if 0
static int xmp_read_buf(const char *path, struct fuse_bufvec **bufp,
                        size_t size, off_t offset, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }
#endif

static int xmp_write(const char *path, const char *buf, size_t size,
                     off_t offset, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }
/*
static int xmp_write_buf(const char *path, struct fuse_bufvec *buf,
                         off_t offset, struct fuse_file_info *fi)
{
#if 0
    struct fuse_bufvec dst = FUSE_BUFVEC_INIT(fuse_buf_size(buf));

    (void) path;

    dst.buf[0].flags = (enum fuse_buf_flags)(FUSE_BUF_IS_FD | FUSE_BUF_FD_SEEK);
    dst.buf[0].fd = fi->fh;
    dst.buf[0].pos = offset;

    return fuse_buf_copy(&dst, buf, FUSE_BUF_SPLICE_NONBLOCK);
#else
    return 0;
#endif
}
*/

static int xmp_statfs(const char *path, struct statvfs *stbuf)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_flush(const char *path, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_release(const char *path, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_fsync(const char *path, int isdatasync,
                     struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_fallocate(const char *path, int mode,
                         off_t offset, off_t length, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }


static int xmp_setxattr(const char *path, const char *name, const char *value,
                        size_t size, int flags)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_getxattr(const char *path, const char *name, char *value,
                        size_t size)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_listxattr(const char *path, char *list, size_t size)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_removexattr(const char *path, const char *name)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_flock(const char *path, struct fuse_file_info *fi, int op)
{ __builtin_trap() /* STUB: not implemented */; }

#if FUSE_USE_VERSION < FUSE_MAKE_VERSION(3, 0)
static int xmp_getdir(const char* path, fuse_dirh_t dir, fuse_dirfil_t dirf)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_utime(const char* path, struct utimbuf* tb)
{ __builtin_trap() /* STUB: not implemented */; }
#endif

static int xmp_mknod(const char* path,  mode_t mode, dev_t dev)
{ __builtin_trap() /* STUB: not implemented */; }

#if 0
static int xmp_ftruncate(const char *path, off_t size, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }
static int xmp_fgetattr(const char *path, struct stat *buf, struct fuse_file_info *fi)
{ __builtin_trap() /* STUB: not implemented */; }
#endif

static int xmp_lock(const char *path, struct fuse_file_info *fi, int cmd, struct flock *lock)
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_bmap(const char *path, size_t blocksize, uint64_t *idx)
{ __builtin_trap() /* STUB: not implemented */; }

#if FUSE_USE_VERSION < FUSE_MAKE_VERSION(3, 5)
static int xmp_ioctl(const char *path, int cmd, void *arg,
                      struct fuse_file_info *fi, unsigned int flags, void *data)
#else
static int xmp_ioctl(const char *path, unsigned int cmd, void *arg,
                      struct fuse_file_info *fi, unsigned int flags, void *data)
#endif
{ __builtin_trap() /* STUB: not implemented */; }

static int xmp_poll(const char *path, struct fuse_file_info *fi,
                     struct fuse_pollhandle *ph, unsigned *reventsp)
{ __builtin_trap() /* STUB: not implemented */; }

static struct fuse_operations xmp_oper = {
    .getattr     = xmp_getattr,
    .readlink    = xmp_readlink,
#if FUSE_USE_VERSION < FUSE_MAKE_VERSION(3, 0)
    .getdir      = xmp_getdir,
#endif
    .mknod       = xmp_mknod,
    .mkdir       = xmp_mkdir,
    .unlink      = xmp_unlink,
    .rmdir       = xmp_rmdir,
    .symlink     = xmp_symlink,
    .rename      = xmp_rename,
    .link        = xmp_link,
    .chmod       = xmp_chmod,
    .chown       = xmp_chown,
    .truncate    = xmp_truncate,
#if FUSE_USE_VERSION < FUSE_MAKE_VERSION(3, 0)
    .utime       = xmp_utime,
#endif
    .open        = xmp_open,
    .read        = xmp_read,
    .write       = xmp_write,
    .statfs      = xmp_statfs,
    .flush       = xmp_flush,
    .release     = xmp_release,
    .fsync       = xmp_fsync,
    .setxattr    = xmp_setxattr,
    .getxattr    = xmp_getxattr,
    .listxattr   = xmp_listxattr,
    .removexattr = xmp_removexattr,
    .opendir     = xmp_opendir,
    .readdir     = xmp_readdir,
    .releasedir  = xmp_releasedir,
    .fsyncdir    = xmp_fsyncdir,
    .init        = xmp_init,
    .destroy     = xmp_destroy,
    .access      = xmp_access,
    .create      = xmp_create,
#if FUSE_USE_VERSION < FUSE_MAKE_VERSION(3, 0)
    .ftruncate   = nullptr,  /* The fgetattr and ftruncate handlers have become obsolete and have been removed */
    .fgetattr    = nullptr,  /* The fgetattr and ftruncate handlers have become obsolete and have been removed */
#endif
    .lock        = xmp_lock,
    .utimens     = xmp_utimens,
    .bmap        = xmp_bmap,
#if FUSE_USE_VERSION < FUSE_MAKE_VERSION(3, 0)
    flag_nullpath_ok:1,
    flag_nopath:1,
    flag_utime_omit_ok:1,
    flag_reserved:29,
#endif
    .ioctl       = xmp_ioctl,
    .poll        = xmp_poll,
    .write_buf   = nullptr, //xmp_write_buf,
    .read_buf    = nullptr, //xmp_read_buf,
    .flock       = xmp_flock,
    .fallocate   = xmp_fallocate,
};

fuse_operations *get_fuse_xmp_oper() { return &xmp_oper; }

void set_fuse_fs(fs::IFileSystem *fs_) { fs = fs_; }

}  // namespace fs
}  // namespace photon
