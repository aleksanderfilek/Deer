#include "texture_packer.h"
#include "group_packer.h"
#include "shader_packer.h"
#include "mesh_packer.h"
#include "font_packer.h"
#include "animation_packer.h"

#include "engine/hashmap.h"

#include <stdio.h>
#include <string.h>

static const char* get_extension(const char* filepath) 
{
    const char *dot = strrchr(filepath, '.');
    if (!dot || dot == filepath) 
    {
        return "";
    }
    return dot + 1;
}


typedef int (*PackFunc)(const char*);
DECLARE_HASHMAP(PackFunc)

int main(int argc, char* argv[]) 
{
    if(argc < 2) 
    {
        printf("[Error] Not enough arguments\n");
        return 0;
    }

    const char* filepath = argv[1];
    const char* extension = get_extension(filepath);

    Arena arena = arena_init(MB(1));

    Hashmap_PackFunc pack_hashmap = hashmap_create_PackFunc(6, &arena);
    hashmap_add_PackFunc(&pack_hashmap, guid_create("png"), pack_texture);
    hashmap_add_PackFunc(&pack_hashmap, guid_create("pack"), pack_group);
    hashmap_add_PackFunc(&pack_hashmap, guid_create("glsl"), pack_shader);
    hashmap_add_PackFunc(&pack_hashmap, guid_create("obj"), pack_mesh);
    hashmap_add_PackFunc(&pack_hashmap, guid_create("ttf"), pack_font);
    hashmap_add_PackFunc(&pack_hashmap, guid_create("anim"), pack_animation);

    PackFunc* func = hashmap_find_PackFunc(&pack_hashmap, guid_create(extension));
    if(func == 0)
    {
        printf("[Error] Could not find packer for file %s\n", filepath);
        return 0;
    }

    if((*func)(filepath) < 0)
    {
        printf("[Error] Could not pack file %s\n", filepath);
        return 0;
    }

    printf("Successfully packed file %s\n", filepath);

    return 0;
}