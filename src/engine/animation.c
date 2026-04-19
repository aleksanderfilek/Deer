#include "animation.h"
#include "resources.h"

void animation_player_tick(AnimationPlayer *animation_player, const float elapsed_seconds)
{
    assert(animation_player != 0);

    if(!animation_player->playing)
    {
        return;
    }

    animation_player->curr_time += elapsed_seconds;
    if(animation_player->curr_time >= animation_player->animation->frame_time)
    {
        animation_player->curr_time = animation_player->curr_time - animation_player->animation->frame_time;
        animation_player->curr_sprite_index++;
        if(animation_player->curr_sprite_index == animation_player->animation->sprite_ids_count)
        {
            if(animation_player->loop)
            {
                animation_player->curr_sprite_index = 0;
            }
            else
            {
                animation_player->playing = false;
                event_broadcast(&animation_player->on_finished, &animation_player);
            }
        }
    }
}

void animation_player_play(AnimationPlayer *animation_player, Animation *animation, bool loop, const Event on_finished)
{
    assert(animation_player != 0);
    assert(animation != 0);
    animation_player->animation = animation;
    animation_player->loop = loop;

    if(event_is_valid(&on_finished))
    {
        animation_player->on_finished = on_finished;
    }
    else
    {
        event_clear(&animation_player->on_finished);
    }

    animation_player->curr_sprite_index = 0;
    animation_player->curr_time = 0.f;
    animation_player->playing = true;
}

AnimationRenderData animation_player_get_render_data(const AnimationPlayer *animation_player)
{
    AnimationRenderData animationRenderData;
    animationRenderData.texture = animation_player->animation->texture;

    animationRenderData.rect = texture_get_sprite_rect(
        animation_player->animation->texture, 
        animation_player->animation->sprite_ids[animation_player->curr_sprite_index]);

    return animationRenderData;
}

AnimationRenderData directional_animation_player_get_render_data(const DirectionalAnimationPlayer *animation_player)
{
    AnimationRenderData animationRenderData = animation_player_get_render_data(&animation_player->base);
    animationRenderData.rect.y += (float)animation_player->direction * animationRenderData.rect.w;
    return animationRenderData;
}
