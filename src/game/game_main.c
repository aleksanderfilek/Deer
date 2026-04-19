#include "game_main.h"

#include "main_menu.h"
#include "battle.h"
#include "test_state.h"

#include "engine/engine.h"
#include "engine/memory.h"
#include "glex/glew.h"

static const StateDefinition state_defs[] = {
    STATE_DEFINITION(MainMenuState, main_menu_state_start, main_menu_state_end, main_menu_state_tick),
    STATE_DEFINITION(BattleState, battle_state_start, battle_state_end, battle_state_tick),
    STATE_DEFINITION(TestState, test_state_start, test_state_end, test_state_tick)
};

SDL_AppResult game_init(void **appstate, int argc, char *argv[])
{
    Arena arena = arena_init(MB(10));
    Engine *engine = arena_push(&arena, sizeof(Engine));
    engine->arena = arena;
    *appstate = engine;

    const WindowConfig windowConfig = {
        .title = "Deer",
        .size = {1280, 720},
        .minimumSize = {640, 480},
        .backgroundColor = COLOR(0.08f, 0.08f, 0.08f, 1.f),
        .fullscreenEnabled = false
    };

    if(!engine_init(engine, &windowConfig))
    {
        return SDL_APP_FAILURE;
    }

    resource_manager_load_pack(&engine->resource_manager, "bin/P_Test.ted", guid_create("P_Test"), &engine->arena);

    state_manager_set_definitions(&engine->state_manager, sizeof(state_defs)/sizeof(StateDefinition), state_defs);
    state_manager_set_next_state(&engine->state_manager, STATE_ID_MAIN_MENU);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  

    return SDL_APP_CONTINUE;
}

SDL_AppResult game_update(void *appstate)
{
    Engine *engine = (Engine*)appstate;
    return engine_update(engine);
}

SDL_AppResult game_handle_event(void *appstate, SDL_Event *event)
{
    Engine *engine = (Engine*)appstate;
    engine_handle_event(engine, event);
    return SDL_APP_CONTINUE;
}

void game_quit(void *appstate, SDL_AppResult result)
{
    Engine *engine = (Engine*)appstate;
    arena_destroy(&engine->arena);
}
