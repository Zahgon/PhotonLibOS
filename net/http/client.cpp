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

#include "client.h"
#include <bitset>
#include <algorithm>
#include <random>
#include <photon/common/alog-stdstring.h>
#include <photon/common/iovector.h>
#include <photon/common/string_view.h>
#include <photon/net/socket.h>
#include <photon/net/security-context/tls-stream.h>
#include <photon/net/utils.h>
#include <photon/photon.h>

namespace photon {
namespace net {
namespace http {
static const uint64_t kDNSCacheLife = 3600ULL * 1000 * 1000;
static constexpr char USERAGENT[] = "PhotonLibOS_HTTP";


class PooledDialer {
public:
    net::TLSContext* tls_ctx = nullptr;
    std::unique_ptr<ISocketClient> tcpsock;
    std::unique_ptr<ISocketClient> tlssock;
    std::unique_ptr<ISocketClient> udssock;
    std::unique_ptr<Resolver> resolver;
    photon::mutex init_mtx;
    bool initialized = false;
    bool tls_ctx_ownership = false;

    // If there is a photon thread switch during construction, the constructor might be called
    // multiple times, even for a thread_local instance. Therefore, ensure that there is no photon
    // thread switch inside the constructor. Place the initialization work in init() and ensure it
    // is initialized only once.
    int init(TLSContext *_tls_ctx, std::vector<IPAddr> &src_ips) { __builtin_trap() /* STUB: not implemented */; }

    void at_photon_fini() { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* dial(std::string_view host, uint16_t port, bool secure,
                             uint64_t timeout = -1ULL);

    template <typename T>
    ISocketStream* dial(const T& x, uint64_t timeout = -1ULL) { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* dial(std::string_view uds_path, uint64_t timeout = -1ULL);
};

ISocketStream* PooledDialer::dial(std::string_view host, uint16_t port, bool secure, uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }

ISocketStream* PooledDialer::dial(std::string_view uds_path, uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }

constexpr uint64_t code3xx() { return {}; }
template<typename...Ts>
constexpr uint64_t code3xx(uint64_t x, Ts...xs)
{ return {}; }
constexpr static std::bitset<10>
    code_redirect_verb(code3xx(300, 301, 302, 307, 308));

static constexpr size_t kMinimalHeadersSize = 8 * 1024 - 1;

void Client::set_proxy(std::string_view proxy) { __builtin_trap() /* STUB: not implemented */; }

enum RoundtripStatus {
    ROUNDTRIP_SUCCESS,
    ROUNDTRIP_FAILED,
    ROUNDTRIP_REDIRECT,
    ROUNDTRIP_NEED_RETRY,
    ROUNDTRIP_FORCE_RETRY,
    ROUNDTRIP_FAST_RETRY,
};

class ClientImpl : public Client {
public:
    CommonHeaders<> m_common_headers;
    TLSContext *m_tls_ctx;
    ICookieJar *m_cookie_jar;
    ClientImpl(ICookieJar *cookie_jar, TLSContext *tls_ctx) :
        m_tls_ctx(tls_ctx),
        m_cookie_jar(cookie_jar) { __builtin_trap() /* STUB: not implemented */; }
    PooledDialer& get_dialer() { __builtin_trap() /* STUB: not implemented */; }

    using SocketStream_ptr = std::unique_ptr<ISocketStream>;
    int redirect(Operation* op) { __builtin_trap() /* STUB: not implemented */; }

    int do_roundtrip(Operation* op, Timeout tmo) { __builtin_trap() /* STUB: not implemented */; }

    int call(Operation* /*IN, OUT*/ op) override { __builtin_trap() /* STUB: not implemented */; }

    ISocketStream* native_connect(std::string_view host, uint16_t port, bool secure, uint64_t timeout) override { __builtin_trap() /* STUB: not implemented */; }

    CommonHeaders<>* common_headers() override { __builtin_trap() /* STUB: not implemented */; }
};

Client* new_http_client(ICookieJar *cookie_jar, TLSContext *tls_ctx) { __builtin_trap() /* STUB: not implemented */; }

} // namespace http
} // namespace net
} // namespace photon
