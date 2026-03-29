#include "uniform_block.h"

#include "glex/glew.h"

#include <assert.h>

void uniform_block_create(UniformBlock* uniformBlock, const uint32_t id, const uint32_t size) 
{
    assert(uniformBlock != 0);

    uniformBlock->id = id;
    uniformBlock->size = size;

    glGenBuffers(1, &uniformBlock->ubo);
	glBindBuffer(GL_UNIFORM_BUFFER, uniformBlock->ubo);
	glBufferData(GL_UNIFORM_BUFFER, uniformBlock->size, NULL, GL_DYNAMIC_DRAW);
	glBindBuffer(GL_UNIFORM_BUFFER, 0);
	glBindBufferRange(GL_UNIFORM_BUFFER, uniformBlock->id, uniformBlock->ubo, 0, uniformBlock->size);
}

void uniform_block_destroy(UniformBlock* uniformBlock) {
    assert(uniformBlock != 0);
    glDeleteBuffers(1, &uniformBlock->id);
}

void uniform_block_define_property(UniformBlock* uniformBlock, const uint32_t id, const uint32_t size) 
{
    assert(uniformBlock != 0);
    assert(id < MAX_UNIFORM_BLOCK_PROPERTIES_COUNT);

    uint32_t offset = 0;
    if(id > 0) {
        const UniformBlockProperty property = uniformBlock->properties[id - 1];
        offset = property.offset + property.size;
    }
    uniformBlock->properties[id] = (UniformBlockProperty){ .offset = offset, .size = size };
}

void uniform_block_set_property(const UniformBlock* uniformBlock, const uint32_t id, const void* value) 
{
    assert(uniformBlock != 0);
    assert(id < MAX_UNIFORM_BLOCK_PROPERTIES_COUNT);

    const UniformBlockProperty property = uniformBlock->properties[id];

    assert((id == 0 && property.offset == 0) || (id > 0 && property.offset > 0));

    glBindBuffer(GL_UNIFORM_BUFFER, uniformBlock->ubo);
    glBufferSubData(GL_UNIFORM_BUFFER, property.offset, property.size, value);
    glBindBuffer(GL_UNIFORM_BUFFER, 0);
}
