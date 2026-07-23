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

/**
 * Copyright (c) 2018 rxi
 *
 * This library is free software; you can redistribute it and/or modify it
 * under the terms of the MIT license. See LICENSE for details.
 */

#include <cstdio>
#include <cstdint>
#include <string.h>
#include <sys/time.h>
#include <cstdlib>
#include "uuid4.h"


static uint64_t seed[2]{};


static uint64_t xorshift128plus(uint64_t *s)
{ __builtin_trap() /* STUB: not implemented */; }

int uuid4_init(void)
{ __builtin_trap() /* STUB: not implemented */; }

static const char *hex_words = "0123456789ABCDEF";

void uuid4_string_generate(char *dst);

void uuid4_generate(uuid4_t uu)
{ __builtin_trap() /* STUB: not implemented */; }

void uuid4_clear(uuid4_t uu)
{ __builtin_trap() /* STUB: not implemented */; }

int uuid4_is_null(uuid4_t uu)
{ __builtin_trap() /* STUB: not implemented */; }

void uuid4_unparse_upper(uuid4_t uu, uuid4_string_t out)
{ __builtin_trap() /* STUB: not implemented */; }

uint8_t get_val(const char ch)
{ __builtin_trap() /* STUB: not implemented */; }

int invalid_uuid4(char *str_uu)
{ __builtin_trap() /* STUB: not implemented */; }

int uuid4_compare(uuid4_t uu1, uuid4_t uu2)
{ __builtin_trap() /* STUB: not implemented */; }

void uuid4_copy(uuid4_t dst, uuid4_t src)
{ __builtin_trap() /* STUB: not implemented */; }

int uuid4_parse(char *in, uuid4_t out)
{ __builtin_trap() /* STUB: not implemented */; }

void uuid4_string_generate(char *dst)
{ __builtin_trap() /* STUB: not implemented */; }

