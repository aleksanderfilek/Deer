#ifndef MAIN_MENU_H_
#define MAIN_MENU_H_

#include "engine/state.h"
#include "engine/user_interface.h"

typedef struct MainMenuState MainMenuState;
typedef struct MainMenuWidget
{
    CanvasControl base;
    VerticalStackControl stack;

    CanvasControl play_group;
    ImageControl play_img;
    LabelControl play_label;

    CanvasControl test_group;
    ImageControl test_img;
    LabelControl test_label;

    CanvasControl quit_group;
    ImageControl quit_img;
    LabelControl quit_label;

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