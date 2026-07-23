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

#include "ring.h"
#include <string.h>
#include <algorithm>
#include <sys/uio.h>
#include "utility.h"
//#include "alog.h"
using namespace std;
using namespace photon;

ssize_t RingBuffer::do_read(void*& buf, uint64_t& count, uint64_t end)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t RingBuffer::do_read(void *buf, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t RingBuffer::readv(const struct iovec *iov, int iovcnt)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t RingBuffer::do_write(const void*& buf, uint64_t& count, uint64_t end)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t RingBuffer::do_write(const void* buf, size_t count)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t RingBuffer::writev(const struct iovec *iov, int iovcnt)
{ __builtin_trap() /* STUB: not implemented */; }
