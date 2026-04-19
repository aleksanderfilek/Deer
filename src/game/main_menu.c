#include "main_menu.h"
#include "game_main.h"

#include "engine/engine.h"

static void on_play_btn_clicked(void *caller, void *listener)
{
    MainMenuWidget *widget = (MainMenuWidget*)listener;
    state_manager_set_next_state(&widget->main_menu_state->state.engine->state_manager, STATE_ID_BATTLE);
}

static void on_test_btn_clicked(void *caller, void *listener)
{
    MainMenuWidget *widget = (MainMenuWidget*)listener;
    state_manager_set_next_state(&widget->main_menu_state->state.engine->state_manager, STATE_ID_TEST);
}

static void on_quit_btn_clicked(void *caller, void *listener)
{
    MainMenuWidget *widget = (MainMenuWidget*)listener;
    engine_quit(widget->main_menu_state->state.engine);
}

static void main_menu_widget_init(MainMenuWidget *widget, MainMenuState *main_menu_state, Arena *arena, ResourceManager *resource_manager)
{
    widget->main_menu_state = main_menu_state;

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

        ControlPtr *children = arena_push(arena, 3 * sizeof(ControlPtr));
        children[0] = &widget->play_group;
        children[1] = &widget->test_group;
        children[2] = &widget->quit_group;
        canvas_control_set_children(&widget->stack, children, 3);
    }

    Texture *texture = resource_manager_find(resource_manager, guid_create("T_Default"));
    assert(texture != 0);

    Font *font = resource_manager_find(resource_manager, guid_create("F_Default"));
    assert(font);

    {
        control_init(&widget->play_group, CONTROL_TYPE_CANVAS);
        control_set_transform(&widget->play_group, (ControlTransform){ 
                .point = (ControlTransformPoint){
                    .height = 30.f
            }});
        control_set_clicked_event(&widget->play_group, event_create(on_play_btn_clicked, widget));

        ControlPtr *children = arena_push(arena, 2 * sizeof(ControlPtr));
        children[0] = &widget->play_img;
        children[1] = &widget->play_label;
        canvas_control_set_children(&widget->play_group, children, 2);

        control_init(&widget->play_img, CONTROL_TYPE_IMAGE);
        control_set_horizontal_anchor(&widget->play_img, CONTROL_HORIZONTAL_ANCHOR_STRETCH);
        control_set_vertical_anchor(&widget->play_img, CONTROL_VERTICAL_ANCHOR_STRETCH);
        image_control_set_sprite(&widget->play_img, (ImageSprite){
                .texture = texture,
                .rect = Vec4f(0.f, 0.f, 1.f, 1.f),
                .color = COLOR_WHITE
            });

        control_init(&widget->play_label, CONTROL_TYPE_LABEL);
        control_set_horizontal_anchor(&widget->play_label, CONTROL_HORIZONTAL_ANCHOR_STRETCH);
        control_set_vertical_anchor(&widget->play_label, CONTROL_VERTICAL_ANCHOR_STRETCH);
        control_set_pivot(&widget->play_label, Vec2f(0.5f, 0.5f));
        control_set_transform(&widget->play_label, (ControlTransform){ 
            .point = (ControlTransformPoint){
                .width = 100.f,
                .height = 30.f
        }});
        label_control_set_text(&widget->play_label, (LabelText){
            .font = font,
            .size = 26,
            .const_str = "BATTLE",
            .color = COLOR_BLACK
        });
    }

    {
        control_init(&widget->test_group, CONTROL_TYPE_CANVAS);
        control_set_transform(&widget->test_group, (ControlTransform){ 
                .point = (ControlTransformPoint){
                    .height = 30.f
            }});
        control_set_clicked_event(&widget->test_group, event_create(on_test_btn_clicked, widget));

        ControlPtr *children = arena_push(arena, 2 * sizeof(ControlPtr));
        children[0] = &widget->test_img;
        children[1] = &widget->test_label;
        canvas_control_set_children(&widget->test_group, children, 2);

        control_init(&widget->test_img, CONTROL_TYPE_IMAGE);
        control_set_horizontal_anchor(&widget->test_img, CONTROL_HORIZONTAL_ANCHOR_STRETCH);
        control_set_vertical_anchor(&widget->test_img, CONTROL_VERTICAL_ANCHOR_STRETCH);
        image_control_set_sprite(&widget->test_img, (ImageSprite){
                .texture = texture,
                .rect = Vec4f(0.f, 0.f, 1.f, 1.f),
                .color = COLOR_WHITE
            });

        control_init(&widget->test_label, CONTROL_TYPE_LABEL);
        control_set_horizontal_anchor(&widget->test_label, CONTROL_HORIZONTAL_ANCHOR_STRETCH);
        control_set_vertical_anchor(&widget->test_label, CONTROL_VERTICAL_ANCHOR_STRETCH);
        control_set_pivot(&widget->test_label, Vec2f(0.5f, 0.5f));
        control_set_transform(&widget->test_label, (ControlTransform){ 
            .point = (ControlTransformPoint){
                .width = 100.f,
                .height = 30.f
        }});
        label_control_set_text(&widget->test_label, (LabelText){
            .font = font,
            .size = 26,
            .const_str = "TEST",
            .color = COLOR_BLACK
        });
    }

    {
        control_init(&widget->quit_group, CONTROL_TYPE_CANVAS);
        control_set_transform(&widget->quit_group, (ControlTransform){ 
                .point = (ControlTransformPoint){
                    .height = 30.f
            }});
        control_set_clicked_event(&widget->quit_group, event_create(on_quit_btn_clicked, widget));

        ControlPtr *children = arena_push(arena, 2 * sizeof(ControlPtr));
        children[0] = &widget->quit_img;
        children[1] = &widget->quit_label;
        canvas_control_set_children(&widget->quit_group, children, 2);

        control_init(&widget->quit_img, CONTROL_TYPE_IMAGE);
        control_set_horizontal_anchor(&widget->quit_img, CONTROL_HORIZONTAL_ANCHOR_STRETCH);
        control_set_vertical_anchor(&widget->quit_img, CONTROL_VERTICAL_ANCHOR_STRETCH);
        image_control_set_sprite(&widget->quit_img, (ImageSprite){
                .texture = texture,
                .rect = Vec4f(0.f, 0.f, 1.f, 1.f),
                .color = COLOR_WHITE
            });

        control_init(&widget->quit_label, CONTROL_TYPE_LABEL);
        control_set_horizontal_anchor(&widget->quit_label, CONTROL_HORIZONTAL_ANCHOR_STRETCH);
        control_set_vertical_anchor(&widget->quit_label, CONTROL_VERTICAL_ANCHOR_STRETCH);
        control_set_pivot(&widget->quit_label, Vec2f(0.5f, 0.5f));
        control_set_transform(&widget->quit_label, (ControlTransform){ 
            .point = (ControlTransformPoint){
                .width = 100.f,
                .height = 30.f
        }});
        label_control_set_text(&widget->quit_label, (LabelText){
            .font = font,
            .size = 26,
            .const_str = "QUIT",
            .color = COLOR_BLACK
        });
    }
}

void main_menu_state_start(State *state)
{    
    MainMenuState *main_menu_state = (MainMenuState*)state;
    
    user_interface_init(&main_menu_state->user_interface, state->engine, state->arena);

    main_menu_widget_init(&main_menu_state->main_menu_widget, main_menu_state, state->arena, &state->engine->resource_manager);
    user_interface_push_widget(&main_menu_state->user_interface, &main_menu_state->main_menu_widget);
}

void main_menu_state_end(State *state)
{  
    MainMenuState *main_menu_state = (MainMenuState*)state;

    user_interface_deinit(&main_menu_state->user_interface);
}

void main_menu_state_tick(State *state, const float elapsedSeconds)
{    
    MainMenuState *main_menu_state = (MainMenuState*)state;
    
    user_interface_update(&main_menu_state->user_interface);    
    user_interface_draw(&main_menu_state->user_interface);
}
