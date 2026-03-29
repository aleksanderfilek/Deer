#ifndef ENGINE_H_
#define ENGINE_H_

#include "input.h"
#include "window.h"
#include "memory.h"
#include "resources.h"
#include "state.h"

typedef union SDL_Event SDL_Event;
typedef enum SDL_AppResult SDL_AppResult;

typedef struct Engine
{
    Arena arena;
    Window window;
    Input input;
    StateManager state_manager;
    ResourceManager resource_manager;
    // UserInterface userInterface;
    // Game game;

    uint32_t last_frame_tick;

    bool quit;
} Engine;

bool engine_init(Engine *engine, const WindowConfig *window_config);
void engine_deinit(Engine *engine);
SDL_AppResult engine_update(Engine *engine);
void engine_handle_event(Engine *engine, const SDL_Event *event);

void engine_quit(Engine *engine);

#endif