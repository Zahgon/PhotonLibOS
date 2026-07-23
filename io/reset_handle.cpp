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

#include "reset_handle.h"
#include <photon/common/alog.h>
#include <photon/thread/std-compat.h>
#include <pthread.h>

namespace photon {

static thread_local ResetHandle *list = nullptr;

ResetHandle::ResetHandle() { __builtin_trap() /* STUB: not implemented */; }

ResetHandle::~ResetHandle() { __builtin_trap() /* STUB: not implemented */; }

void reset_all_handle() { __builtin_trap() /* STUB: not implemented */; }

} // namespace photon
