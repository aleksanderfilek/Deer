#include "game/game_main.h"
#include "engine/hashmap.h"

#define SDL_MAIN_USE_CALLBACKS 1
#include "SDL3/SDL_main.h"

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    return game_init(appstate, argc, argv);
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    return game_update(appstate);
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    return game_handle_event(appstate, event);
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    game_quit(appstate, result);
}
