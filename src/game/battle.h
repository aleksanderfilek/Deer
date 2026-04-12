#ifndef BATTLE_H_
#define BATTLE_H_

#include "pause_menu.h"

#include "engine/state.h"
#include "engine/user_interface.h"

typedef struct BattleState
{
    State state;

    UserInterface user_interface;

    PauseMenuWidget pause_menu_widget;
    bool paused;

} BattleState;

void battle_state_start(State *state);
void battle_state_end(State *state);
void battle_state_tick(State *state, const float elapsedSeconds);

void battle_state_pause(BattleState *state);
void battle_state_unpause(BattleState *state);

#endif