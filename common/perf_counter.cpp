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

#include "perf_counter.h"
#include <assert.h>
#include <fstream>
#include <thread>
#include <sys/time.h>
#include "string_view.h"
#include "alog.h"
using namespace std;

static ofstream* of = nullptr;
static __perf_counter* pc_begin = nullptr;

static void __register_perf_counter(__perf_counter* pc)
{ __builtin_trap() /* STUB: not implemented */; }

template<typename T>
static void output(const char* date, string_view name, T value)
{ __builtin_trap() /* STUB: not implemented */; }

static uint64_t current_time(char cur[], int length)
{ __builtin_trap() /* STUB: not implemented */; }

static void log_perf_counters()
{ __builtin_trap() /* STUB: not implemented */; }

void init_perf_counter(__perf_counter* pc)
{ __builtin_trap() /* STUB: not implemented */; }

REGISTER_PERF(__example_pc__, TOTAL)
inline int example_pc()
{ __builtin_trap() /* STUB: not implemented */; }
