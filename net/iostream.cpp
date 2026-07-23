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

#include "iostream.h"
#include <photon/common/alog.h>

namespace photon {
namespace net {

#define _EOF traits_type::eof()
#define NOT_EOF(x) traits_type::not_eof((x))
#define TO_INT(x) traits_type::to_int_type((x))
#define EQ_INT(a, b) traits_type::eq_int_type((a), (b))

class streambuf : public std::streambuf {
    ISocketStream* _sock;
    char _ibuf[1024];
    char _obuf[1024];
    bool _owner;

public:
    explicit streambuf(ISocketStream* sock, bool owner_ship) :
        _sock(sock), _owner(owner_ship) { __builtin_trap() /* STUB: not implemented */; }

    ~streambuf() { __builtin_trap() /* STUB: not implemented */; }

    int underflow() override { __builtin_trap() /* STUB: not implemented */; }

    int_type overflow(int_type value) override  { __builtin_trap() /* STUB: not implemented */; };

    int sync() override { __builtin_trap() /* STUB: not implemented */; }
};

class iostream : public streambuf, public std::iostream {
public:
    iostream(ISocketStream* sock, bool owner_ship) :
        streambuf(sock, owner_ship), std::iostream(this) { __builtin_trap() /* STUB: not implemented */; }
};

std::iostream* new_iostream(ISocketStream* sock, bool owner_ship) { __builtin_trap() /* STUB: not implemented */; }


}
}
