#ifndef MEMORY_H_
#define MEMORY_H_

#include <stdint.h>
#include <stddef.h>

#define KB(N) N*1024
#define MB(N) KB(N) * 1024
#define GB(N) MB(N) * 1024

typedef struct Arena
{
    size_t size;
    uint8_t *mem;
    uint8_t *front_marker;
    uint8_t *back_marker;
} Arena;

Arena arena_init(const size_t size);
void arena_destroy(Arena *arena);

void *arena_push(Arena *arena, const size_t size);
void arena_pop(Arena *arena, void *ptr);

void *arena_push_back(Arena *arena, const size_t size);
void arena_pop_back(Arena *arena, void *ptr);

void arena_clear(Arena *arena);

Arena arena_push_sub_arena(Arena *arena, const size_t size);
void arena_pop_sub_arena(Arena *arena, Arena *arena_to_pop);

#endif
