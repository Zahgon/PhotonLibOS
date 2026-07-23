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

#include <photon/thread/workerpool.h>
#include <photon/common/alog.h>

#include "std-compat.h"

static inline void throw_system_error(int err_num, const char* msg) { __builtin_trap() /* STUB: not implemented */; }

template<typename FMT, typename...Ts>
static inline void log_error(FMT fmt, Ts&& ...xs) { __builtin_trap() /* STUB: not implemented */; }

namespace photon_std {

static photon::WorkPool* g_work_pool = nullptr;

void __throw_system_error(int err_num, const char* msg) { __builtin_trap() /* STUB: not implemented */; }

void thread::do_migrate() { __builtin_trap() /* STUB: not implemented */; }

int work_pool_init(int vcpu_num, int event_engine, int io_engine) { __builtin_trap() /* STUB: not implemented */; }

int work_pool_fini() { __builtin_trap() /* STUB: not implemented */; }

namespace this_thread {

void migrate() { __builtin_trap() /* STUB: not implemented */; }

}

}