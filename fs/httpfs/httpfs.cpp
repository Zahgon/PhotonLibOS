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

#include "httpfs.h"

#include <fcntl.h>
#include <sys/stat.h>

#include <cerrno>
#include <cstdarg>
#include <string>
#include <vector>

#include <photon/net/curl.h>
#include <photon/thread/thread.h>
#include <photon/common/string-keyed.h>
#include <photon/common/estring.h>
#include <photon/common/string_view.h>
#include <photon/common/timeout.h>
#include <photon/common/utility.h>
#include <photon/fs/virtual-file.h>

namespace photon {
namespace fs {

constexpr static char HTTP_PREFIX[] = "http:/";
constexpr static char HTTPS_PREFIX[] = "https:/";

class HttpFs : public fs::IFileSystem {
protected:
    bool default_https;
    uint64_t conn_timeout;
    uint64_t stat_timeout;
    FileOpenCallback m_cb;

public:
    HttpFs(bool default_https, uint64_t conn_timeout, uint64_t stat_timeout, FileOpenCallback cb)
        : default_https(default_https),
          conn_timeout(conn_timeout),
          stat_timeout(stat_timeout),
          m_cb(cb) { __builtin_trap() /* STUB: not implemented */; }
    IFile* open(const char* pathname, int flags) override;
    IFile* open(const char* pathname, int flags, mode_t) override { __builtin_trap() /* STUB: not implemented */; }
    int stat(const char* pathname, struct stat* buf) override { __builtin_trap() /* STUB: not implemented */; }
    int lstat(const char* path, struct stat* buf) override { __builtin_trap() /* STUB: not implemented */; }
    UNIMPLEMENTED_POINTER(IFile* creat(const char*, mode_t) override);
    UNIMPLEMENTED(int mkdir(const char*, mode_t) override);
    UNIMPLEMENTED(int rmdir(const char*) override);
    UNIMPLEMENTED(int link(const char*, const char*) override);
    UNIMPLEMENTED(int symlink(const char*, const char*) override);
    UNIMPLEMENTED(ssize_t readlink(const char*, char*, size_t) override);
    UNIMPLEMENTED(int rename(const char*, const char*) override);
    UNIMPLEMENTED(int chmod(const char*, mode_t) override);
    UNIMPLEMENTED(int chown(const char*, uid_t, gid_t) override);
    UNIMPLEMENTED(int statfs(const char* path, struct statfs* buf) override);
    UNIMPLEMENTED(int statvfs(const char* path, struct statvfs* buf) override);
    UNIMPLEMENTED(int access(const char* pathname, int mode) override);
    UNIMPLEMENTED(int truncate(const char* path, off_t length) override);
    UNIMPLEMENTED(int syncfs() override);
    UNIMPLEMENTED(int unlink(const char* filename) override);
    UNIMPLEMENTED(int lchown(const char* pathname, uid_t owner, gid_t group)
                      override);
    UNIMPLEMENTED(int utime(const char *path, const struct utimbuf *file_times) override);
    UNIMPLEMENTED(int utimes(const char *path, const struct timeval times[2]) override);
    UNIMPLEMENTED(int lutimes(const char *path, const struct timeval times[2]) override);
    UNIMPLEMENTED(int mknod(const char *path, mode_t mode, dev_t dev) override);
    UNIMPLEMENTED_POINTER(DIR* opendir(const char*) override);

    net::cURL* acquire_curl() { __builtin_trap() /* STUB: not implemented */; }

    void release_curl(net::cURL* curl) { __builtin_trap() /* STUB: not implemented */; }
};

class HttpFile : public fs::VirtualReadOnlyFile {
public:
    std::string url;
    HttpFs* fs;
    struct stat m_stat;
    uint64_t stat_gettime = 0;
    uint64_t conn_timeout;
    uint64_t stat_timeout;
    bool exists;
    bool authorized;

    std::unordered_map<std::string, std::string> common_header;
    std::string url_param;

    net::cURL* acuqire_curl() { __builtin_trap() /* STUB: not implemented */; }

    std::string get_url() { __builtin_trap() /* STUB: not implemented */; }

    void release_curl(net::cURL* curl) { __builtin_trap() /* STUB: not implemented */; }

    int refresh_stat() { __builtin_trap() /* STUB: not implemented */; }

    HttpFile(const char* url, IFileSystem* httpfs, uint64_t conn_timeout,
             uint64_t stat_timeout, FileOpenCallback cb)
        : url(url),
          fs((HttpFs*)httpfs),
          conn_timeout(conn_timeout),
          stat_timeout(stat_timeout) { __builtin_trap() /* STUB: not implemented */; }

    HttpFile(std::string&& url, IFileSystem* httpfs, uint64_t conn_timeout,
             uint64_t stat_timeout, const std::string_view& param, FileOpenCallback cb)
        : url(std::move(url)),
          fs((HttpFs*)httpfs),
          conn_timeout(conn_timeout),
          stat_timeout(stat_timeout),
          url_param(std::move(param)) { __builtin_trap() /* STUB: not implemented */; }

    IFileSystem* filesystem() override { __builtin_trap() /* STUB: not implemented */; }
    ssize_t preadv(const struct iovec* iovec, int iovcnt,
                   off_t offset) override { __builtin_trap() /* STUB: not implemented */; }

    int fstat(struct stat* buf) override { __builtin_trap() /* STUB: not implemented */; }

    void add_header(va_list args) { __builtin_trap() /* STUB: not implemented */; }

    void add_url_param(va_list args) { __builtin_trap() /* STUB: not implemented */; }

    int vioctl(int request, va_list args) override { __builtin_trap() /* STUB: not implemented */; }
};

IFile* HttpFs::open(const char* pathname, int flags) { __builtin_trap() /* STUB: not implemented */; }

IFileSystem* new_httpfs(bool default_https, uint64_t conn_timeout,
                        uint64_t stat_timeout, FileOpenCallback cb) { __builtin_trap() /* STUB: not implemented */; }

IFile* new_httpfile(const char* url, IFileSystem* httpfs, uint64_t conn_timeout,
                    uint64_t stat_timeout, FileOpenCallback cb) { __builtin_trap() /* STUB: not implemented */; }
}  // namespace fs
}
