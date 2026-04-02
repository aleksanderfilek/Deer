#ifndef RENDER_TARGET_H_
#define RENDER_TARGET_H_

#include "math.h"

#include <stdbool.h>
#include <stdint.h>

typedef struct RenderTarget
{
    uint32_t buffer_id;
    uint32_t texture_id;
    uint32_t depth_buffer_id;
    Vec2i size;
} RenderTarget;

RenderTarget render_target_create(const Vec2i size, const bool enable_depth_buffer);
void render_target_destroy(RenderTarget *render_target);
void render_target_resize(RenderTarget *render_target, const Vec2i size);
void render_target_bind(const RenderTarget *render_target);
void render_target_bind_as_texture(const RenderTarget *render_target, const int slot);
void render_target_blit_buffer(const RenderTarget *render_target, const uint32_t target_buffer_id, const Vec2i target_buffer_size);
void render_target_clear(const RenderTarget *render_target);

#endif