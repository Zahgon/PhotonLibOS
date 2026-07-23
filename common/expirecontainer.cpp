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

#include "expirecontainer.h"

#include <photon/thread/thread.h>

ExpireContainerBase::ExpireContainerBase(uint64_t lifespan,
                                         uint64_t timer_cycle,
                                         uint64_t num_limit)
    : _lifespan(lifespan),
      _num_limit(num_limit),
      _timer(std::max(static_cast<uint64_t>(1000), timer_cycle),
             {this, &ExpireContainerBase::expire}, true, 8ULL * 1024 * 1024) { __builtin_trap() /* STUB: not implemented */; }

auto ExpireContainerBase::insert(Item* item) -> std::pair<iterator, bool> { __builtin_trap() /* STUB: not implemented */; }

auto ExpireContainerBase::__find_prelock(const Item& key_item) -> iterator { __builtin_trap() /* STUB: not implemented */; }

auto ExpireContainerBase::find(const Item& key_item) -> iterator { __builtin_trap() /* STUB: not implemented */; }

void ExpireContainerBase::clear() { __builtin_trap() /* STUB: not implemented */; }

uint64_t ExpireContainerBase::expire() { __builtin_trap() /* STUB: not implemented */; }

bool ExpireContainerBase::keep_alive(const Item& x, bool insert_if_not_exists) { __builtin_trap() /* STUB: not implemented */; }

auto ObjectCacheBase::ref_acquire(const Item& key_item,
                                  Delegate<void, void*> ctor,
                                  uint64_t failure_cooldown) -> Item* { __builtin_trap() /* STUB: not implemented */; }

void* ObjectCacheBase::ref_release(ItemPtr item, bool recycle, bool destroy) { __builtin_trap() /* STUB: not implemented */; }

// the argument `key` plays the roles of (type-erased) key
void* ObjectCacheBase::release(const Item& key_item, bool recycle,
                               bool destroy) { __builtin_trap() /* STUB: not implemented */; }
