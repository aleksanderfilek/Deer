#include "resources.h"
#include "animation.h"
#include "byte_ops.h"
#include "qoi.h"

#include "glex/glew.h"
#include "glex/gldebug.h"

#include <assert.h>
#include <stdio.h>

static void resource_def_pack_init(ResourceDefPack *pack, const uint32_t capacity, Arena *arena)
{
    pack->arena = arena;
    pack->map = hashmap_create_ResourceDef(capacity, arena);
}

void resource_def_pack_add(ResourceDefPack *pack, const Guid type_id, const ResourceDef definition)
{
    assert(pack != 0);
    assert(type_id != GUID_NONE);

    hashmap_add_ResourceDef(&pack->map, type_id, definition);
}

const ResourceDef *resource_def_pack_find(ResourceDefPack *pack, const Guid type_id)
{
    assert(pack != 0);
    assert(type_id != GUID_NONE);

    const ResourceDef *definition = hashmap_find_ResourceDef(&pack->map, type_id);
    if(definition == 0 && pack->previous != 0)
    {
        definition = resource_def_pack_find(pack->previous, type_id);
    }
    return definition;
}

void resource_pack_add(ResourcePack *pack, Resource *resource)
{
    assert(pack != 0);
    assert(resource != 0);

    hashmap_add_ResourcePtr(&pack->map, resource->id, resource);
}

static Resource *resource_pack_find(ResourcePack *pack, const Guid id)
{
    if(pack == 0)
    {
        return 0;
    }

    ResourcePtr *resource = hashmap_find_ResourcePtr(&pack->map, id);
    if(resource != 0)
    {
        return *resource;
    }

    return resource_pack_find(pack->previous, id);
}

void resource_manager_init(ResourceManager *resource_manager, Arena *arena)
{
    assert(resource_manager != 0);

    ResourceDefPack *def_pack = resource_manager_add_def_pack(resource_manager, 5, arena);
    resource_def_pack_add(def_pack, texture_get_type_id(),  RESOURCE_DEF(texture_load, texture_unload));
    resource_def_pack_add(def_pack, mesh_get_type_id(),  RESOURCE_DEF(mesh_load, mesh_unload));
    resource_def_pack_add(def_pack, shader_get_type_id(),  RESOURCE_DEF(shader_load, shader_unload));
    resource_def_pack_add(def_pack, font_get_type_id(),  RESOURCE_DEF(font_load, font_unload));
    resource_def_pack_add(def_pack, animation_get_type_id(),  RESOURCE_DEF(animation_load, animaton_unload));
}

void resource_manager_deinit(ResourceManager *resource_manager)
{
    assert(resource_manager != 0);
}

ResourceDefPack *resource_manager_add_def_pack(ResourceManager *resource_manager, const uint32_t capacity, Arena *arena)
{
    assert(resource_manager != 0);
    assert(capacity > 0);

    ResourceDefPack *pack = arena_push(arena, sizeof(ResourceDefPack));
    resource_def_pack_init(pack, capacity, arena);
    pack->previous = resource_manager->def_tail;

    if(resource_manager->def_head == 0)
    {
        resource_manager->def_head = pack;
    }

    resource_manager->def_tail = pack;

    return pack;
}

static ResourcePack *resource_manager_add_pack(ResourceManager *resource_manager, const Guid pack_id, const uint32_t capacity, Arena *arena)
{
    assert(resource_manager != 0);
    assert(capacity > 0);

    ResourcePack *pack = arena_push(arena, sizeof(ResourcePack));
    pack->id = pack_id;
    pack->arena = arena;
    pack->map = hashmap_create_ResourcePtr(capacity, arena);
    pack->previous = resource_manager->pack_tail;

    if(resource_manager->pack_head == 0)
    {
        resource_manager->pack_head = pack;
    }

    resource_manager->pack_tail = pack;

    return pack;
}

static ResourcePack *resource_manager_find_pack(ResourceManager *resource_manager, const Guid pack_id)
{
    ResourcePack *pack = resource_manager->pack_tail;
    while(pack != 0)
    {
        if(pack->id == pack_id)
        {
            return pack;
        }

        pack = pack->previous;
    }

    return 0;
}

static Resource *resource_manager_load(ResourceManager *resource_manager, const char *filepath, Arena *arena)
{
    FILE *file = fopen(filepath, "rb");
    assert(file != NULL);

    fseek(file, 0, SEEK_END);
    const long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    uint8_t *file_content = arena_push_back(arena, file_size + 1);
    fread(file_content, file_size, 1, file);

    fclose(file);

    int property_index = 0;
    const Guid resource_type_id = read_uint32(file_content, &property_index);
    const Guid resource_id = read_uint32(file_content, &property_index);
    const uint32_t resource_data_size = read_uint32(file_content, &property_index);;
    uint8_t *resource_data = arena_push_back(arena, resource_data_size);
    read_ptr(file_content, &property_index, resource_data, resource_data_size);

    const ResourceDef *resource_def = resource_def_pack_find(resource_manager->def_tail, resource_type_id);
    if(resource_def == 0)
    {
        return 0;
    }

    Resource *resource = resource_def->load_func(resource_data, resource_data_size, arena, resource_manager);
    resource->id = resource_id;
    resource->type_id = resource_type_id;

    arena_pop_back(arena, resource_data);
    arena_pop_back(arena, file_content);

    return resource;
}

void resource_manager_load_pack(ResourceManager *resource_manager, const char *filepath, const Guid pack_id, Arena *arena)
{
    assert(resource_manager != 0);
    assert(filepath != 0);

    FILE *file = fopen(filepath, "rb");
    assert(file != NULL);

    fseek(file, 0, SEEK_END);
    const long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    uint8_t *file_content = arena_push_back(arena, file_size + 1);
    file_content[file_size] = '\0';
    fread(file_content, file_size, 1, file);

    fclose(file);

    int property_index = 0;
    const uint32_t resources_count = read_uint32(file_content, &property_index);
    ResourcePack *pack = resource_manager_add_pack(resource_manager, pack_id, resources_count, arena);
    for(uint32_t i = 0; i < resources_count; ++i)
    { 
        const uint32_t resource_filepath_size = read_uint32(file_content, &property_index);
        char *resource_filepath = arena_push_back(arena, resource_filepath_size + 1);
        resource_filepath[resource_filepath_size] = '\0';
        read_ptr(file_content, &property_index, (uint8_t*)resource_filepath, resource_filepath_size);

        Resource *resource = resource_manager_load(resource_manager, resource_filepath, arena);
        assert(resource != 0);
        resource_pack_add(pack, resource);

        arena_pop_back(arena, resource_filepath);
    }

    arena_pop_back(arena, file_content);
}

static void resource_manager_remove_pack(ResourceManager *resource_manager, ResourcePack *pack)
{
    assert(resource_manager->pack_tail == pack);

    resource_manager->pack_tail = pack->previous;
    if(resource_manager->pack_head == pack)
    {
        resource_manager->pack_head = 0;
    }

    for(uint32_t i = 0; i < pack->map.size; ++i)
    {
        const Guid type_id = pack->map.elements[i].value->type_id;
        const ResourceDef *resource_def = resource_def_pack_find(resource_manager->def_tail, type_id);
        if(resource_def == 0)
        {
            continue;
        }

        resource_def->unload_func(pack->map.elements[i].value);
    }

    arena_pop(pack->arena, pack);
}

void resource_manager_unload_pack(ResourceManager *resource_manager, const Guid pack_id)
{
    assert(resource_manager != 0);

    ResourcePack *pack = resource_manager_find_pack(resource_manager, pack_id);
    if(pack == 0)
    {
        return;
    }

    // unload all newer pack till choosen one
    ResourcePack *curr_pack = resource_manager->pack_tail;
    while(curr_pack != 0 && curr_pack >= pack)
    {
        resource_manager_remove_pack(resource_manager, curr_pack);
        curr_pack = curr_pack->previous;
    }
}

void *resource_manager_find(const ResourceManager *resource_manager, const Guid resource_id)
{
    assert(resource_manager != 0);
    assert(resource_id != GUID_NONE);

    if(resource_manager->pack_tail == 0)
    {
        return 0;
    }

    return resource_pack_find(resource_manager->pack_tail, resource_id);
}

static int convert_filter_to_gl(const TextureFilterMethod method)
{
    switch (method)
    {
    case TEX_FILTER_NEAREST:
        return GL_NEAREST;
    case TEX_FILTER_LINEAR:
        return GL_LINEAR;
    default:
        assert(0);
        return 0;
    }
}

static int convert_wrap_to_gl(const TextureWrapMethod method)
{
    switch (method)
    {
    case TEX_WRAP_REPEAT:
        return GL_REPEAT;
    case TEX_WRAP_CLAMP_TO_EDGE:
        return GL_CLAMP_TO_EDGE;
    case TEX_WRAP_CLAMP_TO_BORDER:
        return GL_CLAMP_TO_BORDER;
    case TEX_WRAP_MIRRORED_REPEAT:
        return GL_MIRRORED_REPEAT;
    case TEX_WRAP_MIRRORED_CLAMP_TO_EDGE:
        return GL_MIRROR_CLAMP_TO_EDGE;
    default:
        assert(0);
        return 0;
    }
}

static int convertC_color_channel_to_gl(const uint8_t channelsCount)
{
    switch (channelsCount)
    {
    case 1:
        return GL_RED;
    case 3:
        return GL_RGB;
    case 4:
        return GL_RGBA;
    default:
        assert(0);
        return 0;
    }
}

void *texture_load(const uint8_t *data, const uint32_t size, Arena *arena, const ResourceManager *resource_manager)
{
    assert(data != 0);
    assert(size > 0);

    Texture* texture = arena_push(arena, sizeof(Texture));
    
    int index = 0;

    texture->size.x = read_int(data, &index);
    texture->size.y = read_int(data, &index);
    texture->channels_count = read_uint8(data, &index);
    texture->filter_method = read_uint8(data, &index);
    texture->wrap_method = read_uint8(data, &index);
    texture->generate_mipmaps = read_uint8(data, &index);
    const uint32_t image_size = read_uint32(data, &index);
    uint8_t* encoded_image = arena_push_back(arena, image_size);
    read_ptr(data, &index, encoded_image, image_size);
    texture->sprite_size.x = read_uint32(data, &index);
    texture->sprite_size.y = read_uint32(data, &index);

    uint8_t* decoded_image = arena_push_back(arena, qoi_get_decoded_image_size(texture->size.x, texture->size.y, texture->channels_count));
    qoi_decode_image(encoded_image, image_size, texture->size.x, texture->size.y, texture->channels_count, decoded_image);
    
    glGenTextures(1, &texture->gl_id);
    glBindTexture(GL_TEXTURE_2D, texture->gl_id);
    
    const int gl_filter = convert_filter_to_gl(texture->filter_method);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, gl_filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, gl_filter);
    glCheckError();
    
    const int gl_wrap = convert_wrap_to_gl(texture->wrap_method);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, gl_wrap);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, gl_wrap);
    glCheckError();
    
    const int glChannel = convertC_color_channel_to_gl(texture->channels_count);
    glTexImage2D(GL_TEXTURE_2D, 0, glChannel, texture->size.x,
        texture->size.y, 0, glChannel, GL_UNSIGNED_BYTE, decoded_image);
    
    if (texture->generate_mipmaps)
    {
        glGenerateMipmap(GL_TEXTURE_2D);
        glCheckError();
    }
    
    glBindTexture(GL_TEXTURE_2D, 0);
    glCheckError();

    arena_pop_back(arena, decoded_image);
    arena_pop_back(arena, encoded_image);

    return texture;
}

void texture_unload(void *resource)
{
    glDeleteTextures(1, &((Texture*)resource)->gl_id);
}

void texture_bind(const Texture *texture, const int slot_id)
{
    glActiveTexture(GL_TEXTURE0 + slot_id);
    glCheckError();
    glBindTexture(GL_TEXTURE_2D, texture->gl_id);
    glCheckError();
}

Vec2f texture_get_sprite_size_normalized(const Texture *texture)
{
    assert(texture != 0);

    return Vec2f(
        (float)texture->sprite_size.x / (float)texture->size.x,
        (float)texture->sprite_size.y / (float)texture->size.y
    );
}

Vec4f texture_get_sprite_rect(const Texture *texture, const uint32_t spriteIndex) 
{
    assert(texture != 0);

    const uint32_t maxColumns = texture->size.x / texture->sprite_size.x;

    const uint32_t col = spriteIndex % maxColumns;
    const uint32_t row = spriteIndex / maxColumns;

    return texture_get_sprite_rect_2d(texture, Vec2i(col, row));
}

Vec4f texture_get_sprite_rect_2d(const Texture *texture, const Vec2i spriteCoords)
{
    assert(texture != 0);

    const float minx = (float)(spriteCoords.x * texture->sprite_size.x) / (float)texture->size.x;
    const float miny = (float)(spriteCoords.y * texture->sprite_size.y) / (float)texture->size.y;
    const Vec2f size = texture_get_sprite_size_normalized(texture);

    return (Vec4f) {
        .x = minx,
        .y = miny,
        .z = size.x,
        .w = size.y
    };
}

static void mesh_create(Mesh *mesh, const int *indices, const uint32_t indices_count, const MeshBuffer *buffers, const uint32_t buffers_count)
{
    int buffer_size = 0;
    for (uint32_t i = 0; i < buffers_count; ++i)
    {
        buffer_size += buffers[i].count;
    }

    uint32_t vao;
    uint32_t vbo;
    uint32_t ebo;
    glGenVertexArrays(1, &vao);
    glCheckError();
    glGenBuffers(1, &vbo);
    glCheckError();
    glGenBuffers(1, &ebo);
    glCheckError();
    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, buffer_size * sizeof(float), NULL, GL_STATIC_DRAW);
    glCheckError();
    size_t buffer_offset = 0;

    for (uint32_t i = 0; i < buffers_count; ++i)
    {
        const uint32_t size = buffers[i].count * sizeof(float);
        assert(size > 0);

        glBufferSubData(GL_ARRAY_BUFFER, buffer_offset, size, buffers[i].data);
        glCheckError();
        buffer_offset += size;
    }

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices_count * sizeof(int), indices, GL_STATIC_DRAW);
    glCheckError();

    size_t vertex_attribute_offset = 0;
    for (uint32_t i = 0; i < buffers_count; ++i)
    {
        glEnableVertexAttribArray(i);
        glVertexAttribPointer(i, (uint32_t)buffers[i].type, GL_FLOAT, GL_FALSE, (uint32_t)buffers[i].type * sizeof(float), (void*)(vertex_attribute_offset));
        glCheckError();
        vertex_attribute_offset += buffers[i].count * sizeof(float);
    }
    glBindVertexArray(0);

    mesh->vao = vao;
    mesh->vbo = vbo;
    mesh->ebo = ebo;
    mesh->indices_count = indices_count;
}

void *mesh_load(const uint8_t *data, const uint32_t size, Arena *arena, const ResourceManager *resource_manager)
{
    assert(data != 0);
    assert(size > 0);
    
    Mesh *mesh = arena_push(arena, sizeof(Mesh));

    int index = 0;
    
    const uint32_t indices_count = read_uint32(data, &index);
    int* indices = arena_push(arena, indices_count * sizeof(int));
    read_ptr(data, &index, (uint8_t*)indices, indices_count * sizeof(int));

    const uint32_t buffers_count = read_uint32(data, &index);
    MeshBuffer* buffers = arena_push(arena, buffers_count * sizeof(MeshBuffer));
    for(uint32_t i = 0; i < buffers_count; ++i)
    {
        const MeshBufferType type = read_uint8(data, &index);
        const uint32_t count = read_uint32(data, &index);
        float* buffer = arena_push(arena, count * sizeof(float));
        read_ptr(data, &index, (uint8_t*)buffer, count * sizeof(float));

        buffers[i] = (MeshBuffer) {
            .type = type,
            .count = count,
            .data = buffer
        };
    }

    mesh_create(mesh, indices, indices_count, buffers, buffers_count);

    arena_pop(arena, indices);

    return mesh;
}

void mesh_unload(void *resource)
{    
    Mesh* mesh = (Mesh*)resource;
    glDeleteBuffers(1, &mesh->vao);
    glDeleteBuffers(1, &mesh->vbo);
    glDeleteBuffers(1, &mesh->ebo);
}

void mesh_draw(const Mesh *mesh)
{
    glBindVertexArray(mesh->vao);
    glCheckError();
    glDrawElements(GL_TRIANGLES, mesh->indices_count, GL_UNSIGNED_INT, 0);
    glCheckError();
    glBindVertexArray(0);
    glCheckError();
}

void *shader_load(const uint8_t *data, const uint32_t size, Arena *arena, const ResourceManager *resource_manager)
{
    int index = 0;

    Shader* shader = arena_push(arena, sizeof(Shader));

    const uint32_t program_id = glCreateProgram();

    static const uint32_t shaderType[] = { GL_VERTEX_SHADER, GL_FRAGMENT_SHADER };
    uint32_t shadersIds[2];

    for(uint32_t i = 0; i < 2; ++i)
    {
        const uint32_t shader_size = read_uint32(data, &index);
        char* shader_content = arena_push_back(arena, shader_size + 1);
        shader_content[shader_size] = '\0';
        read_ptr(data, &index, (uint8_t*)shader_content, shader_size);

        const uint32_t shader_id = shadersIds[i] = glCreateShader(shaderType[i]);
        glShaderSource(shader_id, 1, (const char**)&shader_content, NULL);
        glCompileShader(shader_id);
        glShaderCheckError(shader_id, GL_COMPILE_STATUS);
    
        glAttachShader(program_id, shader_id);
        glProgramCheckError(program_id, GL_ATTACHED_SHADERS);

        arena_pop_back(arena, shader_content);
    }

    glLinkProgram(program_id);
    int success;
    glGetProgramiv(program_id, GL_LINK_STATUS, &success);
    glProgramCheckError(program_id, GL_LINK_STATUS);
    if (success == GL_FALSE)
    {
        return NULL;
    }

    glValidateProgram(program_id);
    glGetProgramiv(program_id, GL_VALIDATE_STATUS, &success);
    if (success == GL_FALSE)
    {
        return NULL;
    }

    for (uint32_t i = 0; i < 2; ++i)
    {
        glDeleteShader(shadersIds[i]);
        glShaderCheckError(shadersIds[i], GL_DELETE_STATUS);
    }

    shader->program_id = program_id;

    return shader;
}

void shader_unload(void *resource)
{
    glDeleteProgram(((Shader*)resource)->program_id);
}

void shader_bind(const Shader *shader)
{
    glUseProgram(shader->program_id);
    glCheckError();
}

void *font_load(const uint8_t *data, const uint32_t size, Arena *arena, const ResourceManager *resource_manager)
{
        assert(data != 0);
    assert(size > 0);

    Font* font = arena_push(arena, sizeof(Font));
    
    int index = 0;

    font->ascent = read_uint32(data, &index);
    font->descent = read_uint32(data, &index);
    font->height = read_uint32(data, &index);
    font->lineSkip = read_uint32(data, &index);
    font->size = read_uint32(data, &index);
    font->charactersCount = read_uint32(data, &index);
    font->characters = arena_push(arena, sizeof(FontCharacter) * font->charactersCount);
    read_ptr(data, &index, (uint8_t*)font->characters,  font->charactersCount * sizeof(FontCharacter));

    Texture *texture = texture_load(data + index, size - index, arena, resource_manager); 
    font->texture = *texture;
    arena_pop(arena, texture);

    return font;
}

void font_unload(void *resource)
{
    texture_unload(&((Font*)resource)->texture);
}

uint32_t font_get_char_advance(const Font *font, const uint32_t character)
{
    return font->characters[character].advance;
}

void *animation_load(const uint8_t *data, const uint32_t size, Arena *arena, const ResourceManager *resource_manager)
{
    Animation* animation = arena_push(arena, sizeof(Animation));
    
    int index = 0;
    
    const uint32_t textureId = read_uint32(data, &index);
    animation->texture = resource_manager_find(resource_manager, textureId);
    assert(animation->texture != 0);
    animation->frame_time = read_float(data, &index);
    animation->sprite_ids_count = read_uint32(data, &index);
    animation->sprite_ids = arena_push(arena, animation->sprite_ids_count * sizeof(uint32_t));
    read_ptr(data, &index, (uint8_t*)animation->sprite_ids, animation->sprite_ids_count * sizeof(uint32_t));

    return animation;
}

void animaton_unload(void *resource)
{
}
