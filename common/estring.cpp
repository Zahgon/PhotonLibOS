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

#include "estring.h"
#include <algorithm>

size_t estring_view::find_first_of(const charset& set) const
{ __builtin_trap() /* STUB: not implemented */; }

size_t estring_view::find_first_not_of(const charset& set) const
{ __builtin_trap() /* STUB: not implemented */; }

size_t estring_view::find_last_of(const charset& set) const
{ __builtin_trap() /* STUB: not implemented */; }

size_t estring_view::find_last_not_of(const charset& set) const
{ __builtin_trap() /* STUB: not implemented */; }

template<size_t N, typename P> inline
size_t _to_uint64_check(estring_view s, uint64_t* v, P parse_digit) { __builtin_trap() /* STUB: not implemented */; }

size_t estring_view::to_uint64_check(uint64_t* v) const { __builtin_trap() /* STUB: not implemented */; }

inline char hex_char_to_digit(char c) { __builtin_trap() /* STUB: not implemented */; }

size_t estring_view::hex_to_uint64_check(uint64_t* v) const { __builtin_trap() /* STUB: not implemented */; }

size_t estring_view::to_double_check(double* v) { __builtin_trap() /* STUB: not implemented */; }

estring& estring::append(uint64_t x)
{ __builtin_trap() /* STUB: not implemented */; }

static_assert(
    std::is_same<estring&, decltype(std::declval<estring>().append(0ULL))>::value,
    "estring append uint64 should return estring"
);

static_assert(
    std::is_same<estring&, decltype(std::declval<estring>().append('0'))>::value,
    "estring append char should return estring"
);

static_assert(
    std::is_same<estring&, decltype(std::declval<estring>().append("Hello"))>::value,
    "estring append char* should return estring"
);

static_assert(
    std::is_same<estring&, decltype(std::declval<estring>().append(std::declval<char*>(), 5))>::value,
    "estring append char* and size should return estring"
);

static_assert(
    std::is_same<estring&, decltype(std::declval<estring>().append(std::declval<std::string>()))>::value,
    "estring append std::string should return estring"
);

static_assert(
    std::is_same<estring&, decltype(std::declval<estring>().append(std::declval<std::string_view>()))>::value,
    "estring append std::string_view should return estring"
);

static_assert(
    std::is_same<estring&, decltype(std::declval<estring>() += 0ULL)>::value,
    "estring += uint64 should return estring"
);

static_assert(
    std::is_same<estring&, decltype(std::declval<estring>() += '0')>::value,
    "estring += char should return estring"
);

static_assert(
    std::is_same<estring&, decltype(std::declval<estring>() += "Hello")>::value,
    "estring += char* should return estring"
);

static_assert(
    std::is_same<estring&, decltype(std::declval<estring>() += std::declval<std::string>())>::value,
    "estring += std::string should return estring"
);

static_assert(
    std::is_same<estring&, decltype(std::declval<estring>() += std::declval<std::string_view>())>::value,
    "estring += std::string_view should return estring"
);

namespace photon {

inline uint64_t check_cases(uint64_t x, char a, char z) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t tolower_fast8(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t toupper_fast8(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

template<typename F1, typename F8> inline
void convert_case(char* out, const char* in, size_t len, F1 f1, F8 f8) { __builtin_trap() /* STUB: not implemented */; }

void tolower_fast(char* out, const char* in, size_t len) { __builtin_trap() /* STUB: not implemented */; }

void toupper_fast(char* out, const char* in, size_t len) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t icmp8(const char* a, const char* b) { __builtin_trap() /* STUB: not implemented */; }
inline int spaceship(uint64_t x) { __builtin_trap() /* STUB: not implemented */; }
int stricmp_fast(std::string_view a, std::string_view b) { __builtin_trap() /* STUB: not implemented */; }

}