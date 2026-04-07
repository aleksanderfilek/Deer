#include "shader_packer.h"
#include "utils.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <assert.h>

#include "engine/guid.h"
#include "engine/byte_ops.h"

static char* loadFile(const char* filepath) {
    FILE* file = 0;
    file = fopen(filepath, "rb");
    assert(file != 0);

    fseek(file, 0, SEEK_END);
    const long fileSize = ftell(file);
    fseek(file, 0, SEEK_SET);

    char* buffer = malloc(fileSize + 1);
    buffer[fileSize] = '\0';

    fread(buffer, fileSize, 1, file);
    fclose(file);

    return buffer;
}

typedef struct Shader {
    char* vertexShader;
    uint32_t vertexShaderSize;
    char* fragmentShader;
    uint32_t fragmentShaderSize;
} Shader_t;

static Shader_t parseFileContent(const char* fileContent) {
    const uint32_t contentSize = strlen(fileContent);

    static const char* vertextSection = "#vertex";
    const char* vertexSectionPos = strstr(fileContent, vertextSection);
    if(vertexSectionPos == NULL) {
        printf("There is no #vertex section\n");
        exit(-1);
    }
    
    const char* vertexShaderPos = vertexSectionPos + strlen(vertextSection) + 1;
    if(vertexShaderPos >= fileContent + contentSize) {
        printf("#vertex section is at the end of file\n");
        exit(-1);
    }

    static const char* fragmentSection = "#fragment";
    const char* fragmentSectionPos = strstr(fileContent, fragmentSection);
    if(fragmentSectionPos == NULL) {
        printf("There is no #fragment section\n");
        exit(-1);
    }

    const char* fragmentShaderPos = fragmentSectionPos + strlen(fragmentSection) + 1;
    if(fragmentShaderPos >= fileContent + contentSize) {
        printf("#fragment section is at the end of file\n");
        exit(-1);
    }

    const uint32_t vertexShaderSize = fragmentSectionPos - vertexShaderPos;
    char* vertexShader = malloc(vertexShaderSize + 1);
    vertexShader[vertexShaderSize] = '\0';
    strncpy(vertexShader, vertexShaderPos, vertexShaderSize);

    const uint32_t fragmentShaderSize = fileContent + contentSize - fragmentShaderPos;
    char* fragmentShader = malloc(fragmentShaderSize + 1);
    fragmentShader[fragmentShaderSize] = '\0';
    strncpy(fragmentShader, fragmentShaderPos, fragmentShaderSize);

    return (Shader_t){ 
        .vertexShader = vertexShader, 
        .vertexShaderSize = vertexShaderSize,
        .fragmentShader = fragmentShader,
        .fragmentShaderSize = fragmentShaderSize
    };
}

static void saveToFile(const char* filepath, const Shader_t* shader) 
{
    const size_t header_size = 3 * sizeof(uint32_t);

    size_t bufferSize = 0;
    bufferSize += sizeof(uint32_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += shader->vertexShaderSize;
    bufferSize += sizeof(uint32_t);
    bufferSize += shader->fragmentShaderSize;

    const size_t total_size = header_size + bufferSize;

    uint8_t* buffer = malloc(total_size);
    memset(buffer, 0, total_size);

    char filename[256];
    get_filename(filepath, filename, sizeof(filename));

    int index = 0;
    write_uint32(buffer, &index, guid_create("shader"));
    write_uint32(buffer, &index, guid_create(filename));
    write_uint32(buffer, &index, bufferSize);
    write_uint32(buffer, &index, shader->vertexShaderSize);
    write_ptr(buffer, &index, (uint8_t*)shader->vertexShader, shader->vertexShaderSize);
    write_uint32(buffer, &index, shader->fragmentShaderSize);
    write_ptr(buffer, &index, (uint8_t*)shader->fragmentShader, shader->fragmentShaderSize);

    char* outFilePath = change_file_ext(filepath, ".ted");

    FILE* file = NULL;
    file = fopen(outFilePath, "wb");
    if(file == NULL) {
        return;
    }
    fwrite(buffer, total_size, sizeof(uint8_t), file);
    fclose(file);

    free(buffer);

    free(outFilePath);
}

int pack_shader(const char *filepath)
{
    char* fileContent = loadFile(filepath);

    Shader_t shader = parseFileContent(fileContent);

    free(fileContent);

    saveToFile(filepath, &shader);

    free(shader.vertexShader);
    free(shader.fragmentShader);

    return 0;
}