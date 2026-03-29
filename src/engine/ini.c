#include "ini.h"

#include "guid.h"
#include "memory.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INI_MAX_LINE_LENGTH 1024

bool ini_parse_file(const char *filename, const unsigned int varc, IniVar *vars, Arena *arena)
{
    FILE* file = NULL;
    file = fopen(filename, "r");
    if(file == NULL)
    {
        return false;
    }

    fseek(file, 0L, SEEK_END);
    const long fileSize = ftell(file);
    fseek(file, 0L, SEEK_SET);

    char* buffer = arena_push(arena, (fileSize + 1) * sizeof(char));
    fread(buffer, sizeof(char), fileSize, file);
    buffer[fileSize] = '\0';

    fclose(file);

    ini_parse_string(buffer, fileSize, varc, vars);

    arena_pop(arena, buffer);

    return true;
}

static void fill_hashes(const unsigned int varc, IniVar *vars);
static int parse_line(const char *line, const unsigned int len, char *name, char *value);
static IniVar* find_var(const unsigned int varc, IniVar *vars, const unsigned int hash);
static void assign_value(IniVar *var, const char *value);

void ini_parse_string(const char *str, const long len, const unsigned int varc, IniVar *vars)
{
    fill_hashes(varc, vars);

    char line_buff[INI_MAX_LINE_LENGTH + 1];
    char name[INI_MAX_LINE_LENGTH + 1];
    char value[INI_MAX_LINE_LENGTH + 1];

    memset(line_buff, 0, INI_MAX_LINE_LENGTH);
    memset(name, 0, INI_MAX_LINE_LENGTH);
    memset(value, 0, INI_MAX_LINE_LENGTH);

    const char* curr_line = str;
    while(curr_line != NULL)
    {
        const char* next_line = strchr(curr_line, '\n');
        const unsigned long curr_line_len = next_line != NULL ? (next_line - curr_line) : (len - (curr_line - str));
        memcpy(line_buff, curr_line, curr_line_len);
        line_buff[curr_line_len] = '\0';
        if(parse_line(line_buff, curr_line_len, name, value) > 0)
        {
            const unsigned int hash = guid_create(name);
            IniVar* var = find_var(varc, vars, hash);
            if(var != NULL)
            {
                assign_value(var, value);
            }

            memset(line_buff, 0, curr_line_len);
            memset(name, 0, INI_MAX_LINE_LENGTH);
            memset(value, 0, INI_MAX_LINE_LENGTH);    
        }

        curr_line = next_line ? (next_line + 1) : NULL;
    }
}

void fill_hashes(const unsigned int varc, IniVar* vars)
{
    for(unsigned int i = 0; i < varc; ++i)
    {
        vars[i]._hash = guid_create(vars[i].name);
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

int parse_line(const char* line, const unsigned int len, char* name, char* value)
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

IniVar* find_var(const unsigned int varc, IniVar* vars, const unsigned int hash)
{
    IniVar* var = NULL;
    for(unsigned int i = 0; i < varc; ++i)
    {
        var = vars + i;
        if(var->_hash == hash)
        {
            return var;
        }
    }
    return NULL;
}

void assign_value(IniVar* var, const char* value)
{
    switch (var->type)
    {
    case INI_VAR_TYPE_STRING:
        strncpy((char*)var->value, value, var->str_buff_size);
        return;
    case INI_VAR_TYPE_INT:
        *(int*)var->value = atoi(value);
        return;
    case INI_VAR_TYPE_FLOAT:
         *(float*)var->value = atof(value);
        return;
    default:
        return;
    }
}