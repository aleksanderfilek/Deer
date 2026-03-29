#include "memory.h"

#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define ALLIGNMENT 0x0F

static inline size_t get_available_mem_size(const Arena *arena)
{
    return arena->back_marker - arena->front_marker;
}

static inline bool is_ptr_inside_arena(const Arena *arena, const void *ptr)
{
    return arena->mem <= (uint8_t*)ptr && (uint8_t*)ptr < arena->mem + arena->size; 
}

static inline bool is_used_ptr(const Arena *arena, const void *ptr)
{
    return (arena->mem <= (uint8_t*)ptr && (uint8_t*)ptr < arena->front_marker) ||
        (arena->back_marker <= (uint8_t*)ptr && (uint8_t*)ptr < arena->mem + arena->size); 
}

static inline size_t allign_size(const size_t size)
{
    return (size + ALLIGNMENT - 1) & ~ALLIGNMENT;
}

Arena arena_init(const size_t size)
{
    assert(size > 0);

    Arena arena;
    arena.size = size;
    arena.mem = malloc(size);
    arena.front_marker = arena.mem;
    arena.back_marker = arena.mem + arena.size;
    return arena;
}

void arena_destroy(Arena *arena)
{
    assert(arena != 0);
    assert(arena->mem != 0);

    free(arena->mem);
}

void *arena_push(Arena *arena, const size_t size)
{
    assert(arena != 0);

    const uint64_t alligned_size = allign_size(size);
    assert(get_available_mem_size(arena) >= alligned_size);

    void *front_marker = arena->front_marker;
    arena->front_marker += alligned_size;

    return front_marker;
}

void arena_pop(Arena *arena, void *ptr)
{
    assert(arena != 0);
    assert(ptr != 0);
    assert(is_used_ptr(arena, ptr));

    arena->front_marker = ptr;
}

void *arena_push_back(Arena *arena, const size_t size)
{
    const uint64_t alligned_size = allign_size(ALLIGNMENT + size);
    assert(get_available_mem_size(arena) >= alligned_size);
    uint8_t* ptr = arena->back_marker - alligned_size;
    uint8_t** ptr_to_back_marker = (uint8_t**)ptr;
    ptr_to_back_marker[0] = (uint8_t*)arena->back_marker;
    arena->back_marker = ptr;
    return (void*)(ptr + ALLIGNMENT);
}

void arena_pop_back(Arena *arena, void *ptr)
{
    assert(arena != 0);
    assert(ptr != 0);
    assert(is_used_ptr(arena, ptr));

    uint8_t** ptr_to_back_marker = (uint8_t**)((uint8_t*)ptr - ALLIGNMENT);
    uint8_t* previous_back_marker = ptr_to_back_marker[0];
    memset(arena->back_marker, 0, previous_back_marker - arena->back_marker);
    arena->back_marker = previous_back_marker;
}

void arena_clear(Arena *arena)
{
    assert(arena != 0);
    
    arena->front_marker = arena->mem;
    arena->back_marker = arena->mem + arena->size;
}

Arena arena_push_sub_arena(Arena *arena, const size_t size)
{
    Arena sub_arena;
    sub_arena.size = size;
    sub_arena.mem = arena_push(arena, size);
    sub_arena.front_marker = sub_arena.mem;
    return sub_arena;
}

void arena_pop_sub_arena(Arena *arena, Arena *arena_to_pop)
{
    assert(arena != 0);
    assert(arena_to_pop != 0);

    arena_pop(arena, arena_to_pop);
}
