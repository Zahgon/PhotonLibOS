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
#include <limits.h>
#include <ext2fs/ext2_fs.h>
#include <ext2fs/ext2fs.h>
#include <photon/photon.h>
#include <photon/fs/filesystem.h>
#include <photon/fs/localfs.h>
#include <photon/common/alog.h>
#include <photon/common/uuid4.h>
#include <string>
#include <fcntl.h>

constexpr char DEFAULT_UUID[] = "bdf7bb2e-c231-43ce-87c2-photonextdev";

int mkdir_lost_found(ext2_filsys fs) { __builtin_trap() /* STUB: not implemented */; }

int do_mkfs(io_manager manager, size_t size, char *uuid) { __builtin_trap() /* STUB: not implemented */; }

namespace photon {
namespace fs {

extern io_manager new_io_manager(photon::fs::IFile *file);

int make_extfs(photon::fs::IFile *file, char *uuid) { __builtin_trap() /* STUB: not implemented */; }

}
}
