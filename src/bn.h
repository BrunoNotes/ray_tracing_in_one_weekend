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
    #define BN_PLATFORM_WINDOWS
#elif defined(__APPLE__) && defined(__MACH__)
    #define BN_PLATFORM_OSX
#elif defined(__linux__)
    #define BN_PLATFORM_LINUX
#else
    #error "BN: Platform not suported"
#endif

#if !defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    // use malloc for other platforms as fallback
    #if defined(BN_PLATFORM_LINUX) || defined(BN_PLATFORM_WINDOWS)
        #define BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY
    #endif
#endif

#if defined(DEBUG)
    #define BN_DEBUG true
#else
    #define BN_DEBUG false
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

#ifndef thread_local
    #if !defined(__cplusplus)
        #define thread_local _Thread_local
    #endif
#endif

#include <stdio.h>

#if defined(__GNUC__)
    #ifndef _VA_LIST_DEFINED
        typedef __gnuc_va_list va_list;
        #define _VA_LIST_DEFINED
    #endif
#else
    #include <stdarg.h>
#endif

#ifndef va_arg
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
    #define debugBreak() __debugbreak()
#else
    #define debugBreak() __builtin_trap()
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

    #define BN_IS_TERMINAL(stream) _isatty(_fileno(stream))
#else
    #include <sys/mman.h>
    #include <sys/stat.h>
    #include <unistd.h>

    #define BN_IS_TERMINAL(stream) isatty(fileno(stream))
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

#define u8_Min 0u
#define u8_Max 0xffu
#define i8_Min (-0x7f - 1)
#define i8_Max 0x7f

#define u16_Min 0u
#define u16_Max 0xffffu
#define i16_Min (-0x7fff - 1)
#define i16_Max 0x7fff

#define u32_Min 0u
#define u32_Max 0xffffffffu
#define i32_Min (-0x7fffffff - 1)
#define i32_Max 0x7fffffff

#define u64_Min 0ull
#define u64_Max 0xffffffffffffffffull
#define i64_Min (-0x7fffffffffffffffll - 1)
#define i64_Max 0x7fffffffffffffffll

#define f32_Min 1.17549435e-38f
#define f32_Max 3.40282347e+38f

#define f64_Min 2.2250738585072014e-308
#define f64_Max 1.7976931348623157e+308

// clang-format off
#ifndef null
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
// clang-format on

#define bn_arrayLen(a) (sizeof(a) / sizeof(a[0]))

typedef struct {
    char* ptr;
    usize length;
} String;

#define stringLit(s)                                                           \
    (String){(char*)(s), sizeof((s)) - 1} // makes a string from char*
#define stringFmt(s)                                                           \
    (s).length, (s).ptr // to be used with "%.*s" in printf for example

#define byte 1
#define kiloByte (usize)(1024 * byte)
#define megaByte (usize)(1024 * kiloByte)
#define gigaByte (usize)(1024 * megaByte)
#define teraByte (usize)(1024 * gigaByte)
#define petaByte (usize)(1024 * teraByte)
#define exaByte (usize)(1024 * petaByte)

#define kib(n) ((usize)(n) * kiloByte)
#define mib(n) ((usize)(n) * megaByte)
#define gib(n) ((usize)(n) * gigaByte)

// clang-format off
// for alignment
#ifndef BN_ALLOCATOR_MIN_SIZE
    #define BN_ALLOCATOR_MIN_SIZE kib(4)
#endif
// clang-format on

#define bn_min(a, b) (((a) < (b)) ? (a) : (b))
#define bn_max(a, b) (((a) > (b)) ? (a) : (b))
#define bn_abs(x) ((x) < 0 ? -(x) : (x))
#define bn_clamp(x, lower, upper) bn_min(bn_max((x), (lower)), (upper))

#define bn_alignPow2(x, b) (((x) + (b) - 1) & (~((b) - 1)))

#define bn_defer(begin, end)                                                   \
    for (i8 _bn_defer_latch = (begin, 0); _bn_defer_latch < 1;                 \
         _bn_defer_latch = 1, end)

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

#define bn_logInfo(message) bn_log(BN_LogLevel_Info, message)
#define bn_logInfof(...) bn_log(BN_LogLevel_Info, __VA_ARGS__)
#define bn_logWarn(message) bn_log(BN_LogLevel_Warning, message)
#define bn_logWarnf(...) bn_log(BN_LogLevel_Warning, __VA_ARGS__)
#define bn_logError(message) bn_log(BN_LogLevel_Error, message)
#define bn_logErrorf(...) bn_log(BN_LogLevel_Error, __VA_ARGS__)
#define bn_logPanic(message) bn_log(BN_LogLevel_Panic, message)
#define bn_logPanicf(...) bn_log(BN_LogLevel_Panic, __VA_ARGS__)
#define bn_logDebug(message) bn_log(BN_LogLevel_Debug, message)
#define bn_logDebugf(...) bn_log(BN_LogLevel_Debug, __VA_ARGS__)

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
    BN_ArenaType type;
} BN_Arena;

#define BN_ARENA_BASE_POS (sizeof(BN_Arena))
#define BN_ARENA_ALIGN (sizeof(void*))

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

#define bn_allocPushStruct(alloc, T)                                           \
    (T*)bn_allocatorPush((BN_AllocatorParams){sizeof(T), false}, (alloc))
#define bn_allocPushStructNZ(alloc, T)                                         \
    (T*)bn_allocatorPush((BN_AllocatorParams){sizeof(T), true}, (alloc))
#define bnAllocPushArray(alloc, T, len)                                        \
    (T*)bn_allocatorPush(                                                      \
        (BN_AllocatorParams){sizeof(T) * (len), false}, (alloc)                \
    )
#define bnAllocPushArrayNZ(alloc, T, len)                                      \
    (T*)bn_allocatorPush((BN_AllocatorParams){sizeof(T) * (len), true}, (alloc))

// generic array
typedef struct {
    void* items;
    usize length;
    usize capacity;
} BN_array;

#define bn_arrayPrototype(T)                                                   \
    typedef struct {                                                           \
        T* items;                                                              \
        usize length;                                                          \
        usize capacity;                                                        \
    } BN_array##T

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

#ifndef BN_DYNAMIC_ARRAY_INITIAL_CAPACITY
#define BN_DYNAMIC_ARRAY_INITIAL_CAPACITY 256
#endif

#define bn_daInit() {.items = null, .length = 0, .capacity = 0}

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
                        old_capacity * sizeof(*(da)->items)                    \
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

#define bn_daAppend(da, item, allocator)                                       \
    do {                                                                       \
        bn_daReserve((da), (da)->length + 1, (allocator));                     \
        (da)->items[(da)->length++] = (item);                                  \
    } while (0)

#define bn_daAppendMany(da, new_items, new_items_count, allocator)             \
    do {                                                                       \
        bn_daReserve((da), (da)->length + (new_items_count), (allocator));     \
        memcpy(                                                                \
            (da)->items + (da)->length, (new_items),                           \
            (new_items_count) * sizeof(*(da)->items)                           \
        );                                                                     \
        (da)->length += (new_items_count);                                     \
    } while (0)

#define bn_daFree(da, allocator)                                               \
    do {                                                                       \
        bn_allocatorFree((allocator), (da)->items);                            \
        (da)->items = null;                                                    \
        (da)->length = 0;                                                      \
        (da)->capacity = 0;                                                    \
    } while (0)

#define bn_daResize(da, new_size, allocator)                                   \
    do {                                                                       \
        bn_daReserve((da), new_size, (allocator));                             \
        (da)->length = (new_size);                                             \
    } while (0)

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
    void* value;
} BN_HashTableEntry;

typedef struct {
    BN_HashTableEntry* items;
    usize length;
    usize capacity;
} BN_HashTable;

#ifndef BN_HASH_TABLE_INITIAL_CAPACITY
#define BN_HASH_TABLE_INITIAL_CAPACITY 256
#endif

#define bn_htInit() {.items = null, .length = 0, .capacity = 0}

void bn_hashTableReserve(
    BN_HashTable* table, usize expected_capacity, BN_Allocator* allocator
);
void bn_hashTableFree(BN_HashTable* table, BN_Allocator* allocator);
usize bn_hashTableLinearProbe(BN_HashTable* table, String key);
void* bn_hashTableGet(BN_HashTable* table, String key);
void bn_hashTableAppend(
    BN_HashTable* table, String key, void* value, BN_Allocator* allocator
);

#define bn_htAppend(ht, key, value, allocator)                                 \
    bn_hashTableAppend(ht, stringLit(key), (void*)value, (allocator))

#define bn_htGet(ht, key) bn_hashTableGet(ht, stringLit(key))

// ----------------------------------------------------------------------------
// init BN_IMPLEMENTATION
// ----------------------------------------------------------------------------

#if defined(BN_IMPLEMENTATION)

#define BN_ANSI_ESC "\e"
// #define BN_ANSI_ESC "\x1b"
#define BN_ANSI_CSI BN_ANSI_ESC "["
#define BN_ANSI_OSC BN_ANSI_ESC "]"
#define BN_ANSI_SGR "m"

#define BN_ANSI_RESET BN_ANSI_CSI "0" BN_ANSI_SGR
#define BN_ANSI_DARK_GREY BN_ANSI_CSI "90" BN_ANSI_SGR
#define BN_ANSI_YELLOW BN_ANSI_CSI "33" BN_ANSI_SGR
#define BN_ANSI_RED BN_ANSI_CSI "31" BN_ANSI_SGR
#define BN_ANSI_PURPLE BN_ANSI_CSI "35" BN_ANSI_SGR

void bn_defaultLogHandler(BN_LogOpts opts, const char* fmt, va_list args) {
    if (opts.level < bn_default_log_level)
        return;

    switch (opts.level) {
    case BN_LogLevel_Debug:
        if (opts.terminal_colors)
            fprintf(stderr, BN_ANSI_DARK_GREY);

        fprintf(stderr, "[DEBUG]");
        break;
    case BN_LogLevel_Info:
        if (opts.terminal_colors)
            fprintf(stderr, BN_ANSI_RESET);

        fprintf(stderr, "[INFO ]");
        break;
    case BN_LogLevel_Warning:
        if (opts.terminal_colors)
            fprintf(stderr, BN_ANSI_YELLOW);

        fprintf(stderr, "[WARN ]");
        break;
    case BN_LogLevel_Error:
        if (opts.terminal_colors)
            fprintf(stderr, BN_ANSI_RED);

        fprintf(stderr, "[ERROR]");
        break;
    case BN_LogLevel_Panic:
        if (opts.terminal_colors)
            fprintf(stderr, BN_ANSI_PURPLE);

        fprintf(stderr, "[PANIC]");
        break;
    default:
        return;
    }

    if (opts.terminal_colors)
        fprintf(stderr, BN_ANSI_RESET);

    fprintf(stderr, " ");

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
                .terminal_colors = (bool)BN_IS_TERMINAL(stderr),
            },
            fmt, args
        );
    } else {
        bn_defaultLogHandler(
            (BN_LogOpts){
                .level = level,
                .terminal_colors = (bool)BN_IS_TERMINAL(stderr),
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
    arena->type = type;

    return arena;
}

void bn_destroyArena(BN_Arena* arena) {
#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    b8 released = bn_platformMemRelease(arena, arena->reserve_size);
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

    u8* out = (u8*)*arena + pos_aligned;

    if (!non_zero) {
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
    usize commit_pos = arena->commit_pos;

#if defined(BN_ALLOCATOR_BACKEND_VIRTUAL_MEMORY)
    usize page_size = bn_platformGetPageSize();
    new_reserve_size = bn_alignPow2(new_reserve_size, page_size);

    BN_Arena* new_arena = (BN_Arena*)bn_platformMemReserve(new_reserve_size);
    assert(new_arena != null);

    if (!bn_platformMemCommit(new_arena, commit_pos)) {
        bn_platformMemRelease(new_arena, new_reserve_size);
        return arena;
    }
    // Copy existing data and commit the current committed size
    memcpy(new_arena, arena, commit_pos);

    new_arena->reserve_size = new_reserve_size;
    new_arena->commit_size = commit_size;
    new_arena->pos = pos;
    new_arena->commit_pos = commit_pos;

    bn_platformMemRelease(arena, arena->reserve_size);
#else
    new_reserve_size = bn_alignPow2(new_reserve_size, BN_ALLOCATOR_MIN_SIZE);

    BN_Arena* new_arena = (BN_Arena*)realloc(arena, new_reserve_size);
    if (new_arena == null) {
        return arena;
    }

    new_arena->reserve_size = new_reserve_size;
    new_arena->commit_size = commit_size;
    new_arena->pos = pos;
    new_arena->commit_pos = commit_pos;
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

    if (!non_zero) {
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
                usize idx = bn_hashTableLinearProbe(table, old_items[i].key);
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
    assert(table->items != null && table->capacity != 0);

    usize hash = bn_fvn32aHash((u8*)key.ptr, key.length);
    usize mask = table->capacity - 1;
    usize idx = hash & mask;

    while (table->items[idx].key.ptr != null) {
        String* existing = &table->items[idx].key;
        if (existing->length == key.length &&
            memcmp(existing->ptr, key.ptr, key.length) == 0) {
            return idx;
        }
        idx = (idx + 1) & mask;
    }
    return idx;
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

    bn_hashTableReserve(table, table->length + 1, allocator);

    usize idx = bn_hashTableLinearProbe(table, key);

    if (table->items[idx].key.ptr == null) {
        table->items[idx].key = key;
        table->length++;
    }
    table->items[idx].value = value;
}

#endif

#if defined(__cplusplus)
}
#endif
