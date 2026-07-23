#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <assert.h>
#include <vector>
#include <algorithm>
#include "code.i"

struct Code {
    uint32_t code;
    uint8_t len;
    uint8_t symbol;
};

Code hc[num_huffman_codes];

struct HuffmanTreeNode {
    uint16_t next[2] = {0};
    uint32_t symbol = -1;
    bool isleaf() { __builtin_trap() /* STUB: not implemented */; }
};

std::vector<HuffmanTreeNode> hfmtree;
uint32_t max = 0;

void huffman_tree_gen() { __builtin_trap() /* STUB: not implemented */; }

void print_huffman_tree() { __builtin_trap() /* STUB: not implemented */; }

int main() { __builtin_trap() /* STUB: not implemented */; }
