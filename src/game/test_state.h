#ifndef TEST_STATE_H_
#define TEST_STATE_H_

#include "engine/animation.h" 
#include "engine/camera.h"
#include "engine/state.h"
#include "engine/renderer.h"
#include "engine/user_interface.h"

typedef struct Shader Shader;
typedef struct Mesh Mesh;
typedef struct Texture Texture;

typedef struct TestState
{
    State state;

    Camera camera;
    Renderer renderer;
    Shader *shader;
    Mesh *mesh;
    Texture *texture;

    AnimationPlayer anim_player;
    Animation *anim_idle;

    UserInterface user_interface;
} TestState;

void test_state_start(State *state);
void test_state_end(State *state);
void test_state_tick(State *state, const float elapsedSeconds);

#endif