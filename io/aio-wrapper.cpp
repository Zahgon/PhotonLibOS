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

#include "aio-wrapper.h"
#include <stdlib.h>
#include <inttypes.h>
#include <string.h>
#include <errno.h>
#include <assert.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/eventfd.h>
#include <sys/uio.h>
#include <signal.h>
#include <fcntl.h>
#include <aio.h>
#include <libaio.h>
#include <memory>
#include "../thread/thread.h"
#include "fd-events.h"
#include "../common/utility.h"
#include "../common/alog.h"
#include "reset_handle.h"

namespace photon
{
    constexpr static int IODEPTH_MAX = 2048;
    struct libaio_ctx_t
    {
        int evfd = -1, running = 0, iodepth = 32;
        io_context_t aio_ctx = {0};
        thread* polling_thread = nullptr;
        condition_variable cond;
    };
    static __thread libaio_ctx_t* libaio_ctx = nullptr;

    template<typename F>
    ssize_t have_n_try(const F& f, const char* name, ssize_t error_level = 0)
    { __builtin_trap() /* STUB: not implemented */; }

#define HAVE_N_TRY_(func, args, error_level) have_n_try( \
    [&]() __INLINE__ { return func args; }, #func, error_level)

#define HAVE_N_TRY(func, args) HAVE_N_TRY_(func, args, 0)

    struct libaiocb : public iocb
    {
        ssize_t ioret;
        void cancel()
        { __builtin_trap() /* STUB: not implemented */; }
        ssize_t submit_and_wait(uint64_t timedout = -1)
        { __builtin_trap() /* STUB: not implemented */; }
        template<typename F, typename... ARGS>
        ssize_t asyncio(F io_prep, ARGS... args)
        { __builtin_trap() /* STUB: not implemented */; }
    };

    static int my_io_getevents(long min_nr, long nr, struct io_event *events)
    { __builtin_trap() /* STUB: not implemented */; }

    static void resume_libaio_requesters()
    { __builtin_trap() /* STUB: not implemented */; }

    static uint64_t wait_for_events()
    { __builtin_trap() /* STUB: not implemented */; }

    static void* libaio_polling(void*)
    { __builtin_trap() /* STUB: not implemented */; }

    struct posix_aiocb : public aiocb
    {
        thread* th;
        ssize_t ioret;
        posix_aiocb(int fd)
        { __builtin_trap() /* STUB: not implemented */; }
        static void aio_completion_handler( sigval_t sigval )
        { __builtin_trap() /* STUB: not implemented */; }
        template<typename F, typename...ARGS>
        ssize_t async_perform(F iofunc, ARGS...args)
        { __builtin_trap() /* STUB: not implemented */; }
        void prep_io(void *buf, size_t count, off_t offset)
        { __builtin_trap() /* STUB: not implemented */; }
        ssize_t pread(void *buf, size_t count, off_t offset)
        { __builtin_trap() /* STUB: not implemented */; }
        ssize_t pwrite(void *buf, size_t count, off_t offset)
        { __builtin_trap() /* STUB: not implemented */; }
        int fsync()         { __builtin_trap() /* STUB: not implemented */; }
        int fdatasync()     { __builtin_trap() /* STUB: not implemented */; }
    };
    class Counter
    {
    public:
        int& c;
        Counter(int& c) : c(c) { __builtin_trap() /* STUB: not implemented */; }
        ~Counter() { __builtin_trap() /* STUB: not implemented */; }
    };
    ssize_t libaio_pread(int fd, void *buf, size_t count, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t libaio_preadv(int fd, const struct iovec *iov, int iovcnt, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t libaio_pwrite(int fd, const void *buf, size_t count, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t libaio_pwritev(int fd, const struct iovec *iov, int iovcnt, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    /*
    int libaio_fsync(int fd)
    {
        Counter<__LINE__> c;
        return (int)libaiocb().asyncio(&io_prep_fsync, fd);
    }
    */
    ssize_t posixaio_pread(int fd, void *buf, size_t count, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t posixaio_pwrite(int fd, const void *buf, size_t count, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    int posixaio_fsync(int fd)
    { __builtin_trap() /* STUB: not implemented */; }
    int posixaio_fdatasync(int fd)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t posixaio::preadv(int fd, const struct iovec *iov, int iovcnt, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }
    ssize_t posixaio::pwritev(int fd, const struct iovec *iov, int iovcnt, off_t offset)
    { __builtin_trap() /* STUB: not implemented */; }

    class AioResetHandle : public ResetHandle {
        int reset() override { __builtin_trap() /* STUB: not implemented */; }
    };
    static thread_local AioResetHandle *reset_handler = nullptr;

    int libaio_wrapper_init(int iodepth)
    { __builtin_trap() /* STUB: not implemented */; }

    int libaio_wrapper_fini()
    { __builtin_trap() /* STUB: not implemented */; }
}
