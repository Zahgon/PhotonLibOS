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

#include "virtual-file.h"
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/uio.h>
#ifndef __APPLE__
#include <sys/vfs.h>
#endif
#include <dirent.h>
#include <fcntl.h>
#include <memory>
#include <photon/common/utility.h>
#include <photon/common/iovector.h>
#include <photon/common/alog.h>

namespace photon {
namespace fs
{
    ssize_t VirtualFile::read(void *buf, size_t count)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t VirtualFile::readv(const struct iovec *iov, int iovcnt)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t VirtualFile::write(const void *buf, size_t count)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t VirtualFile::writev(const struct iovec *iov, int iovcnt)
    { __builtin_trap() /* STUB: not implemented */; }

    ssize_t VirtualFile::pread(void *buf, size_t count, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t VirtualFile::pwrite(const void *buf, size_t count, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t VirtualFile::preadv(const struct iovec *iov, int iovcnt, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t VirtualFile::pwritev(const struct iovec *iov, int iovcnt, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    off_t VirtualFile::lseek(off_t offset, int whence)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t VirtualFile::piov_nocopy(FuncPIO f, const struct iovec *iov, int iovcnt, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t VirtualFile::piov_copy(FuncPIO f, const struct iovec *iov, int iovcnt, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }

#ifdef __linux__
    #ifndef FALLOC_FL_KEEP_SIZE
    #define FALLOC_FL_KEEP_SIZE     0x01 /* default is extend size */
    #endif
    #ifndef FALLOC_FL_PUNCH_HOLE
    #define FALLOC_FL_PUNCH_HOLE	0x02 /* de-allocates range */
    #endif
    int IFile::trim(off_t offset, off_t len)
    { __builtin_trap() /* STUB: not implemented */; }

    #ifndef FALLOC_FL_ZERO_RANGE
    #define FALLOC_FL_ZERO_RANGE            0x10
    #endif
    int IFile::zero_range(off_t offset, off_t len)
    { __builtin_trap() /* STUB: not implemented */; }
#endif //__linux__
}
}
