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

#include "headers.h"
#include <algorithm>
#include <photon/common/utility.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/iovector.h>
#include "url.h"
#include "parser.h"

using namespace std;

namespace photon {
namespace net {
namespace http {

class HeaderAssistant {
public:
    const HeadersBase* _h;
    HeaderAssistant(const HeadersBase* h) : _h(h) { __builtin_trap() /* STUB: not implemented */; }

    bool equal_to(rstring_view16 _k, std::string_view key) const { __builtin_trap() /* STUB: not implemented */; }
    bool less(rstring_view16 _k1, rstring_view16 _k2) const { __builtin_trap() /* STUB: not implemented */; }
    bool less(rstring_view16 _k, std::string_view key) const { __builtin_trap() /* STUB: not implemented */; }
    bool less(std::string_view key, rstring_view16 _k) const { __builtin_trap() /* STUB: not implemented */; }

    bool operator()(HeadersBase::KV a, std::string_view b) const { __builtin_trap() /* STUB: not implemented */; }
    bool operator()(std::string_view a, HeadersBase::KV b) const { __builtin_trap() /* STUB: not implemented */; }
    bool operator()(HeadersBase::KV a, HeadersBase::KV b) const { __builtin_trap() /* STUB: not implemented */; }
};

using HA = HeaderAssistant;

HeadersBase::iterator HeadersBase::find(std::string_view key) const { __builtin_trap() /* STUB: not implemented */; }

std::pair<HeadersBase::iterator, HeadersBase::iterator>
HeadersBase::equal_range(std::string_view key) const { __builtin_trap() /* STUB: not implemented */; }

void buf_append(char*& ptr, uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

int HeadersBase::insert(std::string_view key, std::string_view value, int allow_dup) { __builtin_trap() /* STUB: not implemented */; }

bool HeadersBase::value_append(std::string_view value) { __builtin_trap() /* STUB: not implemented */; }

int HeadersBase::reset_host(int delta, std::string_view host) { __builtin_trap() /* STUB: not implemented */; }

HeadersBase::KV* HeadersBase::kv_add_sort(KV kv) { __builtin_trap() /* STUB: not implemented */; }

HeadersBase::KV* HeadersBase::kv_add(KV kv) { __builtin_trap() /* STUB: not implemented */; }

int HeadersBase::parse() { __builtin_trap() /* STUB: not implemented */; }

std::pair<ssize_t, ssize_t> Headers::range() const { __builtin_trap() /* STUB: not implemented */; }

} // namespace http
} // namespace net
} // namespace photon
