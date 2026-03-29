#include "input.h"

#include "SDL3/SDL.h"

#include <assert.h>
#include <string.h>
#include <stdlib.h>

bool input_init(Input* input)
{
    if (!SDL_InitSubSystem(SDL_INIT_EVENTS))
    {
        return false;
    }

    input->currentKeyboardState = SDL_GetKeyboardState(0);

    return true;
}

void input_deinit(Input* input)
{
}

void input_update(Input* input)
{
    //update mouse
    input->previousMouseState = input->currentMouseState;
    input->previousMousePosition = input->currentMousePosition;

    if(input->relativeMode)
    {
        input->currentMouseState = SDL_GetRelativeMouseState(
            &input->currentMousePosition.x, 
            &input->currentMousePosition.y); 
    }
    else
    {
        input->currentMouseState = SDL_GetMouseState(
            &input->currentMousePosition.x, 
            &input->currentMousePosition.y);
    }

    //update keyboard
    SDL_memcpy(input->previousKeyboardState, 
        input->currentKeyboardState, KEYCODE_MAX * sizeof(bool));

    input->mouseStateConsumtion = 0;
}

bool input_is_key_pressed(const Input* input, const KeyCode key)
{
    return input->currentKeyboardState[key] && 
        input->previousKeyboardState[key]; 
}

bool input_is_key_down(const Input* input, const KeyCode key)
{
    return input->currentKeyboardState[key] && 
        !input->previousKeyboardState[key]; 
}

bool input_is_key_up(const Input* input, const KeyCode key)
{
    return !input->currentKeyboardState[key] && 
        input->previousKeyboardState[key]; 
}

bool input_is_mouse_button_pressed(const Input* input, const MouseKey button)
{
    return input->currentMouseState&SDL_BUTTON_MASK(button) && 
        input->previousMouseState&SDL_BUTTON_MASK(button); 
}

bool input_is_mouse_button_down(const Input* input, const MouseKey button)
{
    return input->currentMouseState&SDL_BUTTON_MASK(button) && 
        !(input->previousMouseState&SDL_BUTTON_MASK(button)) && 
        !(input->mouseStateConsumtion&SDL_BUTTON_MASK(button)); 
}

bool input_is_mouse_button_up(const Input* input, const MouseKey button)
{
    return !(input->currentMouseState&SDL_BUTTON_MASK(button)) && 
        input->previousMouseState&SDL_BUTTON_MASK(button); 
}

void input_consume_mouse_button(Input* input, const MouseKey button)
{
    input->mouseStateConsumtion |= SDL_BUTTON_MASK(button);
}

Vec2f input_get_mouse_position(const Input* input)
{
    return input->currentMousePosition;
}

void input_set_mouse_position(Input* input, const Vec2f position)
{
    input->currentMousePosition = position;
}

Vec2f input_get_mouse_delta_position(const Input* input)
{
    if(input->relativeMode == 0)
    {
        return sub_v2f(input->currentMousePosition, 
            input->previousMousePosition);
    }

    return input->currentMousePosition;
}

// void SetRelativeMode(const bool enable)
// {
//     input->relativeMode = enable;
//     // TODO: capture mouse
//     //SDL_SetRelativeMouseMode();
//     //SDL_SetRelativeMouseMode((enable)? SDL_TRUE : SDL_FALSE);
// }
