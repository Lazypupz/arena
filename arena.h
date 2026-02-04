#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <stdint.h>
#include <assert.h>
#include <string.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;
typedef uintptr_t uptr;

typedef struct Arena {
    void* buf;
    u64 capacity;
    u64 offset;
    u64 prev_offset;
} Arena;

void* init_arena(Arena* a, u32 size);
void* arena_push(Arena* arena, u32 size);
void arena_free_all(Arena* arena);
