#include "window.h"

#include "glex/glew.h"
#include "SDL3/SDL.h"
#include "SDL3/SDL_opengl.h"

#include <assert.h>

#define WINDOW_UNIFORM_BLOCK_ID 0

bool window_create(Window *window, const WindowConfig *config)
{
    assert(window != NULL);
    window->config = *config;

    if (!SDL_InitSubSystem(SDL_INIT_VIDEO))
    {
        return false;
    }

    window->sdlWindow = SDL_CreateWindow(window->config.title, 
        config->size.x, config->size.y, SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);
    assert(window->sdlWindow != NULL);

    window->id = SDL_GetWindowID(window->sdlWindow);

    SDL_SetWindowMinimumSize(window->sdlWindow, config->minimumSize.x, config->minimumSize.y);
    
    SDL_SetWindowFullscreen(window->sdlWindow, config->fullscreenEnabled);

    window->glContext = SDL_GL_CreateContext(window->sdlWindow);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    SDL_GL_MakeCurrent(window->sdlWindow, window->glContext);
    SDL_GL_SetSwapInterval(1);

    glewExperimental = GL_TRUE;

    glewInit();

    window_set_size(window, config->size);

    SDL_ShowWindow(window->sdlWindow);

    return true;
}

void window_destroy(Window *window)
{
    assert(window != NULL);
    uniform_block_destroy(&window->uniformBlock);
    SDL_GL_DestroyContext(window->glContext);
    SDL_DestroyWindow(window->sdlWindow);
}

void window_handle_event(Window *window, const SDL_Event *event)
{
    switch(event->type)
    {
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            window_set_size(window, Vec2i(event->window.data1, event->window.data2));
            break;
    }
}

void window_clear(Window *window)
{
    assert(window != NULL);
    glClearColor((float)window->config.backgroundColor.r / 255.f,
                (float)window->config.backgroundColor.g / 255.f,
                (float)window->config.backgroundColor.b / 255.f,
                1.f);
    glClear(GL_COLOR_BUFFER_BIT);
}

void window_render(Window *window)
{
    assert(window != NULL);
    SDL_GL_SwapWindow(window->sdlWindow);
}

void window_set_size(Window *window, const Vec2i size)
{
    window->config.size = size;
    glViewport(0, 0, size.x, size.y);

    uniform_block_create(&window->uniformBlock, WINDOW_UNIFORM_BLOCK_ID, sizeof(Vec2f) + sizeof(Vec2f) + sizeof(float));
    uniform_block_define_property(&window->uniformBlock, 0, sizeof(Vec2f));
    const Vec2f windowSizeF = Vec2f((float)size.x, (float)size.y);
    uniform_block_set_property(&window->uniformBlock, 0, &windowSizeF);
}