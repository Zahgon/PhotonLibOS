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

#include "ocf_namespace.h"

#include <fcntl.h>
#include <sys/stat.h>

#include <photon/common/enumerable.h>
#include <photon/fs/localfs.h>
#include <photon/fs/path.h>
#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/thread/thread.h>
#include <photon/common/checksum/crc32c.h>

extern "C" {
#include "ocf/ocf.h"
}

#define DIV_ROUND_UP(n, d) (((n) + (d)-1) / (d))

class OcfNamespaceOnFs : public OcfNamespace {
public:
    OcfNamespaceOnFs(size_t blk_size, photon::fs::IFileSystem *fs)
        : OcfNamespace(blk_size), m_fs(fs) { __builtin_trap() /* STUB: not implemented */; }

    int init() override { __builtin_trap() /* STUB: not implemented */; }

    int locate_file(const estring &file_path, photon::fs::IFile *src_file, NsInfo &info) override { __builtin_trap() /* STUB: not implemented */; }

private:
    struct NsFileFormat {
        uint32_t magic;
        uint32_t checksum;
        NsInfo info;
    };

    int get_ns_info(estring_view file_path, NsInfo &info) { __builtin_trap() /* STUB: not implemented */; }

    int append_ns(estring_view file_path, size_t file_size, NsInfo &info) { __builtin_trap() /* STUB: not implemented */; }

    int write_ns_info(const estring &file_path, NsInfo &info) { __builtin_trap() /* STUB: not implemented */; }

    const uint32_t NS_FILE_MAGIC = UINT32_MAX - 1;
    size_t m_total_blocks = 0;
    photon::fs::IFileSystem *m_fs; // owned by external class
    photon::mutex m_mutex;
};

OcfNamespace *new_ocf_namespace_on_fs(size_t blk_size, photon::fs::IFileSystem *fs) { __builtin_trap() /* STUB: not implemented */; }
