#include "battle.h"

#include "engine/input.h"

void battle_state_start(State *state)
{
    BattleState *battle_state = (BattleState*)state;
    
    user_interface_init(&battle_state->user_interface, state->engine, state->arena);

    pause_menu_widget_init(&battle_state->pause_menu_widget, battle_state);

    battle_state->paused = false;
}

void battle_state_end(State *state)
{
    BattleState *battle_state = (BattleState*)state;

    user_interface_deinit(&battle_state->user_interface);
}

void battle_state_tick(State *state, const float elapsedSeconds)
{
    BattleState *battle_state = (BattleState*)state;

    if(!battle_state->paused)
    {
        // update game here
    
        if(input_is_key_down(state_get_input(battle_state), KEYCODE_ESCAPE))
        {
            battle_state_pause(battle_state);
        }
    }

    // render game here

    user_interface_update(&battle_state->user_interface);    
    user_interface_draw(&battle_state->user_interface);
}

void battle_state_pause(BattleState *state)
{
    state->paused = true;
    user_interface_push_widget(&state->user_interface, &state->pause_menu_widget);
}

void battle_state_unpause(BattleState *state)
{
    state->paused = false;
    user_interface_pop_widget(&state->user_interface, &state->pause_menu_widget);
}
