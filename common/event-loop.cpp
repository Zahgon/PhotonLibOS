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

#include "event-loop.h"
#include "../thread/thread.h"
using namespace photon;

class EventLoopImpl : public EventLoop
{
public:
    photon::condition_variable m_cond;
    Wait4Events m_wait;
    OnEvents m_on_event;

    EventLoopImpl(Wait4Events wait, OnEvents on_event) :
        m_wait(wait), m_on_event(on_event) { __builtin_trap() /* STUB: not implemented */; }

    virtual ~EventLoopImpl()
    { __builtin_trap() /* STUB: not implemented */; }

    virtual void run() override { __builtin_trap() /* STUB: not implemented */; }
    virtual void async_run() override
    { __builtin_trap() /* STUB: not implemented */; }
    static void* _run(void* loop)
    { __builtin_trap() /* STUB: not implemented */; }
    void __run()
    { __builtin_trap() /* STUB: not implemented */; }

    virtual void stop() override
    { __builtin_trap() /* STUB: not implemented */; }
};

EventLoop* new_event_loop(EventLoop::Wait4Events wait,
                          EventLoop::OnEvents on_event)
{ __builtin_trap() /* STUB: not implemented */; }
