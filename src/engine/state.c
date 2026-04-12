#include "state.h"
#include "engine.h"
#include "memory.h"

#include <assert.h>
#include <stdbool.h>

static void end_current_state(StateManager *state_manager)
{
    if(state_manager->state != 0)
    {
        if(state_manager->state_def != 0 && state_manager->state_def->on_end != 0)
        {
            state_manager->state_def->on_end(state_manager->state);
        }

        arena_pop(state_manager->arena, state_manager->state);
        state_manager->state = 0;
        state_manager->state_def = 0;
    }
}

static bool can_switch_state(const StateManager *state_manager)
{
    return state_manager->next_state_id >= 0;
}

static void set_next_state_as_current(StateManager *state_manager)
{
    state_manager->state_def = &state_manager->definitions[state_manager->next_state_id];
    state_manager->next_state_id = -1;

    State *state = arena_push(state_manager->arena, state_manager->state_def->size);
    state_manager->state = state;

    state->engine = state_manager->engine;
    state->arena = state_manager->arena;
    if(state_manager->state_def->on_start != 0)
    {
        state_manager->state_def->on_start(state);  
    }
}

static void switch_state(StateManager *state_manager)
{
    end_current_state(state_manager);
    set_next_state_as_current(state_manager);
}

void state_manager_init(StateManager *state_manager, Engine *engine)
{
    assert(state_manager != 0);
    assert(engine != 0);
    
    state_manager->arena = &engine->arena;
    state_manager->definitions = 0;
    state_manager->definitions_count = 0;
    state_manager->engine = engine;
    state_manager->state = 0;
    state_manager->state_def = 0;
    state_manager->next_state_id = -1;
}

void state_manager_deinit(StateManager *state_manager)
{
    assert(state_manager != 0);

    end_current_state(state_manager);
}

void state_manager_set_definitions(StateManager *state_manager, const uint32_t count, const StateDefinition *definitions)
{
    assert(state_manager != 0);
    assert(count > 0 && definitions != 0);

    state_manager->definitions_count = count;
    state_manager->definitions = definitions;
}

void state_manater_update(StateManager *state_manager, const float elapsed_seconds)
{
    assert(state_manager != 0);

    if(can_switch_state(state_manager))
    {
        switch_state(state_manager);
    }

    if(state_manager->state_def != 0 && state_manager->state_def->on_tick != 0)
    {
        state_manager->state_def->on_tick(state_manager->state, elapsed_seconds);
    }
}

void state_manager_set_next_state(StateManager *state_manager, const uint32_t next_state_id)
{
    assert(state_manager != 0);
    assert(next_state_id < state_manager->definitions_count);

    state_manager->next_state_id = next_state_id;
}

Input *state_get_input(StatePtr state)
{
    return &((State*)state)->engine->input;
}

StateManager *state_get_state_manager(StatePtr state)
{
    return &((State*)state)->engine->state_manager;
}

ResourceManager *state_get_resource_manager(StatePtr state)
{
    return &((State*)state)->engine->resource_manager;
}
