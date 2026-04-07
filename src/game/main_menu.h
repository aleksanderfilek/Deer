#ifndef MAIN_MENU_H_
#define MAIN_MENU_H_

#include "engine/state.h"
#include "engine/user_interface.h"

typedef struct MainMenuState MainMenuState;
typedef struct MainMenuWidget
{
    CanvasControl base;
    VerticalStackControl stack;
    ImageControl play_img;
    ImageControl quit_img;

    MainMenuState *main_menu_state;
} MainMenuWidget;

typedef struct MainMenuState
{
    State state;

    UserInterface user_interface;

    MainMenuWidget main_menu_widget;
} MainMenuState;

void main_menu_state_start(State *state);
void main_menu_state_end(State *state);
void main_menu_state_tick(State *state, const float elapsedSeconds);

#endif