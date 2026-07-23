#include "spdknvme-wrapper.h"
#include <photon/common/alog-stdstring.h>
#include <photon/common/expirecontainer.h>
#include <photon/thread/thread.h>
#include <photon/thread/thread11.h>

#include <unordered_map>


namespace photon {
namespace spdk {

struct nvme_qpair {
    bool is_complete = false;
    struct spdk_nvme_qpair* qpair = nullptr;
    photon::join_handle* jh = nullptr;

    nvme_qpair(struct spdk_nvme_ctrlr* ctrlr, struct spdk_nvme_io_qpair_opts* opts, size_t opts_size) { __builtin_trap() /* STUB: not implemented */; }

    ~nvme_qpair() { __builtin_trap() /* STUB: not implemented */; }
};

using qpm = ObjectCache<struct spdk_nvme_ctrlr*, struct nvme_qpair*>;
static qpm* get_qpair_manager() { __builtin_trap() /* STUB: not implemented */; }


struct CBContextBase{
    int rc = 0;
    Awaiter<PhotonContext> awaiter;
    static void cb_fn(void *cb_ctx, const struct spdk_nvme_cpl *cpl);

    // for vector io
    struct iovec *iov;  // origin iov
    int iovcnt;         // origin iovcnt
    IOVector iovec;
    static void reset_sgl_fn(void *cb_ctx, uint32_t offset);
    static int next_sge_fn(void *cb_ctx, void **address, uint32_t *length);
};
void CBContextBase::cb_fn(void *cb_ctx, const struct spdk_nvme_cpl *cpl) { __builtin_trap() /* STUB: not implemented */; }

void CBContextBase::reset_sgl_fn(void *cb_ctx, uint32_t offset) { __builtin_trap() /* STUB: not implemented */; }

int CBContextBase::next_sge_fn(void *cb_ctx, void **address, uint32_t *length) { __builtin_trap() /* STUB: not implemented */; }

int nvme_env_init() { __builtin_trap() /* STUB: not implemented */; }

void nvme_env_fini() { __builtin_trap() /* STUB: not implemented */; }

struct spdk_nvme_ctrlr* nvme_probe_attach(const char* trid_str) { __builtin_trap() /* STUB: not implemented */; }

int nvme_detach(struct spdk_nvme_ctrlr* ctrlr) { __builtin_trap() /* STUB: not implemented */; }

struct spdk_nvme_ns* nvme_get_namespace(struct spdk_nvme_ctrlr* ctrlr, uint32_t nsid) { __builtin_trap() /* STUB: not implemented */; }

struct spdk_nvme_qpair* nvme_ctrlr_alloc_io_qpair(struct spdk_nvme_ctrlr* ctrlr, struct spdk_nvme_io_qpair_opts* opts, size_t opts_size) { __builtin_trap() /* STUB: not implemented */; }

int nvme_ctrlr_free_io_qpair(struct spdk_nvme_ctrlr* ctrlr, struct spdk_nvme_qpair* qpair) { __builtin_trap() /* STUB: not implemented */; }

typedef int (*spdk_nvme_ns_cmd_rw) (struct spdk_nvme_ns *ns, struct spdk_nvme_qpair *qpair, void *payload, uint64_t lba, uint32_t lba_count, spdk_nvme_cmd_cb cb_fn, void *cb_arg, uint32_t io_flags);

typedef int (*spdk_nvme_ns_cmd_rwv) (struct spdk_nvme_ns *ns, struct spdk_nvme_qpair *qpair, uint64_t lba, uint32_t lba_count, spdk_nvme_cmd_cb cb_fn, void *cb_arg, uint32_t io_flags, spdk_nvme_req_reset_sgl_cb reset_sgl_fn, spdk_nvme_req_next_sge_cb next_sge_fn);

static int io_helper(struct spdk_nvme_ns* ns, struct spdk_nvme_qpair* qpair, void* buffer, uint64_t lba, uint32_t lba_count, uint32_t io_flags, spdk_nvme_ns_cmd_rw rw_fn) { __builtin_trap() /* STUB: not implemented */; }

int nvme_ns_cmd_write(struct spdk_nvme_ns* ns, struct spdk_nvme_qpair* qpair, void* buffer, uint64_t lba, uint32_t lba_count, uint32_t io_flags) { __builtin_trap() /* STUB: not implemented */; }

int nvme_ns_cmd_read(struct spdk_nvme_ns* ns, struct spdk_nvme_qpair* qpair, void* buffer, uint64_t lba, uint32_t lba_count, uint32_t io_flags) { __builtin_trap() /* STUB: not implemented */; }

static int vec_io_helper(struct spdk_nvme_ns* ns, struct spdk_nvme_qpair* qpair, struct iovec *iov, int iovcnt, uint64_t lba, uint32_t lba_count, uint32_t io_flags, spdk_nvme_ns_cmd_rwv rwv_fn) { __builtin_trap() /* STUB: not implemented */; }

int nvme_ns_cmd_writev(struct spdk_nvme_ns* ns, struct spdk_nvme_qpair* qpair, struct iovec *iov, int iovcnt, uint64_t lba, uint32_t lba_count, uint32_t io_flags) { __builtin_trap() /* STUB: not implemented */; }

int nvme_ns_cmd_readv(struct spdk_nvme_ns* ns, struct spdk_nvme_qpair* qpair, struct iovec *iov, int iovcnt, uint64_t lba, uint32_t lba_count, uint32_t io_flags) { __builtin_trap() /* STUB: not implemented */; }

}   // namespace spdk
}   // namespace photon