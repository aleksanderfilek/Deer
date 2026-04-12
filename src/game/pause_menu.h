#ifndef PAUSE_MENU_H_
#define PAUSE_MENU_H_

#include "engine/user_interface.h"

typedef struct BattleState BattleState;

typedef struct PauseMenuWidget
{
    CanvasControl base;
    VerticalStackControl stack;
    ImageControl resume_img;
    ImageControl return_img;

    BattleState *state;
} PauseMenuWidget;

void pause_menu_widget_init(PauseMenuWidget *widget, BattleState *state);

#endif