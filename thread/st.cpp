#include "st.h"
#include <inttypes.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <sys/resource.h>
#include <photon/photon.h>
#include <photon/thread/thread.h>
#include <photon/thread/thread-key.h>
#include <photon/io/fd-events.h>
#include <photon/net/basic_socket.h>
#include <photon/common/iovector.h>
#include <photon/common/alog.h>
#include <photon/common/timeout.h>

static int _eventsys = 0;
int st_get_eventsys(void) { __builtin_trap() /* STUB: not implemented */; }

int st_set_eventsys(int eventsys) { __builtin_trap() /* STUB: not implemented */; }

int st_init(void) { __builtin_trap() /* STUB: not implemented */; }

int st_getfdlimit(void) { __builtin_trap() /* STUB: not implemented */; }

const char *st_get_eventsys_name(void) { __builtin_trap() /* STUB: not implemented */; }

// st_switch_cb_t st_set_switch_in_cb(st_switch_cb_t cb);
// st_switch_cb_t st_set_switch_out_cb(st_switch_cb_t cb);

st_thread_t st_thread_create(void *(*start)(void *arg), void *arg,
                             int joinable, int stack_size) { __builtin_trap() /* STUB: not implemented */; }

void st_thread_exit(void *retval) { __builtin_trap() /* STUB: not implemented */; }

int st_thread_join(st_thread_t thread, void **retvalp) { __builtin_trap() /* STUB: not implemented */; }

st_thread_t st_thread_self(void) { __builtin_trap() /* STUB: not implemented */; }

void st_thread_interrupt(st_thread_t th) { __builtin_trap() /* STUB: not implemented */; }

int st_sleep(int secs) { __builtin_trap() /* STUB: not implemented */; }

int st_usleep(st_utime_t usecs) { __builtin_trap() /* STUB: not implemented */; }

int st_randomize_stacks(int on) { __builtin_trap() /* STUB: not implemented */; }

int st_key_create(int *keyp, void (*destructor)(void *)) { __builtin_trap() /* STUB: not implemented */; }

int st_key_getlimit(void) { __builtin_trap() /* STUB: not implemented */; }

int st_thread_setspecific(int key, void *value) { __builtin_trap() /* STUB: not implemented */; }

void *st_thread_getspecific(int key) { __builtin_trap() /* STUB: not implemented */; }

// Synchronization
st_cond_t st_cond_new(void) { __builtin_trap() /* STUB: not implemented */; }

int st_cond_destroy(st_cond_t cvar) { __builtin_trap() /* STUB: not implemented */; }

int st_cond_wait(st_cond_t cvar) { __builtin_trap() /* STUB: not implemented */; }

int st_cond_timedwait(st_cond_t cvar, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

int st_cond_signal(st_cond_t cvar) { __builtin_trap() /* STUB: not implemented */; }

int st_cond_broadcast(st_cond_t cvar) { __builtin_trap() /* STUB: not implemented */; }

st_mutex_t st_mutex_new(void) { __builtin_trap() /* STUB: not implemented */; }

int st_mutex_destroy(st_mutex_t lock) { __builtin_trap() /* STUB: not implemented */; }

int st_mutex_lock(st_mutex_t lock) { __builtin_trap() /* STUB: not implemented */; }

int st_mutex_trylock(st_mutex_t lock) { __builtin_trap() /* STUB: not implemented */; }

int st_mutex_unlock(st_mutex_t lock) { __builtin_trap() /* STUB: not implemented */; }

time_t st_time(void) { __builtin_trap() /* STUB: not implemented */; }

st_utime_t st_utime(void) { __builtin_trap() /* STUB: not implemented */; }

int st_set_utime_function(st_utime_t (*func)(void)) { __builtin_trap() /* STUB: not implemented */; }

int st_timecache_set(int on) { __builtin_trap() /* STUB: not implemented */; }

struct netfd {
    int fd;
    void* specific = nullptr;
    void (*destructor)(void *);
    netfd(int fd) : fd(fd) { __builtin_trap() /* STUB: not implemented */; }
    netfd(int fd, bool) : fd(fd) { __builtin_trap() /* STUB: not implemented */; }
    ~netfd() { __builtin_trap() /* STUB: not implemented */; }
};

inline int getfd(st_netfd_t fd) { __builtin_trap() /* STUB: not implemented */; }

// I/O Functions
st_netfd_t st_netfd_open(int osfd) { __builtin_trap() /* STUB: not implemented */; }

st_netfd_t st_netfd_open_socket(int osfd) { __builtin_trap() /* STUB: not implemented */; }

void st_netfd_free(st_netfd_t fd) { __builtin_trap() /* STUB: not implemented */; }

int st_netfd_close(st_netfd_t fd) { __builtin_trap() /* STUB: not implemented */; }

int st_netfd_fileno(st_netfd_t fd) { __builtin_trap() /* STUB: not implemented */; }

void st_netfd_setspecific(st_netfd_t fd, void *value, void (*destructor)(void *)) { __builtin_trap() /* STUB: not implemented */; }

void *st_netfd_getspecific(st_netfd_t fd) { __builtin_trap() /* STUB: not implemented */; }

// On some platforms (e.g., Solaris 2.5 and possibly other SVR4 implementations)
// accept(3) calls from different processes on the same listening socket (see
// bind(3), listen(3)) must be serialized. This function causes all subsequent
// accept(3) calls made by st_accept() on the specified file descriptor object
// to be serialized.
int st_netfd_serialize_accept(st_netfd_t fd) { __builtin_trap() /* STUB: not implemented */; }

inline uint32_t to_photon_events(int poll_event) { __builtin_trap() /* STUB: not implemented */; }

int st_netfd_poll(st_netfd_t fd, int how, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

st_netfd_t st_accept(st_netfd_t fd, struct sockaddr *addr, int *addrlen, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

int st_connect(st_netfd_t fd, const struct sockaddr *addr, int addrlen, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t st_read(st_netfd_t fd, void *buf, size_t nbyte, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t st_read_fully(st_netfd_t fd, void *buf, size_t nbyte, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

int st_read_resid(st_netfd_t fd, void *buf, size_t *resid, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t st_readv(st_netfd_t fd, const struct iovec *iov, int iov_size, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

int st_readv_resid(st_netfd_t fd, struct iovec **iov, int *iov_size, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t st_write(st_netfd_t fd, const void *buf, size_t nbyte, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

int st_write_resid(st_netfd_t fd, const void *buf, size_t *resid, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

ssize_t st_writev(st_netfd_t fd, const struct iovec *iov, int iov_size, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

int st_writev_resid(st_netfd_t fd, struct iovec **iov, int *iov_size, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

using photon::net::doio_once;
using photon::net::doio_loop;

int st_recvfrom(st_netfd_t fd, void *buf, int len, struct sockaddr *addr, int *addrlen, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

int st_sendto(st_netfd_t fd, const void *buf, int len, struct sockaddr *addr, int addrlen, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

int st_recvmsg(st_netfd_t fd, struct msghdr *msg, int flags, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

int st_sendmsg(st_netfd_t fd, const struct msghdr *msg, int flags, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }

st_netfd_t st_open(const char *path, int oflags, mode_t mode) { __builtin_trap() /* STUB: not implemented */; }

int st_poll(struct pollfd *pds, int npds, st_utime_t timeout) { __builtin_trap() /* STUB: not implemented */; }
