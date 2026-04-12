#ifndef GAME_MAIN_H_
#define GAME_MAIN_H_

#include "SDL3/SDL.h"

#define STATE_ID_MAIN_MENU 0
#define STATE_ID_BATTLE 1
#define STATE_ID_TEST 2

SDL_AppResult game_init(void **appstate, int argc, char *argv[]);
SDL_AppResult game_update(void *appstate);
SDL_AppResult game_handle_event(void *appstate, SDL_Event *event);
void game_quit(void *appstate, SDL_AppResult result);

#endif