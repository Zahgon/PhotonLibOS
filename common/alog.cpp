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

#ifdef _WIN64
#define _POSIX_C_SOURCE 1
#endif
#include "alog.h"
#include "lockfree_queue.h"
#include "photon/thread/thread.h"
#include "photon/io/fd-events.h"
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <limits.h>
#include <algorithm>
#include <thread>
#include <chrono>
#include <photon/common/iovector.h>
#include <sys/uio.h>
#include <vector>
#include <sys/time.h>
using namespace std;

static uint32_t now0;

class BaseLogOutput : public ILogOutput {
public:
    uint64_t throttle = -1ULL;
    uint64_t count = 0;
    uint32_t ts = 0;
    int log_file_fd;
    constexpr BaseLogOutput(int fd = 0) : log_file_fd(fd) { }
    unsigned char level_color[ALOG_AUDIT + 1] = { ALOG_COLOR_DARKGRAY,
           ALOG_COLOR_NOTHING, ALOG_COLOR_YELLOW, ALOG_COLOR_RED,
           ALOG_COLOR_MAGENTA, ALOG_COLOR_CYAN,   ALOG_COLOR_GREEN};
    void clear_color() { __builtin_trap() /* STUB: not implemented */; }
    uint16_t decode(uint16_t c) { __builtin_trap() /* STUB: not implemented */; }
    uint16_t get_color(unsigned int level) { __builtin_trap() /* STUB: not implemented */; }
    int set_level_color(int level, unsigned char code) override { __builtin_trap() /* STUB: not implemented */; }

    struct LineIOV {
        struct iovec iov[3];
        size_t total_length;
        uint8_t iovst, iovcnt;
        char color_prefix[6] = "\033[00m";
        LineIOV(uint16_t color, const char* begin, const char* end) { __builtin_trap() /* STUB: not implemented */; }
        iovec* start() { __builtin_trap() /* STUB: not implemented */; }
        int count() { __builtin_trap() /* STUB: not implemented */; }
    };
    void write(int level, const char* begin, const char* end) override { __builtin_trap() /* STUB: not implemented */; }
    void throttle_block() { __builtin_trap() /* STUB: not implemented */; }
    virtual int get_log_file_fd() override { __builtin_trap() /* STUB: not implemented */; }
    virtual uint64_t set_throttle(uint64_t t = -1) override { __builtin_trap() /* STUB: not implemented */; }
    virtual uint64_t get_throttle() override { __builtin_trap() /* STUB: not implemented */; }
    virtual void destruct() override { __builtin_trap() /* STUB: not implemented */; }
};

static BaseLogOutput _log_output_stdout(1);
static BaseLogOutput _log_output_stderr(2);
ILogOutput* const log_output_stdout = &_log_output_stdout;
ILogOutput* const log_output_stderr = &_log_output_stderr;

class LogOutputNull : public BaseLogOutput {
public:
    void write(int, const char* , const char* ) override { __builtin_trap() /* STUB: not implemented */; }
};

static LogOutputNull _log_output_null;
ILogOutput* const log_output_null = &_log_output_null;

#ifndef DEFAULT_LOG_LEVEL
#define DEFAULT_LOG_LEVEL ALOG_DEBUG
#endif
ALogLogger default_logger {log_output_stdout, DEFAULT_LOG_LEVEL};
ALogLogger default_audit_logger {log_output_null, ALOG_AUDIT};

uint32_t& log_output_level = default_logger.log_level;
ILogOutput* &log_output = default_logger.log_output;

void LogFormatter::put(ALogBuffer& buf, FP x)
{ __builtin_trap() /* STUB: not implemented */; }

static inline void put_uint64(LogFormatter* log, ALogBuffer& buf, uint64_t x)
{ __builtin_trap() /* STUB: not implemented */; }

void LogFormatter::put_integer(ALogBuffer& buf, uint64_t x)
{ __builtin_trap() /* STUB: not implemented */; }

static void move_and_fill(char* begin, char*& ptr, uint64_t width, char padding)
{ __builtin_trap() /* STUB: not implemented */; }

void LogFormatter::put_integer_hbo(ALogBuffer& buf, ALogInteger X)
{ __builtin_trap() /* STUB: not implemented */; }

//static inline void insert_comma(char* begin, char*& ptr, uint64_t width, char padding)
static void insert_commas(char*& digits_end, uint64_t ndigits)
{ __builtin_trap() /* STUB: not implemented */; }

void LogFormatter::put_integer_dec(ALogBuffer& buf, ALogInteger x)
{ __builtin_trap() /* STUB: not implemented */; }

class LogOutputFile final : public BaseLogOutput {
public:
    uint64_t log_file_size_limit = 0;
    char* log_file_name = nullptr;
    atomic<uint64_t> log_file_size{0};
    unsigned int log_file_max_cnt = 10;

    LogOutputFile() { __builtin_trap() /* STUB: not implemented */; }

    virtual void destruct() override { __builtin_trap() /* STUB: not implemented */; }

    int fopen(const char* fn) { __builtin_trap() /* STUB: not implemented */; }

    void write(int level, const char* begin, const char* end) override { __builtin_trap() /* STUB: not implemented */; }

    static inline void add_generation(char* buf, int size,
                                      unsigned int generation) { __builtin_trap() /* STUB: not implemented */; }

    void log_output_file_setting(int fd) { __builtin_trap() /* STUB: not implemented */; }

    int log_output_file_setting(const char* fn, uint64_t rotate_limit,
                                int max_log_files) { __builtin_trap() /* STUB: not implemented */; }

    void reopen_log_output_file() { __builtin_trap() /* STUB: not implemented */; }

    void log_file_rotate() { __builtin_trap() /* STUB: not implemented */; }

    int log_output_file_close() { __builtin_trap() /* STUB: not implemented */; }
};

static const uint64_t SPSC_CAPACITY     = 1024 * 1024ULL;
static const int      MIN_NUM_OF_QUEUES = 1;
static const int      MAX_NUM_OF_QUEUES = 128;
static const uint32_t MAX_YIELD_TURNS   = 1024;

class AsyncLogOutput final : public BaseLogOutput {
public:
    ILogOutput* log_output;
    photon::semaphore sem;
    std::thread background;
    typedef LockfreeSPSCRingQueue<char, SPSC_CAPACITY> spsc;
    std::vector<std::unique_ptr<spsc>> buf;
    std::vector<std::unique_ptr<photon::spinlock>> lock;
    int num_of_queues;
    bool stopped = false;

    AsyncLogOutput(ILogOutput* output, int num) : log_output(output), num_of_queues(num) { __builtin_trap() /* STUB: not implemented */; }

    void worker() { __builtin_trap() /* STUB: not implemented */; }

    uint64_t writeback() { __builtin_trap() /* STUB: not implemented */; }

    void write(int level, const char* begin, const char* end) override { __builtin_trap() /* STUB: not implemented */; }
    virtual int get_log_file_fd() override { __builtin_trap() /* STUB: not implemented */; }
    virtual uint64_t set_throttle(uint64_t t = -1ULL) override { __builtin_trap() /* STUB: not implemented */; }
    virtual uint64_t get_throttle() override { __builtin_trap() /* STUB: not implemented */; }
    virtual void destruct() override { __builtin_trap() /* STUB: not implemented */; }
};

ILogOutput* new_log_output_file(const char* fn, uint64_t rotate_limit,
                                int max_log_files, uint64_t throttle, bool rotate_on_start) { __builtin_trap() /* STUB: not implemented */; }

ILogOutput* new_log_output_file(int fd, uint64_t throttle) { __builtin_trap() /* STUB: not implemented */; }

ILogOutput* new_async_log_output(ILogOutput* output, int num_of_queues) { __builtin_trap() /* STUB: not implemented */; }

// default_log_file is not defined in header
// so that user can not operate it unless using
// log_output_file(...) and log_output_file_close()
static LogOutputFile default_log_output_file;

int log_output_file(int fd, uint64_t throttle) { __builtin_trap() /* STUB: not implemented */; }

int log_output_file(const char* fn, uint64_t rotate_limit, int max_log_files, uint64_t throttle) { __builtin_trap() /* STUB: not implemented */; }

int log_output_file_close() { __builtin_trap() /* STUB: not implemented */; }

// for using variable `timezone` later
__attribute__((constructor))
static void __init_timezone() { __builtin_trap() /* STUB: not implemented */; }

struct TM : tm {
    uint64_t tsdelta = 0;
    uint32_t dayid = -1, minuteid = -1, tm_usec;
    TM() : tm{0} { __builtin_trap() /* STUB: not implemented */; }
    template<typename T>
    T cut(T& x, uint64_t mod) { __builtin_trap() /* STUB: not implemented */; }
    void update(uint64_t now0) { __builtin_trap() /* STUB: not implemented */; }
};

static thread_local TM alog_time;

LogBuffer& operator << (LogBuffer& log, const Prologue& pro)
{ __builtin_trap() /* STUB: not implemented */; }

LogBuffer& operator << (LogBuffer& log, ERRNO e) { __builtin_trap() /* STUB: not implemented */; }
