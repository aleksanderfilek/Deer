#ifndef ANIMATION_H_
#define ANIMATION_H_

#include "event.h"
#include "math.h"
#include "resources.h"

#include <stdbool.h>
#include <stdint.h>

typedef struct Texture Texture;

typedef struct Animation
{
    Resource resource;
    Texture *texture;
    float frame_time;
    uint32_t sprite_ids_count;
    uint32_t *sprite_ids;
} Animation;

typedef struct AnimationPlayer
{
    Animation *animation;
    Event on_finished;
    uint32_t curr_sprite_index;
    float curr_time;
    bool loop : 1;
    bool playing : 1;
} AnimationPlayer;

void animation_player_tick(AnimationPlayer *animation_player, const float elapsed_seconds);
void animation_player_play(AnimationPlayer *animation_player, Animation *animation, bool loop, const Event on_finished);

typedef enum AnimationDirection
{
    ANIM_DIR_FRONT = 0,
    ANIM_DIR_FRONT_RIGHT,
    ANIM_DIR_RIGHT,
    ANIM_DIR_BACK_RIGHT,
    ANIM_DIR_BACK,
    ANIM_DIR_BACK_LEFT,
    ANIM_DIR_LEFT,
    ANIM_DIR_FRONT_LEFT,
    ANIM_DIR_COUNT
} AnimationDirection;

typedef struct DirectionalAnimationPlayer
{
    AnimationPlayer base;
    AnimationDirection direction;
} DirectionalAnimationPlayer;

static inline void directional_animation_player_tick(DirectionalAnimationPlayer *animation_player, const float elapsed_seconds)
{
    animation_player_tick(&animation_player->base, elapsed_seconds);
}

static inline void directional_animation_player_play(DirectionalAnimationPlayer *animation_player, Animation *animation, bool loop, AnimationDirection direction, const Event on_finished) 
{
    animation_player_play(&animation_player->base, animation, loop, on_finished);
    animation_player->direction = direction;
}

typedef struct AnimationRenderData
{
    Texture* texture;
    Vec4f rect;
} AnimationRenderData;

AnimationRenderData animation_player_get_render_data(const AnimationPlayer *animation_player);
AnimationRenderData directional_animation_player_get_render_data(const DirectionalAnimationPlayer *animation_player);

#endif