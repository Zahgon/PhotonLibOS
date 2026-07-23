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

#include "sasl-stream.h"

#include <photon/common/alog.h>
#include <photon/common/iovector.h>
#include <photon/net/socket.h>
#include <photon/net/basic_socket.h>

#include "../base_socket.h"

namespace photon {
namespace net {

enum class SecurityRole {
    Client = 1,
    Server = 2,
};
constexpr size_t TOKEN_SIZE = 8 * 1024;

static int delegate_callback(Gsasl *ctx, Gsasl_session *sctx, Gsasl_property prop) { __builtin_trap() /* STUB: not implemented */; }

class SaslSessionImpl : public SaslSession {
  public:
    Gsasl *ctx = nullptr;
    Gsasl_session *session = nullptr;
    const char *mech;
    SecurityRole role;
    Gsasl_auth_cb auth_cb;
    Gsasl_prep_cb prep_cb;
    bool inited = false;

    SaslSessionImpl(const char *mech, SecurityRole r, Gsasl_auth_cb auth_cb, Gsasl_prep_cb prep_cb)
        : mech(mech), role(r), auth_cb(auth_cb), prep_cb(prep_cb) { __builtin_trap() /* STUB: not implemented */; }
    SaslSessionImpl(const SaslSessionImpl &) = delete;
    SaslSessionImpl(SaslSessionImpl &&) = delete;
    SaslSessionImpl &operator=(const SaslSessionImpl &) = delete;
    SaslSessionImpl &operator=(SaslSessionImpl &&) = delete;
    ~SaslSessionImpl() override { __builtin_trap() /* STUB: not implemented */; }

    void property_set(Gsasl_property prop, const char *data) override { __builtin_trap() /* STUB: not implemented */; }

  private:
    bool initGsaslCtx() { __builtin_trap() /* STUB: not implemented */; }
};

SaslSession *new_sasl_client_session(const char *mech, Gsasl_auth_cb auth_cb,
                                     Gsasl_prep_cb prep_cb) { __builtin_trap() /* STUB: not implemented */; }

SaslSession *new_sasl_server_session(const char *mech, Gsasl_auth_cb auth_cb,
                                     Gsasl_prep_cb prep_cb) { __builtin_trap() /* STUB: not implemented */; }
class SaslSocketStream : public ForwardSocketStream {
  private:
    SaslSessionImpl *sasl_session;
    Gsasl_qop qop = Gsasl_qop::GSASL_QOP_AUTH;
    char *saslmsg;
    size_t saslmsg_size;
    char *decodebuf = nullptr;
    size_t decodebuf_start = 0;
    size_t decodebuf_finish = 0;

  public:
    SaslSocketStream(SaslSessionImpl *session, ISocketStream *stream, bool ownership)
        : ForwardSocketStream(stream, ownership), sasl_session(session) { __builtin_trap() /* STUB: not implemented */; }

    ~SaslSocketStream() { __builtin_trap() /* STUB: not implemented */; }

    bool initSasl() { __builtin_trap() /* STUB: not implemented */; }

    ssize_t recv(void *buf, size_t cnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t recv(const struct iovec *iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(const void *buf, size_t cnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t send(const struct iovec *iov, int iovcnt, int flags = 0) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t write(const void *buf, size_t cnt) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t writev(const struct iovec *iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t read(void *buf, size_t cnt) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t readv(const struct iovec *iov, int iovcnt) override { __builtin_trap() /* STUB: not implemented */; }

    ssize_t sendfile(int fd, off_t offset, size_t count) override { __builtin_trap() /* STUB: not implemented */; }

    int close() override { __builtin_trap() /* STUB: not implemented */; }

  private:
    int do_send(const void *buf, size_t cnt) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t read_more(void *userbuf, size_t cnt) { __builtin_trap() /* STUB: not implemented */; }

    ssize_t do_recv(void *buf, size_t cnt) { __builtin_trap() /* STUB: not implemented */; }
};

ISocketStream *new_sasl_stream(SaslSession *session, ISocketStream *stream,
                                    bool ownership) { __builtin_trap() /* STUB: not implemented */; }

class SaslSocketClient : public ForwardSocketClient {
  public:
    SaslSessionImpl *session;

    SaslSocketClient(SaslSessionImpl* session, ISocketClient* underlay, bool ownership)
            : ForwardSocketClient(underlay, ownership), session(session) { __builtin_trap() /* STUB: not implemented */; }
    virtual ISocketStream *connect(const char *path, size_t count) override { __builtin_trap() /* STUB: not implemented */; }
    virtual ISocketStream* connect(const EndPoint& remote,
                                   const EndPoint* local) override { __builtin_trap() /* STUB: not implemented */; }
};

ISocketClient *new_sasl_client(SaslSession *session, ISocketClient *base,
                                    bool ownership) { __builtin_trap() /* STUB: not implemented */; }

class SaslSocketServer : public ForwardSocketServer {
public:
    SaslSessionImpl* session;
    Handler m_handler;

    SaslSocketServer(SaslSessionImpl* session, ISocketServer* underlay, bool ownership)
            : ForwardSocketServer(underlay, ownership), session(session) { __builtin_trap() /* STUB: not implemented */; }

    virtual ISocketStream* accept(EndPoint* remote_endpoint = nullptr) override { __builtin_trap() /* STUB: not implemented */; }

    int forwarding_handler(ISocketStream* stream) { __builtin_trap() /* STUB: not implemented */; }

    virtual ISocketServer* set_handler(Handler handler) override { __builtin_trap() /* STUB: not implemented */; }
};

ISocketServer *new_sasl_server(SaslSession *session, ISocketServer *base,
                                    bool ownership) { __builtin_trap() /* STUB: not implemented */; }

}
}
