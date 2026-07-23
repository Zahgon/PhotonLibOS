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

#include "path.h"
#include <dirent.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <photon/common/utility.h>
#include "string.h"
#include "assert.h"
#include <photon/common/alog.h>
#include <photon/common/alog-stdstring.h>
#include <photon/common/enumerable.h>

using namespace std;

#define ERROR_RETURN(no, ret) { errno = no; return ret; }

#define SEEK2NODE(node, fn, create_path)    \
    Node* node;                             \
    std::string fn;                         \
    {                                       \
        Path p(path);                       \
        auto dir_base = p.dir_base_name();  \
        node = seek2node(dir_base.first, create_path);  \
        if (!node) return -1;               \
        fn = string(dir_base.second);       \
    }

#define SEEK2ENT(node, it)                  \
    Node::iterator it;                      \
    SEEK2NODE(node, __fn__, false)          \
    it = node->find(__fn__);                \
    if (it == node->end())                  \
        ERROR_RETURN(ENOENT, -1);

namespace photon {
namespace fs
{
    void Path::iterator::set(const char* p)
    { __builtin_trap() /* STUB: not implemented */; }

    bool Path::level_valid()
    { __builtin_trap() /* STUB: not implemented */; }

    // 1. no relative path. Use Tree::Node to transform relative path to absolute one.
    // 2. If pathname is not ended with '/', mkdir_recursive will regard it as a file and then create its base,
    //    which differs from Linux mkdir -p
    int mkdir_recursive(const string_view &pathname, IFileSystem* fs, mode_t mode) { __builtin_trap() /* STUB: not implemented */; }

    namespace Tree
    {
        Node* Node::seek2node(string_view path, bool create_path)
        { __builtin_trap() /* STUB: not implemented */; }
        int Node::creat(string_view path, void* v, bool create_path)
        { __builtin_trap() /* STUB: not implemented */; }
        int Node::read(string_view path, void** v)
        { __builtin_trap() /* STUB: not implemented */; }
        int Node::write(string_view path, void* v)
        { __builtin_trap() /* STUB: not implemented */; }
        int Node::unlink(string_view path)
        { __builtin_trap() /* STUB: not implemented */; }
        int Node::mkdir(string_view path, bool _p)
        { __builtin_trap() /* STUB: not implemented */; }
        int Node::rmdir(string_view path)
        { __builtin_trap() /* STUB: not implemented */; }
        int Node::stat(string_view path)
        { __builtin_trap() /* STUB: not implemented */; }
        Node* Node::chdir(string_view path)
        { __builtin_trap() /* STUB: not implemented */; }
    }

    Walker::Walker(IFileSystem* fs, string_view path)
    { __builtin_trap() /* STUB: not implemented */; }
    int Walker::enter_dir()
    { __builtin_trap() /* STUB: not implemented */; }
    int Walker::is_dir(dirent* entry)
    { __builtin_trap() /* STUB: not implemented */; }
    void Walker::path_push_back(string_view s) { __builtin_trap() /* STUB: not implemented */; }
    void Walker::path_pop_back(size_t len1) { __builtin_trap() /* STUB: not implemented */; }
    int Walker::next()
    { __builtin_trap() /* STUB: not implemented */; }
}
}
