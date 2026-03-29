#ifndef RENDERER_H_
#define RENDERER_H_

#include "math.h"

#include <stdint.h>

typedef struct Shader Shader;
typedef struct Texture Texture;
typedef struct Mesh Mesh;

typedef struct RenderInstanceData
{
    Vec2f position;
    Vec2f scale;
    Vec4f rect;
} RenderInstanceData;

typedef struct RenderCmd
{
    Shader *shader;
    Texture *texture;
    Mesh *mesh;
    uint32_t count;
    const RenderInstanceData *data;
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
    Aabb frustrum;
    RenderCmdListElement *cmd_head;
    RenderCmdListElement *cmd_tail;
} Renderer;

void renderer_init(Renderer *renderer, Arena *arena, const uint32_t instance_buffer_capacity);
void renderer_deinit(Renderer *renderer);
void renderer_push_cmd(Renderer *renderer, const RenderCmd *cmd);
void renderer_render(Renderer *renderer);
void renderer_flush(Renderer *renderer);

#endif