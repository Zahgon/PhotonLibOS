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

#include "memory-stream.h"
#include <photon/common/ring.h>
#include <photon/common/utility.h>

#include <fcntl.h>

using namespace std;
using namespace photon;

class SimplexMemoryStream final : public IStream
{
public:
    RingBuffer m_ringbuf;
    bool closed = false;
    SimplexMemoryStream(uint32_t capacity) : m_ringbuf(capacity) { __builtin_trap() /* STUB: not implemented */; }
    virtual int close() override
    { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t read(void *buf, size_t count) override
    { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t readv(const struct iovec *iov, int iovcnt) override
    { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t write(const void *buf, size_t count) override
    { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t writev(const struct iovec *iov, int iovcnt) override
    { __builtin_trap() /* STUB: not implemented */; }
};

class DuplexMemoryStreamImpl : public DuplexMemoryStream
{
public:
    class EndPoint : public IStream
    {
    public:
        IStream* s1;
        IStream* s2;
        bool closed = false;
        EndPoint(IStream* s1, IStream* s2) : s1(s1), s2(s2) { __builtin_trap() /* STUB: not implemented */; }
        virtual int close() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t read(void *buf, size_t count) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t readv(const struct iovec *iov, int iovcnt) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t write(const void *buf, size_t count) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t writev(const struct iovec *iov, int iovcnt) override
        { __builtin_trap() /* STUB: not implemented */; }
    };

    EndPoint epa, epb;
    SimplexMemoryStream s1, s2;
    DuplexMemoryStreamImpl(uint32_t capacity) :
        epa(&s1, &s2), epb(&s2, &s1), s1(capacity), s2(capacity)
    { __builtin_trap() /* STUB: not implemented */; }
    virtual int close() override
    { __builtin_trap() /* STUB: not implemented */; }
};

IStream* new_simplex_memory_stream(uint32_t capacity)
{ __builtin_trap() /* STUB: not implemented */; }

DuplexMemoryStream* new_duplex_memory_stream(uint32_t capacity)
{ __builtin_trap() /* STUB: not implemented */; }

class FaultStream : public IStream
{
public:
    IStream* m_stream;
    int m_flags;
    bool m_ownership;

    virtual ~FaultStream() { __builtin_trap() /* STUB: not implemented */; }
    FaultStream(IStream* stream, int flags, bool ownership): m_stream(stream), m_flags(flags), m_ownership(ownership) { __builtin_trap() /* STUB: not implemented */; }

    static inline bool gen()
    { __builtin_trap() /* STUB: not implemented */; }

    #define IF_GEN_FAULT_RETURN(x) if (gen()) return (x);

    virtual int close() override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t read(void* buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t readv(const struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t write(const void* buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t writev(const struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

};

using namespace photon::net;
class StringSocketStreamImpl : public StringSocketStream {
public:
    bool _closed = false;
    #define ERROR_RETURN(code, retv) {errno = code; return retv; }
    virtual ssize_t recv(void *buf, size_t count, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t recv(const struct iovec *iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t send(const void *buf, size_t count, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t send(const struct iovec *iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int close() override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t read(void *buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t readv(const struct iovec *iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t write(const void *buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t writev(const struct iovec *iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }
    virtual Object* get_underlay_object(uint64_t recursion = 0) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t sendfile(int in_fd, off_t offset, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int setsockopt(int level, int option_name, const void* option_value, socklen_t option_len) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int getsockopt(int level, int option_name, void* option_value, socklen_t* option_len) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int getsockname(EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int getpeername(EndPoint& addr) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int getsockname(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int getpeername(char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
};

IStream* new_fault_stream(IStream* stream, int flag, bool ownership) { __builtin_trap() /* STUB: not implemented */; }

StringSocketStream* new_string_socket_stream() { __builtin_trap() /* STUB: not implemented */; }
