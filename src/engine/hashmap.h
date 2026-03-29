#ifndef HASHMAP_H_
#define HASHMAP_H_

#include "guid.h"
#include "memory.h"

#include <assert.h>
#include <stdbool.h>
#include <stdint.h>

#define DECLARE_HASHMAP(TYPE)                                                       \
typedef struct HashmapElement_##TYPE                                                \
{                                                                                   \
    Guid key;                                                                       \
    TYPE value;                                                                     \
} HashmapElement_##TYPE;                                                            \
                                                                                    \
typedef struct Hashmap_##TYPE                                                       \
{                                                                                   \
    HashmapElement_##TYPE *elements;                                                \
    uint32_t size;                                                                  \
    uint32_t capacity;                                                              \
} Hashmap_##TYPE;                                                                   \
                                                                                    \
static inline                                                                       \
Hashmap_##TYPE hashmap_create_##TYPE(const uint32_t capacity, Arena *arena)         \
{                                                                                   \
    assert(capacity > 0);                                                           \
    Hashmap_##TYPE map;                                                             \
    map.elements = (HashmapElement_##TYPE*)arena_push(                              \
        arena, capacity * sizeof(HashmapElement_##TYPE));                           \
    for(uint32_t i = 0; i < capacity; ++i)                                          \
    {                                                                               \
        map.elements[i].key = GUID_NONE;                                            \
    }                                                                               \
    map.size = 0;                                                                   \
    map.capacity = capacity;                                                        \
    return map;                                                                     \
}                                                                                   \
                                                                                    \
static inline                                                                       \
void hashmap_destroy_##TYPE(Hashmap_##TYPE *map, Arena *arena)                      \
{                                                                                   \
    assert(map != 0);                                                               \
    assert(map->elements != 0);                                                     \
    arena_pop(arena, map->elements);                                                \
}                                                                                   \
                                                                                    \
static inline                                                                       \
TYPE *hashmap_find_##TYPE(Hashmap_##TYPE *map, const Guid key)                      \
{                                                                                   \
    const uint32_t hash = key % map->capacity;                                      \
    for(uint32_t i = 0; i < map->capacity; ++i)                                     \
    {                                                                               \
        const uint32_t index = (hash + i) % map->capacity;                          \
        if(map->elements[index].key == key)                                         \
        {                                                                           \
            return &map->elements[index].value;                                     \
        }                                                                           \
    }                                                                               \
    return 0;                                                                       \
}                                                                                   \
                                                                                    \
static inline                                                                       \
bool hashmap_add_##TYPE(Hashmap_##TYPE *map, const Guid key, const TYPE value)      \
{                                                                                   \
    assert(map != 0);                                                               \
    if(map->size == map->capacity)                                                  \
    {                                                                               \
        return false;                                                               \
    }                                                                               \
    const uint32_t hash = key % map->capacity;                                      \
    for(uint32_t i = 0; i < map->capacity; ++i)                                     \
    {                                                                               \
        const uint32_t index = (hash + i) % map->capacity;                          \
        if(map->elements[index].key == GUID_NONE)                                   \
        {                                                                           \
            map->elements[index].key = key;                                         \
            map->elements[index].value = value;                                     \
            map->size++;                                                            \
            return true;                                                            \
        }                                                                           \
    }                                                                               \
    return false;                                                                   \
}                                                                                   \
                                                                                    \
static inline                                                                       \
bool hashmap_remove_##TYPE(Hashmap_##TYPE *map, const Guid key)                     \
{                                                                                   \
    assert(map != 0);                                                               \
                                                                                    \
    if(map->size == 0)                                                              \
    {                                                                               \
        return false;                                                               \
    }                                                                               \
    const uint32_t hash = key % map->capacity;                                      \
    for(uint32_t i = 0; i < map->capacity; ++i)                                     \
    {                                                                               \
        const uint32_t index = (hash + i) % map->capacity;                          \
        if(map->elements[index].key == key)                                         \
        {                                                                           \
            map->elements[index].key = GUID_NONE;                                   \
            map->size--;                                                            \
            return true;                                                            \
        }                                                                           \
    }                                                                               \
    return false;                                                                   \
}

#endif
