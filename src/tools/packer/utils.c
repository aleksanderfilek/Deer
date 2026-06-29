#include "utils.h"
#include <string.h>
#include <stdlib.h>

bool convert_string_to_bool(const char* string) 
{
    return strcmp("true", string) == 0;
}

char* change_file_ext(const char* filepath, const char* extension) 
{
    if (filepath == NULL || extension == NULL) 
    {
        return NULL;
    }

    const char* dot = strrchr(filepath, '.');

    size_t baseLength = (dot != NULL) ? (size_t)(dot - filepath) : strlen(filepath);

    char* newPath = (char*)malloc(baseLength + strlen(extension) + 1);
    if (newPath == NULL) 
    {
        perror("Failed to allocate memory");
        return NULL;
    }

    strncpy(newPath, filepath, baseLength);
    newPath[baseLength] = '\0';

    strcat(newPath, extension);

    return newPath;
}

void get_filename(const char *path, char *name, size_t size)
 {
    const char *last_slash = strrchr(path, '/');
    const char *last_backslash = strrchr(path, '\\');

    // Find last path separator
    const char *start = last_slash > last_backslash ? last_slash : last_backslash;
    start = start ? start + 1 : path;

    // Copy filename into buffer
    strncpy(name, start, size - 1);
    name[size - 1] = '\0';

    // Find last dot in the filename
    char *dot = strrchr(name, '.');

    // Remove extension (but ignore hidden files like ".bashrc")
    if (dot && dot != name) {
        *dot = '\0';
    }
}