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

#include "streams.h"
#include <unordered_map>
#include <photon/common/alog.h>
#include <photon/common/iovector.h>
#include <photon/common/conststr.h>
#include <photon/common/string_view.h>
#include <photon/thread/thread.h>
#include "huffman/codec.h"

namespace photon {
namespace net {
namespace http {

struct DataFrameHeader : public FrameHeader {
    size_t   size()    const { __builtin_trap() /* STUB: not implemented */; }
}__attribute__((packed));
static_assert(sizeof(DataFrameHeader) == 9, "");

struct HeadersFrameHeader : public FrameHeader {
    size_t   size()         const { __builtin_trap() /* STUB: not implemented */; }
    bool     exclusive()  const { __builtin_trap() /* STUB: not implemented */; }
    uint32_t stream_dep() const { __builtin_trap() /* STUB: not implemented */; }
    uint8_t  weight()     const { __builtin_trap() /* STUB: not implemented */; }
    void     set_priority(uint32_t stream_dep, uint8_t exclusive, uint8_t weight) { __builtin_trap() /* STUB: not implemented */; }
    void byte_order_encode();
    void byte_order_decode();
}__attribute__((packed));
static_assert(sizeof(HeadersFrameHeader) == 9, "");

struct PriorityFrameHeader : public FrameHeader {
    uint32_t stream_dependency : 31;
    uint8_t  exclusive : 1;
    uint8_t  weight;
    void byte_order_encode();
    void byte_order_decode();
    size_t   size()       const { __builtin_trap() /* STUB: not implemented */; }
}__attribute__((packed));
static_assert(sizeof(PriorityFrameHeader) == 14, "");

struct ResetStreamFrameHeader : public FrameHeader {
    uint32_t error_code;
    void byte_order_encode();
    void byte_order_decode();
    size_t   size()       const { __builtin_trap() /* STUB: not implemented */; }
}__attribute__((packed));
static_assert(sizeof(ResetStreamFrameHeader) == 13, "");

struct SettingsFrameHeader : public FrameHeader {
    void byte_order_encode();
    void byte_order_decode();
    void _bswap_all();

    size_t   size()       const { __builtin_trap() /* STUB: not implemented */; }
    size_t   count()        const { __builtin_trap() /* STUB: not implemented */; }
    Setting& operator[](size_t i) const { __builtin_trap() /* STUB: not implemented */; }
}__attribute__((packed));
static_assert(sizeof(SettingsFrameHeader) == 9, "");

struct PushPromiseFrameHeader : public FrameHeader {
    size_t   size()       const { __builtin_trap() /* STUB: not implemented */; }
    const uint32_t& promise_stream_id() const { __builtin_trap() /* STUB: not implemented */; }
    void set_promise_stream_id(uint32_t id) { __builtin_trap() /* STUB: not implemented */; }
    void byte_order_encode();
    void byte_order_decode();
}__attribute__((packed));
static_assert(sizeof(PushPromiseFrameHeader) == 9, "");

struct PingFrameHeader : public FrameHeader {
    char data[8];
    size_t   size()       const { __builtin_trap() /* STUB: not implemented */; }
}__attribute__((packed));
static_assert(sizeof(PingFrameHeader) == 17, "");

struct GoawayFrameHeader : public FrameHeader {
    uint32_t last_stream_id;
    uint32_t error_code;
    void byte_order_encode();
    void byte_order_decode();
    size_t   size()       const { __builtin_trap() /* STUB: not implemented */; }
    bool has_additional_data() const { __builtin_trap() /* STUB: not implemented */; }
}__attribute__((packed));
static_assert(sizeof(GoawayFrameHeader) == 17, "");

struct WindowUpdateFrameHeader : public FrameHeader {
    uint32_t window_size_increment;
    void byte_order_encode();
    void byte_order_decode();
    size_t   size()       const { __builtin_trap() /* STUB: not implemented */; }
}__attribute__((packed));
static_assert(sizeof(WindowUpdateFrameHeader) == 13, "");

struct ContinuationFrameHeader : public FrameHeader {
    size_t   size()       const { __builtin_trap() /* STUB: not implemented */; }
}__attribute__((packed));
static_assert(sizeof(ContinuationFrameHeader) == 9, "");

static void LE_bswap32(void* p) { __builtin_trap() /* STUB: not implemented */; }
static void LE_bswap16(void* p) { __builtin_trap() /* STUB: not implemented */; }

void FrameHeader::byte_order_encode() { __builtin_trap() /* STUB: not implemented */; }

void FrameHeader::byte_order_decode() { __builtin_trap() /* STUB: not implemented */; }
void HeadersFrameHeader::byte_order_encode() { __builtin_trap() /* STUB: not implemented */; }
void HeadersFrameHeader::byte_order_decode() { __builtin_trap() /* STUB: not implemented */; }
void PriorityFrameHeader::byte_order_encode() { __builtin_trap() /* STUB: not implemented */; }
void PriorityFrameHeader::byte_order_decode() { __builtin_trap() /* STUB: not implemented */; }
void ResetStreamFrameHeader::byte_order_encode() { __builtin_trap() /* STUB: not implemented */; }
void ResetStreamFrameHeader::byte_order_decode() { __builtin_trap() /* STUB: not implemented */; }
void SettingsFrameHeader::_bswap_all() { __builtin_trap() /* STUB: not implemented */; }
void SettingsFrameHeader::byte_order_encode() { __builtin_trap() /* STUB: not implemented */; }
void SettingsFrameHeader::byte_order_decode() { __builtin_trap() /* STUB: not implemented */; }
void PushPromiseFrameHeader::byte_order_encode() { __builtin_trap() /* STUB: not implemented */; }
void PushPromiseFrameHeader::byte_order_decode() { __builtin_trap() /* STUB: not implemented */; }
void GoawayFrameHeader::byte_order_encode() { __builtin_trap() /* STUB: not implemented */; }
void GoawayFrameHeader::byte_order_decode() { __builtin_trap() /* STUB: not implemented */; }
void WindowUpdateFrameHeader::byte_order_encode() { __builtin_trap() /* STUB: not implemented */; }
void WindowUpdateFrameHeader::byte_order_decode() { __builtin_trap() /* STUB: not implemented */; }

// HPACK integer encoding/decoding (RFC 7541 Section 5.1)

// Field representation masks (RFC 7541 Section 6)
constexpr uint8_t HPACK_INDEXED         = 0x80;  // Section 6.1
constexpr uint8_t HPACK_LITERAL_INDEXED = 0x40;  // Section 6.2.1
constexpr uint8_t HPACK_HUFFMAN         = 0x80;  // Huffman flag for strings

inline uint8_t make_octet(uint8_t value, uint8_t flags, uint8_t prefix_length) { __builtin_trap() /* STUB: not implemented */; }

static void hpack_encode_integer(char*& ptr, uint8_t flags, uint8_t prefix_length, uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

struct integer {
    uint64_t value;
    uint8_t flags;
    operator uint64_t() const { __builtin_trap() /* STUB: not implemented */; }
};

static integer hpack_decode_integer(const char*& ptr, uint8_t prefix_length) { __builtin_trap() /* STUB: not implemented */; }

// HPACK string encoding (RFC 7541 Section 5.2)
// Returns number of bytes written, or -1 on error
static ssize_t hpack_encode_string(char*& ptr, std::string_view str, bool use_huffman = true) { __builtin_trap() /* STUB: not implemented */; }

// HPACK string decoding (RFC 7541 Section 5.2)
static ssize_t hpack_decode_string(const char*& ptr, const char* end, char* out_buf, size_t out_buf_size) { __builtin_trap() /* STUB: not implemented */; }

// HPACK static table (RFC 7541 Appendix A)
const static auto static_header_names = ConstString::make_compact_str_array<uint16_t>(
    /* 0  */  TSTRING("_"),
    /* 1  */  TSTRING(":authority"),
    /* 2  */  TSTRING(":method"),
    /* 3  */  TSTRING(":method"),
    /* 4  */  TSTRING(":path"),
    /* 5  */  TSTRING(":path"),
    /* 6  */  TSTRING(":scheme"),
    /* 7  */  TSTRING(":scheme"),
    /* 8  */  TSTRING(":status"),
    /* 9  */  TSTRING(":status"),
    /* 10 */  TSTRING(":status"),
    /* 11 */  TSTRING(":status"),
    /* 12 */  TSTRING(":status"),
    /* 13 */  TSTRING(":status"),
    /* 14 */  TSTRING(":status"),
    /* 15 */  TSTRING("accept-charset"),
    /* 16 */  TSTRING("accept-encoding"),
    /* 17 */  TSTRING("accept-language"),
    /* 18 */  TSTRING("accept-ranges"),
    /* 19 */  TSTRING("accept"),
    /* 20 */  TSTRING("access-control-allow-origin"),
    /* 21 */  TSTRING("age"),
    /* 22 */  TSTRING("allow"),
    /* 23 */  TSTRING("authorization"),
    /* 24 */  TSTRING("cache-control"),
    /* 25 */  TSTRING("content-disposition"),
    /* 26 */  TSTRING("content-encoding"),
    /* 27 */  TSTRING("content-language"),
    /* 28 */  TSTRING("content-length"),
    /* 29 */  TSTRING("content-location"),
    /* 30 */  TSTRING("content-range"),
    /* 31 */  TSTRING("content-type"),
    /* 32 */  TSTRING("cookie"),
    /* 33 */  TSTRING("date"),
    /* 34 */  TSTRING("etag"),
    /* 35 */  TSTRING("expect"),
    /* 36 */  TSTRING("expires"),
    /* 37 */  TSTRING("from"),
    /* 38 */  TSTRING("host"),
    /* 39 */  TSTRING("if-match"),
    /* 40 */  TSTRING("if-modified-since"),
    /* 41 */  TSTRING("if-none-match"),
    /* 42 */  TSTRING("if-range"),
    /* 43 */  TSTRING("if-unmodified-since"),
    /* 44 */  TSTRING("last-modified"),
    /* 45 */  TSTRING("link"),
    /* 46 */  TSTRING("location"),
    /* 47 */  TSTRING("max-forwards"),
    /* 48 */  TSTRING("proxy-authenticate"),
    /* 49 */  TSTRING("proxy-authorization"),
    /* 50 */  TSTRING("range"),
    /* 51 */  TSTRING("referer"),
    /* 52 */  TSTRING("refresh"),
    /* 53 */  TSTRING("retry-after"),
    /* 54 */  TSTRING("server"),
    /* 55 */  TSTRING("set-cookie"),
    /* 56 */  TSTRING("strict-transport-security"),
    /* 57 */  TSTRING("transfer-encoding"),
    /* 58 */  TSTRING("user-agent"),
    /* 59 */  TSTRING("vary"),
    /* 60 */  TSTRING("via"),
    /* 61 */  TSTRING("www-authenticate"));

const static auto static_header_values = ConstString::make_compact_str_array<uint16_t>(
    /* 0  */  TSTRING("_"),
    /* 1  */  TSTRING(""),
    /* 2  */  TSTRING("GET"),
    /* 3  */  TSTRING("POST"),
    /* 4  */  TSTRING("/"),
    /* 5  */  TSTRING("/index.html"),
    /* 6  */  TSTRING("http"),
    /* 7  */  TSTRING("https"),
    /* 8  */  TSTRING("200"),
    /* 9  */  TSTRING("204"),
    /* 10 */  TSTRING("206"),
    /* 11 */  TSTRING("304"),
    /* 12 */  TSTRING("400"),
    /* 13 */  TSTRING("404"),
    /* 14 */  TSTRING("500"),
    /* 15 */  TSTRING(""),
    /* 16 */  TSTRING("gzip, deflate"));

static int hpack_find_static_entry(std::string_view name, std::string_view value) { __builtin_trap() /* STUB: not implemented */; }

enum class HpackIndexing {
    Incremental,  // RFC 7541 6.2.1 — flags=1, prefix=6
    NoIndex,      // RFC 7541 6.2.2 — flags=0, prefix=4
    NeverIndex,   // RFC 7541 6.2.3 — flags=1, prefix=4
};

// HPACK header field encoding (RFC 7541 Section 6)
static ssize_t hpack_encode_field(char*& ptr,
            std::string_view name, std::string_view value,
            HpackIndexing indexing = HpackIndexing::Incremental) { __builtin_trap() /* STUB: not implemented */; }

// Public API: Encode a list of headers into an HPACK-encoded header block
// headers: array of name-value pairs (name1, value1, name2, value2, ...)
// num_headers: number of header pairs
// out_buf: output buffer for encoded data
// out_buf_size: size of output buffer
// Returns: number of bytes written, or -1 on error
static ssize_t hpack_encode_headers(const Headers& headers,
                                     char* out_buf, size_t out_buf_size) { __builtin_trap() /* STUB: not implemented */; }

// Decode HPACK-encoded header block into name-value pairs
// encoded_buf: HPACK-encoded header block
// encoded_len: length of encoded data
// out_headers: output array of string pointers (name1, value1, name2, value2, ...)
// max_headers: maximum number of header pairs to decode
// Returns: number of header pairs decoded, or -1 on error
static int hpack_decode_headers(const char* encoded_buf, size_t encoded_len,
                                 Headers& out_headers) { __builtin_trap() /* STUB: not implemented */; }

const static char http2_preface[] = "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n";
// const static char http2_alpn[] = "h2";

class H2Connection::Impl {
public:
    IStream* _stream;
    mutex _mutex;
    uint32_t _next_stream_id = 0;
    bool _ownership;

    explicit Impl(IStream* stream, bool ownership) :
        _stream(stream), _ownership(ownership) { __builtin_trap() /* STUB: not implemented */; }

    ~Impl() { __builtin_trap() /* STUB: not implemented */; }

    template<typename T, size_t N = 20>
    struct Extension : public T {
        static_assert(std::is_base_of<FrameHeader, T>::value, "T must be FrameHeader");
        static_assert(sizeof(T) <= N, "T must be smaller than N");
        Extension() = default;
        Extension(uint8_t type, uint32_t stream_id) { __builtin_trap() /* STUB: not implemented */; }
        char _extension[N - sizeof(T)];
    };

    using GenericFrame = Extension<FrameHeader>;

    int recv_headers(uint32_t stream_id, Headers& headers, bool* end_stream) { __builtin_trap() /* STUB: not implemented */; }

    int send_data(uint32_t stream_id, const iovec* iov, int iovcnt, bool end_stream) { __builtin_trap() /* STUB: not implemented */; }
    struct HeadersOptions {
        uint8_t padding = 0;
        bool end_stream = false;
        bool priority   = false;
        uint8_t weight  = 0;
        uint32_t stream_dependency;
        uint8_t exclusive;
    };
    int write_headers(uint32_t stream_id, const iovec* iov, int iovcnt, HeadersOptions opt) { __builtin_trap() /* STUB: not implemented */; }

    // Write headers using HPACK encoding
    // headers: array of name-value pairs (name1, value1, name2, value2, ...)
    // num_headers: number of header pairs
    int write_headers_hpack(uint32_t stream_id, const Headers& headers, HeadersOptions opt) { __builtin_trap() /* STUB: not implemented */; }

    // Decode HPACK-encoded header block from a buffer
    // encoded_buf: HPACK-encoded header data
    // encoded_len: length of encoded data
    // out_headers: output array of string pointers (caller must free with free())
    // max_headers: maximum number of header pairs
    // Returns: number of header pairs decoded, or -1 on error
    int decode_headers_hpack(const char* encoded_buf, size_t encoded_len,
                             Headers& headers) { __builtin_trap() /* STUB: not implemented */; }

    int write_priority(uint32_t stream_id, bool exclusive, uint32_t stream_dependency, uint8_t weight) { __builtin_trap() /* STUB: not implemented */; }
    int write_push_promise(uint32_t stream_id, uint32_t promised_stream_id, uint8_t padding,
            bool end_headers, const iovec* iov, int iovcnt) { __builtin_trap() /* STUB: not implemented */; }
    int write_ping(bool ack, const void* data) { __builtin_trap() /* STUB: not implemented */; }
    int send_goaway(uint32_t last_stream_id, uint32_t error_code, const void* debug_data, size_t debug_len) { __builtin_trap() /* STUB: not implemented */; }
    int write_window_update(uint32_t stream_id, uint32_t increment) { __builtin_trap() /* STUB: not implemented */; }
    int write_continuation(uint32_t stream_id, bool end_headers, const iovec* iov, int iovcnt) { __builtin_trap() /* STUB: not implemented */; }

    // Connection lifecycle implementation
    int send_preface() { __builtin_trap() /* STUB: not implemented */; }

    int recv_preface() { __builtin_trap() /* STUB: not implemented */; }

    int send_settings(const Setting* settings, size_t count) { __builtin_trap() /* STUB: not implemented */; }

    uint32_t create_stream_id() { __builtin_trap() /* STUB: not implemented */; }

    uint32_t accept_stream_id() { __builtin_trap() /* STUB: not implemented */; }

    // Per-stream data transfer
    int send_headers(uint32_t stream_id, const Headers& headers, bool end_stream) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t recv_data(uint32_t stream_id, iovec* iov, int iovcnt, bool* end_stream) { __builtin_trap() /* STUB: not implemented */; }

    // Per-stream control
    int reset_stream(uint32_t stream_id, uint32_t error_code) { __builtin_trap() /* STUB: not implemented */; }

    int close_stream(uint32_t stream_id) { __builtin_trap() /* STUB: not implemented */; }

    int update_stream_window(uint32_t stream_id, uint32_t increment) { __builtin_trap() /* STUB: not implemented */; }

    // Control frames implementation
    int send_ping(const void* opaque_data) { __builtin_trap() /* STUB: not implemented */; }

    template<typename T, size_t N>
    int write_frame(Extension<T, N>& h, const iovec* iov = nullptr, int iovcnt = 0) { __builtin_trap() /* STUB: not implemented */; }
    int write_frame(const void* buf, size_t len, const iovec* iov, int iovcnt, uint8_t padding = 0) { __builtin_trap() /* STUB: not implemented */; }

    GenericFrame _frame;
    GenericFrame _pending_recv = {};
    uint8_t _header_length = 0, _remaining_length = 0;
    int _do_read_frame_header() { __builtin_trap() /* STUB: not implemented */; }

    bool process_generic_frame() { __builtin_trap() /* STUB: not implemented */; }

    void stream_error(uint32_t stream_id, uint32_t error_code) { __builtin_trap() /* STUB: not implemented */; }

    photon::spinlock _readers_lock;
    std::unordered_map<uint32_t, std::pair<thread*, GenericFrame*>> _readers;
    GenericFrame read_frame_header(uint32_t stream_id) { __builtin_trap() /* STUB: not implemented */; }

    int read_frame(int stream_id, void* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

    int write_frame(int stream_id, const void* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }
};

H2Connection::H2Connection(IStream* stream, bool ownership)
    : _impl(std::make_unique<Impl>(stream, ownership)) { __builtin_trap() /* STUB: not implemented */; }

int H2Connection::send_preface() { __builtin_trap() /* STUB: not implemented */; }
int H2Connection::recv_preface() { __builtin_trap() /* STUB: not implemented */; }
int H2Connection::send_settings(const Setting* settings, size_t count) { __builtin_trap() /* STUB: not implemented */; }
int H2Connection::send_goaway(uint32_t last_stream_id, uint32_t error_code, const void* debug_data, size_t debug_len) { __builtin_trap() /* STUB: not implemented */; }

H2Stream H2Connection::create_stream() { __builtin_trap() /* STUB: not implemented */; }
H2Stream H2Connection::accept_stream() { __builtin_trap() /* STUB: not implemented */; }

int H2Connection::send_headers(uint32_t stream_id, const Headers& headers, bool end_stream) { __builtin_trap() /* STUB: not implemented */; }
int H2Connection::recv_headers(uint32_t stream_id, Headers& headers, bool* end_stream) { __builtin_trap() /* STUB: not implemented */; }
int H2Connection::send_data(uint32_t stream_id, const iovec* iov, int iovcnt, bool end_stream) { __builtin_trap() /* STUB: not implemented */; }
ssize_t H2Connection::recv_data(uint32_t stream_id, iovec* iov, int iovcnt, bool* end_stream) { __builtin_trap() /* STUB: not implemented */; }

int H2Connection::reset_stream(uint32_t stream_id, uint32_t error_code) { __builtin_trap() /* STUB: not implemented */; }
int H2Connection::close_stream(uint32_t stream_id) { __builtin_trap() /* STUB: not implemented */; }
int H2Connection::update_stream_window(uint32_t stream_id, uint32_t increment) { __builtin_trap() /* STUB: not implemented */; }

int H2Connection::send_ping(const void* opaque_data) { __builtin_trap() /* STUB: not implemented */; }

int H2Connection::read_frame(int stream_id, void* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }
int H2Connection::write_frame(int stream_id, const void* buf, size_t len) { __builtin_trap() /* STUB: not implemented */; }

}
}
}
