#include "spdkbdev-wrapper.h"
#include <photon/common/alog-stdstring.h>

namespace photon {
namespace spdk {

spdk_thread* g_app_thread;
static std::thread* bg_thread;

static void bdev_env_init_impl(struct spdk_app_opts* opts) { __builtin_trap() /* STUB: not implemented */; }

void bdev_env_init(int argc, char** argv) { __builtin_trap() /* STUB: not implemented */; }

void bdev_env_init(const char* json_cfg_path) { __builtin_trap() /* STUB: not implemented */; }

void bdev_env_fini() { __builtin_trap() /* STUB: not implemented */; }

static int _open_ext(const char* bdev_name, bool write,
        struct spdk_bdev_desc** desc, spdk_bdev_io_completion_cb, void* ctx) { __builtin_trap() /* STUB: not implemented */; }

int bdev_open_ext(const char* bdev_name, bool write, struct spdk_bdev_desc** desc) { __builtin_trap() /* STUB: not implemented */; }

static int _get_io_channel(struct spdk_bdev_desc* desc, struct spdk_io_channel** ch,
                    spdk_bdev_io_completion_cb, void* ctx) { __builtin_trap() /* STUB: not implemented */; }

struct spdk_io_channel* bdev_get_io_channel(spdk_bdev_desc* desc) { __builtin_trap() /* STUB: not implemented */; }

static int _close(struct spdk_bdev_desc* desc, spdk_bdev_io_completion_cb, void* ctx) { __builtin_trap() /* STUB: not implemented */; }

void bdev_close(struct spdk_bdev_desc* desc) { __builtin_trap() /* STUB: not implemented */; }

static int _put_io_channel(struct spdk_io_channel* ch, spdk_bdev_io_completion_cb, void* ctx) { __builtin_trap() /* STUB: not implemented */; }

void bdev_put_io_channel(struct spdk_io_channel* ch) { __builtin_trap() /* STUB: not implemented */; }

int bdev_read(struct spdk_bdev_desc *desc, struct spdk_io_channel *ch,
		    void *buf, uint64_t offset, uint64_t nbytes)
{ __builtin_trap() /* STUB: not implemented */; }

int bdev_read_blocks(struct spdk_bdev_desc *desc, struct spdk_io_channel *ch,
			void *buf, uint64_t offset_blocks, uint64_t num_blocks)
{ __builtin_trap() /* STUB: not implemented */; }

int bdev_readv(struct spdk_bdev_desc *desc, struct spdk_io_channel *ch,
		    struct iovec *iov, int iovcnt,
		    uint64_t offset, uint64_t nbytes)
{ __builtin_trap() /* STUB: not implemented */; }

int bdev_readv_blocks(struct spdk_bdev_desc *desc, struct spdk_io_channel *ch,
			struct iovec *iov, int iovcnt,
			uint64_t offset_blocks, uint64_t num_blocks)
{ __builtin_trap() /* STUB: not implemented */; }

int bdev_write(struct spdk_bdev_desc *desc, struct spdk_io_channel *ch,
		    void *buf, uint64_t offset, uint64_t nbytes)
{ __builtin_trap() /* STUB: not implemented */; }

int bdev_write_blocks(struct spdk_bdev_desc *desc, struct spdk_io_channel *ch,
			void *buf, uint64_t offset_blocks, uint64_t num_blocks)
{ __builtin_trap() /* STUB: not implemented */; }

int bdev_writev(struct spdk_bdev_desc *desc, struct spdk_io_channel *ch,
		    struct iovec *iov, int iovcnt,
		    uint64_t offset, uint64_t len)
{ __builtin_trap() /* STUB: not implemented */; }

int bdev_writev_blocks(struct spdk_bdev_desc *desc, struct spdk_io_channel *ch,
			struct iovec *iov, int iovcnt,
			uint64_t offset_blocks, uint64_t num_blocks)
{ __builtin_trap() /* STUB: not implemented */; }

void _MsgCtxBase::cb_fn(struct spdk_bdev_io *bdev_io, bool success, void *cb_arg) { __builtin_trap() /* STUB: not implemented */; }

}   // namespace spdk
}   // namespace photon