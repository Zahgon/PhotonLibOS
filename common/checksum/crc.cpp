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

#include "crc32c.h"
#include "crc64ecma.h"
#include "crc_tables.h"
#include <stdlib.h>
#if defined(__linux__) && defined(__aarch64__)
#include <sys/auxv.h>
#include <asm/hwcap.h>
#endif
#include <photon/common/utility.h>
#include <photon/common/alog.h>

template<typename T, typename F1, typename F8> __attribute__((always_inline))
inline T do_crc(const uint8_t *data, size_t nbytes, T crc, F1 f1, F8 f8) { __builtin_trap() /* STUB: not implemented */; }

template<size_t begin, size_t end, ssize_t step, typename F,
        typename = typename std::enable_if<begin != end>::type>
inline __attribute__((always_inline))
void static_loop(const F& f) { __builtin_trap() /* STUB: not implemented */; }

template<size_t begin, size_t end, ssize_t step, typename F, typename = void,
        typename = typename std::enable_if<begin == end>::type>
inline __attribute__((always_inline))
void static_loop(const F& f) { __builtin_trap() /* STUB: not implemented */; }

// Conditional value: returns val if c is true, 0 otherwise
template<typename T>
inline __attribute__((always_inline)) T cval(bool c, T val) { __builtin_trap() /* STUB: not implemented */; }

template<typename T>
struct TableCRC {
    typedef T (*Table)[256];
    Table table = (Table) malloc(sizeof(*table) * 8);
    ~TableCRC() { __builtin_trap() /* STUB: not implemented */; }
    TableCRC(T POLY) { __builtin_trap() /* STUB: not implemented */; }
    __attribute__((always_inline))
    T operator()(const uint8_t *buffer, size_t nbytes, T crc) const { __builtin_trap() /* STUB: not implemented */; }
};

uint32_t crc32c_sw(const uint8_t *buffer, size_t nbytes, uint32_t crc) { __builtin_trap() /* STUB: not implemented */; }

uint64_t crc64ecma_sw(const uint8_t *buffer, size_t nbytes, uint64_t crc) { __builtin_trap() /* STUB: not implemented */; }

uint64_t crc64ecma_hw_sse128(const uint8_t *buf, size_t len, uint64_t crc);
uint64_t crc64ecma_hw_avx512(const uint8_t *buf, size_t len, uint64_t crc);
uint32_t (*crc32c_auto)(const uint8_t*, size_t, uint32_t) = nullptr;
uint32_t (*crc32c_combine_auto)(uint32_t crc1, uint32_t crc2, uint32_t len2);
uint32_t (*crc32c_combine_series_auto)(uint32_t* crc, uint32_t part_size, uint32_t n_parts);
void (*crc32c_series_auto)(const uint8_t *buffer, uint32_t part_size, uint32_t n_parts, uint32_t* crc_parts);
uint64_t (*crc64ecma_auto)(const uint8_t *data, size_t nbytes, uint64_t crc);
uint64_t (*crc64ecma_combine_auto)(uint64_t crc1, uint64_t crc2, uint32_t len2);
uint64_t (*crc64ecma_combine_series_auto)(uint64_t* crc, uint32_t part_size, uint32_t n_parts);
void (*crc64ecma_series_auto)(const uint8_t *buffer, uint32_t part_size, uint32_t n_parts, uint64_t* crc_parts);
uint32_t (*crc32c_trim_auto)(CRC32C_Component all, CRC32C_Component prefix, CRC32C_Component suffix);
uint64_t (*crc64ecma_trim_auto)(CRC64ECMA_Component all, CRC64ECMA_Component prefix,CRC64ECMA_Component suffix);

__attribute__((constructor))
static void crc_init() { __builtin_trap() /* STUB: not implemented */; }

// =============================================================================
// Architecture-specific implementation
// =============================================================================

#if defined(__x86_64__)
#include <immintrin.h>
#ifdef __clang__
#pragma clang attribute push (__attribute__((target("crc32,sse4.1,pclmul"))), apply_to=function)
#else // __GNUC__
#pragma GCC push_options
#pragma GCC target ("crc32,sse4.1,pclmul")
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Winit-self"
#endif

// CRC32C hardware instructions for x86
inline __attribute__((always_inline)) uint32_t crc32c(uint32_t crc, uint8_t data) { __builtin_trap() /* STUB: not implemented */; }
inline __attribute__((always_inline)) uint32_t crc32c(uint32_t crc, uint16_t data) { __builtin_trap() /* STUB: not implemented */; }
inline __attribute__((always_inline)) uint32_t crc32c(uint32_t crc, uint32_t data) { __builtin_trap() /* STUB: not implemented */; }
inline __attribute__((always_inline)) uint32_t crc32c(uint32_t crc, uint64_t data) { __builtin_trap() /* STUB: not implemented */; }

#elif defined(__aarch64__)
#include "mm_intrin_neon.h"
#ifdef __clang__
#pragma clang attribute push (__attribute__((target("aes,crc"))), apply_to=function)
#else // __GNUC__
#pragma GCC push_options
#pragma GCC target ("+crc+crypto")
#pragma GCC diagnostic ignored "-Wstrict-aliasing"
#endif

// CRC32C hardware instructions for ARM
inline __attribute__((always_inline)) uint32_t crc32c(uint32_t crc, uint8_t data) { __builtin_trap() /* STUB: not implemented */; }
inline __attribute__((always_inline)) uint32_t crc32c(uint32_t crc, uint16_t data) { __builtin_trap() /* STUB: not implemented */; }
inline __attribute__((always_inline)) uint32_t crc32c(uint32_t crc, uint32_t data) { __builtin_trap() /* STUB: not implemented */; }
inline __attribute__((always_inline)) uint32_t crc32c(uint32_t crc, uint64_t data) { __builtin_trap() /* STUB: not implemented */; }

#else
#error "Unsupported architecture"
#endif

// =============================================================================
// SIMD helpers
// =============================================================================

using v128 = __m128i;

// Combined PCLMULQDQ operation: clmul<0x10> ^ clmul<0x01>
inline __attribute__((always_inline))
v128 fold(v128 x, v128 rk) { __builtin_trap() /* STUB: not implemented */; }

// Load small buffer (< 16 bytes)
#pragma GCC diagnostic ignored "-Wstrict-aliasing"
inline __attribute__((always_inline)) v128 load_small(const void* data, size_t n) { __builtin_trap() /* STUB: not implemented */; }

template<size_t blksz, typename T> inline __attribute__((always_inline))
void crc32c_hw_block(const uint8_t*& data, size_t& nbytes, uint32_t& crc) { __builtin_trap() /* STUB: not implemented */; }

inline __attribute__((always_inline))
void crc32c_hw_tiny(uint64_t d, size_t nbytes, uint32_t& crc) { __builtin_trap() /* STUB: not implemented */; }

inline __attribute__((always_inline))
void crc32c_hw_small(const uint8_t*& data, size_t nbytes, uint32_t& crc) { __builtin_trap() /* STUB: not implemented */; }

template<uint16_t blksz> inline __attribute__((always_inline))
bool crc32c_3way_ILP(const uint8_t*& data, size_t& nbytes, uint32_t& crc) { __builtin_trap() /* STUB: not implemented */; }

// This is a portable re-imlementation of crc32_iscsi_00()
// in pure x86_64 assembly in ISA-L. It is as fast as the
// latter one for both small and big data blocks. And it is
// event faster than the ARMv8 counterpart in ISA-L, i.e.
// crc32_iscsi_crc_ext().
uint32_t crc32c_hw_portable(const uint8_t *data, size_t nbytes, uint32_t crc) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_hw_simple(const uint8_t *data, size_t nbytes, uint32_t crc) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_hw(const uint8_t *data, size_t nbytes, uint32_t crc) { __builtin_trap() /* STUB: not implemented */; }

// *virtually* pad or remove `len` bytes of trailing 0s
// to source data, and return resulting crc value
template<typename T> inline
T crc_apply_shifts(T crc, uint32_t len, const T* table,
                   T (*apply_shift)(T, T)) { __builtin_trap() /* STUB: not implemented */; }

inline v128 clmul64_128(uint64_t a, uint64_t b) { __builtin_trap() /* STUB: not implemented */; }

static uint32_t clmul_modp_crc32c_hw(uint32_t crc1, uint32_t x) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_combine_hw(uint32_t crc1, uint32_t crc2, uint32_t len2) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_combine_series_hw(uint32_t* crc, uint32_t part_size, uint32_t n_parts) { __builtin_trap() /* STUB: not implemented */; }

// (a*b) % poly
template<typename T, T POLY> inline
T clmul_modp_sw(T a, T b) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_combine_sw(uint32_t crc1, uint32_t crc2, uint32_t len2) { __builtin_trap() /* STUB: not implemented */; }

static uint32_t crc32c_rshift_hw(uint32_t crc, size_t len) { __builtin_trap() /* STUB: not implemented */; }

static uint32_t crc32c_rshift_sw(uint32_t crc, size_t len) { __builtin_trap() /* STUB: not implemented */; }

template<typename T, typename F1, typename F2> static inline
auto do_crc_trim(T all, T prefix, T suffix, F1 rm_prefix, F2 rm_suffix) -> decltype(all.crc) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_trim_sw(CRC32C_Component all, CRC32C_Component prefix, CRC32C_Component suffix) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_trim_hw(CRC32C_Component all, CRC32C_Component prefix, CRC32C_Component suffix) { __builtin_trap() /* STUB: not implemented */; }

uint32_t crc32c_combine_series_sw(uint32_t* crc, uint32_t part_size, uint32_t n_parts) { __builtin_trap() /* STUB: not implemented */; }

void crc32c_series_sw(const uint8_t *buffer, uint32_t part_size, uint32_t n_parts, uint32_t* crc_parts) { __builtin_trap() /* STUB: not implemented */; }

void crc32c_series_hw(const uint8_t *buffer, uint32_t part_size, uint32_t n_parts, uint32_t* crc_parts) { __builtin_trap() /* STUB: not implemented */; }

// Helper tables for CRC64 SIMD operations
namespace {

// Mask table for SIMD blending operations
alignas(16) constexpr uint64_t simd_mask_table[] = {
    0xFFFFFFFFFFFFFFFF, 0x0000000000000000,  // mask1: all 1s, all 0s
    0xFFFFFFFF00000000, 0xFFFFFFFFFFFFFFFF,  // mask2: upper 32 bits
    0x8080808080808080, 0x8080808080808080,  // mask3: sign bits
};

// PSHUFB shift table for byte shuffling
constexpr uint64_t pshufb_shf_table[] = {
    0x8786858483828100, 0x8f8e8d8c8b8a8988,  // shift left pattern
    0x0706050403020100, 0x000e0d0c0b0a0908,  // identity + right shift
};

} // anonymous namespace

// SIMD mask accessor
inline v128 simd_mask(int i) { __builtin_trap() /* STUB: not implemented */; }

inline v128 get_shift_constant(size_t i) { __builtin_trap() /* STUB: not implemented */; }

#define LOAD_RK64_512(x) _mm512_load_si512((const v512*)&crc64_rk_table[x])
#define LOAD_RK64(x) _mm_load_si128((const v128*)&crc64_rk_table[x])
#define CRC64_RK1       LOAD_RK64(12)     // shift 16 bytes
#define CRC64_RK3       LOAD_RK64(18)     // shift 128 bytes
#define CRC64_RK_1_2    LOAD_RK64(16)     // shift 256 bytes
#define CRC64_RK7       LOAD_RK64(20)     // barrett constants

inline __attribute__((always_inline))
v128 crc64ecma_hw_big_sse(const uint8_t*& data, size_t& nbytes, uint64_t crc) { __builtin_trap() /* STUB: not implemented */; }

inline uint64_t barrett_reduce_64(v128 x) { __builtin_trap() /* STUB: not implemented */; }

template<typename F> inline __attribute__((always_inline))
uint64_t crc64ecma_hw_portable(const uint8_t *data, size_t nbytes, uint64_t crc, F hw_big) { __builtin_trap() /* STUB: not implemented */; }

uint64_t crc64ecma_hw_sse128(const uint8_t *buf, size_t len, uint64_t crc) { __builtin_trap() /* STUB: not implemented */; }

static uint64_t clmul_modp_crc64ecma_hw(uint64_t crc, uint64_t x) { __builtin_trap() /* STUB: not implemented */; }

uint64_t crc64ecma_combine_hw(uint64_t crc1, uint64_t crc2, uint32_t len2) { __builtin_trap() /* STUB: not implemented */; }

// (a*b) % poly
inline uint64_t clmul_modp64_sw(uint64_t a, uint64_t b) { __builtin_trap() /* STUB: not implemented */; }

uint64_t crc64ecma_combine_sw(uint64_t crc1, uint64_t crc2, uint32_t len2) { __builtin_trap() /* STUB: not implemented */; }

// crc64ecma_rshift_table is now in crc_tables.cpp

static uint64_t crc64ecma_rshift_hw(uint64_t crc, uint64_t n) { __builtin_trap() /* STUB: not implemented */; }

static uint64_t crc64ecma_rshift_sw(uint64_t crc, uint64_t n) { __builtin_trap() /* STUB: not implemented */; }

uint64_t crc64ecma_trim_hw(CRC64ECMA_Component all,
                           CRC64ECMA_Component prefix,
                           CRC64ECMA_Component suffix) { __builtin_trap() /* STUB: not implemented */; }

uint64_t crc64ecma_trim_sw(CRC64ECMA_Component all,
                           CRC64ECMA_Component prefix,
                           CRC64ECMA_Component suffix) { __builtin_trap() /* STUB: not implemented */; }


#ifdef __x86_64__
#ifdef __APPLE__ // apple basically doens't support avx-512
uint64_t crc64ecma_hw_avx512(const uint8_t *buf, size_t len, uint64_t crc) { __builtin_trap() /* STUB: not implemented */; }
#else
#ifdef __clang__
#pragma clang attribute pop
#pragma clang attribute push (__attribute__((target("crc32,sse4.1,pclmul,avx512f,avx512dq,avx512vl,vpclmulqdq"))), apply_to=function)
#else // __GNUC__
#pragma GCC push_options
#pragma GCC target ("crc32,sse4.1,pclmul,avx512f,avx512dq,avx512vl,vpclmulqdq")
#endif
// crc64_rk512 accessor is in crc_tables.h

#if !defined(__OPTIMIZE__)
# define PHOTON_CRC512_INLINE inline
#else
# define PHOTON_CRC512_INLINE inline __attribute__((always_inline))
#endif

using v512 = __m512i;
PHOTON_CRC512_INLINE
v512 fold512(v512 a, v512 b) { __builtin_trap() /* STUB: not implemented */; };

PHOTON_CRC512_INLINE
v512 fold512(v512 a, v512 b, v512 c) { __builtin_trap() /* STUB: not implemented */; };

PHOTON_CRC512_INLINE
v512 fold512(v512 a, v512 b, const v512* c) { __builtin_trap() /* STUB: not implemented */; }

PHOTON_CRC512_INLINE
__m128i crc64ecma_hw_big_avx512(const uint8_t*& data, size_t& nbytes, uint64_t crc) { __builtin_trap() /* STUB: not implemented */; }

uint64_t crc64ecma_hw_avx512(const uint8_t *buf, size_t len, uint64_t crc) { __builtin_trap() /* STUB: not implemented */; }
#ifdef __clang__
#pragma clang attribute pop
#else // __GNUC__
#pragma GCC pop_options
#endif

#endif  // apple
#endif  // __x86_64__

uint64_t crc64ecma_hw(const uint8_t *buffer, size_t nbytes, uint64_t crc) { __builtin_trap() /* STUB: not implemented */; }

// Pop the basic SSE/PCLMUL pragma that was pushed at the beginning of this file
#if defined(__x86_64__)
#ifdef __clang__
#pragma clang attribute pop
#else // __GNUC__
#pragma GCC pop_options
#endif
#elif defined(__aarch64__)
#ifdef __clang__
#pragma clang attribute pop
#else // __GNUC__
#pragma GCC pop_options
#endif
#endif // architecture
