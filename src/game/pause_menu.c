#include "pause_menu.h"
#include "battle.h"
#include "game_main.h"

#include "engine/memory.h"
#include "engine/resources.h"

#include <assert.h>

static void on_resume_btn_clicked(void *caller, void *listener)
{
    PauseMenuWidget *widget = (PauseMenuWidget*)listener;
    battle_state_unpause(widget->state);
}

static void on_return_btn_clicked(void *caller, void *listener)
{
    PauseMenuWidget *widget = (PauseMenuWidget*)listener;
    state_manager_set_next_state(state_get_state_manager(widget->state), STATE_ID_MAIN_MENU);
}

void pause_menu_widget_init(PauseMenuWidget *widget, BattleState *state)
{
    assert(widget != 0);
    assert(state != 0);

    widget->state = state;

    Arena *arena = state_get_arena(state);

    {
        control_init(&widget->base, CONTROL_TYPE_CANVAS);
        ControlPtr *children = arena_push(arena, sizeof(ControlPtr));
        children[0] = &widget->stack;
        canvas_control_set_children(&widget->base, children, 1);
    }

    {
        control_init(&widget->stack, CONTROL_TYPE_VERTICAL_STACK);
        control_set_horizontal_anchor(&widget->stack, CONTROL_HORIZONTAL_ANCHOR_CENTER);
        control_set_vertical_anchor(&widget->stack, CONTROL_VERTICAL_ANCHOR_CENTER);
        control_set_pivot(&widget->stack, Vec2f(0.5f, 0.5f));
        control_set_transform(&widget->stack, (ControlTransform){ 
                .point = (ControlTransformPoint){
                    .width = 100.f,
                    .height = 70.f
            }});

        vertical_stack_control_set_child_anchor(&widget->stack, CONTROL_HORIZONTAL_ANCHOR_STRETCH);
        vertical_stack_control_set_spacing(&widget->stack, 10);

        ControlPtr *children = arena_push(arena, 2 * sizeof(ControlPtr));
        children[0] = &widget->resume_img;
        children[1] = &widget->return_img;
        canvas_control_set_children(&widget->stack, children, 2);
    }

    ResourceManager *resource_manager = state_get_resource_manager(state);
    Texture *texture = resource_manager_find(resource_manager, guid_create("T_Default"));
    assert(texture != 0);

    {
        control_init(&widget->resume_img, CONTROL_TYPE_IMAGE);
        control_set_transform(&widget->resume_img, (ControlTransform){ 
                .point = (ControlTransformPoint){
                    .height = 30.f
            }});
        image_control_set_sprite(&widget->resume_img, (ImageSprite){
                .texture = texture,
                .rect = Vec4f(0.f, 0.f, 1.f, 1.f),
                .color = COLOR_WHITE
            });

        control_set_clicked_event(&widget->resume_img, event_create(on_resume_btn_clicked, widget));
    }

    {
        control_init(&widget->return_img, CONTROL_TYPE_IMAGE);
        control_set_transform(&widget->return_img, (ControlTransform){ 
                .point = (ControlTransformPoint){
                    .height = 30.f
            }});
        image_control_set_sprite(&widget->return_img, (ImageSprite){
                .texture = texture,
                .rect = Vec4f(0.f, 0.f, 1.f, 1.f),
                .color = COLOR_WHITE
            });

        control_set_clicked_event(&widget->return_img, event_create(on_return_btn_clicked, widget));
    }
}
