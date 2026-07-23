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

#include "utils.h"

#include <inttypes.h>
#include <netdb.h>
#include <sys/socket.h>
#include <unistd.h>

#include <chrono>
#include <thread>
#include <string>

#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/thread/thread11.h>
#include <photon/common/utility.h>
#include <photon/common/expirecontainer.h>
#include "socket.h"
#include "basic_socket.h"

namespace photon {
namespace net {

IPAddr gethostbypeer(IPAddr remote) { __builtin_trap() /* STUB: not implemented */; }

IPAddr gethostbypeer(std::string_view domain) { __builtin_trap() /* STUB: not implemented */; }

int _gethostbyname(std::string_view name, TempDelegate<int, IPAddr> append_op) { __builtin_trap() /* STUB: not implemented */; }

struct xlator {
    unsigned char _;
    unsigned char a : 6;
    unsigned char b : 6;
    unsigned char c : 6;
    unsigned char d : 6;
} __attribute__((packed));
#ifndef _WIN32
static_assert(sizeof(xlator) == 4, "...");
#endif

inline __attribute__((always_inline))
void base64_translate_3to4(const char *in, char *out)  { __builtin_trap() /* STUB: not implemented */; }

void Base64Encode(std::string_view in, std::string &out) { __builtin_trap() /* STUB: not implemented */; }

static bool do_zerocopy_available() { __builtin_trap() /* STUB: not implemented */; }

bool zerocopy_available() { __builtin_trap() /* STUB: not implemented */; }


static const char base64_index_min = '+';
static const char base64_index_max = 'z';
#define EI 255
static unsigned char base64_index_map[]= {
    //'+', ',', '-', '.', '/', '0', '1', '2', '3', '4', '5', '6', '7', '8', '9', ':', ';', '<', '=', '>', '?', '@',
       62,  EI,  EI,  EI,  63,  52,  53,  54,  55,  56,  57,  58,  59,  60,  61,  EI,  EI,  EI,  EI,  EI,  EI,  EI,
    //'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z',
        0,   1,   2,   3,   4,   5,   6,   7,   8,   9,  10,  11,  12,  13,  14,  15,  16,  17,  18,  19,  20,  21,  22,  23,  24,  25,
    //'[', '\', ']', '^', '_', '`',
        EI, EI,  EI,  EI,  EI,  EI,
    //abcdefghijklmnopqrstuvwxyz
        26, 27,  28,  29,  30,  31,  32,  33,  34,  35,  36,  37, 38, 39, 40, 41, 42,  43,  44,  45,  46,  47,  48,  49,  50,  51,  52 };

static unsigned char get_index_of(char val, bool &ok) { __builtin_trap() /* STUB: not implemented */; }
 #undef EI

inline
bool base64_translate_4to3(const char *in, char *out)  { __builtin_trap() /* STUB: not implemented */; }

bool Base64Decode(std::string_view in, std::string &out) { __builtin_trap() /* STUB: not implemented */; }

class DefaultResolver : public Resolver {
protected:
    struct IPAddrNode : public intrusive_list_node<IPAddrNode> {
        IPAddr addr;
        IPAddrNode(IPAddr addr) : addr(addr) { __builtin_trap() /* STUB: not implemented */; }
    };
    struct IPAddrList : public intrusive_list<IPAddrNode>, spinlock {
        ~IPAddrList() { __builtin_trap() /* STUB: not implemented */; }
    };
    struct ResolveCtx {
        std::string host;
        Delegate<bool, IPAddr> filter;
        spinlock lock;
        IPAddrList *addrs;
        photon::semaphore sem;
    };
    IPAddr do_resolve(std::string_view host, Delegate<bool, IPAddr> filter) { __builtin_trap() /* STUB: not implemented */; }

public:
    DefaultResolver(uint64_t cache_ttl, uint64_t resolve_timeout)
        : dnscache_(cache_ttl), resolve_timeout_(resolve_timeout) { __builtin_trap() /* STUB: not implemented */; }
    IPAddr resolve(std::string_view host) override { __builtin_trap() /* STUB: not implemented */; }

    IPAddr resolve_filter(std::string_view host, Delegate<bool, IPAddr> filter) override { __builtin_trap() /* STUB: not implemented */; }

    void discard_cache(std::string_view host, IPAddr ip) override { __builtin_trap() /* STUB: not implemented */; }

private:
    ObjectCache<std::string, IPAddrList*> dnscache_;
    uint64_t resolve_timeout_;
};

Resolver* new_default_resolver(uint64_t cache_ttl, uint64_t resolve_timeout) { __builtin_trap() /* STUB: not implemented */; }

int parse_address_list(std::string_view list, std::vector<EndPoint>* addresses, uint16_t default_port) { __builtin_trap() /* STUB: not implemented */; }


}  // namespace net
}
