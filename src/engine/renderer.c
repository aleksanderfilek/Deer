#include "renderer.h"
#include "memory.h"
#include "resources.h"
#include "math.h"
#include "defines.h"

#include "glex/glew.h"
#include "glex/gldebug.h"

#include <assert.h>

void renderer_init(Renderer *renderer, Arena *arena, const uint32_t instance_data_size, const uint32_t instance_buffer_capacity, const bool sort)
{
    assert(renderer != 0);

    renderer->arena = arena;
    renderer->instance_buffer_capacity = instance_buffer_capacity;
    renderer->instance_data_size = instance_data_size;
    renderer->sort = sort;
    renderer->cmd_head = 0;
    renderer->cmd_tail = 0;

    glCreateBuffers(1, &renderer->instance_buffer_id);
    glCheckError();
    glNamedBufferStorage(renderer->instance_buffer_id, instance_data_size * instance_buffer_capacity, 0, GL_DYNAMIC_STORAGE_BIT);
    glCheckError();
}

void renderer_deinit(Renderer *renderer)
{
    assert(renderer != 0);

    glDeleteBuffers(1, &renderer->instance_buffer_id);
}

void renderer_push_cmd(Renderer *renderer, const RenderCmd *cmd)
{
    assert(renderer != 0);
    assert(cmd != 0);
    assert(cmd->shader != 0);
    assert(cmd->mesh != 0);
    assert(cmd->count > 0);
    assert(cmd->data != 0);

    RenderCmdListElement* cmdElement = arena_push(renderer->arena, sizeof(RenderCmdListElement));
    cmdElement->cmd = *cmd;
    cmdElement->next = 0;

    if(renderer->cmd_head == 0)
    {
        renderer->cmd_head = cmdElement;
    }

    if(renderer->cmd_tail != 0)
    {
        renderer->cmd_tail->next = cmdElement;
    }
    renderer->cmd_tail = cmdElement;
}

static void sort_cmds(Renderer* renderer)
{
    RenderCmdListElement* current_cmd = renderer->cmd_head;

    while(current_cmd != 0)
    {
        const uint32_t currentShader = current_cmd->cmd.shader->program_id;

        RenderCmdListElement* second_pass_cmd = current_cmd->next;
        RenderCmdListElement* prevCmd = 0;
        while(second_pass_cmd != 0)
        {
            if(second_pass_cmd->cmd.shader->program_id == currentShader && second_pass_cmd != current_cmd->next)
            {
                if(prevCmd != 0)
                {
                    prevCmd->next = second_pass_cmd->next;
                }

                second_pass_cmd->next = current_cmd->next;
                current_cmd->next = second_pass_cmd;
                current_cmd = prevCmd;
            }

            prevCmd = second_pass_cmd;
            second_pass_cmd = second_pass_cmd->next;
        }

        current_cmd = current_cmd->next;
    }
}

static void update_instance_data(const uint32_t instance_buffer_id, const uint32_t count, const void* data, const uint32_t instance_data_size)
{
    glNamedBufferSubData(instance_buffer_id, 0, instance_data_size * count, data);
    glCheckError();
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, SSBO_INDEX_PER_OBJECT_DATA, instance_buffer_id);
    glCheckError();
}

void renderer_render(Renderer *renderer)
{
    assert(renderer != 0);

    if(renderer->sort)
    {
        sort_cmds(renderer);
    }

    RenderCmdListElement* current_cmd_element = renderer->cmd_head;
    if(current_cmd_element == 0)
    {
        return;
    }

    while(current_cmd_element != 0)
    {
        const RenderCmd* cmd = &current_cmd_element->cmd;
        shader_bind(cmd->shader);
        if(cmd->texture != 0)
        {
            texture_bind(cmd->texture, 0);
        }

        // TODO: add batching multiple RenderCmd if shader, mesh, texture are the same

        uint32_t renderCount = cmd->count;
        while(renderCount > 0)
        {
            const uint32_t current_render_count = min(renderer->instance_buffer_capacity, renderCount);
            const uint32_t data_offset = (cmd->count - renderCount) * renderer->instance_data_size;
            update_instance_data(renderer->instance_buffer_id, current_render_count, cmd->data + data_offset, renderer->instance_data_size);

            glBindVertexArray(cmd->mesh->vao);
            glCheckError();
            glDrawElementsInstanced(GL_TRIANGLES, cmd->mesh->indices_count, GL_UNSIGNED_INT, 0, current_render_count);
            glCheckError();
            
            renderCount -= current_render_count;
        }

        current_cmd_element = current_cmd_element->next;
    }
}

void renderer_flush(Renderer *renderer)
{
    assert(renderer != 0);

    if(renderer->cmd_head != 0)
    {
        arena_pop(renderer->arena, renderer->cmd_head);
    }
    renderer->cmd_head = 0;
    renderer->cmd_tail = 0;
}
