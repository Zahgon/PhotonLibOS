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

#ifndef _WIN32
#include <sys/utsname.h>
#include <execinfo.h>
#endif
#include "utility.h"
#include "estring.h"
#include "alog.h"

using namespace std;

int version_compare(string_view a, string_view b, int& result) { __builtin_trap() /* STUB: not implemented */; }

int kernel_version_compare(std::string_view dst, int& result) { __builtin_trap() /* STUB: not implemented */; }

void print_stacktrace() { __builtin_trap() /* STUB: not implemented */; }

