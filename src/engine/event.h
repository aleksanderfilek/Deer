#ifndef EVENT_H_
#define EVENT_H_

#include <assert.h>
#include <stdbool.h>

typedef void (*EventFunc)(void *caller, void *listener);
typedef struct Event 
{
    EventFunc func;
    void *listener;
} Event;

#define EVENT_NONE (Event){ .func = 0, .listener = 0}

static inline Event event_create(EventFunc func, void *listener) 
{
    return (Event)
    { 
        .func = func, 
        .listener = listener
    };
}

static inline void event_broadcast(Event *event, void *caller)
{
    assert(event != 0);
    
    if(event->func != 0)
    {
        event->func(caller, event->listener);
    }
}

static inline void event_clear(Event *event)
{
    assert(event != 0);

    event->func = 0;
    event->listener = 0;
}

static inline bool event_is_valid(const Event *event)
{
    assert(event != 0);
    return event->func != 0;
}

#define DEFINE_EVENT_ONE_PARAM(NAME, PARAM_TYPE, PARAM_NAME)                                \
typedef void (*NAME##Func)(void *caller, void *listener, PARAM_TYPE PARAM_NAME);            \
typedef struct NAME {                                                                       \
    NAME##Func func;                                                                        \
    void *listener;                                                                         \
} NAME;                                                                                     \
static inline NAME NAME##_create(NAME##Func func, void *listener) {                         \
    assert(event != 0);                                                                     \
    return (NAME) {                                                                         \
        .func = func,                                                                       \
        .listener = listener                                                                \
    };                                                                                      \
}                                                                                           \
static inline void NAME##_broadcast(NAME *event, void *caller, PARAM_TYPE PARAM_NAME) {     \
    assert(event != 0);                                                                     \
    if(event->func != 0) {                                                                  \
        event->func(caller, event->listener, PARAM_NAME);                                   \
    }                                                                                       \
}                                                                                           \
static inline void NAME##_clear(NAME *event) {                                              \
    assert(event != 0);                                                                     \
    event->func = 0;                                                                        \
    event->listener = 0;                                                                    \
}                                                                                           \
static inline bool NAME##_is_valid(NAME *event) {                                           \
    assert(event != 0);                                                                     \
    return event->func = 0;                                                                 \
}

#endif