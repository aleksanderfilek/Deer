#ifndef GUID_H_
#define GUID_H_

#include <stdint.h>

typedef uint32_t Guid;
#define GUID_NONE UINT32_MAX

Guid guid_create(const char* text);

#define DEFINE_GUID_GETTER(FUNC_NAME, GUID_STR) \
static inline Guid FUNC_NAME() \
{\
    static Guid GUID_STR##_guid = GUID_NONE;\
    if (GUID_STR##_guid == GUID_NONE) \
    {\
        GUID_STR##_guid = guid_create(#GUID_STR);\
    }\
    return GUID_STR##_guid;\
}

#endif