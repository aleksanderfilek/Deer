#ifndef EVENT_H_
#define EVENT_H_

typedef void (*EventFunc)(void *caller, void *listener);
typedef struct Event 
{
    EventFunc func;
    void *listener;
} Event;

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
    if(event->func != 0)
    {
        event->func(caller, event->listener);
    }
}

#define DEFINE_EVENT_ONE_PARAM(NAME, PARAM_TYPE, PARAM_NAME)                                \
typedef void (*NAME##Func)(void *caller, void *listener, PARAM_TYPE PARAM_NAME);            \
typedef struct NAME {                                                                       \
    NAME##Func func;                                                                        \
    void *listener;                                                                         \
} NAME;                                                                                     \
static inline NAME NAME##_create(NAME##Func func, void *listener) {                         \
    return (NAME) {                                                                         \
        .func = func,                                                                       \
        .listener = listener                                                                \
    };                                                                                      \
}                                                                                           \
static inline void NAME##_broadcast(NAME *event, void *caller, PARAM_TYPE PARAM_NAME) {     \
    if(event->func != 0) {                                                                  \
        event->func(caller, event->listener, PARAM_NAME);                                   \
    }                                                                                       \
}

#endif