#ifndef RESOURCES_H_
#define RESOURCES_H_

#include "hashmap.h"
#include "math.h"

#include <stdint.h>

typedef struct ResourceManager ResourceManager;

typedef struct ResourceDef
{
    void *(*load_func)(const uint8_t*, const uint32_t, Arena *arena, const ResourceManager*);
    void (*unload_func)(void*);
} ResourceDef;

#define RESOURCE_DEF(LOAD_FUNC, UNLOAD_FUNC) (ResourceDef){ .load_func = LOAD_FUNC, .unload_func = UNLOAD_FUNC }

DECLARE_HASHMAP(ResourceDef)

typedef struct ResourceDefPack ResourceDefPack;
typedef struct ResourceDefPack
{
    Arena *arena;
    Hashmap_ResourceDef map;
    ResourceDefPack *previous;
} ResourceDefPack;

void resource_def_pack_add(ResourceDefPack *pack, const Guid type_id, const ResourceDef definition);
const ResourceDef *resource_def_pack_find(ResourceDefPack *pack, const Guid type_id);

typedef struct Resource
{
    Guid id;
    Guid type_id;
} Resource;
typedef Resource* ResourcePtr; 

DECLARE_HASHMAP(ResourcePtr)

typedef struct ResourcePack ResourcePack;
typedef struct ResourcePack
{
    Guid id;
    Arena *arena;
    Hashmap_ResourcePtr map;
    ResourcePack *previous;
} ResourcePack;

typedef struct ResourceManager
{
    ResourceDefPack *def_head;
    ResourceDefPack *def_tail;

    ResourcePack *pack_head;
    ResourcePack *pack_tail;   
} ResourceManager;

void resource_manager_init(ResourceManager *resource_manager, Arena *arena);
void resource_manager_deinit(ResourceManager *resource_manager);

ResourceDefPack *resource_manager_add_def_pack(ResourceManager *resource_manager, const uint32_t capacity, Arena *arena);

void resource_manager_load_pack(ResourceManager *resource_manager, const char *filepath, const Guid pack_id, Arena *arena);
void resource_manager_unload_pack(ResourceManager *resource_manager, const Guid pack_id);
void *resource_manager_find(const ResourceManager *resource_manager, const Guid resource_id);

typedef enum TextureFilterMethod {
    TEX_FILTER_NEAREST =   0,
    TEX_FILTER_LINEAR =    1
} TextureFilterMethod;

typedef enum TextureWrapMethod {
    TEX_WRAP_REPEAT =                    0,
    TEX_WRAP_CLAMP_TO_EDGE =             1,
    TEX_WRAP_CLAMP_TO_BORDER =           2,
    TEX_WRAP_MIRRORED_REPEAT =           3,
    TEX_WRAP_MIRRORED_CLAMP_TO_EDGE =    4
} TextureWrapMethod;

typedef struct Texture {
    Resource resource;
    Vec2i size;
    uint8_t channels_count;
    TextureFilterMethod filter_method;
    TextureWrapMethod wrap_method;
    bool generate_mipmaps;
    Vec2i sprite_size;
    uint32_t gl_id;
} Texture;

DEFINE_GUID_GETTER(texture_get_type_id, texture)
void* texture_load(const uint8_t *data, const uint32_t size, Arena *arena, const ResourceManager *resource_manager);
void texture_unload(void *resource);
void texture_bind(const Texture *texture, const int slot_id);
Vec2f texture_get_sprite_size_normalized(const Texture *texture);
Vec4f texture_get_sprite_rect(const Texture *texture, const uint32_t spriteIndex);
Vec4f texture_get_sprite_rect_2d(const Texture *texture, const Vec2i spriteCoords);

typedef enum MeshBufferType 
{
    MESH_BUFFER_TYPE_SINGLE =    1,
    MESH_BUFFER_TYPE_VEC2 =      2,
    MESH_BUFFER_TYPE_VEC3 =      3
} MeshBufferType;

typedef struct MeshBuffer 
{
    MeshBufferType type;
    uint32_t count;
    float* data;
} MeshBuffer;

typedef struct Mesh 
{
    Resource resource;
    uint32_t vao;
    uint32_t vbo;
    uint32_t ebo;
    uint32_t indices_count;
} Mesh;

DEFINE_GUID_GETTER(mesh_get_type_id, mesh)
void* mesh_load(const uint8_t *data, const uint32_t size, Arena *arena, const ResourceManager *resource_manager);
void mesh_unload(void *resource);
void mesh_draw(const Mesh *mesh);

typedef struct Shader
{
    Resource resource;
    uint32_t program_id;
} Shader;

DEFINE_GUID_GETTER(shader_get_type_id, shader)
void* shader_load(const uint8_t *data, const uint32_t size, Arena *arena, const ResourceManager *resource_manager);
void shader_unload(void *resource);

void shader_bind(const Shader *shader);

typedef struct FontCharacter {
    uint32_t advance;
} FontCharacter;

typedef struct Font {
    Texture texture;
    uint32_t ascent;
    uint32_t descent;
    uint32_t height;
    uint32_t lineSkip;
    uint32_t size;
    uint32_t charactersCount;
    FontCharacter* characters;
} Font;

DEFINE_GUID_GETTER(font_get_type_id, font)
void* font_load(const uint8_t *data, const uint32_t size, Arena *arena, const ResourceManager *resource_manager);
void font_unload(void *resource);

uint32_t font_get_char_advance(const Font *font, const uint32_t character);

DEFINE_GUID_GETTER(animation_get_type_id, animation)
void* animation_load(const uint8_t *data, const uint32_t size, Arena *arena, const ResourceManager *resource_manager);
void animaton_unload(void *resource);

#endif