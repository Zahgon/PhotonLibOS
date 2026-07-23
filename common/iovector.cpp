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

#include <sstream>
#define protected public
#include "iovector.h"
#include "utility.h"
#include "alog.h"

size_t iovector_view::sum() const
{ __builtin_trap() /* STUB: not implemented */; }

size_t iovector_view::shrink_to(size_t size)
{ __builtin_trap() /* STUB: not implemented */; }

size_t iovector_view::shrink_less_than(size_t size)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t iovector_view::slice(size_t count, off_t offset, iovector_view* /*OUT*/ iov) const
{ __builtin_trap() /* STUB: not implemented */; }

struct ioview : public iovector_view
{
    template<typename CB> __INLINE__
    ssize_t do_extract_front(size_t bytes, const CB& cb)
    { __builtin_trap() /* STUB: not implemented */; }

    template<typename CB> __INLINE__
    ssize_t do_extract_back(size_t bytes, const CB& cb)
    { __builtin_trap() /* STUB: not implemented */; }
};

#define _this static_cast<ioview*>(this)
size_t iovector_view::extract_front(size_t bytes)
{ __builtin_trap() /* STUB: not implemented */; }

size_t iovector_view::extract_front(size_t bytes, void* buf)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t iovector_view::extract_front(size_t bytes, iovector_view* iov)
{ __builtin_trap() /* STUB: not implemented */; }

size_t iovector_view::extract_back(size_t bytes)
{ __builtin_trap() /* STUB: not implemented */; }

size_t iovector_view::extract_back(size_t bytes, void* buf)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t iovector_view::extract_back(size_t bytes, iovector_view* iov)
{ __builtin_trap() /* STUB: not implemented */; }
#undef _this

inline void operator+=(iovec& v, size_t nbytes) { __builtin_trap() /* STUB: not implemented */; }

class iov_iterator {
    const iovec* _iov;
    iovec _v;
    int _iovcnt;
public:
    iov_iterator(iov_iterator&&) = default;
    iov_iterator(const iov_iterator&) = default;
    iov_iterator(iovector_view v) : _iov(v.iov), _v(v.iov[0]), _iovcnt(v.iovcnt) { __builtin_trap() /* STUB: not implemented */; }
    bool empty() const { __builtin_trap() /* STUB: not implemented */; }
    iovec front() const { __builtin_trap() /* STUB: not implemented */; }
    iov_iterator& operator += (size_t n) { __builtin_trap() /* STUB: not implemented */; }
};

inline size_t min(size_t a, size_t b, size_t c) { __builtin_trap() /* STUB: not implemented */; }

template<typename T, typename P> inline
size_t _copy_pipe_iov(T&& dest, P&& src, size_t size) { __builtin_trap() /* STUB: not implemented */; }

size_t iovector_view::memcpy_iov(iovector_view d, iovector_view s, size_t size) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
struct src_extractor : public T {
    void operator+=(size_t n) { __builtin_trap() /* STUB: not implemented */; }
};

size_t iovector_view::pipe_iov(iovector_view d, iovector_view& src, size_t size) { __builtin_trap() /* STUB: not implemented */; }

size_t iovector::pipe_iov(iovector_view d, iovector& s, size_t size) { __builtin_trap() /* STUB: not implemented */; }

size_t iovector::push_front_more(size_t bytes)
{ __builtin_trap() /* STUB: not implemented */; }

size_t iovector::push_back_more(size_t bytes)
{ __builtin_trap() /* STUB: not implemented */; }

void iovector::debug_print() { __builtin_trap() /* STUB: not implemented */; }

