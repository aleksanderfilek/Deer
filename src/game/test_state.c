#include "test_state.h"
#include "engine/engine.h"

void test_state_start(State *state)
{
    TestState *test_state = (TestState*)state;
    renderer_init(&test_state->renderer, state->arena, 10);

    test_state->shader = resource_manager_find(
        &state->engine->resource_manager,
        guid_create("S_Simple"));
    assert(test_state->shader != 0);

    test_state->mesh = resource_manager_find(
        &state->engine->resource_manager,
        guid_create("M_Plane"));
    assert(test_state->mesh != 0);

    test_state->texture = resource_manager_find(
        &state->engine->resource_manager,
        guid_create("T_Szafka"));
    assert(test_state->texture != 0);
}

void test_state_end(State *state)
{
    TestState *test_state = (TestState*)state;
    renderer_deinit(&test_state->renderer);
}

void test_state_tick(State *state, const float elapsedSeconds)
{
    TestState *test_state = (TestState*)state;
    RenderCmd cmd;
    cmd.shader = test_state->shader;
    cmd.mesh = test_state->mesh;
    cmd.texture = test_state->texture;
    cmd.count = 1;
    RenderInstanceData instance = {
        .position = Vec2f_Zero,
        .scale = Vec2f(1.0, 1.0),
        .rect = Vec4f(0.f, 0.f, 1.f, 1.f)
    };
    cmd.data = &instance;

    renderer_push_cmd(&test_state->renderer, &cmd);
    renderer_render(&test_state->renderer);
    renderer_flush(&test_state->renderer);
}
