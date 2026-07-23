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

#include "async_filesystem.h"

#include <cinttypes>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <type_traits>

#include <photon/thread/thread.h>
#include <photon/io/fd-events.h>
#include <photon/common/utility.h>

#include "filesystem.h"
#include "exportfs.h"
#include "../third_party/easy_weak/easy_weak.h"

using namespace std;

// Concepts
// Performer: a facility that performs the intended operation in background, without blocking photon
// ThPerformer, th_performer: perform operations by creating kernel threads (TODO: thread pool)
// AsyncPerformer: performs async operations that are executed in other kernel threads
// UIF: Underlay Interface ---- the IF to be wrapped

namespace photon {
namespace fs
{   // threaded performer, for general functions
    template<typename R>
    struct th_performer
    {
        template<typename Obj, typename Func, typename...ARGS>
        R call(Obj* obj, Func func, ARGS...args)
        { __builtin_trap() /* STUB: not implemented */; }
        template<typename F>
        void do_call(F& f)
        { __builtin_trap() /* STUB: not implemented */; }
    };

    template<>  // threaded performer, for void functions
    struct th_performer<void> : public th_performer<int>
    {
        template<typename Obj, typename Func, typename...ARGS>
        void call(Obj* obj, Func func, ARGS...args)
        { __builtin_trap() /* STUB: not implemented */; }
    };

    // threaded performer       TODO: thread pool
    class ThPerformer
    {
    public:
        template<typename IF, typename Func, typename...ARGS,
#if __cplusplus < 201703LL
            typename R = typename std::result_of<Func(IF*, ARGS...)>::type >
#else
            typename R = typename std::invoke_result<Func, IF*, ARGS...>::type>
#endif
        R perform(IF* _if, Func func, ARGS...args)
        { __builtin_trap() /* STUB: not implemented */; }
    };

    // Async performer
    class AsyncPerformer
    {
    public:
        AsyncPerformer() = default;
        AsyncPerformer(uint64_t timeout) : _timeout(timeout) { __builtin_trap() /* STUB: not implemented */; }

        uint64_t _timeout;

        template<typename IF, typename Func, typename...ARGS,
            typename R = typename af_traits<Func>::result_type >
        R perform(IF* _if, Func func, ARGS...args)
        { __builtin_trap() /* STUB: not implemented */; }

        template<typename IF, typename Func, typename...ARGS,
            typename R = typename af_traits<Func>::result_type >
        R perform2(IF* _if, Func func, ARGS...args)
        { __builtin_trap() /* STUB: not implemented */; }
    };

    class ExportPerformer
    {
    public:
        ExportPerformer() = default;
        ExportPerformer(uint64_t timeout) : _timeout(timeout) { __builtin_trap() /* STUB: not implemented */; }

        uint64_t _timeout;

        template<typename R>
        struct AsyncWaiter
        {
            std::mutex _mtx;
            std::condition_variable _cond;
            bool _got_it = false;
            typename AsyncResult<R>::result_type ret;
            int err = 0;

            int on_done(AsyncResult<R>* r)
            { __builtin_trap() /* STUB: not implemented */; }
            Done<R> done()
            { __builtin_trap() /* STUB: not implemented */; }
            R wait()
            { __builtin_trap() /* STUB: not implemented */; }
        };

        template<typename IF, typename Func, typename...ARGS,
            typename R = typename af_traits<Func>::result_type >
        R perform(IF* _if, Func func, ARGS...args)
        { __builtin_trap() /* STUB: not implemented */; }
    };

    #ifdef __linux__
    class EasyPerformer {
    public:
        EasyPerformer() = default;
        EasyPerformer(uint64_t timeout) : _timeout(timeout) { __builtin_trap() /* STUB: not implemented */; }

        uint64_t _timeout;
        template<typename R>
        struct AsyncWaiter
        {
            easy_comutex_t _mtx;
            std::mutex smtx;
            bool _got_it = false;
            typename AsyncResult<R>::result_type ret;
            AsyncWaiter() { __builtin_trap() /* STUB: not implemented */; }
            int on_done(AsyncResult<R>* r)
            { __builtin_trap() /* STUB: not implemented */; }
            Done<R> done()
            { __builtin_trap() /* STUB: not implemented */; }
            R wait()
            { __builtin_trap() /* STUB: not implemented */; }
        };

        template<typename IF, typename Func, typename...ARGS,
            typename R = typename af_traits<Func>::result_type >
        R perform(IF* _if, Func func, ARGS...args)
        { __builtin_trap() /* STUB: not implemented */; }
    };
#endif

    template<typename UIF>
    class Adaptor
    {
    public:
        UIF* _uif;  // Underlay Interface
        ~Adaptor() { __builtin_trap() /* STUB: not implemented */; }
    };

    #define PERFORM0(func) \
        _p.perform(_uif, &UIF::func)
    #define PERFORM(func, ...) \
        _p.perform(_uif, &UIF::func, __VA_ARGS__)

    template<typename UIF, typename Performer>
    class FileAdaptor : public Adaptor<UIF>, public IFile
    {
    public:
        using Adaptor<UIF>::_uif;
        IFileSystem* _fs;
        Performer _p;
        template<typename...Ts>
        FileAdaptor(UIF* file, IFileSystem* fs, Ts...xs) :
            Adaptor<UIF>{file}, _fs(fs), _p(xs...) { __builtin_trap() /* STUB: not implemented */; }
        virtual IFileSystem* filesystem() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual Object* get_underlay_object(int i) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int close() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t read(void *buf, size_t count) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t readv(const struct iovec *iov, int iovcnt) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t readv_mutable(struct iovec *iov, int iovcnt) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t write(const void *buf, size_t count) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t writev(const struct iovec *iov, int iovcnt) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t writev_mutable(struct iovec *iov, int iovcnt) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pread(void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwrite(const void *buf, size_t count, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t preadv(const struct iovec *iov, int iovcnt, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t preadv_mutable(struct iovec *iov, int iovcnt, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t preadv2(const struct iovec *iov, int iovcnt, off_t offset, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t preadv2_mutable(struct iovec *iov, int iovcnt, off_t offset, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwritev(const struct iovec *iov, int iovcnt, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwritev_mutable(struct iovec *iov, int iovcnt, off_t offset) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwritev2(const struct iovec *iov, int iovcnt, off_t offset, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t pwritev2_mutable(struct iovec *iov, int iovcnt, off_t offset, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual off_t lseek(off_t offset, int whence) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fstat(struct stat* buf) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fsync() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fdatasync() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int sync_file_range(off_t offset, off_t nbytes, unsigned int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fchmod(mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fchown(uid_t owner, gid_t group) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int ftruncate(off_t length) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fallocate(int mode, off_t offset, off_t len) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t do_appendv(const struct iovec *iov, int iovcnt,
                                      off_t*  /*IN*/ offset = nullptr,
                                      off_t* /*OUT*/ position = nullptr) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int vioctl(int request, va_list args) override
        { __builtin_trap() /* STUB: not implemented */; }
    };

    template<typename UIF, typename Base>
    class FileXattrAdaptor : public Base, public IFileXAttr
    {
    public:
        UIF* _uif;
        using Base::_p;
        template<typename...Ts>
        FileXattrAdaptor(UIF* xattr, Ts...xs) : Base(xs...), _uif(xattr) { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t fgetxattr(const char *name, void *value, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t flistxattr(char *list, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fsetxattr(const char *name, const void *value, size_t size, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int fremovexattr(const char *name) override
        { __builtin_trap() /* STUB: not implemented */; }
    };

    template<typename UIF, typename Performer>
    class DIRAdaptor : public Adaptor<UIF>, public DIR
    {
    public:
        using Adaptor<UIF>::_uif;
        Performer _p;
        template<typename...Ts>
        DIRAdaptor(UIF* dir, Ts...xs) : Adaptor<UIF>{dir}, _p(xs...) { __builtin_trap() /* STUB: not implemented */; }
        virtual Object* get_underlay_object(int i) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int closedir() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual dirent* get() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int next() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual void rewinddir() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual void seekdir(long long loc) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual long long telldir() override
        { __builtin_trap() /* STUB: not implemented */; }
    };

    template<typename FS>
    struct fstraits;

    template<>
    struct fstraits<IFileSystem>
    {
        using file_type = IFile;
        using dir_type = DIR;
        using file_xattr_type = IFileXAttr;
        using fs_xattr_type = IFileSystemXAttr;
        using open2_type = IFile* (IFileSystem::*)(const char*, int);
        using open3_type = IFile* (IFileSystem::*)(const char*, int, mode_t);
        constexpr static open2_type open2 = &IFileSystem::open;
        constexpr static open3_type open3 = &IFileSystem::open;
    };
    template<>
    struct fstraits<IFile> : fstraits<IFileSystem> { };

    template<>
    struct fstraits<IAsyncFileSystem>
    {
        using file_type = IAsyncFile;
        using dir_type = AsyncDIR;
        using file_xattr_type = IAsyncFileXAttr;
        using fs_xattr_type = IAsyncFileSystemXAttr;
        using open2_type = AsyncFunc<IAsyncFile*, IAsyncFileSystem, const char*, int>;
        using open3_type = AsyncFunc<IAsyncFile*, IAsyncFileSystem, const char*, int, mode_t>;
        constexpr static open2_type open2 = &IAsyncFileSystem::open;
        constexpr static open3_type open3 = &IAsyncFileSystem::open;
    };

    template<>
    struct fstraits<IAsyncFile> : fstraits<IAsyncFileSystem> { };

    template<typename UIF, typename Performer>
    class FSAdaptor : public Adaptor<UIF>, public IFileSystem
    {
    public:
        using Adaptor<UIF>::_uif;
        Performer _p;
        template<typename...Ts>
        FSAdaptor(UIF* fs, Ts...xs) : Adaptor<UIF>{fs}, _p(xs...) { __builtin_trap() /* STUB: not implemented */; }
        virtual Object* get_underlay_object(int i) override
        { __builtin_trap() /* STUB: not implemented */; }
        template<typename T, typename Obj, typename...ARGS>
        T* new_adaptor(Obj* obj, ARGS...args)
        { __builtin_trap() /* STUB: not implemented */; }
        using performer_type = Performer;
        using ufile_type = typename fstraits<UIF>::file_type;
        using udir_type = typename fstraits<UIF>::dir_type;
        virtual IFile* open(const char *pathname, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* open(const char *pathname, int flags, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* creat(const char *pathname, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int mkdir (const char *pathname, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int rmdir(const char *pathname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int symlink (const char *oldname, const char *newname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t readlink(const char *pathname, char *buf, size_t bufsiz) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int link(const char *oldname, const char *newname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int rename (const char *oldname, const char *newname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int unlink (const char *pathname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int chmod(const char *pathname, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int chown(const char *pathname, uid_t owner, gid_t group) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lchown(const char *pathname, uid_t owner, gid_t group) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual DIR* opendir(const char *pathname) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int stat(const char *path, struct stat *buf) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lstat(const char *path, struct stat *buf) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int access(const char *path, int mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int truncate(const char *path, off_t length) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int syncfs() override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int statfs(const char *path, struct statfs *buf) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int statvfs(const char *path, struct statvfs *buf) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int utime(const char *path, const struct utimbuf *file_times) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int utimes(const char *path, const struct timeval times[2]) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lutimes(const char *path, const struct timeval times[2]) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int mknod(const char *path, mode_t mode, dev_t dev) override
        { __builtin_trap() /* STUB: not implemented */; }
    };

    template<typename UIF, typename Performer, typename...Timeout>
    static IFile* _new_file_adaptor(UIF* file, IFileSystem* fs, Timeout...timeout)
    { __builtin_trap() /* STUB: not implemented */; }

    template<typename UIF, typename Base>
    class FSXAttrAdaptor : public Base, public IFileSystemXAttr
    {
    public:
        UIF* _uif;
        using Base::_p;
        using BUIF = typename std::remove_pointer<decltype(Base::_uif)>::type;
        using ufile_type = typename fstraits<BUIF>::file_type;
        using ufilex_type = typename fstraits<BUIF>::file_xattr_type;
        using udir_type = typename fstraits<BUIF>::dir_type;
        using Performer = typename Base::performer_type;
        template<typename...Ts>
        FSXAttrAdaptor(UIF* fsxattr, Ts...xs) : Base(xs...), _uif(fsxattr) { __builtin_trap() /* STUB: not implemented */; }

        IFile* new_file_xattr_adaptor(ufile_type* file)
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* open(const char *pathname, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* open(const char *pathname, int flags, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual IFile* creat(const char *pathname, mode_t mode) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t getxattr(const char *path, const char *name, void *value, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t lgetxattr(const char *path, const char *name, void *value, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t listxattr(const char *path, char *list, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual ssize_t llistxattr(const char *path, char *list, size_t size) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int setxattr(const char *path, const char *name, const void *value, size_t size, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lsetxattr(const char *path, const char *name, const void *value, size_t size, int flags) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int removexattr(const char *path, const char *name) override
        { __builtin_trap() /* STUB: not implemented */; }
        virtual int lremovexattr(const char *path, const char *name) override
        { __builtin_trap() /* STUB: not implemented */; }
    };

    IFile* new_async_file_adaptor(IAsyncFile* afile, uint64_t timeout)
    { __builtin_trap() /* STUB: not implemented */; }
    IFile* new_sync_file_adaptor(IFile* file)
    { __builtin_trap() /* STUB: not implemented */; }

    template<typename UIF, typename Performer, typename...Timeout>
    static IFileSystem* _new_fs_adaptor(UIF* fs, Timeout...timeout)
    { __builtin_trap() /* STUB: not implemented */; }
    IFileSystem* new_async_fs_adaptor(IAsyncFileSystem* afs, uint64_t timeout)
    { __builtin_trap() /* STUB: not implemented */; }
    IFileSystem* new_sync_fs_adaptor(IFileSystem* fs)
    { __builtin_trap() /* STUB: not implemented */; }

    template<typename UIF, typename Performer, typename...Timeout>
    static DIR* _new_dir_adaptor(UIF* dir, Timeout...timeout)
    { __builtin_trap() /* STUB: not implemented */; }
    DIR* new_async_dir_adaptor(AsyncDIR* adir, uint64_t timeout)
    { __builtin_trap() /* STUB: not implemented */; }
    DIR* new_sync_dir_adaptor(DIR* dir)
    { __builtin_trap() /* STUB: not implemented */; }

    IFile* export_as_sync_file(IFile* file)
    { __builtin_trap() /* STUB: not implemented */; }
    IFileSystem* export_as_sync_fs(IFileSystem* fs)
    { __builtin_trap() /* STUB: not implemented */; }
    DIR* export_as_sync_dir(DIR* dir)
    { __builtin_trap() /* STUB: not implemented */; }
#ifdef __linux__
    IFile* export_as_easy_sync_file(IFile* file)
    { __builtin_trap() /* STUB: not implemented */; }
    IFileSystem* export_as_easy_sync_fs(IFileSystem* fs)
    { __builtin_trap() /* STUB: not implemented */; }
    DIR* export_as_easy_sync_dir(DIR* dir)
    { __builtin_trap() /* STUB: not implemented */; }
#endif
}
}
