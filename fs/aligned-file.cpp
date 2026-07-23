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

#include "aligned-file.h"

#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <photon/common/iovector.h>
#include "filesystem.h"
#include "forwardfs.h"
#include "range-split.h"
#include "range-split-vi.h"
#include <photon/common/utility.h>
#include <photon/common/alog.h>
#include <photon/common/io-alloc.h>

namespace photon {
namespace fs
{
    static constexpr size_t MAX_TMP_IOVEC_SIZE=32;

    class AlignedFileAdaptor : public ForwardFile_Ownership
    {
    public:
        uint32_t m_alignment;
        bool m_align_memory;
        IOAlloc m_allocator;

        AlignedFileAdaptor(IFile *underlay_file, uint32_t alignment, bool align_memory,
                           bool ownership, IOAlloc *allocator)
            : ForwardFile_Ownership(underlay_file, ownership)
        { __builtin_trap() /* STUB: not implemented */; }
        void* mem_alloc(uint64_t size)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pread(void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwrite(const void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t preadv(const struct iovec *iov, int iovcnt, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t preadv_mutable(struct iovec *iov, int iovcnt, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t preadv2(const struct iovec *iov, int iovcnt, off_t offset, int flags) override { __builtin_trap() /* STUB: not implemented */; }

        bool iov_align_check(const iovector_view& view) { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t preadv2_mutable(struct iovec *iov, int iovcnt, off_t offset, int flags) override { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwritev(const struct iovec *iov, int iovcnt, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwritev_mutable(struct iovec *iov, int iovcnt, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwritev2(const struct iovec *iov, int iovcnt, off_t offset, int flags) override { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwritev2_mutable(struct iovec *iov, int iovcnt, off_t offset, int flags) override { __builtin_trap() /* STUB: not implemented */; }
    };

    class AlignedFSAdaptor: public ForwardFS_Ownership
    {


    public:
        uint32_t m_alignment;
        bool m_align_memory;
        IOAlloc *m_allocator;
        AlignedFSAdaptor(IFileSystem* underlay_fs, uint32_t alignment, bool align_memory, bool ownership, IOAlloc* allocator):
            ForwardFS_Ownership(underlay_fs, ownership),
            m_alignment(alignment),
            m_align_memory(align_memory),
            m_allocator(allocator)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* open(const char* path, int flags, mode_t mode) override { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* open(const char* path, int flags) override { __builtin_trap() /* STUB: not implemented */; }
    };

    IFile* new_aligned_file_adaptor(IFile* file, uint32_t alignment, bool align_memory, bool ownership, IOAlloc* alloc)
    { __builtin_trap() /* STUB: not implemented */; }

    IFileSystem* new_aligned_fs_adaptor(IFileSystem* fs, uint32_t alignment, bool align_memory, bool ownership, IOAlloc* alloc)
    { __builtin_trap() /* STUB: not implemented */; }
}
}
