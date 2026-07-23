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

#include "message.h"
#include <photon/common/utility.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/stream.h>
#include <photon/common/timeout.h>
#include <photon/net/socket.h>
#include "headers.h"
#include "url.h"
#include "parser.h"
#include "body.h"

namespace photon {
namespace net {
namespace http {

static ssize_t constexpr MAX_TRANSFER_BYTES = 4 * 1024;
static ssize_t constexpr RESERVED_INDEX_SIZE = 1024;

Message::~Message() { __builtin_trap() /* STUB: not implemented */; }

void Message::reset() { __builtin_trap() /* STUB: not implemented */; }

int Message::receive_header(uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }


int Message::receive_bytes(net::ISocketStream* stream) { __builtin_trap() /* STUB: not implemented */; }

int Message::append_bytes(uint16_t size) { __builtin_trap() /* STUB: not implemented */; }

int Message::send_header(net::ISocketStream* stream) { __builtin_trap() /* STUB: not implemented */; }

ssize_t Message::read(void *buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t Message::readv(const struct iovec *iov, int iovcnt) { __builtin_trap() /* STUB: not implemented */; }

ssize_t Message::write(const void *buf, size_t count) { __builtin_trap() /* STUB: not implemented */; }

ssize_t Message::writev(const struct iovec *iov, int iovcnt) { __builtin_trap() /* STUB: not implemented */; }

ssize_t Message::write_stream(IStream *input, size_t size_limit) { __builtin_trap() /* STUB: not implemented */; }

int Message::skip_remain() { __builtin_trap() /* STUB: not implemented */; }

int Message::send() { __builtin_trap() /* STUB: not implemented */; }

static constexpr size_t LINE_BUFFER_SIZE = 4 * 1024;

int Message::prepare_body_read_stream() { __builtin_trap() /* STUB: not implemented */; }

int Message::prepare_body_write_stream() { __builtin_trap() /* STUB: not implemented */; }

ssize_t Message::resource_size() const { __builtin_trap() /* STUB: not implemented */; }

size_t Message::body_size() const { __builtin_trap() /* STUB: not implemented */; }

Verb string_to_verb(std::string_view v) { __builtin_trap() /* STUB: not implemented */; }

inline size_t full_url_size(const URL& u) { __builtin_trap() /* STUB: not implemented */; }

void Request::make_request_line(Verb v, const URL& u, bool enable_proxy) { __builtin_trap() /* STUB: not implemented */; }

Request::Request(void* buf, uint16_t buf_capacity, Verb v,
                std::string_view url, bool enable_proxy) : Message(buf, buf_capacity) { __builtin_trap() /* STUB: not implemented */; }

int Request::reset(Verb v, std::string_view url, bool enable_proxy) { __builtin_trap() /* STUB: not implemented */; }

int Request::redirect(Verb v, estring_view location, bool enable_proxy) { __builtin_trap() /* STUB: not implemented */; }

int Request::parse_request_line(Parser &p) { __builtin_trap() /* STUB: not implemented */; }

int Response::parse_status_line(Parser &p) { __builtin_trap() /* STUB: not implemented */; }

int Response::set_result(int code, std::string_view reason) { __builtin_trap() /* STUB: not implemented */; }


} // namespace http
} // namespace net
} // namespace photon
