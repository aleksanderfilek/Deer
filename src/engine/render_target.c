#include "render_target.h"

#include "glex/glew.h"
#include "glex/gldebug.h"

#include "SDL3/SDL.h"

#include <string.h>

RenderTarget render_target_create(const Vec2i size, const bool enable_depth_buffer)
{
    assert(size.x > 0 && size.y > 0);

    uint32_t buffer_id = 0;
    glGenFramebuffers(1, &buffer_id);
    glCheckError();
    glBindFramebuffer(GL_FRAMEBUFFER, buffer_id);
    glCheckError();

    uint32_t texture_id = 0;
    glGenTextures(1, &texture_id);
    glBindTexture(GL_TEXTURE_2D, texture_id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, size.x, size.y, 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
    glCheckError();

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texture_id, 0);
    glCheckError();

    uint32_t depth_buffer_id = 0;
    if (enable_depth_buffer)
    {
        glGenRenderbuffers(1, &depth_buffer_id);
        glCheckError();
        glBindRenderbuffer(GL_RENDERBUFFER, depth_buffer_id);
        glCheckError();
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH24_STENCIL8, size.x, size.y);
        glCheckError();
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_STENCIL_ATTACHMENT, GL_RENDERBUFFER, depth_buffer_id);
        glCheckError();
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);   

    return (RenderTarget){
        .buffer_id = buffer_id,
        .texture_id = texture_id,
        .depth_buffer_id = depth_buffer_id,
        .size = size
    };
}

void render_target_destroy(RenderTarget *render_target)
{
    assert(render_target != 0);

    if (render_target->depth_buffer_id > 0)
    {
        glDeleteRenderbuffers(1, &render_target->depth_buffer_id);
    }

    glDeleteTextures(1, &render_target->buffer_id);
    glDeleteFramebuffers(1, &render_target->depth_buffer_id);

    memset(render_target, 0, sizeof(RenderTarget));
}

void render_target_resize(RenderTarget *render_target, const Vec2i size)
{
    assert(render_target != 0);
    assert(size.x > 0 && size.y > 0);

    const bool depth_buffer_enabled = render_target->depth_buffer_id > 0;

    render_target_destroy(render_target);
    *render_target = render_target_create(size, depth_buffer_enabled);
}

void render_target_bind(const RenderTarget *render_target)
{
    assert(render_target != 0);

    if (render_target->depth_buffer_id > 0)
    {
        glEnable(GL_DEPTH_TEST);
    }
    else
    {
        glDisable(GL_DEPTH_TEST);
    }

    glBindFramebuffer(GL_FRAMEBUFFER, render_target->buffer_id);
    glViewport(0, 0, render_target->size.x, render_target->size.y);
}

void render_target_bind_as_texture(const RenderTarget *render_target, const int slot)
{
    assert(render_target != 0);
    assert(slot >= 0);

    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, render_target->texture_id);
}

void render_target_blit_buffer(const RenderTarget *render_target, const uint32_t target_buffer_id, const Vec2i target_buffer_size)
{
    assert(render_target != 0);
    assert(target_buffer_size.x > 0 && target_buffer_size.y > 0);

    glBindFramebuffer(GL_READ_FRAMEBUFFER, render_target->buffer_id);
    glBindFramebuffer(GL_DRAW_FRAMEBUFFER, target_buffer_id);

    glBlitFramebuffer(0, 0, render_target->size.x, render_target->size.y, 0, 0, target_buffer_size.x, target_buffer_size.y, GL_COLOR_BUFFER_BIT, GL_NEAREST);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void render_target_clear(const RenderTarget *render_target)
{
    assert(render_target != 0);

    GLbitfield mask = GL_COLOR_BUFFER_BIT;
    mask |= render_target->depth_buffer_id > 0 ? GL_DEPTH_BUFFER_BIT : 0;
    glClear(mask);
}
