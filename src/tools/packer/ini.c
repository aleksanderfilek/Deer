#include "ini.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool Ini_parseFile(const char *fileName, const unsigned int varc, Ini_Variable* vars)
{
    FILE* file = NULL;
    file = fopen(fileName, "r");
    if(file == NULL)
    {
        return false;
    }

    fseek(file, 0L, SEEK_END);
    const long fileSize = ftell(file);
    fseek(file, 0L, SEEK_SET);

    char* buffer = (char*)INI_ALLOCATOR((fileSize + 1) * sizeof(char));
    fread(buffer, sizeof(char), fileSize, file);
    buffer[fileSize] = '\0';

    fclose(file);

    Ini_parseString(buffer, fileSize, varc, vars);

    INI_MEM_FREE(buffer);

    return true;
}

static unsigned int hashKey(const char* key);
static void fillNameHashes(const unsigned int varc, Ini_Variable* vars);
static int parseLine(const char* line, const unsigned int len, char* name, char* value);
static Ini_Variable* findVariable(const unsigned int varc, Ini_Variable* vars, const unsigned int nameHash);
static void assignValue(Ini_Variable* var, const char* value);

void Ini_parseString(const char *str, const long len, const unsigned int varc, Ini_Variable* vars)
{
    fillNameHashes(varc, vars);

    char lineBuffer[INI_MAX_LINE_LENGTH + 1];
    char name[INI_MAX_LINE_LENGTH + 1];
    char value[INI_MAX_LINE_LENGTH + 1];

    memset(lineBuffer, 0, INI_MAX_LINE_LENGTH);
    memset(name, 0, INI_MAX_LINE_LENGTH);
    memset(value, 0, INI_MAX_LINE_LENGTH);

    const char* curLine = str;
    while(curLine != NULL)
    {
        const char* nextLine = strchr(curLine, '\n');
        const unsigned long curLineLen = nextLine != NULL ? (nextLine - curLine) : (len - (curLine - str));
        memcpy(lineBuffer, curLine, curLineLen);
        lineBuffer[curLineLen] = '\0';
        if(parseLine(lineBuffer, curLineLen, name, value) > 0)
        {
            const unsigned int nameHash = hashKey(name);
            Ini_Variable* var = findVariable(varc, vars, nameHash);
            if(var != NULL)
            {
                assignValue(var, value);
            }

            memset(lineBuffer, 0, curLineLen);
            memset(name, 0, INI_MAX_LINE_LENGTH);
            memset(value, 0, INI_MAX_LINE_LENGTH);    
        }

        curLine = nextLine ? (nextLine+1) : NULL;
    }
}

unsigned int hashKey(const char* key)
{
    unsigned int crc = 0xFFFFFFFF;
    unsigned int n = strlen(key);

    for (unsigned int i = 0; i < n; i++) 
    {
        char ch = key[i];
        for (unsigned long long j = 0; j < 8; j++) 
        {
            unsigned int b = (ch ^ crc) & 1;
            crc >>= 1;
            if (b)
            {
                crc = crc ^ 0xEDB88320;
            }
            ch >>= 1;
        }
    }

    return ~crc;
}

void fillNameHashes(const unsigned int varc, Ini_Variable* vars)
{
    for(unsigned int i = 0; i < varc; ++i)
    {
        vars[i]._nameHash = hashKey(vars[i].name);
    }
}

static unsigned int strstrip(char * s)
{
    char *last = NULL ;
    char *dest = s;

    if (s==NULL) return 0;

    last = s + strlen(s);
    while (isspace((unsigned char)*s) && *s) s++;
    while (last > s) {
        if (!isspace((unsigned char)*(last-1)))
            break ;
        last -- ;
    }
    *last = (char)0;

    memmove(dest,s,last - s + 1);
    return last - s;
}

static void strstripc(char* str, char quote)
{
    int i = 0, j = 0, esc = 0;
    char c;
    while((c = str[i]) != '\0')
    {
        if(!esc) 
        {
            if(c == '\\') 
            {
                esc = 1;
                i++;
                continue;
            }

            if(c == quote) 
            {
                str[j] = '\0';
                return;
            }
        }
        esc = 0;
        str[j] = c;
        j++;
        i++;
    }
}

int parseLine(const char* line, const unsigned int len, char* name, char* value)
{
    int quote;
    if(len < 1 || 
        line[0]=='#' || line[0]==';' || 
        (line[0]=='[' && line[len-1]==']'))
    {
        return 0;
    }
    else if ((quote = sscanf (line, "%[^=] = \"%[^\n]\"", name, value)) == 2
               ||  sscanf (line, "%[^=] = '%[^\n]'",   name, value) == 2) 
    {
        strstrip(name);
        strstrip(value);
        strstripc(value, quote == 2 ? '"' : '\'');
        return 1;
    }
    else if(sscanf (line, "%[^=] = %[^;#]", name, value) == 2 || 
            sscanf(line, "%[^=] = %[;#]", name, value) == 2 ||  
            sscanf(line, "%[^=] %[=]", name, value) == 2)
    {
        strstrip(name);
        strstrip(value);
        return 1;
    }

    return 0;
}

Ini_Variable* findVariable(const unsigned int varc, Ini_Variable* vars, const unsigned int nameHash)
{
    Ini_Variable* var = NULL;
    for(unsigned int i = 0; i < varc; ++i)
    {
        var = vars + i;
        if(var->_nameHash == nameHash)
        {
            return var;
        }
    }
    return NULL;
}

void assignValue(Ini_Variable* var, const char* value)
{
    switch (var->type)
    {
    case INI_STRING:
        strncpy((char*)var->value, value, var->_strSize);
        return;
    case INI_INT:
        *(int*)var->value = atoi(value);
        return;
    case INI_FLOAT:
         *(float*)var->value = atof(value);
        return;
    default:
        return;
    }
}