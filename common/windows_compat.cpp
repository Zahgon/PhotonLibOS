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

// Windows POSIX-compatibility function implementations.
// These were extracted from include/*.h headers to keep headers clean.
// Only compiled on _WIN32.

#ifdef _WIN32

#include <windows.h>
#include <winioctl.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <mswsock.h>
#include <io.h>
#include <fcntl.h>
#include <malloc.h>
#include <cstring>

#include <sys/socket.h>   // struct msghdr
#include <sys/uio.h>      // struct iovec
#include <sys/statvfs.h>  // struct statvfs
#include <sys/mman.h>     // PROT_*, MAP_*, MADV_* defines

#ifndef WSAENOSYS
#define WSAENOSYS 40
#endif

// ---- windows_compat.h implementations ----

// usleep: POSIX microsecond sleep via NtDelayExecution (100ns precision).
//
// Overflow detection techniques used here:
// 1. (usec | nsec) >> 63 — if either the microsecond value or its ×10
//    100ns equivalent has bit 63 set, the result exceeds INT64_MAX and the
//    NtDelayExecution argument would overflow.  Single bit-test, no division.
// 2. !!(usec % 1000) — ceiling to ms without (usec + 999) which risks
//    UINT64 overflow on its own.  The modulo result is 0..999, ! is 0 iff
//    no remainder, !! is 1 iff there is, avoiding a branch.
// 3. ms > uint64_t((DWORD)-1) — DWORD overflow check for Sleep.  (DWORD)-1
//    is INFINITE (0xFFFFFFFF), the max value Sleep accepts.

int usleep(uint64_t usec) { __builtin_trap() /* STUB: not implemented */; }

// ---- signal.h stubs (signal.cpp excluded from Windows build) ----

extern "C" int sync_signal_init()   { __builtin_trap() /* STUB: not implemented */; }
extern "C" int block_all_signal()   { __builtin_trap() /* STUB: not implemented */; }
extern "C" sighandler_t sync_signal(int, sighandler_t) { __builtin_trap() /* STUB: not implemented */; }
extern "C" int sync_sigaction(int, const struct sigaction*, struct sigaction*) { __builtin_trap() /* STUB: not implemented */; }
extern "C" int sync_signal_fini()   { __builtin_trap() /* STUB: not implemented */; }

// ---- easy_weak stubs ----

struct easy_comutex_t { char _[40]; };
extern "C" int v1_easy_comutex_init(easy_comutex_t*) { __builtin_trap() /* STUB: not implemented */; }
extern "C" int v1_easy_comutex_cond_wait(easy_comutex_t*) { __builtin_trap() /* STUB: not implemented */; }
extern "C" int v1_easy_comutex_cond_timedwait(easy_comutex_t*, int64_t) { __builtin_trap() /* STUB: not implemented */; }
extern "C" int v1_easy_comutex_cond_signal(easy_comutex_t*) { __builtin_trap() /* STUB: not implemented */; }
extern "C" int v1_easy_comutex_cond_broadcast(easy_comutex_t*) { __builtin_trap() /* STUB: not implemented */; }
extern "C" void v1_easy_comutex_lock(easy_comutex_t*) { __builtin_trap() /* STUB: not implemented */; }
extern "C" void v1_easy_comutex_unlock(easy_comutex_t*) { __builtin_trap() /* STUB: not implemented */; }

// ---- unistd.h implementations ----

int fsync(int fd) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pread(int fd, void* buf, size_t count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pwrite(int fd, const void* buf, size_t count, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t preadv(int fd, const struct iovec* iov, int iovcnt, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t pwritev(int fd, const struct iovec* iov, int iovcnt, off_t offset) { __builtin_trap() /* STUB: not implemented */; }

ssize_t readlink(const char* path, char* buf, size_t bufsiz) { __builtin_trap() /* STUB: not implemented */; }

int truncate(const char* path, off_t length) { __builtin_trap() /* STUB: not implemented */; }

// ---- sys/uio.h implementations ----

ssize_t writev(int fd, const struct iovec* iov, int iovcnt) { __builtin_trap() /* STUB: not implemented */; }

ssize_t readv(int fd, const struct iovec* iov, int iovcnt) { __builtin_trap() /* STUB: not implemented */; }

// ---- sys/socket.h implementations ----

// LPFN_WSARECVMSG is a function pointer type obtained via WSAIoctl
typedef int (WSAAPI *LPFN_WSARECVMSG)(
    SOCKET, LPWSAMSG, LPDWORD, LPWSAOVERLAPPED, LPWSAOVERLAPPED_COMPLETION_ROUTINE);

// ---- Shared iovec→WSABUF conversion + WSAMSG fill for sendmsg/recvmsg ----
// Caller provides a pre-allocated WSABUF array (_malloca/_freea pair).

static void fill_wsamsg(WSAMSG& wm, const struct msghdr* msg, WSABUF* wsa) { __builtin_trap() /* STUB: not implemented */; }

int sendmsg(int s, const struct msghdr* msg, int flags) { __builtin_trap() /* STUB: not implemented */; }

LPFN_WSARECVMSG _get_wsarecvmsg(SOCKET s) { __builtin_trap() /* STUB: not implemented */; }

int recvmsg(int s, struct msghdr* msg, int flags) { __builtin_trap() /* STUB: not implemented */; }

// ---- sys/mman.h implementations ----

static DWORD _mman_protect(int prot) { __builtin_trap() /* STUB: not implemented */; }

void* mmap(void* addr, size_t length, int prot, int flags, int fd, long long offset) { __builtin_trap() /* STUB: not implemented */; }

int munmap(void* addr, size_t length) { __builtin_trap() /* STUB: not implemented */; }

int mprotect(void* addr, size_t length, int prot) { __builtin_trap() /* STUB: not implemented */; }

int madvise(void* addr, size_t length, int advice) { __builtin_trap() /* STUB: not implemented */; }

// ---- sys/statvfs.h implementations ----

int statvfs(const char* path, struct statvfs* buf) { __builtin_trap() /* STUB: not implemented */; }

#endif // _WIN32
