#include "photon/net/vdma.h"

#include <photon/common/alog-stdstring.h>
#include <photon/common/string-keyed.h>
#include <photon/common/utility.h>
#include <photon/thread/thread.h>

#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <string>
#include <vector>
#include <unordered_map>

#include <sstream>
#include <iomanip>
#include <iostream>
#include <assert.h>

namespace photon {

class SharedMemoryBuffer : public vDMABuffer {
public:
    SharedMemoryBuffer(uint64_t idx, char* begin_ptr, size_t buffer_size, int type)
    :
    idx_(idx), begin_ptr_(begin_ptr), buffer_size_(buffer_size), type_(type), id_(16, 0)
    { __builtin_trap() /* STUB: not implemented */; }

    SharedMemoryBuffer(std::string_view id, char* shm_begin_ptr, int type)
    :
    type_(type)
    { __builtin_trap() /* STUB: not implemented */; }

    static void encode_to(std::string& str, uint64_t idx, size_t buffer_size) { __builtin_trap() /* STUB: not implemented */; }

    static void decode_from(const std::string_view str, uint64_t* idx, size_t* buffer_size) { __builtin_trap() /* STUB: not implemented */; }

    ~SharedMemoryBuffer() { __builtin_trap() /* STUB: not implemented */; }

    bool is_registered() const override { __builtin_trap() /* STUB: not implemented */; }

    bool is_valid() const override { __builtin_trap() /* STUB: not implemented */; }

    std::string_view id() const override { __builtin_trap() /* STUB: not implemented */; }

    void* address() const override { __builtin_trap() /* STUB: not implemented */; }

    size_t buf_size() const override { __builtin_trap() /* STUB: not implemented */; }

    int type_code() const override { __builtin_trap() /* STUB: not implemented */; }

    uint64_t idx() const { __builtin_trap() /* STUB: not implemented */; }

private:
    uint64_t idx_;
    char* begin_ptr_;
    size_t buffer_size_;
    int type_;

    std::string id_;
};

class SharedMemoryBufferAllocator {
public:
    SharedMemoryBufferAllocator() : shm_size_(0), unit_(0), is_inited_(false) { __builtin_trap() /* STUB: not implemented */; }

    int init(const char* shm_name, size_t shm_size, size_t unit) { __builtin_trap() /* STUB: not implemented */; }

    ~SharedMemoryBufferAllocator() { __builtin_trap() /* STUB: not implemented */; }

    vDMABuffer* alloc_one() { __builtin_trap() /* STUB: not implemented */; }

    int free_one(vDMABuffer* buf) { __builtin_trap() /* STUB: not implemented */; }

    size_t unit() const { __builtin_trap() /* STUB: not implemented */; }

private:
    std::string shm_name_;
    int shm_fd_;
    size_t shm_size_;
    char* shm_begin_ptr_;

    size_t unit_;
    size_t nbuffer_;

    photon::mutex mutex_;
    std::vector<SharedMemoryBuffer> buffers_;
    std::vector<bool> used_mark_;

    bool is_inited_;
};

class SharedMemoryTarget : public vDMATarget {
public:
    int init(const char* shm_name, size_t shm_size, size_t unit) { __builtin_trap() /* STUB: not implemented */; }

    vDMABuffer* alloc(size_t size) override { __builtin_trap() /* STUB: not implemented */; }

    int dealloc(vDMABuffer* buf) override { __builtin_trap() /* STUB: not implemented */; }

    vDMABuffer* register_memory(void* buf, size_t size) override { __builtin_trap() /* STUB: not implemented */; }

    int unregister_memory(vDMABuffer* vbuf) override { __builtin_trap() /* STUB: not implemented */; }

private:
    // allocator_ has the mutex lock
    SharedMemoryBufferAllocator allocator_;
    static const int max_retry_ = 10000;
};


class SharedMemoryInitiator : public vDMAInitiator {
public:
    SharedMemoryInitiator(const char* shm_name, size_t shm_size)
    :
    shm_name_(shm_name), shm_size_(shm_size)
    { __builtin_trap() /* STUB: not implemented */; }

    ~SharedMemoryInitiator() { __builtin_trap() /* STUB: not implemented */; }

    vDMABuffer* map(std::string_view id) override { __builtin_trap() /* STUB: not implemented */; }

    int unmap(vDMABuffer* buffer) override { __builtin_trap() /* STUB: not implemented */; }

    int write(vDMABuffer* vbuf, size_t size, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }

    int read(vDMABuffer* vbuf, size_t size, off_t offset) override { __builtin_trap() /* STUB: not implemented */; }

private:
    std::string shm_name_;
    int shm_fd_;
    size_t shm_size_;
    char* shm_begin_ptr_;

    photon::mutex mutex_;
    unordered_map_string_key<std::unique_ptr<SharedMemoryBuffer>> buf_map_;
};

vDMATarget* new_shm_vdma_target(const char* shm_name, size_t shm_size, size_t unit) { __builtin_trap() /* STUB: not implemented */; }

vDMAInitiator* new_shm_vdma_initiator(const char* shm_name, size_t shm_size) { __builtin_trap() /* STUB: not implemented */; }

}   // namespace photon
