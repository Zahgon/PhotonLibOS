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

#include "thread-pool.h"
#include "thread-key.h"
#include "../common/alog.h"

namespace photon
{
    static bool __bypass_threadpool = false;

    bool __should_bypass_threadpool() { __builtin_trap() /* STUB: not implemented */; }

    void set_bypass_threadpool(bool flag) { __builtin_trap() /* STUB: not implemented */; }

    TPControl* ThreadPoolBase::thread_create_ex(thread_entry start, void* arg, bool joinable)
    { __builtin_trap() /* STUB: not implemented */; }
    bool ThreadPoolBase::wait_for_work(TPControl &ctrl)
    { __builtin_trap() /* STUB: not implemented */; }
    bool ThreadPoolBase::after_work_done(TPControl &ctrl)
    { __builtin_trap() /* STUB: not implemented */; }
    void* ThreadPoolBase::stub(void* arg)
    { __builtin_trap() /* STUB: not implemented */; }
    bool ThreadPoolBase::do_thread_join(TPControl* pCtrl)
    { __builtin_trap() /* STUB: not implemented */; }
    void ThreadPoolBase::join(TPControl* pCtrl)
    { __builtin_trap() /* STUB: not implemented */; }
    int ThreadPoolBase::ctor(ThreadPoolBase* pool, TPControl** out)
    { __builtin_trap() /* STUB: not implemented */; }
    int ThreadPoolBase::dtor(ThreadPoolBase* tpb, TPControl* pCtrl)
    { __builtin_trap() /* STUB: not implemented */; }
}
