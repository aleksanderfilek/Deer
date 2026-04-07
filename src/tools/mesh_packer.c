#include "mesh_packer.h"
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

typedef enum DataType {
    DATA_TYPE_NONE      = 0,
    DATA_TYPE_VERTEX    = 1,
    DATA_TYPE_NORMAL    = 2,
    DATA_TYPE_UV        = 3,
    DATA_TYPE_FACE      = 4
} DataType_t;

bool match(const char* str, const char* key) {
    for(size_t i = 0; i < strlen(key); ++i) {
        if(str[i] != key[i]) {
            return false;
        }
    }
    return true;
}

DataType_t determinDataType(const char* str) {
    if(match(str, "f ")) {
        return DATA_TYPE_FACE;
    }
    else if(match(str, "v ")) {
        return DATA_TYPE_VERTEX;
    }
    else if(match(str, "vt ")) {
        return DATA_TYPE_UV;
    }
    else if(match(str, "vn ")) {
        return DATA_TYPE_NORMAL;
    }
    return DATA_TYPE_NONE;
}

typedef struct Vec3f {
    float x, y, z;
} Vec3f_t;

typedef struct Vec2f {
    float x, y;
} Vec2f_t;

typedef struct Vec3i {
    int x, y, z;
} Vec3i_t;

typedef struct Face {
    Vec3i_t ids[3];
} Face_t;

typedef struct Mesh {
    Vec3f_t* positions;
    uint32_t positionsCount;
    Vec3f_t* normals;
    uint32_t normalsCount;
    Vec2f_t* uvs;
    uint32_t uvsCount;
    Face_t* faces;
    uint32_t facesCount;
} Mesh_t;

static void parsePositionData(const char* str, Mesh_t* mesh) {
    char type[8];
    float x, y, z;
    sscanf(str, "%s %f %f %f", type, &x, &y, &z);

    ++mesh->positionsCount;
    mesh->positions = realloc(mesh->positions, mesh->positionsCount * sizeof(Vec3f_t));
    mesh->positions[mesh->positionsCount - 1] = (Vec3f_t){ .x = x, .y = y, .z = z };
}

static void parseNormalData(const char* str, Mesh_t* mesh) {
    char type[8];
    float x, y, z;
    sscanf(str, "%s %f %f %f", type, &x, &y, &z);

    ++mesh->normalsCount;
    mesh->normals = realloc(mesh->normals, mesh->normalsCount * sizeof(Vec3f_t));
    mesh->normals[mesh->normalsCount - 1] = (Vec3f_t){ .x = x, .y = y, .z = z };
}

static void parseUVData(const char* str, Mesh_t* mesh) {
    char type[8];
    float x, y;
    sscanf(str, "%s %f %f", type, &x, &y);

    ++mesh->uvsCount;
    mesh->uvs = realloc(mesh->uvs, mesh->uvsCount * sizeof(Vec2f_t));
    mesh->uvs[mesh->uvsCount - 1] = (Vec2f_t){ .x = x, .y = y };
}

static void parseFaceData(const char* str, Mesh_t* mesh) {
    char type[8];
    Face_t face;
    sscanf(str, "%s %d/%d/%d %d/%d/%d %d/%d/%d", type, 
        &face.ids[0].x, &face.ids[0].y, &face.ids[0].z,
        &face.ids[1].x, &face.ids[1].y, &face.ids[1].z,
        &face.ids[2].x, &face.ids[2].y, &face.ids[2].z);

    ++mesh->facesCount;
    mesh->faces = realloc(mesh->faces, mesh->facesCount * sizeof(Face_t));
    mesh->faces[mesh->facesCount - 1] = face;
}

static Mesh_t parseFileContent(const char* fileContent) {
    Mesh_t mesh = {
        .positions = NULL,
        .positionsCount = 0,
        .normals = NULL,
        .normalsCount = 0,
        .uvs = NULL,
        .uvsCount = 0,
        .faces = NULL,
        .facesCount = 0 
    };

    char* content = strdup(fileContent);
    char* line = strtok(content, "\n");
    while(line != NULL) {
        
        switch (determinDataType(line))
        {
        case DATA_TYPE_VERTEX:
            parsePositionData(line, &mesh);
            break;
        case DATA_TYPE_NORMAL:
            parseNormalData(line, &mesh);
            break;
        case DATA_TYPE_UV:
            parseUVData(line, &mesh);
            break;
        case DATA_TYPE_FACE:
            parseFaceData(line, &mesh);
            break;
        default: 
            break;
        }

        line = strtok(NULL, "\n");
    }
    free(content);

    return mesh;
}

static void saveMeshToFile(const char* filepath, const Mesh_t* mesh) {
    const uint32_t indicesCount = mesh->facesCount * 3;

    Vec3f_t* positions = malloc(indicesCount * sizeof(Vec3f_t));
    Vec3f_t* normals = malloc(indicesCount * sizeof(Vec3f_t));
    Vec2f_t* uvs = malloc(indicesCount * sizeof(Vec2f_t));
    int* indices = malloc(indicesCount * sizeof(int));
    
    for(uint32_t i = 0 ; i < mesh->facesCount; ++i) {
        positions[3*i + 0] = mesh->positions[mesh->faces[i].ids[0].x - 1];
        positions[3*i + 1] = mesh->positions[mesh->faces[i].ids[1].x - 1];
        positions[3*i + 2] = mesh->positions[mesh->faces[i].ids[2].x - 1];

        uvs[3*i + 0] = mesh->uvs[mesh->faces[i].ids[0].y - 1];
        uvs[3*i + 1] = mesh->uvs[mesh->faces[i].ids[1].y - 1];
        uvs[3*i + 2] = mesh->uvs[mesh->faces[i].ids[2].y - 1];

        normals[3*i + 0] = mesh->normals[mesh->faces[i].ids[0].z - 1];
        normals[3*i + 1] = mesh->normals[mesh->faces[i].ids[1].z - 1];
        normals[3*i + 2] = mesh->normals[mesh->faces[i].ids[2].z - 1];

        indices[3*i + 0] = 3*i + 0;
        indices[3*i + 1] = 3*i + 1;
        indices[3*i + 2] = 3*i + 2;
    }

    const size_t header_size = 3 * sizeof(uint32_t);

    size_t bufferSize = 0;
    bufferSize += sizeof(uint32_t);
    bufferSize += indicesCount * sizeof(int);
    bufferSize += sizeof(uint32_t);
    bufferSize += sizeof(uint8_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += indicesCount * sizeof(Vec3f_t);
    bufferSize += sizeof(uint8_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += indicesCount * sizeof(Vec3f_t);
    bufferSize += sizeof(uint8_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += indicesCount * sizeof(Vec2f_t);

    const size_t total_size = header_size + bufferSize;

    uint8_t* buffer = malloc(total_size);
    int index = 0;

    char filename[256];
    get_filename(filepath, filename, sizeof(filename));

    write_uint32(buffer, &index, guid_create("mesh"));
    write_uint32(buffer, &index, guid_create(filename));
    write_uint32(buffer, &index, bufferSize);
    write_uint32(buffer, &index, indicesCount);
    write_ptr(buffer, &index, (uint8_t*)indices, indicesCount * sizeof(int));

    write_uint32(buffer, &index, 3);

    write_uint8(buffer, &index, 3);
    write_uint32(buffer, &index, indicesCount * 3);
    write_ptr(buffer, &index, (uint8_t*)positions, indicesCount * sizeof(Vec3f_t));

    write_uint8(buffer, &index, 3);
    write_uint32(buffer, &index, indicesCount * 3);
    write_ptr(buffer, &index, (uint8_t*)normals, indicesCount * sizeof(Vec3f_t));

    write_uint8(buffer, &index, 2);
    write_uint32(buffer, &index, indicesCount * 2);
    write_ptr(buffer, &index, (uint8_t*)uvs, indicesCount * sizeof(Vec2f_t));

    char* configFilePath = change_file_ext(filepath, ".ted");

    FILE* file = NULL;
    file = fopen(configFilePath, "wb");
    if(file == NULL) {
        return;
    }
    fwrite(buffer, total_size, sizeof(uint8_t), file);
    fclose(file);

    free(buffer);

    free(positions);
    free(normals);
    free(uvs);
    free(indices);
}

int pack_mesh(const char *filepath)
{
    char* fileContent = loadFile(filepath);

    const Mesh_t mesh = parseFileContent(fileContent);
    free(fileContent);

    saveMeshToFile(filepath, &mesh);

    return 0;
}
