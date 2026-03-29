#ifndef INI_H_
#define INI_H_

#include <stdbool.h>

#define INI_MAX_LINE_LENGTH 1024
#define INI_ALLOCATOR(size) malloc(size)
#define INI_MEM_FREE(ptr) free(ptr)

typedef enum Ini_VariableType
{
    INI_NONE = 0,
    INI_STRING,
    INI_INT,
    INI_FLOAT
} Ini_VariableType;

typedef struct Ini_Variable
{
    const char* name;
    Ini_VariableType type;
    void* value;
    unsigned int _strSize;

    // do not set
    unsigned int _nameHash;
} Ini_Variable;

bool Ini_parseFile(const char* fileName, const unsigned int varc, Ini_Variable* vars);
void Ini_parseString(const char* str, const long len, const unsigned int varc, Ini_Variable* vars);

#endif