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
#include "fuse_adaptor.h"
#include "session_loop.h"

#ifndef FUSE_USE_VERSION
#define FUSE_USE_VERSION 317
#endif

#include <thread>
#include <vector>

#ifdef HAVE_CONFIG_H
#include <config.h>
#endif

#ifndef _GNU_SOURCE
#define _GNU_SOURCE
#endif

#include <photon/io/fd-events.h>
#include <photon/common/alog.h>
#include <photon/fs/exportfs.h>
#include <photon/fs/filesystem.h>
#include <photon/thread/thread.h>

namespace photon {
namespace fs{

/*
static void fuse_logger(enum fuse_log_level level, const char *fmt, va_list ap)
{
    const int LEN = 4096;
    char buf[LEN + 1];
    int ret = vsnprintf(buf, LEN, fmt, ap);
    if (ret < 0) return;
    if (ret > LEN) ret = LEN;

    buf[LEN] = '\n';
    log_output(buf, buf + LEN + 1);
}
*/
int fuser_go(IFileSystem* fs_, int argc, char* argv[])
{ __builtin_trap() /* STUB: not implemented */; }

int fuser_go_exportfs(IFileSystem *fs_, int argc, char *argv[]) { __builtin_trap() /* STUB: not implemented */; }

struct user_config {
    int threads;
    int force_splice_read;
    char *looptype;
};

uint64_t find_looptype(const char *name) { __builtin_trap() /* STUB: not implemented */; }

#define USER_OPT(t, p, v) { t, offsetof(struct user_config, p), v }
struct fuse_opt user_opts[] = { USER_OPT("threads=%d",  threads, 0),
                                USER_OPT("force_splice_read=%d", force_splice_read, 0),
                                USER_OPT("looptype=%s", looptype, 0),
                                FUSE_OPT_END };
struct fuse_handle {
    struct fuse *fuse = NULL;
    struct fuse_session *se = NULL;
    uint64_t looptype = FUSE_SESSION_LOOP_EPOLL;
    char *mountpoint = NULL;
    int multithreaded = 1;
    int threads = 4;
    int force_splice_read = 0;
    void *userdata = NULL;

    int setup(
            int argc, char *argv[],
            const struct ::fuse_operations *ops,
            const struct ::fuse_lowlevel_ops *llops,
            void *user_data) { __builtin_trap() /* STUB: not implemented */; }

    ~fuse_handle() { __builtin_trap() /* STUB: not implemented */; }
};

static int fuse_session_loop_mpt(struct fuse_session *se,
                                 const struct fuse_handle &fh) { __builtin_trap() /* STUB: not implemented */; }

static int _run_fuse(int argc, char *argv[],
                     const struct ::fuse_operations *op,
                     const struct ::fuse_lowlevel_ops *llops,
                     void *user_data) { __builtin_trap() /* STUB: not implemented */; }

int run_fuse(int argc, char *argv[],
             const struct ::fuse_operations *ops,
             void *user_data) { __builtin_trap() /* STUB: not implemented */; }

int run_fuse_ll(int argc, char *argv[],
                const struct ::fuse_lowlevel_ops *llops,
                void *user_data) { __builtin_trap() /* STUB: not implemented */; }

}  // namespace fs
}  // namespace photon
