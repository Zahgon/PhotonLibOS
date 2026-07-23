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

#include <memory>
#include <type_traits>
#include <cstring>
#include <photon/common/utility.h>
#include "codec.h"

#undef  LOG_ERROR_RETURN
#define LOG_ERROR_RETURN(a, b, ...) return b;

namespace photon {
namespace net {
namespace http {

struct HuffmanDecodeEntry {
    uint8_t next_state = 0;
    uint8_t num_symbols = 0;
    uint8_t symbols[2] = {0, 0};
};

typedef HuffmanDecodeEntry (*HuffmanDecodeTable)[256];

#include "code.i"

inline uint8_t bswap(char x) { __builtin_trap() /* STUB: not implemented */; }
inline uint32_t bswap(uint32_t x) { __builtin_trap() /* STUB: not implemented */; }

size_t huffman_encoded_length(std::string_view src) { __builtin_trap() /* STUB: not implemented */; }

ssize_t huffman_encode(std::string_view src, char* dst, const char* dst_end) { __builtin_trap() /* STUB: not implemented */; }

#include "tree.i"

static ssize_t huffman_decode_slow(std::string_view src, char* dst,
            const char* dst_end, uint16_t* start_node = nullptr) { __builtin_trap() /* STUB: not implemented */; }

struct _HuffmanDecodeTable {
    HuffmanDecodeEntry huffman_decode_table[256][256];
    _HuffmanDecodeTable() { __builtin_trap() /* STUB: not implemented */; }
};

[[maybe_unused]] static const HuffmanDecodeTable get_huffman_decode_table() { __builtin_trap() /* STUB: not implemented */; }

ssize_t huffman_decode(std::string_view src, char* dst, const char* dst_end) { __builtin_trap() /* STUB: not implemented */; }

}
}
}
