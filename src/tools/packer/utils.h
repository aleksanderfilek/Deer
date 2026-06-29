#ifndef UTILS_H_
#define UTILS_H_

#include <stdbool.h>
#include <stddef.h>

bool convert_string_to_bool(const char* string);
char* change_file_ext(const char* filepath, const char* extension);
void get_filename(const char *path, char *name, size_t size);
#endif