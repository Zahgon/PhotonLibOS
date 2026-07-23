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
#include "body.h"
#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/iovector.h>
#include <photon/common/string_view.h>
#include <photon/fs/filesystem.h>
#include <photon/net/socket.h>
#include <photon/common/estring.h>
#include <photon/common/stream.h>
#include <tuple>
#include <utility>

namespace photon {
namespace net {
namespace http {

static constexpr size_t SKIP_LIMIT = 4 * 1024;
static constexpr size_t LINE_BUFFER_SIZE = 4 * 1024;

class ROStream: public IStream {
public:
    virtual int close() override { __builtin_trap() /* STUB: not implemented */; }
    UNIMPLEMENTED(ssize_t write(const void *buf, size_t count) override);
    UNIMPLEMENTED(ssize_t writev(const struct iovec *iov, int iovcnt) override);
};

class WOStream: public IStream {
public:
    virtual int close() override { __builtin_trap() /* STUB: not implemented */; }
    UNIMPLEMENTED(ssize_t read(void *buf, size_t count) override);
    UNIMPLEMENTED(ssize_t readv(const struct iovec *iov, int iovcnt) override);
};

class BodyReadStream : public ROStream {
public:
    BodyReadStream(net::ISocketStream *stream, std::string_view body,
                   size_t body_remain) : m_stream(stream),
                   m_partial_body_buf((char*)body.data()),
                   m_partial_body_remain(body.size()),
                   m_body_remain(body_remain) { __builtin_trap() /* STUB: not implemented */; }
    ~BodyReadStream() { __builtin_trap() /* STUB: not implemented */; }
    virtual int close() override { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t read(void *buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t readv(const struct iovec *iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

protected:
    net::ISocketStream *m_stream;
    char* m_partial_body_buf;
    size_t m_partial_body_remain, m_body_remain;
    bool m_close_delim = false;
};

class ChunkedBodyReadStream : public BodyReadStream {
public:
    ChunkedBodyReadStream(net::ISocketStream *stream, std::string_view body) :
                   BodyReadStream(stream, body, 0) { __builtin_trap() /* STUB: not implemented */; }
    int close() override { __builtin_trap() /* STUB: not implemented */; }
    bool pos_next_chunk(int pos) { __builtin_trap() /* STUB: not implemented */; }
    ssize_t read_from_line_buf(void* &buf, size_t &count) { __builtin_trap() /* STUB: not implemented */; }
    ssize_t read_from_stream(void* &buf, size_t &count) { __builtin_trap() /* STUB: not implemented */; }
    int get_new_chunk() { __builtin_trap() /* STUB: not implemented */; }
    virtual ssize_t read(void *buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

protected:
    char *m_get_line_buf;
    size_t m_chunked_remain = 0, m_line_size = 0, m_cursor = 0;
    bool m_finish = false;
};


class BodyWriteStream: public WOStream {
public:
    BodyWriteStream(net::ISocketStream *stream, size_t size): m_stream(stream), m_size(size) { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t write(const void *buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t writev(const struct iovec *iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

    virtual uint64_t timeout() const override { __builtin_trap() /* STUB: not implemented */; }
    virtual void timeout(uint64_t timeout) override { __builtin_trap() /* STUB: not implemented */; }

protected:
    net::ISocketStream *m_stream;
    size_t m_size = 0;
    size_t m_cnt = 0;
};

class ChunkedBodyWriteStream: public WOStream {
public:
    ChunkedBodyWriteStream(net::ISocketStream *stream): m_stream(stream) { __builtin_trap() /* STUB: not implemented */; }
    ~ChunkedBodyWriteStream() { __builtin_trap() /* STUB: not implemented */; }
    virtual int close() override { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t write(const void *buf, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    virtual ssize_t writev(const struct iovec *iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

    virtual uint64_t timeout() const override { __builtin_trap() /* STUB: not implemented */; }
    virtual void timeout(uint64_t timeout) override { __builtin_trap() /* STUB: not implemented */; }

protected:
    net::ISocketStream *m_stream;
    bool m_finish = false;
};


IStream *new_chunked_body_read_stream(net::ISocketStream *stream, std::string_view body) { __builtin_trap() /* STUB: not implemented */; }

IStream *new_body_read_stream(net::ISocketStream *stream, std::string_view body, size_t body_remain) { __builtin_trap() /* STUB: not implemented */; }

IStream *new_body_write_stream(net::ISocketStream *stream, size_t size) { __builtin_trap() /* STUB: not implemented */; }

IStream *new_chunked_body_write_stream(net::ISocketStream *stream) { __builtin_trap() /* STUB: not implemented */; }

} // namespace http
} // namespace net
} // namespace photon
