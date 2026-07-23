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

#include "xfile.h"
#include <assert.h>
#include <vector>
#include <new>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "virtual-file.h"
#include "range-split.h"
#include "range-split-vi.h"
#include <photon/common/utility.h>
#include <photon/common/alog.h>

using namespace std;

namespace photon {
namespace fs
{
    class XFile : public VirtualFile
    {
    public:
        vector<IFile*> m_files;
        uint64_t m_size = 0;
        bool m_ownership;
        int init(IFile** files, uint64_t n, bool ownership)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int close() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pio(const ALogStringL& piof_name, FuncPIO piof,
                            void *buf, size_t count, off_t offset) = 0;
        virtual ssize_t pread(void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwrite(const void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fsync() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fdatasync() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fstat(struct stat *buf) override
        { __builtin_trap() /* STUB: not implemented */; }
        UNIMPLEMENTED_POINTER(IFileSystem* filesystem() override);
        UNIMPLEMENTED(int fchmod(mode_t mode) override);
        UNIMPLEMENTED(int fchown(uid_t owner, gid_t group) override);
        UNIMPLEMENTED(int ftruncate(off_t length) override);
    };

    template<typename RangeSplit>
    class FixedSizeLinearFile : public XFile
    {
    public:
        uint64_t m_unit_size;
        int init(uint64_t unit_size, IFile** files, uint64_t n, bool ownership)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pio(const ALogStringL& piof_name, FuncPIO piof,
                            void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
    };

    class VariableSizeLinearFile : public XFile
    {
    public:
        vector<uint64_t> m_key_points;
        int init(IFile** files, uint64_t n, bool ownership)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pio(const ALogStringL& piof_name, FuncPIO piof,
                            void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
    };

    class StripeFile : public XFile
    {
    public:
        uint64_t m_stripe_size;
        int init(uint64_t stripe_size, IFile** files, uint64_t n, bool ownership)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pio(const ALogStringL& piof_name, FuncPIO piof,
                            void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
    };

    template<typename F, typename...Ts>
    static inline IFile* new_file(Ts...xs)
    { __builtin_trap() /* STUB: not implemented */; }

    IFile* new_fixed_size_linear_file(uint64_t unit_size, IFile** files, uint64_t n, bool ownership)
    { __builtin_trap() /* STUB: not implemented */; }

    IFile* new_linear_file(IFile** files, uint64_t n, bool ownership)
    { __builtin_trap() /* STUB: not implemented */; }

    IFile* new_stripe_file(uint64_t stripe_size, IFile** files, uint64_t n, bool ownership)
    { __builtin_trap() /* STUB: not implemented */; }
}
}
