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

#include "url.h"
#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/utility.h>

namespace photon {
namespace net {
namespace http {

void URL::fix_target() { __builtin_trap() /* STUB: not implemented */; }

bool URL::from_string(std::string_view url_) { __builtin_trap() /* STUB: not implemented */; }

static bool isunreserved(char c) { __builtin_trap() /* STUB: not implemented */; }

std::string url_escape(std::string_view url, bool escape_slash) { __builtin_trap() /* STUB: not implemented */; }

std::string url_unescape(std::string_view url) { __builtin_trap() /* STUB: not implemented */; }

} // namespace http
} // namespace net
} // namespace photon
