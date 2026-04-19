#include "animation_packer.h"
#include "utils.h"

#include "engine/guid.h"
#include "engine/byte_ops.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static char *loadFileContent(const char *filepath);

typedef struct Animation
{
    Guid textureId;
    float frameTime;
    uint32_t spriteIdsCount;
    uint32_t *spriteIds;
} Animation;

static Animation loadAnimation(const char *content);
static void saveAnimation(const Animation *animation, const char *filePath);

char *loadFileContent(const char *filepath)
{
    FILE *file = NULL;
    file = fopen(filepath, "r");
    if(file == NULL)
    {
        return NULL;
    }

    fseek(file, 0L, SEEK_END);
    const long fileSize = ftell(file);
    fseek(file, 0L, SEEK_SET);

    char* content = (char*)malloc((fileSize + 1) * sizeof(char));
    fread(content, sizeof(char), fileSize, file);
    content[fileSize] = '\0';

    fclose(file);

    return content;
}

int startsWith(const char *str, const char *pre);
uint32_t *parseSpriteIdArray(const char *start, const char *end, uint32_t *outCount);

Animation loadAnimation(const char *content)
{
    Animation animation;

    const uint32_t len = strlen(content);
    char line[2048] = {0}; 
    const char* curLine = content;
    while(curLine != NULL)
    {
        const char* nextLine = strchr(curLine, '\n');
        const unsigned long curLineLen = nextLine != NULL ? (nextLine - curLine) : (len - (curLine - content));
        memcpy(line, curLine, curLineLen);
        line[curLineLen] = '\0';
        
        if(startsWith(line, "Texture"))
        {
            char textureName[256];
            sscanf(line, "Texture = %s\n", textureName);
            //printf("Texture = %s\n", textureName);
            animation.textureId = guid_create(textureName);
        }
        else if(startsWith(line, "FrameTime"))
        {
            float frameTime = 0.f;
            sscanf(line, "FrameTime = %f\n", &frameTime);
            //printf("FrameTiem = %f\n", frameTime);
            animation.frameTime = frameTime;
        }
        else if(startsWith(line, "SpriteIds"))
        {
            const char *arrayStart = strchr(line, '[') + 1;
            const char *arrayeEnd = strchr(line, ']');

            animation.spriteIds = parseSpriteIdArray(arrayStart, arrayeEnd, &animation.spriteIdsCount);
        }
        
        curLine = nextLine ? (nextLine+1) : NULL;
    }

    return animation;
}

void saveAnimation(const Animation *animation, const char *filePath)
{
    const size_t header_size = 3 * sizeof(uint32_t);

    size_t bufferSize = 0;
    bufferSize += sizeof(uint32_t);
    bufferSize += sizeof(float);
    bufferSize += sizeof(uint32_t);
    bufferSize += animation->spriteIdsCount * sizeof(uint32_t);

    const size_t total_size = header_size + bufferSize;

    uint8_t* buffer = malloc(total_size);
    memset(buffer, 0, total_size);
    
    int index = 0;
    char filename[256];
    get_filename(filePath, filename, sizeof(filename));

    write_uint32(buffer, &index, guid_create("animation"));
    write_uint32(buffer, &index, guid_create(filename));
    write_uint32(buffer, &index, bufferSize);

    write_uint32(buffer, &index, animation->textureId);
    write_float(buffer, &index, animation->frameTime);
    write_uint32(buffer, &index, animation->spriteIdsCount);
    write_ptr(buffer, &index, (uint8_t*)animation->spriteIds, animation->spriteIdsCount * sizeof(uint32_t));

    FILE* file = NULL;
    file = fopen(filePath, "wb");
    if(file == NULL) {
        return;
    }
    fwrite(buffer, sizeof(uint8_t), total_size, file);
    fclose(file);

    free(buffer);
}

int startsWith(const char *str, const char *pre)
{
    const size_t lenstr = strlen(str);
    const size_t lenpre = strlen(pre);
    return lenstr < lenpre ? 0 : memcmp(pre, str, lenpre) == 0;
}

uint32_t* parseSpriteIdArray(const char *start, const char *end, uint32_t *outCount)
{
    typedef struct IdListElement
    {
        uint32_t value;
        struct IdListElement *next;
    } IdListElement;

    IdListElement id = {0};
    IdListElement *currentId = &id;

    const char* current = start;
    while(current < end)
    {
        int value = 0;
        if(sscanf(current, "%d", &value) == 1)
        {
            currentId->value = value;
            currentId->next = malloc(sizeof(IdListElement));
            currentId = currentId->next;
            currentId->next = NULL;

            while(*(current + 1) != ',' && current + 1 != end)
            {
                current++;
            }
        }

        current++;
    }

    uint32_t count = 0;
    currentId = &id;
    while(currentId->next != NULL)
    {
        count++;
        currentId = currentId->next;
    }

    // printf("SpriteIdsCount = %d\n", count);
    // printf("SpriteIds = [");

    uint32_t *spriteIds = NULL;
    if(count > 0)
    {
        spriteIds = malloc(count * sizeof(uint32_t));
        uint32_t i = 0;
        currentId = &id;
        while(currentId->next != NULL)
        {
            spriteIds[i++] = currentId->value;
            // printf("%d", currentId->value);
            currentId = currentId->next;
            // if(currentId->next != NULL)
            // {
            //     printf(",");
            // }
        }
    }
    // printf("]\n");

    currentId = id.next;
    while(currentId->next != NULL)
    {
        IdListElement* next = currentId->next;
        free(currentId);
        currentId = next;
    }

    *outCount = count;
    return spriteIds;
}

int pack_animation(const char *filepath)
{
    char* fileContent = loadFileContent(filepath);
    if(fileContent == NULL)
    {
        printf("[Error] Couldn't load file content, %s\n", filepath);
        return -1;
    }

    const Animation animation = loadAnimation(fileContent);
    char* outputFilePath = change_file_ext(filepath, ".ted");
    saveAnimation(&animation, outputFilePath);

    free(outputFilePath);
    if(animation.spriteIdsCount > 0)
    {
        free(animation.spriteIds);
    }
    free(fileContent);

    return 0;
}
