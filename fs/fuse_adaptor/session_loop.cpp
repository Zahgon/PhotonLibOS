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
#include "session_loop.h"


#if FUSE_USE_VERSION >= 30
#include <fuse3/fuse_lowlevel.h>
#else
#include <fuse/fuse_lowlevel.h>
#endif

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#include <vector>
#include <tuple>
#include <unordered_set>

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif
#include <sys/ioctl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

#include <photon/common/alog.h>
#include <photon/io/fd-events.h>
#include <photon/thread/thread.h>
#include <photon/thread/thread11.h>
#include <photon/thread/thread-local.h>
#include <photon/thread/thread-pool.h>
#include <photon/common/event-loop.h>
#include <photon/io/iouring-wrapper.h>

namespace photon {
namespace fs {

#if FUSE_USE_VERSION >= 30
struct fuse_pipe {
    size_t size;
    int pipefd[2] = {-1, -1};
    ssize_t flush() { __builtin_trap() /* STUB: not implemented */; }

    int setup() { __builtin_trap() /* STUB: not implemented */; }

    int setdown() { __builtin_trap() /* STUB: not implemented */; }
};

int fuse_session_receive_splice(
        struct fuse_session *se,
        struct fuse_buf *buf,
        struct fuse_pipe *iopipe,
        int fd) { __builtin_trap() /* STUB: not implemented */; }

int fuse_session_receive_splice(
        struct fuse_session *se,
        struct fuse_buf *buf,
        struct fuse_pipe *iopipe) { __builtin_trap() /* STUB: not implemented */; }

int fuse_session_receive_fd(
        struct fuse_session *se,
        struct fuse_buf *buf,
        int fd) { __builtin_trap() /* STUB: not implemented */; }

int fuse_session_receive_uring_splice(struct fuse_session *se, struct fuse_buf *buf,
        int fd, struct fuse_pipe *iopipe, CascadingEventEngine *cee) { __builtin_trap() /* STUB: not implemented */; }
#endif

class EPollSessionLoop : public FuseSessionLoop {
private:
    loop_args args_;
    struct fuse_session *se;
#if FUSE_USE_VERSION < FUSE_MAKE_VERSION(3, 0)
    struct fuse_chan *ch;
    size_t bufsize = 0;
    IdentityPool<void, 32> bufpool;
#else
    IdentityPool<struct fuse_buf, 32> bufpool;
    IdentityPool<struct fuse_pipe, 32> pipepool;
#endif
    ThreadPool<32> threadpool;
    EventLoop *loop;
    int ref = 1;
    condition_variable cond;

    int wait_for_readable(EventLoop *) { __builtin_trap() /* STUB: not implemented */; }

    static void *fuse_do_work(void *args) { __builtin_trap() /* STUB: not implemented */; }

    int on_accept(EventLoop *) { __builtin_trap() /* STUB: not implemented */; }

#if FUSE_USE_VERSION < FUSE_MAKE_VERSION(3, 0)
    int bufctor(void **buf) { __builtin_trap() /* STUB: not implemented */; }

    int bufdtor(void *buf) { __builtin_trap() /* STUB: not implemented */; }
#else
    int bufctor(struct fuse_buf **pbuf) { __builtin_trap() /* STUB: not implemented */; }

    int bufdtor(struct fuse_buf *fbuf) { __builtin_trap() /* STUB: not implemented */; }
#endif

public:
   explicit EPollSessionLoop(struct fuse_session *session)
        : se(session),
#if FUSE_USE_VERSION < FUSE_MAKE_VERSION(3, 0)
          ch(fuse_session_next_chan(se, NULL)),
          bufsize(fuse_chan_bufsize(ch)),
#endif
          bufpool({this, &EPollSessionLoop::bufctor},
                  {this, &EPollSessionLoop::bufdtor}),
          threadpool(),
          loop(new_event_loop({this, &EPollSessionLoop::wait_for_readable},
                              {this, &EPollSessionLoop::on_accept})) {}

    int init(const loop_args &args) { __builtin_trap() /* STUB: not implemented */; }

    ~EPollSessionLoop() { __builtin_trap() /* STUB: not implemented */; }

    void run() { __builtin_trap() /* STUB: not implemented */; }
};

FuseSessionLoop* new_epoll_session_loop(struct fuse_session *se, loop_args args) { __builtin_trap() /* STUB: not implemented */; }


#if FUSE_USE_VERSION >= FUSE_MAKE_VERSION(3, 0)

#define FUSE_DEV_IOC_MAGIC  229
#define FUSE_DEV_IOC_CLONE  _IOR(FUSE_DEV_IOC_MAGIC, 0, uint32_t)

static photon::thread_local_ptr<int> iofd;
static photon::thread_local_ptr<struct fuse_pipe> iopipe;

static ssize_t custom_writev(int fd, struct iovec *iov, int count, void *userdata)
{ __builtin_trap() /* STUB: not implemented */; }

static ssize_t custom_read(int fd, void *buf, size_t len, void *userdata)
{ __builtin_trap() /* STUB: not implemented */; }

static ssize_t custom_splice_receive(
    int fdin, off_t *offin,
    int fdout, off_t *offout, size_t len,
    unsigned int flags, void *userdata)
{ __builtin_trap() /* STUB: not implemented */; }

static ssize_t custom_splice_send(
    int fdin, off_t *offin,
    int fdout, off_t *offout, size_t len,
    unsigned int flags, void *userdata)
{ __builtin_trap() /* STUB: not implemented */; }

class SyncSessionLoop : public FuseSessionLoop {
public:
    int init(const loop_args &args) { __builtin_trap() /* STUB: not implemented */; }

    explicit SyncSessionLoop(struct fuse_session *se)
        : se_(se),
          blk_fd_(-1),
          nonblk_fd_(-1),
          max_workers_(32),
          waitting_(false) { __builtin_trap() /* STUB: not implemented */; }

    void run() { __builtin_trap() /* STUB: not implemented */; }

    ~SyncSessionLoop() { __builtin_trap() /* STUB: not implemented */; }

    static int set_custom_io(struct fuse_session *se) { __builtin_trap() /* STUB: not implemented */; }

private:
    loop_args args_;
    struct fuse_session *se_;
    int blk_fd_;
    int nonblk_fd_;
    int max_workers_;
    bool waitting_;
    std::vector<photon::thread *> workers_;
    std::unordered_set<int>idlers_;
    photon::semaphore sem_;

    void wait_all_fini() { __builtin_trap() /* STUB: not implemented */; }

    int set_fd() { __builtin_trap() /* STUB: not implemented */; }

    void *fuse_do_work(int id) { __builtin_trap() /* STUB: not implemented */; }
};

FuseSessionLoop *new_sync_session_loop(struct fuse_session *se, loop_args args) { __builtin_trap() /* STUB: not implemented */; }

int set_sync_custom_io(struct fuse_session *se) { __builtin_trap() /* STUB: not implemented */; }

static thread_local CascadingEventEngine *IOengine = nullptr;
static ssize_t custom_iou_writev(int fd, struct iovec *iov, int count, void *userdata);
static ssize_t custom_iou_read(int fd, void *buf, size_t len, void *userdata);

class IouringSessionLoop : public FuseSessionLoop {
public:
    explicit IouringSessionLoop(struct fuse_session *se)
        : se_(se),
          max_workers_(32),
          poller_(nullptr) { __builtin_trap() /* STUB: not implemented */; }

    ~IouringSessionLoop() { __builtin_trap() /* STUB: not implemented */; }

    int init(const loop_args &args) { __builtin_trap() /* STUB: not implemented */; }

    void run() { __builtin_trap() /* STUB: not implemented */; }

    static int set_custom_io(struct fuse_session *se) { __builtin_trap() /* STUB: not implemented */; }

    static thread_local int io_fd;

private:
    loop_args args_;
    struct fuse_session *se_;
    int max_workers_;
    std::vector<photon::thread *> workers_;
    photon::thread * poller_;
    photon::semaphore sem_;
    CascadingEventEngine *io_engine_;

    void wait_all_fini() { __builtin_trap() /* STUB: not implemented */; }

    int set_fd() { __builtin_trap() /* STUB: not implemented */; }

    void *fuse_do_work() { __builtin_trap() /* STUB: not implemented */; }

    void *fuse_do_poll() { __builtin_trap() /* STUB: not implemented */; }
};

thread_local int IouringSessionLoop::io_fd = -1;

ssize_t custom_iou_writev(int fd, struct iovec *iov, int count, void *userdata)
{ __builtin_trap() /* STUB: not implemented */; }

ssize_t custom_iou_read(int fd, void *buf, size_t len, void *userdata)
{ __builtin_trap() /* STUB: not implemented */; }

FuseSessionLoop *new_iouring_session_loop(struct fuse_session *se, loop_args args) { __builtin_trap() /* STUB: not implemented */; }

int set_iouring_custom_io(struct fuse_session *se) { __builtin_trap() /* STUB: not implemented */; }

#endif

}  // namespace fs
}  // namespace photon
