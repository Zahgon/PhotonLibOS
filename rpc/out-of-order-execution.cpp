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

#include "out-of-order-execution.h"
#include <unordered_map>
#include <photon/thread/thread.h>
#include <photon/common/utility.h>
#include <photon/common/alog.h>
using namespace std;

namespace photon {
namespace rpc {

    class OooEngine
    {
    public:
        unordered_map<uint64_t, OutOfOrderContext*> m_map;
        condition_variable m_cond_collected, m_wait;
        mutex m_mutex_w, m_mutex_r, m_mutex_map;
        uint64_t m_issuing = 0;
        uint64_t m_tag = 0;
        bool m_running = true;

        // rlock used as both reader lock and wait notifier.
        // add yield in lock will break the assuption that threads
        // not holding lock should kept in sleep.
        // so do not yield, just put into sleep when needed
        // make sure it able to wake by interrupts
        OooEngine(): m_mutex_r(0) { __builtin_trap() /* STUB: not implemented */; }

        ~OooEngine() { __builtin_trap() /* STUB: not implemented */; }
        int shutdown() { __builtin_trap() /* STUB: not implemented */; }
        int get_queue_count() { __builtin_trap() /* STUB: not implemented */; }
        int issue_operation(OutOfOrderContext& args) //firing issue
        { __builtin_trap() /* STUB: not implemented */; }

        static void wait_check(void* args) { __builtin_trap() /* STUB: not implemented */; };
        int wait_completion(OutOfOrderContext& args) //recieving work
        { __builtin_trap() /* STUB: not implemented */; }
        int issue_wait(OutOfOrderContext& args)
        { __builtin_trap() /* STUB: not implemented */; }
        void result_collected()
        { __builtin_trap() /* STUB: not implemented */; }
    };

    OutOfOrder_Execution_Engine* new_ooo_execution_engine()
    { __builtin_trap() /* STUB: not implemented */; }
    void delete_ooo_execution_engine(OutOfOrder_Execution_Engine* engine)
    { __builtin_trap() /* STUB: not implemented */; }
    int ooo_issue_operation(OutOfOrderContext& args)
    { __builtin_trap() /* STUB: not implemented */; }
    int ooo_wait_completion(OutOfOrderContext& args)
    { __builtin_trap() /* STUB: not implemented */; }
    int ooo_issue_wait(OutOfOrderContext& args)
    { __builtin_trap() /* STUB: not implemented */; }
    void ooo_result_collected(OutOfOrderContext& args)
    { __builtin_trap() /* STUB: not implemented */; }
    int ooo_get_queue_count(OutOfOrder_Execution_Engine* engine)
    { __builtin_trap() /* STUB: not implemented */; }
}
}
