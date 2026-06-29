#include "group_packer.h"

#include "utils.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "engine/byte_ops.h"

#define RESOURCE_FILEPATH_SIZE 4096
#define RESOURCE_FILES_MAX_COUNT 100

typedef struct Group
{
    uint32_t count;
    char resource_paths[RESOURCE_FILEPATH_SIZE][RESOURCE_FILES_MAX_COUNT];
} Group;

static bool load_raw_group(const char *filepath, Group *group)
{
    memset(group, 0, sizeof(Group));

    FILE *file = NULL;
    file = fopen(filepath, "r");
    if(file == NULL)
    {
        return false;
    }

    char line[RESOURCE_FILEPATH_SIZE] =  {'\0'};
    while(fgets(line, RESOURCE_FILEPATH_SIZE, file))
    {
        if(group->count >= RESOURCE_FILES_MAX_COUNT)
        {
            printf("Group Packer: Exceeded number of resources in pack\n");
            break;
        }

        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        strncpy(group->resource_paths[group->count], line, strlen(line));
        group->count++;
    }

    fclose(file);

    return true;
}

static void save_group(const char* filepath, const Group *group)
{
    size_t bufferSize = 0;
    bufferSize += sizeof(uint32_t);
    for(uint32_t i = 0; i < group->count; ++i)
    {
        bufferSize += sizeof(uint32_t);
        bufferSize += strlen(group->resource_paths[i]);
    }

    uint8_t* buffer = malloc(bufferSize);
    memset(buffer, 0, bufferSize);

    int index = 0;
    write_uint32(buffer, &index, group->count);
    for(uint32_t i = 0; i < group->count; ++i)
    {
        const uint32_t size = strlen(group->resource_paths[i]);
        write_uint32(buffer, &index, size);
        write_ptr(buffer, &index, (const uint8_t*)group->resource_paths[i], size);
    }

    char* configFilePath = change_file_ext(filepath, ".ted");

    FILE* file = NULL;
    file = fopen(configFilePath, "wb");
    if(file == NULL) {
        return;
    }
    fwrite(buffer, bufferSize, sizeof(uint8_t), file);
    fclose(file);
}

int pack_group(const char *filepath)
{
    Group group;
    if(!load_raw_group(filepath, &group))
    {
        return -1;
    }

    save_group(filepath, &group);

    return 0;
}
