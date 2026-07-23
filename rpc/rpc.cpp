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

#include "rpc.h"
#include "out-of-order-execution.h"
#include <unordered_map>
#include <netinet/tcp.h>
#include <photon/thread/thread11.h>
#include <photon/thread/thread-pool.h>
#include <photon/common/intrusive_list.h>
#include <photon/common/utility.h>
#include <photon/common/alog.h>
#include <photon/common/timeout.h>
#include <photon/common/expirecontainer.h>
#include <photon/net/socket.h>
#include <photon/net/security-context/tls-stream.h>

using namespace std;

namespace photon {
namespace rpc {

    class StubImpl : public Stub
    {
    public:
        Header m_header;
        IStream* m_stream;
        OutOfOrder_Execution_Engine* m_engine = new_ooo_execution_engine();
        bool m_ownership;
        photon::rwlock m_rwlock;
        StubImpl(IStream* s, bool ownership = false) :
            m_stream(s), m_ownership(ownership) { __builtin_trap() /* STUB: not implemented */; }
        virtual ~StubImpl() override
        { __builtin_trap() /* STUB: not implemented */; }

        IStream* get_stream() override { __builtin_trap() /* STUB: not implemented */; }
        int set_stream(IStream* stream) override { __builtin_trap() /* STUB: not implemented */; }
        int get_queue_count() override { __builtin_trap() /* STUB: not implemented */; }
        int do_send(OutOfOrderContext* args_)
        { __builtin_trap() /* STUB: not implemented */; }
        int do_recv_header(OutOfOrderContext* args_)
        { __builtin_trap() /* STUB: not implemented */; }
        int do_recv_body(OutOfOrderContext* args_)
        { __builtin_trap() /* STUB: not implemented */; }
        struct OooArgs : public OutOfOrderContext
        {
            union
            {
                ssize_t RET;
                FunctionID function;
            };
            iovector *request, *response;
            OooArgs(StubImpl* stub, FunctionID function, iovector* req, iovector* resp, Timeout timeout_)
            { __builtin_trap() /* STUB: not implemented */; }
        };

        int do_call(FunctionID function, iovector* request, iovector* response, Timeout tmo) override { __builtin_trap() /* STUB: not implemented */; }
    };
    Stub* new_rpc_stub(IStream* stream, bool ownership)
    { __builtin_trap() /* STUB: not implemented */; }

    static constexpr uint32_t MAX_RPC_MESSAGE_SIZE = 64 * 1024 * 1024; // 64MB

    class SkeletonImpl final: public Skeleton
    {
    public:
        unordered_map<uint64_t, Function> m_map;
        virtual int add_function(FunctionID func_id, Function func) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int remove_function(FunctionID func_id) override
        { __builtin_trap() /* STUB: not implemented */; }
        Notifier stream_accept_notify, stream_close_notify;
        virtual int set_accept_notify(Notifier notifier) override { __builtin_trap() /* STUB: not implemented */; }
        virtual int set_close_notify(Notifier notifier) override { __builtin_trap() /* STUB: not implemented */; }
        IOAlloc m_allocator;
        virtual void set_allocator(IOAlloc allocator) override
        { __builtin_trap() /* STUB: not implemented */; }
        struct Context
        {
            Header header;
            Function func;
            IOVector request;
            IStream* stream;
            SkeletonImpl* sk;
            bool got_it;
            int* stream_serv_count;
            photon::condition_variable *stream_cv;
            photon::mutex* w_lock;

            Context(SkeletonImpl* sk, IStream* s) :
                request(sk->m_allocator), stream(s), sk(sk) { __builtin_trap() /* STUB: not implemented */; }

            Context(Context&& rhs) : request(std::move(rhs.request))
            { __builtin_trap() /* STUB: not implemented */; }

            int read_request()
            { __builtin_trap() /* STUB: not implemented */; }
            int serve_request()
            { __builtin_trap() /* STUB: not implemented */; }
            int response_sender(iovector* resp)
            { __builtin_trap() /* STUB: not implemented */; }
        };
        condition_variable m_cond_served;
        struct ThreadLink : public intrusive_list_node<ThreadLink>
        {
            photon::thread* thread = photon::CURRENT;
        };
        intrusive_list<ThreadLink> m_list;  // Stores the thread ID of every stream
        uint64_t m_serving_count = 0;
        bool m_running = true;
        photon::ThreadPoolBase *m_thread_pool;
        virtual int serve(IStream* stream) override
        { __builtin_trap() /* STUB: not implemented */; }
        static void* async_serve(void* args_)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int shutdown(bool no_more_requests) override { __builtin_trap() /* STUB: not implemented */; }
        int shutdown_no_wait() override { __builtin_trap() /* STUB: not implemented */; }
        virtual ~SkeletonImpl() { __builtin_trap() /* STUB: not implemented */; }
        explicit SkeletonImpl(uint32_t pool_size = 128) :
              m_thread_pool(photon::new_thread_pool(pool_size)) { __builtin_trap() /* STUB: not implemented */; }
    };
    Skeleton* new_skeleton(uint32_t pool_size)
    { __builtin_trap() /* STUB: not implemented */; }

    class StubPoolImpl : public StubPool {
    public:
        explicit StubPoolImpl(uint64_t expiration, uint64_t timeout,
                              std::shared_ptr<net::ISocketClient> socket_client = nullptr)
            : m_socket_client(std::move(socket_client)) { __builtin_trap() /* STUB: not implemented */; }

        ~StubPoolImpl() { __builtin_trap() /* STUB: not implemented */; }

        Stub* get_stub(const net::EndPoint& endpoint, bool tls) override { __builtin_trap() /* STUB: not implemented */; }

        int put_stub(const net::EndPoint& endpoint, bool immediately) override { __builtin_trap() /* STUB: not implemented */; }

        Stub* acquire(const net::EndPoint& endpoint) override { __builtin_trap() /* STUB: not implemented */; }

        uint64_t get_timeout() const override { __builtin_trap() /* STUB: not implemented */; }

    protected:
        net::ISocketStream* get_socket(const net::EndPoint& ep, bool tls) const { __builtin_trap() /* STUB: not implemented */; }

        ObjectCache<net::EndPoint, rpc::Stub*>* m_pool;
        std::shared_ptr<net::ISocketClient> m_socket_client;
        net::TLSContext* tls_ctx = nullptr;
    };

    // dummy pool, for unix domain socket connection to only one point only
    // so no-mather what connection in, gets domain socket
    class UDSStubPoolImpl : public StubPoolImpl {
    public:
        explicit UDSStubPoolImpl(const char* path, uint64_t expiration,
                                 uint64_t timeout)
            : StubPoolImpl(expiration, timeout),
              m_path(path), m_client(net::new_uds_client()) { __builtin_trap() /* STUB: not implemented */; }

        ~UDSStubPoolImpl() { __builtin_trap() /* STUB: not implemented */; }

        Stub* get_stub(const net::EndPoint& endpoint, bool) override { __builtin_trap() /* STUB: not implemented */; }

    protected:
        std::string m_path;
        net::ISocketClient * m_client;
    };

    StubPool* new_stub_pool(uint64_t expiration, uint64_t timeout,
                            std::shared_ptr<net::ISocketClient> socket_client) { __builtin_trap() /* STUB: not implemented */; }

    StubPool* new_uds_stub_pool(const char* path, uint64_t expiration,
                                uint64_t timeout) { __builtin_trap() /* STUB: not implemented */; }
    }  // namespace rpc
}
