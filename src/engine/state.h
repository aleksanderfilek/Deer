#ifndef STAH_
#define STAH_

#include <stddef.h>
#include <stdint.h>

typedef struct Engine Engine;

typedef struct Arena Arena;
typedef struct State
{
    Engine *engine;
    Arena *arena;
} State;

typedef void* StatePtr;

static inline Engine *state_get_engine(StatePtr state)
{
    return ((State*)state)->engine;
}

static inline Arena* state_get_arena(StatePtr state)
{
    return ((State*)state)->arena;
}

typedef struct Input Input;
Input* state_get_input(StatePtr state);

typedef struct StateManager StateManager;
StateManager* state_get_state_manager(StatePtr state);

typedef struct ResourceManager ResourceManager;
ResourceManager* state_get_resource_manager(StatePtr state);

typedef struct StateDefinition
{
    size_t size;
    void (*on_start)(State*);
    void (*on_end)(State*);
    void (*on_tick)(State*, const float);
} StateDefinition;

#define STATE_DEFINITION(TYPE, ON_START, ON_END, ON_TICK) \
    (StateDefinition){ .size = sizeof(TYPE), .on_start = ON_START, .on_end = ON_END, .on_tick = ON_TICK }

typedef struct StateManager
{   
    Arena *arena;
    const StateDefinition *definitions;
    uint32_t definitions_count;
    Engine *engine;
    State *state;
    const StateDefinition *state_def;
    int next_state_id;
} StateManager;

void state_manager_init(StateManager *state_manager, Engine *engine);
void state_manager_deinit(StateManager *state_manager);
void state_manager_set_definitions(StateManager *state_manager, const uint32_t count, const StateDefinition *definitions);
void state_manater_update(StateManager *state_manager, const float elapsed_seconds);

void state_manager_set_next_state(StateManager *state_manager, const uint32_t next_state_id);

#endif