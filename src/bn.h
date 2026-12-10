#pragma once

/*
BrunoNotes C helper lib

References:
- nob.h (https://github.com/tsoding/nob.h)
- odin (https://odin-lang.org)
- gb.h (https://github.com/gingerBill/gb)
- MagicalBat (https://www.youtube.com/@Magicalbat)

#define BN_IMPLEMENTATION
#include "bn.h"
*/

// clang-format off

#if defined(_WIN32) || defined(_WIN64)
    #if !defined(BN_PLATFORM_WINDOWS)
        #define BN_PLATFORM_WINDOWS
    #endif
#elif defined(__APPLE__) && defined(__MACH__)
    #if !defined(BN_PLATFORM_OSX)
        #define BN_PLATFORM_OSX
    #endif
#elif defined(__linux__)
    #if !defined(BN_PLATFORM_LINUX)
        #define BN_PLATFORM_LINUX
    #endif
#else
    #error "BN: Platform not suported"
#endif

#if !defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    // use malloc for other platforms as fallback
    #if defined(BN_PLATFORM_LINUX) || defined(BN_PLATFORM_WINDOWS)
        #define BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY
    #endif
#endif

#if !defined(BN_DEBUG)
    #if defined(DEBUG)
        #define BN_DEBUG true
    #else
        #define BN_DEBUG false
    #endif
#endif

// clang-format on

#if defined(__cplusplus)
extern "C" {
#endif

// clang-format off
#if defined(BN_PLATFORM_LINUX) || defined(BN_PLATFORM_OSX)
    #if !defined(_GNU_SOURCE)
        #define _GNU_SOURCE
    #endif
#endif

#if !defined(thread_local)
    #if !defined(__cplusplus)
        #define thread_local _Thread_local
    #endif
#endif

#include <stdio.h>

#if defined(__GNUC__)
    #if !defined(_VA_LIST_DEFINED)
        typedef __gnuc_va_list va_list;
        #define _VA_LIST_DEFINED
    #endif
#else
    #include <stdarg.h>
#endif

#if !defined(va_arg)
    #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
        /* C23 uses a special builtin. */
        #define va_start(...) __builtin_c23_va_start(__VA_ARGS__)
    #else
        /* Versions before C23 do require the second parameter. */
        #define va_start(ap, param) __builtin_va_start(ap, param)
    #endif

    #define va_end(ap) __builtin_va_end(ap)
    #define va_arg(ap, T) __builtin_va_arg(ap, T)
#endif

#if _MSC_VER
    #include <intrin.h>
    #if !defined(debugBreak)
        #define debugBreak() __debugbreak()
    #endif
#else
    #if !defined(debugBreak)
        #define debugBreak() __builtin_trap()
    #endif
#endif
// clang-format on

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// clang-format off
#if defined(BN_PLATFORM_WINDOWS)
    #include <windows.h>
    #include <io.h>
#else
    #include <sys/mman.h>
    #include <sys/stat.h>
    #include <unistd.h>
#endif

#if !defined(BN_IS_TERMINAL)
    #if defined(BN_PLATFORM_WINDOWS)
        #define BN_IS_TERMINAL(stream) _isatty(_fileno(stream))
    #else
        #define BN_IS_TERMINAL(stream) isatty(fileno(stream))
    #endif
#endif

// clang-format on

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

static_assert(sizeof(i8) == 1, "");
static_assert(sizeof(i16) == 2, "");
static_assert(sizeof(i32) == 4, "");
static_assert(sizeof(i64) == 8, "");

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

static_assert(sizeof(u8) == 1, "");
static_assert(sizeof(u16) == 2, "");
static_assert(sizeof(u32) == 4, "");
static_assert(sizeof(u64) == 8, "");

static_assert(sizeof(u8) == sizeof(i8), "");
static_assert(sizeof(u16) == sizeof(i16), "");
static_assert(sizeof(u32) == sizeof(i32), "");
static_assert(sizeof(u64) == sizeof(i64), "");

typedef i8 b8;
typedef i32 b32;
typedef i64 b64;

typedef float f32;
typedef double f64;

static_assert(sizeof(f32) == 4, "");
static_assert(sizeof(f64) == 8, "");

typedef size_t usize;
typedef ptrdiff_t isize;

// clang-format off
#if !defined(u8_Min)
    #define u8_Min 0u
#endif
#if !defined(u8_Max)
    #define u8_Max 0xffu
#endif
#if !defined(i8_Min)
    #define i8_Min (-0x7f - 1)
#endif
#if !defined(i8_Max)
    #define i8_Max 0x7f
#endif

#if !defined(u16_Min)
    #define u16_Min 0u
#endif
#if !defined(u16_Max)
    #define u16_Max 0xffffu
#endif
#if !defined(i16_Min)
    #define i16_Min (-0x7fff - 1)
#endif
#if !defined(i16_Max)
    #define i16_Max 0x7fff
#endif

#if !defined(u32_Min)
    #define u32_Min 0u
#endif
#if !defined(u32_Max)
    #define u32_Max 0xffffffffu
#endif
#if !defined(i32_Min)
    #define i32_Min (-0x7fffffff - 1)
#endif
#if !defined(i32_Max)
    #define i32_Max 0x7fffffff
#endif

#if !defined(u64_Min)
    #define u64_Min 0ull
#endif
#if !defined(u64_Max)
    #define u64_Max 0xffffffffffffffffull
#endif
#if !defined(i64_Min)
    #define i64_Min (-0x7fffffffffffffffll - 1)
#endif
#if !defined(i64_Max)
    #define i64_Max 0x7fffffffffffffffll
#endif

#if !defined(f32_Min)
    #define f32_Min 1.17549435e-38f
#endif
#if !defined(f32_Max)
    #define f32_Max 3.40282347e+38f
#endif

#if !defined(f64_Min)
    #define f64_Min 2.2250738585072014e-308
#endif
#if !defined(f64_Max)
    #define f64_Max 1.7976931348623157e+308
#endif

#if !defined(null)
    #if defined(__cplusplus)
        #if __cplusplus >= 201103L
            #define null nullptr
        #else
            #define null 0
        #endif
    #else
        #if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 202311L
            #define null nullptr
        #else
            #define null ((void*)0)
        #endif
    #endif
#endif

#if !defined(bn_arrayLen)
    #define bn_arrayLen(a) (sizeof(a) / sizeof(a[0]))
#endif

// clang-format on

typedef struct {
    char* ptr;
    usize length;
} String;

// clang-format off
#if !defined(stringLit)
    #define stringLit(s) (String){(char*)(s), sizeof((s)) - 1} // makes a string from char*
#endif
#if !defined(stringFmt)
    #define stringFmt(s) (s).length, (s).ptr // to be used with "%.*s" in printf for example
#endif

#if !defined(byte)
    #define byte 1
#endif
#if !defined(kiloByte)
    #define kiloByte (usize)(1024 * byte)
#endif
#if !defined(megaByte)
    #define megaByte (usize)(1024 * kiloByte)
#endif
#if !defined(gigaByte)
    #define gigaByte (usize)(1024 * megaByte)
#endif
#if !defined(teraByte)
    #define teraByte (usize)(1024 * gigaByte)
#endif
#if !defined(petaByte)
    #define petaByte (usize)(1024 * teraByte)
#endif
#if !defined(exaByte)
    #define exaByte (usize)(1024 * petaByte)
#endif

#if !defined(kib)
    #define kib(n) ((usize)(n) * kiloByte)
#endif
#if !defined(mib)
    #define mib(n) ((usize)(n) * megaByte)
#endif
#if !defined(gib)
    #define gib(n) ((usize)(n) * gigaByte)
#endif

// for alignment
#ifndef BN_ALLOCATOR_MIN_SIZE
    #define BN_ALLOCATOR_MIN_SIZE kib(4)
#endif

#if !defined(bn_min)
    #define bn_min(a, b) (((a) < (b)) ? (a) : (b))
#endif
#if !defined(bn_max)
    #define bn_max(a, b) (((a) > (b)) ? (a) : (b))
#endif
#if !defined(bn_abs)
    #define bn_abs(x) ((x) < 0 ? -(x) : (x))
#endif
#if !defined(bn_clamp)
    #define bn_clamp(x, lower, upper) bn_min(bn_max((x), (lower)), (upper))
#endif

#if !defined(bn_alignPow2)
    #define bn_alignPow2(x, b) (((x) + (b) - 1) & (~((b) - 1)))
#endif

#if !defined(bn_defer)
    #define bn_defer(begin, end)                                               \
        for (i8 _bn_defer_latch = (begin, 0); _bn_defer_latch < 1;             \
             _bn_defer_latch = 1, end)
#endif
// clang-format on

typedef enum {
    BN_LogLevel_Debug = 0,
    BN_LogLevel_Info = 1,
    BN_LogLevel_Warning = 2,
    BN_LogLevel_Error = 3,
    BN_LogLevel_Panic = 4,
} BN_LogLevel;

typedef struct {
    BN_LogLevel level;
    b8 terminal_colors;
} BN_LogOpts;

void bn_defaultLogHandler(BN_LogOpts opts, const char* fmt, va_list args);

typedef void(BN_LogHandler)(BN_LogOpts opts, const char* fmt, va_list args);

void bn_log(BN_LogLevel level, const char* fmt, ...);

// clang-format off
#if !defined(bn_logInfo)
    #define bn_logInfo(message) bn_log(BN_LogLevel_Info, message)
#endif
#if !defined(bn_logInfof)
    #define bn_logInfof(...) bn_log(BN_LogLevel_Info, __VA_ARGS__)
#endif
#if !defined(bn_logWarn)
    #define bn_logWarn(message) bn_log(BN_LogLevel_Warning, message)
#endif
#if !defined(bn_logWarnf)
    #define bn_logWarnf(...) bn_log(BN_LogLevel_Warning, __VA_ARGS__)
#endif
#if !defined(bn_logError)
    #define bn_logError(message) bn_log(BN_LogLevel_Error, message)
#endif
#if !defined(bn_logErrorf)
    #define bn_logErrorf(...) bn_log(BN_LogLevel_Error, __VA_ARGS__)
#endif
#if !defined(bn_logPanic)
    #define bn_logPanic(message) bn_log(BN_LogLevel_Panic, message)
#endif
#if !defined(bn_logPanicf)
    #define bn_logPanicf(...) bn_log(BN_LogLevel_Panic, __VA_ARGS__)
#endif
#if !defined(bn_logDebug)
    #define bn_logDebug(message) bn_log(BN_LogLevel_Debug, message)
#endif
#if !defined(bn_logDebugf)
    #define bn_logDebugf(...) bn_log(BN_LogLevel_Debug, __VA_ARGS__)
#endif
// clang-format on

static BN_LogLevel bn_default_log_level =
    BN_DEBUG ? BN_LogLevel_Debug : BN_LogLevel_Info;
static BN_LogHandler* bn_logHandler = null;

usize bn_platformGetPageSize(void);
void* bn_platformMemReserve(usize size);
b8 bn_platformMemCommit(void* ptr, usize size);
b8 bn_platformMemDecommit(void* ptr, usize size);
b8 bn_platformMemRelease(void* ptr, usize size);

typedef enum {
    BN_ArentaType_Static,
    BN_ArenaType_Growing,
} BN_ArenaType;

typedef struct {
    usize reserve_size;
    usize commit_size;
    usize pos;
    usize commit_pos;
    usize max_used_pos;
    BN_ArenaType type;
} BN_Arena;

// clang-format off
#if !defined(BN_ARENA_BASE_POS)
    #define BN_ARENA_BASE_POS (sizeof(BN_Arena))
#endif
#if !defined(BN_ARENA_ALIGN)
    #define BN_ARENA_ALIGN (sizeof(void*))
#endif
// clang-format on

BN_Arena*
bn_initArena(usize reserve_size, usize commit_size, BN_ArenaType type);
void bn_destroyArena(BN_Arena* arena);

void* bn_arenaPush(BN_Arena** arena, usize size, b8 non_zero);
BN_Arena* bn_arenaRealloc(BN_Arena* arena, usize new_pos);
void bn_arenaPop(BN_Arena* arena, usize size);
void bn_arenaPopTo(BN_Arena* arena, usize pos);

typedef struct {
    BN_Arena* arena;
    usize start_pos;
} BN_TempArena;

BN_TempArena bn_beginTempArena(BN_Arena* arena);
void bn_endTempArena(BN_TempArena temp);

void* bn_heapAllocatorPush(usize size, b8 non_zero);
void bn_heapAllocatorFree(void* data, usize size);

typedef enum {
    BN_AllocatorType_ArenaStatic,
    BN_AllocatorType_ArenaGrowing,
    BN_AllocatorType_HeapAllocator,
    BN_AllocatorType_TempAllocator,
} BN_AllocatorType;

typedef struct {
    usize reserve_size;
    usize commit_size;
    BN_AllocatorType type;
} BN_AllocatorInitParams;

typedef struct {
    usize size;
    b8 non_zero;
} BN_AllocatorParams;

typedef struct {
    BN_AllocatorType type;
    void* data;
    usize size;
    BN_TempArena _temp;
} BN_Allocator;

BN_Allocator bn_initAllocator(BN_AllocatorInitParams params);
void bn_destroyAllocator(BN_Allocator* alloc);

void* bn_allocatorPush(BN_AllocatorParams params, BN_Allocator* alloc);
void bn_allocatorFree(BN_Allocator* alloc, void* data);
void bn_allocatorFreeAll(BN_Allocator* alloc);

// clang-format off
#if !defined(bn_allocPushStruct)
    #define bn_allocPushStruct(alloc, T)                                       \
        (T*)bn_allocatorPush((BN_AllocatorParams){sizeof(T), false}, (alloc))
#endif
#if !defined(bn_allocPushStructNZ)
    #define bn_allocPushStructNZ(alloc, T)                                     \
        (T*)bn_allocatorPush((BN_AllocatorParams){sizeof(T), true}, (alloc))
#endif
#if !defined(bnAllocPushArray)
    #define bnAllocPushArray(alloc, T, len)                                    \
        (T*)bn_allocatorPush(                                                  \
            (BN_AllocatorParams){sizeof(T) * (len), false}, (alloc)            \
        )
#endif
#if !defined(bnAllocPushArrayNZ)
    #define bnAllocPushArrayNZ(alloc, T, len)                                  \
        (T*)bn_allocatorPush(                                                  \
                (BN_AllocatorParams){sizeof(T) * (len), true}, (alloc)         \
        )
#endif
// clang-format on

// generic array
typedef struct {
    void* items;
    usize length;
    usize capacity;
} BN_array;

// clang-format off
#if !defined(bn_arrayPrototype)
    #define bn_arrayPrototype(T)                                               \
        typedef struct {                                                       \
            T* items;                                                          \
            usize length;                                                      \
            usize capacity;                                                    \
        } BN_array##T
#endif
// clang-format on

bn_arrayPrototype(i8);
bn_arrayPrototype(i16);
bn_arrayPrototype(i32);
bn_arrayPrototype(i64);
bn_arrayPrototype(u8);
bn_arrayPrototype(u16);
bn_arrayPrototype(u32);
bn_arrayPrototype(u64);
bn_arrayPrototype(b8);
bn_arrayPrototype(b32);
bn_arrayPrototype(b64);
bn_arrayPrototype(f32);
bn_arrayPrototype(f64);
bn_arrayPrototype(String);

// clang-format off
#ifndef BN_DYNAMIC_ARRAY_INITIAL_CAPACITY
    #define BN_DYNAMIC_ARRAY_INITIAL_CAPACITY 256
#endif

#if !defined(bn_daInit)
    #define bn_daInit() {.items = null, .length = 0, .capacity = 0}
#endif
// clang-format on

#if !defined(bn_daReserve)
#define bn_daReserve(da, expected_capacity, allocator)                         \
    do {                                                                       \
        if ((expected_capacity) > (da)->capacity) {                            \
            if ((da)->capacity == 0) {                                         \
                (da)->capacity = BN_DYNAMIC_ARRAY_INITIAL_CAPACITY;            \
                (da)->items = (__typeof__((da)->items))bn_allocatorPush(       \
                    (BN_AllocatorParams){                                      \
                        (da)->capacity * sizeof(*(da)->items), false           \
                    },                                                         \
                    (allocator)                                                \
                );                                                             \
            } else {                                                           \
                usize old_capacity = (da)->capacity;                           \
                while ((expected_capacity) > (da)->capacity) {                 \
                    (da)->capacity *= 2;                                       \
                }                                                              \
                void* new_entries = bn_allocatorPush(                          \
                    (BN_AllocatorParams){                                      \
                        (da)->capacity * sizeof(*(da)->items), false           \
                    },                                                         \
                    (allocator)                                                \
                );                                                             \
                assert(new_entries != null);                                   \
                if (new_entries != null) {                                     \
                    memcpy(                                                    \
                        new_entries, (da)->items,                              \
                        (da)->length * sizeof(*(da)->items)                    \
                    );                                                         \
                    bn_allocatorFree((allocator), (da)->items);                \
                    (da)->items = (__typeof__((da)->items))new_entries;        \
                } else {                                                       \
                    (da)->capacity = old_capacity;                             \
                }                                                              \
            }                                                                  \
            assert((da)->items != null);                                       \
        }                                                                      \
    } while (0)
#endif

#if !defined(bn_daAppend)
#define bn_daAppend(da, item, allocator)                                       \
    do {                                                                       \
        bn_daReserve((da), (da)->length + 1, (allocator));                     \
        (da)->items[(da)->length++] = (item);                                  \
    } while (0)
#endif

#if !defined(bn_daAppendMany)
#define bn_daAppendMany(da, new_items, new_items_count, allocator)             \
    do {                                                                       \
        bn_daReserve((da), (da)->length + (new_items_count), (allocator));     \
        memcpy(                                                                \
            (da)->items + (da)->length, (new_items),                           \
            (new_items_count) * sizeof(*(da)->items)                           \
        );                                                                     \
        (da)->length += (new_items_count);                                     \
    } while (0)
#endif

#if !defined(bn_daFree)
#define bn_daFree(da, allocator)                                               \
    do {                                                                       \
        bn_allocatorFree((allocator), (da)->items);                            \
        (da)->items = null;                                                    \
        (da)->length = 0;                                                      \
        (da)->capacity = 0;                                                    \
    } while (0)
#endif

#if !defined(bn_daResize)
#define bn_daResize(da, new_size, allocator)                                   \
    do {                                                                       \
        bn_daReserve((da), new_size, (allocator));                             \
        (da)->length = (new_size);                                             \
    } while (0)
#endif

typedef struct {
    char* items;
    usize length;
    usize capacity;
} BN_stringBuilder;

void bn_stringBuilderAppendf(
    BN_stringBuilder* builder, BN_Allocator* allocator, const char* fmt, ...
);
String bn_stringBuilderToString(BN_stringBuilder* builder);

u32 bn_fvn32aHash(u8* data, usize length);

typedef struct {
    String key;
    u64 hash;
    void* value;
} BN_HashTableEntry;

typedef struct {
    BN_HashTableEntry* items;
    usize length;
    usize capacity;
} BN_HashTable;

// clang-format off
#ifndef BN_HASH_TABLE_INITIAL_CAPACITY
    #define BN_HASH_TABLE_INITIAL_CAPACITY 256
#endif

#if !defined(bn_htInit)
    #define bn_htInit() {.items = null, .length = 0, .capacity = 0}
#endif
// clang-format on

void bn_hashTableReserve(
    BN_HashTable* table, usize expected_capacity, BN_Allocator* allocator
);
void bn_hashTableFree(BN_HashTable* table, BN_Allocator* allocator);
usize bn_hashTableLinearProbe(BN_HashTable* table, String key);
void* bn_hashTableGet(BN_HashTable* table, String key);
void bn_hashTableAppend(
    BN_HashTable* table, String key, void* value, BN_Allocator* allocator
);

// clang-format off
#if !defined(bn_htAppend)
    #define bn_htAppend(ht, key, value, allocator)                             \
        bn_hashTableAppend(ht, stringLit(key), (void*)value, (allocator))
#endif

#if !defined(bn_htGet)
    #define bn_htGet(ht, key) bn_hashTableGet(ht, stringLit(key))
#endif
// clang-format on

// ----------------------------------------------------------------------------
// init BN_IMPLEMENTATION
// ----------------------------------------------------------------------------

#if defined(BN_IMPLEMENTATION)

// clang-format off
#if !defined(BN_ANSI_ESC)
    #define BN_ANSI_ESC "\e"
#endif
// #define BN_ANSI_ESC "\x1b"
#if !defined(BN_ANSI_CSI)
    #define BN_ANSI_CSI BN_ANSI_ESC "["
#endif
#if !defined(BN_ANSI_OSC)
    #define BN_ANSI_OSC BN_ANSI_ESC "]"
#endif
#if !defined(BN_ANSI_SGR)
    #define BN_ANSI_SGR "m"
#endif

#if !defined(BN_ANSI_RESET)
    #define BN_ANSI_RESET BN_ANSI_CSI "0" BN_ANSI_SGR
#endif
#if !defined(BN_ANSI_DARK_GREY)
    #define BN_ANSI_DARK_GREY BN_ANSI_CSI "90" BN_ANSI_SGR
#endif
#if !defined(BN_ANSI_YELLOW)
    #define BN_ANSI_YELLOW BN_ANSI_CSI "33" BN_ANSI_SGR
#endif
#if !defined(BN_ANSI_RED)
    #define BN_ANSI_RED BN_ANSI_CSI "31" BN_ANSI_SGR
#endif
#if !defined(BN_ANSI_PURPLE)
    #define BN_ANSI_PURPLE BN_ANSI_CSI "35" BN_ANSI_SGR
#endif
// clang-format on

static b8 bn_isTerminalCached = -1;

static b8 bn_logTerminalColors(void) {
    if (bn_isTerminalCached < 0) {
        bn_isTerminalCached = BN_IS_TERMINAL(stderr) ? 1 : 0;
    }
    return bn_isTerminalCached;
}

void bn_defaultLogHandler(BN_LogOpts opts, const char* fmt, va_list args) {
    if (opts.level < bn_default_log_level)
        return;

    if (opts.level > BN_LogLevel_Panic)
        return;

    static const char* const level_tags[] = {
        "DEBUG", "INFO ", "WARN ", "ERROR", "PANIC",
    };
    static const char* const level_colors[] = {
        BN_ANSI_DARK_GREY, BN_ANSI_RESET,  BN_ANSI_YELLOW,
        BN_ANSI_RED,       BN_ANSI_PURPLE,
    };

    fprintf(
        stderr, "%s[%s]%s ",
        opts.terminal_colors ? level_colors[opts.level] : "",
        level_tags[opts.level], opts.terminal_colors ? BN_ANSI_RESET : ""
    );

    vfprintf(stderr, fmt, args);
    fprintf(stderr, "\r\n");

    if (opts.level == BN_LogLevel_Panic) {
        exit(1);
    }
}

void bn_log(BN_LogLevel level, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);

    if (bn_logHandler != null) {
        bn_logHandler(
            (BN_LogOpts){
                .level = level,
                .terminal_colors = bn_logTerminalColors(),
            },
            fmt, args
        );
    } else {
        bn_defaultLogHandler(
            (BN_LogOpts){
                .level = level,
                .terminal_colors = bn_logTerminalColors(),
            },
            fmt, args
        );
    }

    va_end(args);
}

#if defined(BN_PLATFORM_WINDOWS)

static void bn_printLastWindowsError(const char* contextMessage) {
    DWORD error_message_id = GetLastError();
    if (error_message_id == 0) {
        return; // No error occurred
    }

    LPSTR message_buffer = null;

    size_t size = FormatMessageA(
        FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
            FORMAT_MESSAGE_IGNORE_INSERTS,
        null, error_message_id, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
        (LPSTR)&message_buffer, 0, null
    );

    if (size > 0) {
        bn_logErrorf(
            "%s Error %lu: %s", contextMessage, error_message_id, message_buffer
        );
    } else {
        bn_logErrorf(
            "%s Error %lu (Failed to format message)\n", contextMessage,
            error_message_id
        );
    }

    LocalFree(message_buffer);
}

usize bn_platformGetPageSize(void) {
    SYSTEM_INFO sysinfo = {};
    GetSystemInfo(&sysinfo);

    return sysinfo.dwPageSize;
}

void* bn_platformMemReserve(usize size) {
    return VirtualAlloc(null, size, MEM_RESERVE, PAGE_READWRITE);
}

b8 bn_platformMemCommit(void* ptr, usize size) {
    void* ret = VirtualAlloc(ptr, size, MEM_COMMIT, PAGE_READWRITE);
    return ret != null;
}

b8 bn_platformMemDecommit(void* ptr, usize size) {
    b8 result = VirtualFree(ptr, size, size > 0 ? MEM_DECOMMIT : MEM_RELEASE);

    if (result <= 0) {
        bn_printLastWindowsError("Error bn_platformMemDecommit");
    }

    return result;
}

b8 bn_platformMemRelease(void* ptr, usize size) {
    (void)size;
    b8 result = VirtualFree(ptr, 0, MEM_RELEASE);

    if (result <= 0) {
        bn_printLastWindowsError("Error bn_platformMemRelease");
    }

    return result;
}

#elif defined(BN_PLATFORM_LINUX)

usize bn_platformGetPageSize(void) {
    return (usize)sysconf(_SC_PAGESIZE);
}

void* bn_platformMemReserve(usize size) {
    int flags = MAP_PRIVATE | MAP_ANONYMOUS;
#if defined(MAP_NORESERVE)
    flags |= MAP_NORESERVE;
#endif
    void* out = mmap(null, size, PROT_NONE, flags, -1, 0);
    if (out == MAP_FAILED) {
        return null;
    }
    return out;
}

b8 bn_platformMemCommit(void* ptr, usize size) {
    i32 ret = mprotect(ptr, size, PROT_READ | PROT_WRITE);
    return ret == 0;
}

b8 bn_platformMemDecommit(void* ptr, usize size) {
    i32 ret = mprotect(ptr, size, PROT_NONE);
    if (ret != 0)
        return false;
    ret = madvise(ptr, size, MADV_DONTNEED);
    return ret == 0;
}

b8 bn_platformMemRelease(void* ptr, usize size) {
    i32 ret = munmap(ptr, size);
    return ret == 0;
}

#endif

BN_Arena*
bn_initArena(usize reserve_size, usize commit_size, BN_ArenaType type) {
    assert(reserve_size > 0);
    assert(commit_size > 0);

#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    usize page_size = bn_platformGetPageSize();

    reserve_size = bn_alignPow2(reserve_size, page_size);
    commit_size = bn_alignPow2(commit_size, page_size);

    BN_Arena* arena = (BN_Arena*)bn_platformMemReserve(reserve_size);

    if (!bn_platformMemCommit(arena, commit_size)) {
        return null;
    }
#else
    reserve_size = bn_alignPow2(reserve_size, BN_ALLOCATOR_MIN_SIZE);
    BN_Arena* arena = (BN_Arena*)malloc(reserve_size);
    assert(arena != null);
#endif

    arena->reserve_size = reserve_size;
    arena->commit_size = commit_size;
    arena->pos = BN_ARENA_BASE_POS;
    arena->commit_pos = commit_size;
    arena->max_used_pos = BN_ARENA_BASE_POS;
    arena->type = type;

    return arena;
}

void bn_destroyArena(BN_Arena* arena) {
#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    b8 released = bn_platformMemRelease(arena, arena->reserve_size);
    (void)released;
    assert(released == true);
#else
    free(arena);
#endif
}

void* bn_arenaPush(BN_Arena** arena, usize size, b8 non_zero) {
    usize pos_aligned = bn_alignPow2((*arena)->pos, BN_ARENA_ALIGN);
    usize new_pos = pos_aligned + size;

    // Grow arena if needed
    if (new_pos > (*arena)->reserve_size) {
        if ((*arena)->type != BN_ArenaType_Growing) {
            return null;
        }
        *arena = bn_arenaRealloc(*arena, new_pos);
        if (new_pos > (*arena)->reserve_size) {
            return null;
        }
    }

    if (new_pos > (*arena)->commit_pos) {
        usize new_commit_pos = new_pos;
        new_commit_pos += (*arena)->commit_size - 1;
        new_commit_pos -= new_commit_pos % (*arena)->commit_size;
        new_commit_pos = bn_min(new_commit_pos, (*arena)->reserve_size);

#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
        u8* mem = (u8*)*arena + (*arena)->commit_pos;
        usize commit_size = new_commit_pos - (*arena)->commit_pos;

        if (!bn_platformMemCommit(mem, commit_size)) {
            return null;
        }
#endif

        (*arena)->commit_pos = new_commit_pos;
    }

    (*arena)->pos = new_pos;

    usize prev_max_used_pos = (*arena)->max_used_pos;
    if (new_pos > prev_max_used_pos) {
        (*arena)->max_used_pos = new_pos;
    }

    u8* out = (u8*)*arena + pos_aligned;

    b8 new_allocation = false;
#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    new_allocation = pos_aligned >= prev_max_used_pos;
#endif

    if (!non_zero && !new_allocation) {
        memset(out, 0, size);
    }

    return out;
}

BN_Arena* bn_arenaRealloc(BN_Arena* arena, usize new_pos) {
    usize new_reserve_size = arena->reserve_size * 2;
    while (new_reserve_size < new_pos) {
        new_reserve_size *= 2;
    }
    usize commit_size = arena->commit_size;
    usize pos = arena->pos;

#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    usize page_size = bn_platformGetPageSize();
    new_reserve_size = bn_alignPow2(new_reserve_size, page_size);

    BN_Arena* new_arena = (BN_Arena*)bn_platformMemReserve(new_reserve_size);
    assert(new_arena != null);

    usize live_bytes = arena->max_used_pos;
    if (live_bytes < pos) {
        live_bytes = pos;
    }
    live_bytes = bn_alignPow2(live_bytes, page_size);

    if (!bn_platformMemCommit(new_arena, live_bytes)) {
        bn_platformMemRelease(new_arena, new_reserve_size);
        return arena;
    }
    // Copy the live data and everything ever written, re-commit the rest on
    // demand
    memcpy(new_arena, arena, live_bytes);

    new_arena->reserve_size = new_reserve_size;
    new_arena->commit_size = commit_size;
    new_arena->pos = pos;
    new_arena->commit_pos = live_bytes;
    new_arena->max_used_pos = arena->max_used_pos;

    bn_platformMemRelease(arena, arena->reserve_size);
#else
    usize commit_pos = arena->commit_pos;
    new_reserve_size = bn_alignPow2(new_reserve_size, BN_ALLOCATOR_MIN_SIZE);

    BN_Arena* new_arena = (BN_Arena*)realloc(arena, new_reserve_size);
    if (new_arena == null) {
        return arena;
    }

    new_arena->reserve_size = new_reserve_size;
    new_arena->commit_size = commit_size;
    new_arena->pos = pos;
    new_arena->commit_pos = commit_pos;
    new_arena->max_used_pos = arena->max_used_pos;
#endif

    return new_arena;
}

void bn_arenaPop(BN_Arena* arena, usize size) {
    size = bn_min(size, arena->pos - BN_ARENA_BASE_POS);
    arena->pos -= size;
}

void bn_arenaPopTo(BN_Arena* arena, usize pos) {
    usize size = pos < arena->pos ? arena->pos - pos : 0;
    bn_arenaPop(arena, size);
}

BN_TempArena bn_beginTempArena(BN_Arena* arena) {
    return (BN_TempArena){
        .arena = arena,
        .start_pos = arena->pos,
    };
}

void bn_endTempArena(BN_TempArena temp) {
    bn_arenaPopTo(temp.arena, temp.start_pos);
}

void* bn_heapAllocatorPush(usize size, b8 non_zero) {
    usize block_size = size + sizeof(usize);
#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    usize page_size = bn_platformGetPageSize();
    block_size = bn_alignPow2(block_size, page_size);
    u8* base = (u8*)bn_platformMemReserve(block_size);
    assert(base != null);

    if (!bn_platformMemCommit(base, block_size)) {
        bn_platformMemRelease(base, block_size);
        return null;
    }
#else
    block_size = bn_alignPow2(block_size, BN_ALLOCATOR_MIN_SIZE);
    u8* base = (u8*)malloc(block_size);
    assert(base != null);
#endif

    *(usize*)base = block_size;
    u8* data = base + sizeof(usize);

    b8 needs_zero = !non_zero;
#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    needs_zero = false;
#endif

    if (needs_zero) {
        memset(data, 0, size);
    }

    return data;
}

void bn_heapAllocatorFree(void* data, usize size) {
    (void)size;
    if (data == null) {
        return;
    }

    u8* base = (u8*)data - sizeof(usize);
    usize block_size = *(usize*)base;

#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    bn_platformMemRelease(base, block_size);
#else
    free(base);
#endif
}

BN_Allocator bn_initAllocator(BN_AllocatorInitParams params) {
    BN_Allocator alloc = {};
    alloc.type = params.type;

    switch (params.type) {
    case BN_AllocatorType_ArenaStatic:
        alloc.data = bn_initArena(
            params.reserve_size, params.commit_size, BN_ArentaType_Static
        );
        break;
    case BN_AllocatorType_ArenaGrowing:
        if (params.reserve_size <= 0) {
            params.reserve_size = BN_ALLOCATOR_MIN_SIZE;
        }
        if (params.commit_size <= 0) {
            params.commit_size = BN_ALLOCATOR_MIN_SIZE;
        }

        alloc.data = bn_initArena(
            params.reserve_size, params.commit_size, BN_ArenaType_Growing
        );
        break;
    case BN_AllocatorType_TempAllocator:
        if (params.reserve_size <= 0) {
            params.reserve_size = BN_ALLOCATOR_MIN_SIZE;
        }
        if (params.commit_size <= 0) {
            params.commit_size = BN_ALLOCATOR_MIN_SIZE;
        }

        alloc.data = bn_initArena(
            params.reserve_size, params.commit_size, BN_ArenaType_Growing
        );
        alloc._temp = bn_beginTempArena((BN_Arena*)alloc.data);
        break;
    case BN_AllocatorType_HeapAllocator:
    default:
        alloc.data = null;
        alloc.size = 0;
        break;
    }

    return alloc;
}

void bn_destroyAllocator(BN_Allocator* alloc) {
    switch (alloc->type) {
    case BN_AllocatorType_ArenaStatic:
    case BN_AllocatorType_ArenaGrowing:
        bn_destroyArena((BN_Arena*)alloc->data);
        break;
    case BN_AllocatorType_TempAllocator:
        bn_endTempArena(alloc->_temp);
        bn_destroyArena((BN_Arena*)alloc->data);
        break;
    case BN_AllocatorType_HeapAllocator:
    default:
        break;
    }
}

void* bn_allocatorPush(BN_AllocatorParams params, BN_Allocator* alloc) {
    alloc->size = params.size;

    switch (alloc->type) {
    case BN_AllocatorType_ArenaStatic:
    case BN_AllocatorType_ArenaGrowing: {
        return bn_arenaPush(
            (BN_Arena**)&alloc->data, params.size, params.non_zero
        );
    }
    case BN_AllocatorType_TempAllocator: {
        void* mem = bn_arenaPush(
            (BN_Arena**)&alloc->_temp.arena, params.size, params.non_zero
        );
        alloc->data = alloc->_temp.arena;
        return mem;
    }
    case BN_AllocatorType_HeapAllocator:
    default:
        return bn_heapAllocatorPush(params.size, params.non_zero);
    }
}

void bn_allocatorFree(BN_Allocator* alloc, void* data) {
    switch (alloc->type) {
    case BN_AllocatorType_ArenaStatic:
    case BN_AllocatorType_ArenaGrowing:
    case BN_AllocatorType_TempAllocator:
        break;
    case BN_AllocatorType_HeapAllocator:
    default:
        bn_heapAllocatorFree(data, alloc->size);
        alloc->size = 0;
        break;
    }
}

void bn_allocatorFreeAll(BN_Allocator* alloc) {
    switch (alloc->type) {
    case BN_AllocatorType_ArenaStatic:
    case BN_AllocatorType_ArenaGrowing:
        bn_arenaPopTo((BN_Arena*)alloc->data, BN_ARENA_BASE_POS);
        break;
    case BN_AllocatorType_TempAllocator:
        bn_endTempArena(alloc->_temp);
        alloc->_temp = bn_beginTempArena((BN_Arena*)alloc->data);
        break;
    case BN_AllocatorType_HeapAllocator:
    default:
        break;
    }
    alloc->size = 0;
}

void bn_stringBuilderAppendf(
    BN_stringBuilder* builder, BN_Allocator* allocator, const char* fmt, ...
) {
    va_list args;

    va_start(args, fmt);
    int n = vsnprintf(null, 0, fmt, args);
    va_end(args);

    assert(n >= 0);

    bn_daReserve(builder, builder->length + (usize)n + 1, allocator);

    char* dest = builder->items + builder->length;

    va_start(args, fmt);
    vsnprintf(dest, (usize)n + 1, fmt, args);
    va_end(args);

    builder->length += (usize)n;
}

String bn_stringBuilderToString(BN_stringBuilder* builder) {
    return (String){
        .ptr = builder->items,
        .length = builder->length,
    };
}

u32 bn_fvn32aHash(u8* data, usize length) {
    u32 h = 0x811c9dc5;

    for (usize i = 0; i < length; i++) {
        h = (h ^ (u32)data[i]) * 0x01000193;
    }

    return h;
}

static usize
bn_hashTableProbeHashed(BN_HashTable* table, String key, u64 hash) {
    assert(table->items != null && table->capacity != 0);

    usize mask = table->capacity - 1;
    usize idx = (usize)hash & mask;

    while (table->items[idx].key.ptr != null) {
        if (table->items[idx].hash == hash) {
            String* existing = &table->items[idx].key;
            if (existing->length == key.length &&
                memcmp(existing->ptr, key.ptr, key.length) == 0) {
                return idx;
            }
        }
        idx = (idx + 1) & mask;
    }
    return idx;
}

void bn_hashTableReserve(
    BN_HashTable* table, usize expected_capacity, BN_Allocator* allocator
) {
    if (expected_capacity > table->capacity) {
        usize old_capacity = table->capacity;
        BN_HashTableEntry* old_items = table->items;

        usize new_capacity =
            (old_capacity == 0) ? BN_HASH_TABLE_INITIAL_CAPACITY : old_capacity;
        while (expected_capacity > new_capacity) {
            new_capacity *= 2;
        }
        table->capacity = new_capacity;

        table->items = (BN_HashTableEntry*)bn_allocatorPush(
            (BN_AllocatorParams){
                table->capacity * sizeof(*table->items), false
            },
            allocator
        );
        assert(table->items != null);

        for (usize i = 0; i < old_capacity; i++) {
            if (old_items[i].key.ptr != null) {
                usize idx = bn_hashTableProbeHashed(
                    table, old_items[i].key, old_items[i].hash
                );
                table->items[idx] = old_items[i];
            }
        }

        if (old_items != null) {
            bn_allocatorFree(allocator, old_items);
        }
    }
}

void bn_hashTableFree(BN_HashTable* table, BN_Allocator* allocator) {
    bn_allocatorFree(allocator, table->items);
    table->items = null;
    table->length = 0;
    table->capacity = 0;
}

usize bn_hashTableLinearProbe(BN_HashTable* table, String key) {
    u64 hash = bn_fvn32aHash((u8*)key.ptr, key.length);
    return bn_hashTableProbeHashed(table, key, hash);
}

void* bn_hashTableGet(BN_HashTable* table, String key) {
    if (table->items == null || table->length == 0) {
        return null;
    }

    usize idx = bn_hashTableLinearProbe(table, key);
    return table->items[idx].value;
}

void bn_hashTableAppend(
    BN_HashTable* table, String key, void* value, BN_Allocator* allocator
) {
    assert(value != null);

    bn_hashTableReserve(table, (table->length + 1) * 2, allocator);

    u64 hash = bn_fvn32aHash((u8*)key.ptr, key.length);
    usize idx = bn_hashTableProbeHashed(table, key, hash);

    if (table->items[idx].key.ptr == null) {
        table->items[idx].key = key;
        table->items[idx].hash = hash;
        table->length++;
    }
    table->items[idx].value = value;
}

#endif

#if defined(__cplusplus)
}
#endif
