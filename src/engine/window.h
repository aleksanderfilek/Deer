#ifndef WINDOW_H_
#define WINDOW_H_

#include "color.h"
#include "math.h"
#include "uniform_block.h"

#include <stdint.h>
#include <stdbool.h>

typedef struct SDL_Window SDL_Window;
typedef struct SDL_GLContextState *SDL_GLContext;

typedef struct WindowConfig
{
    const char *title;
    Vec2i size;
    Vec2i minimumSize;
    Color backgroundColor;
    bool fullscreenEnabled;
} WindowConfig;

typedef struct Window
{
    WindowConfig config;

    uint32_t id;
    SDL_Window *sdlWindow;
    SDL_GLContext glContext;

    UniformBlock uniformBlock;
} Window;

bool window_create(Window *window, const WindowConfig *config);
void window_destroy(Window *window);

typedef union SDL_Event SDL_Event;
void window_handle_event(Window *window, const SDL_Event *event);

void window_clear(Window *window);
void window_render(Window *window);

void window_set_size(Window *window, const Vec2i size);

#endif