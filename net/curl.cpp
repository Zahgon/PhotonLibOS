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

#include <curl/curl.h>
#include <openssl/err.h>
#include <shared_mutex>
#include <vector>
#include <memory>
#include <sstream>

#include <photon/common/alog.h>
#include <photon/common/event-loop.h>
#include <photon/io/fd-events.h>
#include <photon/thread/thread11.h>
#include <photon/thread/timer.h>
#include <photon/common/timeout.h>
#include <photon/common/utility.h>
#include <photon/net/security-context/tls-stream.h>
#include "../io/reset_handle.h"

namespace photon {
namespace net {
static constexpr int poll_size = 16;

class cURLLoop;
struct CurlThCtx {
    photon::Timer* g_timer = nullptr;
    CURLM* g_libcurl_multi = nullptr;
    photon::CascadingEventEngine* g_poller = nullptr;
    cURLLoop* g_loop = nullptr;
};

struct CurlCallCtx {
    photon::thread* th = nullptr;
    bool canceled = false;
};

struct CurlRequestPrivateData {
    photon::semaphore sem{0};
    CURLcode ret_code = CURLcode::CURLE_OK;
};

__thread CurlThCtx cctx;
static CURLcode global_initialized;
static int do_action(curl_socket_t fd, int event) { __builtin_trap() /* STUB: not implemented */; }
int curl_perform(CURL* curl, uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }
static uint64_t on_timer(void* = nullptr) { __builtin_trap() /* STUB: not implemented */; }
/* CURLMOPT_TIMERFUNCTION */
static int timer_cb(CURLM*, long timeout_ms, void*) { __builtin_trap() /* STUB: not implemented */; }

/* CURLMOPT_SOCKETFUNCTION */
static int sock_cb(CURL* curl, curl_socket_t fd, int event, void*, void*) { __builtin_trap() /* STUB: not implemented */; }

class cURLLoop : public Object {
public:
    cURLLoop()
        : loop(new_event_loop({this, &cURLLoop::wait_fds},
                              {this, &cURLLoop::on_poll})) { __builtin_trap() /* STUB: not implemented */; }

    ~cURLLoop() override { __builtin_trap() /* STUB: not implemented */; }

    void start() { __builtin_trap() /* STUB: not implemented */; }

    void stop() { __builtin_trap() /* STUB: not implemented */; }

    photon::thread* loop_thread() { __builtin_trap() /* STUB: not implemented */; }

protected:
    EventLoop* loop;
    int cnt;
    uint64_t cbs[poll_size];

    int wait_fds(EventLoop*) { __builtin_trap() /* STUB: not implemented */; }

    int on_poll(EventLoop*) { __builtin_trap() /* STUB: not implemented */; }
};

// CAUTION: this feature is incomplete in curl
int libcurl_set_pipelining(long val) { __builtin_trap() /* STUB: not implemented */; }

int libcurl_set_maxconnects(long val) { __builtin_trap() /* STUB: not implemented */; }

__attribute__((constructor)) void global_init() { __builtin_trap() /* STUB: not implemented */; }

// Fuction defined in tls-stream.
void __OpenSSLGlobalInit();

// Since global cleanup will cleanup openssl
// it needs mutex_buf, which will be destructed before global fini
// Considering destructor always called just before process exit
// even do not cleanup, memories will be released after process exit

// __attribute__((destructor)) void global_fini() {
//     curl_global_cleanup();
// }

class CurlResetHandle : public ResetHandle {
     int reset() override { __builtin_trap() /* STUB: not implemented */; }
};
static thread_local CurlResetHandle *reset_handler = nullptr;
void libcurl_fini();

int libcurl_init(long flags, long pipelining, long maxconn) { __builtin_trap() /* STUB: not implemented */; }
void libcurl_fini() { __builtin_trap() /* STUB: not implemented */; }

std::string url_escape(const char* str) { __builtin_trap() /* STUB: not implemented */; }

std::string url_unescape(const char* str) { __builtin_trap() /* STUB: not implemented */; }
}  // namespace net
}
