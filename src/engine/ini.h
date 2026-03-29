#ifndef INI_H_
#define INI_H_

#include <stdbool.h>

typedef enum IniVarType
{
    INI_VAR_TYPE_NONE = 0,
    INI_VAR_TYPE_STRING,
    INI_VAR_TYPE_INT,
    INI_VAR_TYPE_FLOAT
} IniVarType;

typedef struct IniVar
{
    const char *name;
    IniVarType type;
    void *value;
    unsigned int str_buff_size;

    // do not set
    unsigned int _hash;
} IniVar;

typedef struct Arena Arena;
bool ini_parse_file(const char *filename, const unsigned int varc, IniVar *vars, Arena *arena);
void ini_parse_string(const char *str, const long len, const unsigned int varc, IniVar *vars);

#endif