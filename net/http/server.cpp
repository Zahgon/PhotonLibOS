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

#include "server.h"
#include <string>
#include <fcntl.h>
#include <vector>
#include <sys/stat.h>
#include <photon/net/socket.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/estring.h>
#include <photon/fs/filesystem.h>
#include <photon/fs/httpfs/httpfs.h>
#include <photon/fs/range-split.h>
#include <photon/common/intrusive_list.h>
#include <photon/thread/thread11.h>
#include "url.h"
#include "client.h"
#include "message.h"
#include "body.h"
#include <atomic>


#ifndef MSG_MORE
# define MSG_MORE 0
#endif

namespace photon {
namespace net {
namespace http {

class HTTPServerImpl : public HTTPServer {
public:
    struct SockItem: public intrusive_list_node<SockItem> {
        SockItem(net::ISocketStream* sock): sock(sock) { __builtin_trap() /* STUB: not implemented */; }
        net::ISocketStream* sock = nullptr;
    };

    struct HandlerRecord {
        estring pattern;
        HTTPHandler* obj;
        bool ownership;
        DelegateHTTPHandler handler;
        int handle(Request &req, Response &resp) { __builtin_trap() /* STUB: not implemented */; }
    };

    enum class Status {
        running = 1,
        stopping = 2,
    } status = Status::running;

    HandlerRecord m_default_handler = {"", nullptr, false, {this, &HTTPServerImpl::not_found_handler}};
    std::atomic<uint64_t> m_workers{0};
    intrusive_list<SockItem> m_connection_list;
    photon::spinlock m_connection_list_lock;
    std::vector<HandlerRecord> m_handlers;

    HTTPServerImpl() { __builtin_trap() /* STUB: not implemented */; }
    ~HTTPServerImpl() { __builtin_trap() /* STUB: not implemented */; }

    int not_found_handler(Request &req, Response &resp, std::string_view) { __builtin_trap() /* STUB: not implemented */; }

    int mux_handler(Request &req, Response &resp) { __builtin_trap() /* STUB: not implemented */; }

    int handle_connection(net::ISocketStream* sock) override { __builtin_trap() /* STUB: not implemented */; }

    void add_handler(DelegateHTTPHandler handler, std::string_view pattern) override { __builtin_trap() /* STUB: not implemented */; }
    void add_handler(HTTPHandler* handler, bool ownership, std::string_view pattern) override { __builtin_trap() /* STUB: not implemented */; }
};


class FsHandler : public HTTPHandler {
public:
    fs::IFileSystem* m_fs;

    FsHandler(fs::IFileSystem* fs): m_fs(fs) { __builtin_trap() /* STUB: not implemented */; }

    void failed_resp(Response &resp, int result = 404) { __builtin_trap() /* STUB: not implemented */; }
    int handle_request(Request &req, Response &resp, std::string_view prefix) override { __builtin_trap() /* STUB: not implemented */; }
};

class ProxyHandler : public HTTPHandler {
public:
    Director m_director;
    Modifier m_modifier;
    Client* m_client;
    bool m_client_ownership;
    ProxyHandler(Director cb_director, Modifier cb_modifier, Client* client, bool client_ownership):
        m_director(cb_director), m_modifier(cb_modifier),
        m_client(client), m_client_ownership(client_ownership) { __builtin_trap() /* STUB: not implemented */; }

    ~ProxyHandler() { __builtin_trap() /* STUB: not implemented */; }

    int handle_request(Request &req, Response &resp, std::string_view) override { __builtin_trap() /* STUB: not implemented */; }
};

class ForwardProxyHandler: public ProxyHandler {
public:
    ForwardProxyHandler(Client* client, bool client_ownership):
        ProxyHandler({this, &default_forward_proxy_director},
                     {this, &default_forward_proxy_modifier},
                     client, client_ownership) { __builtin_trap() /* STUB: not implemented */; }

    int tunnel_copy(ISocketStream *src, ISocketStream *dst) { __builtin_trap() /* STUB: not implemented */; }

    int handle_request(Request &req, Response &resp, std::string_view prefix) override { __builtin_trap() /* STUB: not implemented */; }

    static int default_forward_proxy_director(void*, Request &src, Request &dst) { __builtin_trap() /* STUB: not implemented */; }

    static int default_forward_proxy_modifier(void*, Response &src, Response &dst) { __builtin_trap() /* STUB: not implemented */; }
};


HTTPServer* new_http_server() { __builtin_trap() /* STUB: not implemented */; }

HTTPHandler* new_fs_handler(fs::IFileSystem* fs) { __builtin_trap() /* STUB: not implemented */; }

HTTPHandler* new_proxy_handler(Director cb_director, Modifier cb_modifier, Client* client, bool client_ownership) { __builtin_trap() /* STUB: not implemented */; }

HTTPHandler* new_default_forward_proxy_handler(uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }


} // namespace http
} // namespace net
} // namespace photon
