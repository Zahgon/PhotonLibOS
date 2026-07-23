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
#include <ext2fs/ext2_fs.h>
#include <ext2fs/ext2fs.h>
#include <photon/common/alog.h>

extern "C" {
extern errcode_t resize_fs(ext2_filsys fs, blk64_t *new_size, int flags,
                           errcode_t (*progress)(void*, int, unsigned long, unsigned long));
}

namespace photon {
namespace fs {

extern io_manager new_io_manager(photon::fs::IFile *file);

int resize_extfs(photon::fs::IFile *file, uint64_t new_size, int flags) { __builtin_trap() /* STUB: not implemented */; }

}
}
