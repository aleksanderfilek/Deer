#ifndef UNIFORM_BLOCK_H_
#define UNIFORM_BLOCK_H_

#include <stdint.h>

#define MAX_UNIFORM_BLOCK_PROPERTIES_COUNT 4

typedef struct UniformBlockProperty {
    uint32_t offset;
    uint32_t size;
} UniformBlockProperty;

typedef struct UniformBlock {
    uint32_t id;
    uint32_t ubo;
    uint32_t size;
    UniformBlockProperty properties[MAX_UNIFORM_BLOCK_PROPERTIES_COUNT];
} UniformBlock;

void uniform_block_create(UniformBlock* uniformBlock, const uint32_t id, const uint32_t size);
void uniform_block_destroy(UniformBlock* uniformBlock);
void uniform_block_define_property(UniformBlock* uniformBlock, const uint32_t id, const uint32_t size);
void uniform_block_set_property(const UniformBlock* uniformBlock, const uint32_t id, const void* value);

#endif