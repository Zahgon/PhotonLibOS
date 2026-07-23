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

#include "identity-pool.h"
#include "../thread/timer.h"
#include "alog.h"

void* IdentityPoolBase::get()
{ __builtin_trap() /* STUB: not implemented */; }

void IdentityPoolBase::put(void* obj)
{ __builtin_trap() /* STUB: not implemented */; }

uint64_t IdentityPoolBase::do_scale()
{ __builtin_trap() /* STUB: not implemented */; }

IdentityPoolBase::~IdentityPoolBase()
{ __builtin_trap() /* STUB: not implemented */; }

struct ScalePoolController;
static thread_local ScalePoolController* g_scale_pool_controller;
struct ScalePoolController {
    photon::Timer timer;
    intrusive_list<IdentityPoolBase> entries;
    ScalePoolController(uint64_t interval = 1000ULL * 1000)
        : timer(interval, {this, &ScalePoolController::scan_pool_scale}) { __builtin_trap() /* STUB: not implemented */; }

    ~ScalePoolController() { __builtin_trap() /* STUB: not implemented */; }
    photon::mutex mutex;

    uint64_t scan_pool_scale() { __builtin_trap() /* STUB: not implemented */; }

    int register_pool(IdentityPoolBase* entry) { __builtin_trap() /* STUB: not implemented */; }

    int unregister_pool(IdentityPoolBase* entry) { __builtin_trap() /* STUB: not implemented */; }
};

int IdentityPoolBase::enable_autoscale() { __builtin_trap() /* STUB: not implemented */; }

int IdentityPoolBase::disable_autoscale() { __builtin_trap() /* STUB: not implemented */; }
