#ifndef RENDERER_H_
#define RENDERER_H_

#include "math.h"

#include <stdint.h>
#include <stdbool.h>

typedef struct Shader Shader;
typedef struct Texture Texture;
typedef struct Mesh Mesh;

typedef struct RenderCmd
{
    Shader *shader;
    Texture *texture;
    Mesh *mesh;
    uint32_t count;
    uint8_t *data;
} RenderCmd;

typedef struct RenderCmdListElement RenderCmdListElement;
typedef struct RenderCmdListElement
{
    RenderCmdListElement *next;
    RenderCmd cmd;
} RenderCmdListElement;

typedef struct Arena Arena;
typedef struct Renderer
{
    Arena *arena;
    uint32_t instance_buffer_id;
    uint32_t instance_buffer_capacity;
    uint32_t instance_data_size;
    bool sort;
    Aabb frustrum;
    RenderCmdListElement *cmd_head;
    RenderCmdListElement *cmd_tail;
} Renderer;

void renderer_init(Renderer *renderer, Arena *arena, const uint32_t instance_data_size, const uint32_t instance_buffer_capacity, const bool sort);
void renderer_deinit(Renderer *renderer);
void renderer_push_cmd(Renderer *renderer, const RenderCmd *cmd);
void renderer_render(Renderer *renderer);
void renderer_flush(Renderer *renderer);

#endif