#include "engine.h"

#include "SDL3/SDL.h"

#include <assert.h>
#include <stdio.h>


bool engine_init(Engine *engine, const WindowConfig *window_config)
{
    assert(engine !=0);
    assert(window_config != 0);

    engine->last_frame_tick = 0;
    engine->quit = false;

    if(!SDL_Init(0))
    {
        return false;
    }
    
    if(!window_create(&engine->window, window_config))
    {
        return false;
    }

    if(!input_init(&engine->input))
    {
        return false;
    }

    resource_manager_init(&engine->resource_manager, &engine->arena);
    state_manager_init(&engine->state_manager, engine);
    // LoadResources();

    // CreateUI(&engine->userInterface, engine);

    // StartNewGame(&engine->game, engine);

    return true;
}

void engine_deinit(Engine *engine)
{
    assert(engine != 0);

    // DestroyUI(&engine->userInterface);
    //UnloadResources(&engine->resourceManager);
    state_manager_deinit(&engine->state_manager);
    //UnloadBasicResources(&engine->resourceManager);
    resource_manager_deinit(&engine->resource_manager);
    input_deinit(&engine->input);
    window_destroy(&engine->window);

    SDL_Quit();
}

SDL_AppResult engine_update(Engine *engine)
{
    assert(engine != 0);

    const uint32_t current_frame_tick = SDL_GetTicks();
    const float elapsed_seconds = (float)(current_frame_tick - engine->last_frame_tick)/1000.0f;
    engine->last_frame_tick = current_frame_tick;

    window_clear(&engine->window);

    // UpdateUI(&engine->userInterface);
    state_manater_update(&engine->state_manager, elapsed_seconds);
    // UpdateGame(&engine->game, elapsedTime);
 
    // RenderGame(&engine->game, &engine->window.renderer);
    // DrawUI(&engine->userInterface, &engine->window.renderer);
    window_render(&engine->window);

    input_update(&engine->input);

    return engine->quit ? SDL_APP_SUCCESS : SDL_APP_CONTINUE;
}

void engine_handle_event(Engine *engine, const SDL_Event *event)
{
    assert(engine != 0);
    assert(event != 0);

    if(event->type == SDL_EVENT_QUIT)
    {
        engine_quit(engine);
    }
    else if(event->type >= SDL_EVENT_WINDOW_FIRST && event->type <= SDL_EVENT_WINDOW_LAST)
    {
        window_handle_event(&engine->window, event);
    }
}

void engine_quit(Engine *engine)
{
    assert(engine != 0);

    engine->quit = true;
}
