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

#include <vector>
#include <time.h>
#include <memory>
#include "client.h"
#include "parser.h"
#include <photon/common/string-keyed.h>
#include <photon/common/estring.h>
#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>

namespace photon {
namespace net {
namespace http {

using namespace std;

struct CookieItem{
    uint64_t expire;
    unique_ptr<char[]> _contents;
    rstring_view16 value, Domain, Path;
    bool HttpOnly, Partitioned, Secure;
    char SameSite;
    estring_view get_value()  { __builtin_trap() /* STUB: not implemented */; }
    estring_view get_domain() { __builtin_trap() /* STUB: not implemented */; }
    estring_view get_path()   { __builtin_trap() /* STUB: not implemented */; }
    void set_contents(estring_view val, estring_view domain,
                                        estring_view path) { __builtin_trap() /* STUB: not implemented */; }
};

class SimpleCookie {
public:
    unordered_map_string_key<CookieItem> m_cookies;
    int get_cookies_from_headers(Message* message)  { __builtin_trap() /* STUB: not implemented */; }

    bool starts_with(std::string_view s, std::string_view x) { __builtin_trap() /* STUB: not implemented */; }
    int set_cookies_to_headers(Request* request) { __builtin_trap() /* STUB: not implemented */; }
};
class SimpleCookiePtr : public std::unique_ptr<SimpleCookie> {
public:
    SimpleCookiePtr() { __builtin_trap() /* STUB: not implemented */; }
};
class SimpleCookieJar : public ICookieJar {
public:
    unordered_map_string_key<SimpleCookiePtr> m_cookie;

    int get_cookies_from_headers(string_view host, Message* message) override { __builtin_trap() /* STUB: not implemented */; }
    int set_cookies_to_headers(Request* request) override { __builtin_trap() /* STUB: not implemented */; }
};

ICookieJar* new_simple_cookie_jar() { __builtin_trap() /* STUB: not implemented */; }

} // namespace http
} // namespace net
} // namespace photon