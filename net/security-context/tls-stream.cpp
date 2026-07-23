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

#include "tls-stream.h"

#include <openssl/bio.h>
#include <openssl/err.h>
#include <openssl/pem.h>
#include <openssl/ssl.h>
#include <openssl/x509.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/iovector.h>
#include <photon/common/alog.h>
#include <photon/net/basic_socket.h>
#include <photon/net/socket.h>
#include <photon/thread/thread.h>

#include <iterator>
#include <vector>

#include "../base_socket.h"

namespace photon {
namespace net {

constexpr size_t MAX_PASSPHASE_SIZE = 4 * 1024;
constexpr size_t MAX_ERRSTRING_SIZE = 4 * 1024;

template <typename T>
class Singleton {
public:
    static T& getInstance() { __builtin_trap() /* STUB: not implemented */; }
    // delete copy and move constructors and assign operators
    Singleton(Singleton const&) = delete;             // Copy construct
    Singleton(Singleton&&) = delete;                  // Move construct
    Singleton& operator=(Singleton const&) = delete;  // Copy assign
    Singleton& operator=(Singleton&&) = delete;       // Move assign
protected:
    Singleton() { __builtin_trap() /* STUB: not implemented */; }
    ~Singleton() { __builtin_trap() /* STUB: not implemented */; }
};

class GlobalSSLContext : public Singleton<GlobalSSLContext> {
public:
    std::vector<std::unique_ptr<photon::mutex>> mtx;

    static unsigned long threadid_callback() { __builtin_trap() /* STUB: not implemented */; }

    static void lock_callback(int mode, int n, const char* file, int line) { __builtin_trap() /* STUB: not implemented */; }

    GlobalSSLContext() { __builtin_trap() /* STUB: not implemented */; }

    ~GlobalSSLContext() { __builtin_trap() /* STUB: not implemented */; }
};


struct ALPNProtos {
    const unsigned char* buf;
    unsigned int buflen;

    struct iterator {
        using difference_type = long;
        using value_type = estring_view;
        using pointer = const estring_view *;
        using reference = const estring_view &;
        using iterator_category = std::forward_iterator_tag;
        const ALPNProtos* proto;
        size_t pos;

        bool operator==(iterator& rhs) const { __builtin_trap() /* STUB: not implemented */; }

        bool operator!=(iterator& rhs) const { __builtin_trap() /* STUB: not implemented */; }

        estring_view sv() const noexcept { __builtin_trap() /* STUB: not implemented */; }

        estring_view operator*() const { __builtin_trap() /* STUB: not implemented */; }
        iterator& operator++() { __builtin_trap() /* STUB: not implemented */; }

        iterator operator++(int) { __builtin_trap() /* STUB: not implemented */; }
    };

    iterator begin() const { __builtin_trap() /* STUB: not implemented */; }
    iterator end() const { __builtin_trap() /* STUB: not implemented */; }
    estring_view operator[](size_t idx) const { __builtin_trap() /* STUB: not implemented */; }
    uint8_t bufsize() const { __builtin_trap() /* STUB: not implemented */; }
};

template <size_t BufSize = 256>
struct ALPNProtosBuf : public ALPNProtos {
    char __buf[BufSize]{};

    ALPNProtosBuf() : ALPNProtos{(const unsigned char*)__buf, 0} { __builtin_trap() /* STUB: not implemented */; }

    int insert(estring_view sv) { __builtin_trap() /* STUB: not implemented */; }
};


class TLSContextImpl : public TLSContext {
public:
    SSL_CTX* ctx;
    char pempassword[MAX_PASSPHASE_SIZE];
    Delegate<estring_view, const std::vector<estring_view>&> alpn_select_cb;

    explicit TLSContextImpl(TLSVersion ver) { __builtin_trap() /* STUB: not implemented */; }

    ~TLSContextImpl() override { __builtin_trap() /* STUB: not implemented */; }

    static int ctx_alpn_select_cb(SSL* ssl, const unsigned char** out, unsigned char*outlen, const unsigned char* in, unsigned int inlen, void* arg) { __builtin_trap() /* STUB: not implemented */; }

    int set_alpn_select_cb(Delegate<estring_view, const std::vector<estring_view>&> cb) override { __builtin_trap() /* STUB: not implemented */; }

    int set_alpn_protos(const std::vector<estring_view>& protos) override { __builtin_trap() /* STUB: not implemented */; }

    static int pem_password_cb(char* buf, int size, int rwflag, void* ptr) { __builtin_trap() /* STUB: not implemented */; }
    int set_pass_phrase(const char* pass) override { __builtin_trap() /* STUB: not implemented */; }
    int set_cert(const char* cert_str) override { __builtin_trap() /* STUB: not implemented */; }
    int set_pkey(const char* key_str, const char* passphrase) override { __builtin_trap() /* STUB: not implemented */; }

    int set_verify_mode(VerifyMode mode) override { __builtin_trap() /* STUB: not implemented */; }

    int set_ca_cert(const char* ca_cert_str) override { __builtin_trap() /* STUB: not implemented */; }

    int set_ca_file(const char* ca_file, const char* ca_path) override { __builtin_trap() /* STUB: not implemented */; }
};

void __OpenSSLGlobalInit() { __builtin_trap() /* STUB: not implemented */; }

TLSContext* new_tls_context(const char* cert_str, const char* key_str,
                            const char* passphrase, TLSVersion version) { __builtin_trap() /* STUB: not implemented */; }

class TLSSocketStream : public ForwardSocketStream {
public:
    SSL* ssl;
    BIO* ssbio;

#if OPENSSL_VERSION_NUMBER < 0x10100000LL
    static void* BIO_get_data(BIO* b) { __builtin_trap() /* STUB: not implemented */; }

    static void BIO_set_data(BIO* b, void* ptr) { __builtin_trap() /* STUB: not implemented */; }

    static int BIO_get_shutdown(BIO* b) { __builtin_trap() /* STUB: not implemented */; }

    static void BIO_set_shutdown(BIO* b, int num) { __builtin_trap() /* STUB: not implemented */; }

    static int BIO_get_init(BIO* b) { __builtin_trap() /* STUB: not implemented */; }

    static void BIO_set_init(BIO* b, int num) { __builtin_trap() /* STUB: not implemented */; }

    static BIO_METHOD* BIO_meth_new(int type, const char* name) { __builtin_trap() /* STUB: not implemented */; }

    static void BIO_meth_free(BIO_METHOD* bm) { __builtin_trap() /* STUB: not implemented */; }

    static void BIO_meth_set_write(BIO_METHOD* biom,
                                   int (*write)(BIO*, const char*, int)) { __builtin_trap() /* STUB: not implemented */; }

    static void BIO_meth_set_read(BIO_METHOD* biom,
                                  int (*read)(BIO*, char*, int)) { __builtin_trap() /* STUB: not implemented */; }

    static void BIO_meth_set_puts(BIO_METHOD* biom,
                                  int (*puts)(BIO*, const char*)) { __builtin_trap() /* STUB: not implemented */; }

    static void BIO_meth_set_ctrl(BIO_METHOD* biom,
                                  long (*ctrl)(BIO*, int, long, void*)) { __builtin_trap() /* STUB: not implemented */; }

    static void BIO_meth_set_create(BIO_METHOD* biom, int (*create)(BIO*)) { __builtin_trap() /* STUB: not implemented */; }

    static void BIO_meth_set_destroy(BIO_METHOD* biom, int (*destroy)(BIO*)) { __builtin_trap() /* STUB: not implemented */; }

#endif

    static BIO_METHOD* BIO_s_sockstream() { __builtin_trap() /* STUB: not implemented */; }

    static ISocketStream* get_bio_sockstream(BIO* b) { __builtin_trap() /* STUB: not implemented */; }

    static int ssbio_bwrite(BIO* b, const char* buf, int cnt) { __builtin_trap() /* STUB: not implemented */; }

    static int ssbio_bread(BIO* b, char* buf, int cnt) { __builtin_trap() /* STUB: not implemented */; }

    static int ssbio_bputs(BIO* bio, const char* str) { __builtin_trap() /* STUB: not implemented */; }

    static long ssbio_ctrl(BIO* b, int cmd, long num, void* ptr) { __builtin_trap() /* STUB: not implemented */; }

    static int ssbio_create(BIO* bi) { __builtin_trap() /* STUB: not implemented */; }

    static int ssbio_destroy(BIO*) { __builtin_trap() /* STUB: not implemented */; }

    TLSSocketStream(TLSContext* ctx, ISocketStream* stream, SecurityRole r,
                    bool ownership = false)
        : ForwardSocketStream(stream, ownership) { __builtin_trap() /* STUB: not implemented */; }

    ~TLSSocketStream() { __builtin_trap() /* STUB: not implemented */; }

    void deal_error() { __builtin_trap() /* STUB: not implemented */; }

    ssize_t recv(void* buf, size_t cnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t recv(const struct iovec* iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(const void* buf, size_t cnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(const struct iovec* iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t write(const void* buf, size_t cnt) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t writev(const struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t read(void* buf, size_t cnt) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t readv(const struct iovec* iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t sendfile(int fd, off_t offset, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    int shutdown(ShutdownHow) override { __builtin_trap() /* STUB: not implemented */; }

    int close() override { __builtin_trap() /* STUB: not implemented */; }
};

ISocketStream* new_tls_stream(TLSContext* ctx, ISocketStream* base,
                              SecurityRole role, bool ownership) { __builtin_trap() /* STUB: not implemented */; };

void tls_stream_set_hostname(ISocketStream* stream, const char* hostname) { __builtin_trap() /* STUB: not implemented */; }

class TLSSocketClient : public ForwardSocketClient {
public:
    TLSContext* ctx;

    TLSSocketClient(TLSContext* ctx, ISocketClient* underlay, bool ownership)
        : ForwardSocketClient(underlay, ownership), ctx(ctx) { __builtin_trap() /* STUB: not implemented */; }

    virtual ISocketStream* connect(const char* path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    virtual ISocketStream* connect(const EndPoint& remote,
                                   const EndPoint* local) override { __builtin_trap() /* STUB: not implemented */; }
};

ISocketClient* new_tls_client(TLSContext* ctx, ISocketClient* base,
                              bool ownership) { __builtin_trap() /* STUB: not implemented */; }

class TLSSocketServer : public ForwardSocketServer {
public:
    TLSContext* ctx;
    Handler m_handler;

    TLSSocketServer(TLSContext* ctx, ISocketServer* underlay, bool ownership)
        : ForwardSocketServer(underlay, ownership), ctx(ctx) { __builtin_trap() /* STUB: not implemented */; }

    virtual ISocketStream* accept(
        EndPoint* remote_endpoint = nullptr) override { __builtin_trap() /* STUB: not implemented */; }

    int forwarding_handler(ISocketStream* stream) { __builtin_trap() /* STUB: not implemented */; }

    virtual ISocketServer* set_handler(Handler handler) override { __builtin_trap() /* STUB: not implemented */; }
};

ISocketServer* new_tls_server(TLSContext* ctx, ISocketServer* base,
                              bool ownership) { __builtin_trap() /* STUB: not implemented */; }

estring_view tls_stream_get_alpn_selected(ISocketStream* stream) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace net
}  // namespace photon
