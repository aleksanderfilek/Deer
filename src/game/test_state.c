#include "test_state.h"
#include "engine/engine.h"

typedef struct RenderInstanceData
{
    Vec4f rect;
    Vec2f position;
} RenderInstanceData;

void test_state_start(State *state)
{
    TestState *test_state = (TestState*)state;
    camera_init(&test_state->camera, state->engine);
    renderer_init(&test_state->renderer, state->arena, sizeof(RenderInstanceData), 10, true);

    test_state->shader = resource_manager_find(
        &state->engine->resource_manager,
        guid_create("S_Sprite"));
    assert(test_state->shader != 0);

    test_state->mesh = resource_manager_find(
        &state->engine->resource_manager,
        guid_create("M_Plane"));
    assert(test_state->mesh != 0);

    test_state->texture = resource_manager_find(
        &state->engine->resource_manager,
        guid_create("T_Szafka"));
    assert(test_state->texture != 0);

    test_state->anim_idle = resource_manager_find(
        &state->engine->resource_manager,
        guid_create("A_Stickman_Idle"));
    assert(test_state->anim_idle != 0);


    user_interface_init(&test_state->user_interface, state->engine, state->arena);

    CanvasControl *canvas = arena_push(state->arena, sizeof(CanvasControl));
    control_init(canvas, CONTROL_TYPE_CANVAS);

    ImageControl* image = arena_push(state->arena, sizeof(ImageControl));
    control_init(image, CONTROL_TYPE_IMAGE);
    control_set_transform(image, (ControlTransform){ 
                .point = (ControlTransformPoint){
                    .pos_x = 10.f, 
                    .pos_y = 10.f, 
                    .width = 50.f, 
                    .height = 100.f
                }});
    image_control_set_sprite(image, (ImageSprite){
        .texture = test_state->texture,
        .rect = Vec4f(0.f, 0.f, 1.f, 1.f),
        .color = COLOR_WHITE
    });
    
    ControlPtr *children = arena_push(state->arena, sizeof(ControlPtr));
    children[0] = image;
    canvas_control_set_children(canvas, children, 1);

    user_interface_push_widget(&test_state->user_interface, canvas);

    animation_player_play(&test_state->anim_player, test_state->anim_idle, true, EVENT_NONE);
}

void test_state_end(State *state)
{
    TestState *test_state = (TestState*)state;
    user_interface_deinit(&test_state->user_interface);
    renderer_deinit(&test_state->renderer);
    camera_deinit(&test_state->camera);
}

void test_state_tick(State *state, const float elapsedSeconds)
{
    TestState *test_state = (TestState*)state;
    
    animation_player_tick(&test_state->anim_player, elapsedSeconds);

    user_interface_update(&test_state->user_interface);

    AnimationRenderData render_data = animation_player_get_render_data(&test_state->anim_player);

    RenderCmd cmd;
    cmd.shader = test_state->shader;
    cmd.mesh = test_state->mesh;
    cmd.texture = render_data.texture;
    cmd.count = 1;

    RenderInstanceData instance = {
        .rect = render_data.rect,
        .position = Vec2f(0.f, 0.f)
    };

    cmd.data = arena_push(test_state->renderer.arena, sizeof(RenderInstanceData));
    ((RenderInstanceData*)cmd.data)[0] = instance; 

    renderer_push_cmd(&test_state->renderer, &cmd);
    renderer_render(&test_state->renderer);
    renderer_flush(&test_state->renderer);

    user_interface_draw(&test_state->user_interface);
}
