#include "texture_packer.h"

#include "utils.h"

#define STB_IMAGE_IMPLEMENTATION
#include "STB/stb_image.h"

#include "engine/resources.h"
#include "engine/byte_ops.h"
#include "engine/qoi.h"

#include "ini.h"

#include <stdio.h>
#include <stdint.h>
#include <string.h>

static const char* filterMethodStr[] = {
    "TEX_FILTER_NEAREST", 
    "TEX_FILTER_LINEAR"
};

static TextureFilterMethod convert_string_to_filter_method(const char* string) 
{
    const size_t count = sizeof(filterMethodStr) / sizeof(char*);
    for(size_t i = 0; i < count; ++i)
    {
        if(strcmp(filterMethodStr[i], string) == 0)
        {
            return (TextureFilterMethod)i;
        }
    } 
    return TEX_FILTER_NEAREST;
}

static const char* wrapMethodStr[] = {
    "TEX_WRAP_REPEAT", 
    "TEX_WRAP_CLAMP_TO_EDGE",
    "TEX_WRAP_CLAMP_TO_BORDER", 
    "TEX_WRAP_MIRRORED_REPEAT",
    "TEX_WRAP_MIRRORED_CLAMP_TO_EDGE"
};

static TextureWrapMethod convert_string_to_wrap_method(const char* string) 
{
    const size_t count = sizeof(wrapMethodStr) / sizeof(char*);
    for(size_t i = 0; i < count; ++i)
    {
        if(strcmp(wrapMethodStr[i], string) == 0)
        {
            return (TextureWrapMethod)i;
        }
    } 
    return TEX_WRAP_REPEAT;
}

typedef struct Image 
{
    uint8_t* data;
    int width;
    int height;
    int channels;
} Image;

static Image load_image_from_file(const char* filepath) 
{
    Image image;
    image.data = stbi_load(filepath, &image.width, &image.height, &image.channels, 0);
    if (image.data == NULL) 
    {
        printf("Failed to load image. Make sure the file path is correct.\n");
        exit(-1);
    }
    return image;
}

typedef struct ImageConfig 
{
    TextureFilterMethod filterMethod;
    TextureWrapMethod wrapMethod;
    bool generateMipmaps;
    int spriteWidth;
    int spriteHeight;
} ImageConfig;

static void save_config_to_file(const char* filepath, const ImageConfig* config) 
{
    FILE* file = NULL;
    file = fopen(filepath, "w");

    if(file == NULL) 
    {
        return;
    }

    fprintf(file, "FilterMethod = %s\n", filterMethodStr[config->filterMethod]);
    fprintf(file, "WrapMethod = %s\n", wrapMethodStr[config->wrapMethod]);
    fprintf(file, "GenerateMipmaps = %s\n", config->generateMipmaps ? "true" : "false");
    fprintf(file, "SpriteWidth = %d\n", config->spriteWidth);
    fprintf(file, "SpriteHeight = %d\n", config->spriteHeight);

    fclose(file);
}

static ImageConfig creadefault_config(const char* filepath) 
{
    const ImageConfig config = {
        .filterMethod = TEX_FILTER_LINEAR,
        .wrapMethod = TEX_WRAP_REPEAT,
        .generateMipmaps = false,
        .spriteWidth = 0,
        .spriteHeight = 0
    };

    char* configFilePath = change_file_ext(filepath, ".ini");
    save_config_to_file(configFilePath, &config);
    free(configFilePath);

    return config;
}

static bool load_config(const char* filepath, ImageConfig* config) 
{
    char filterMethod[64];
    char wrapMethod[64];
    char generateMipmaps[64];
    int spriteWidth = 0;
    int spriteHeight = 0;
    
    Ini_Variable variables[] = {
        { .name = "FilterMethod", .type = INI_STRING, .value = filterMethod, ._strSize = 64 },
        { .name = "WrapMethod", .type = INI_STRING, .value = wrapMethod, ._strSize = 64 },
        { .name = "GenerateMipmaps", .type = INI_STRING, .value = generateMipmaps, ._strSize = 64 },
        { .name = "SpriteWidth", .type = INI_INT, .value = &spriteWidth },
        { .name = "SpriteHeight", .type = INI_INT, .value = &spriteHeight }
    };
    const int variablesCount = sizeof(variables) / sizeof(Ini_Variable);

    char* configFilePath = change_file_ext(filepath, ".ini");
    const bool bSuccess = Ini_parseFile(configFilePath, variablesCount, variables);
    free(configFilePath);
    if(!bSuccess)
    {
        return false;
    }

    config->filterMethod = convert_string_to_filter_method(filterMethod);
    config->wrapMethod = convert_string_to_wrap_method(wrapMethod);
    config->generateMipmaps = convert_string_to_bool(generateMipmaps);
    config->spriteWidth = spriteWidth;
    config->spriteHeight = spriteHeight;

    return true;
}

static void convert_image(const char* filepath, const Image* image, const ImageConfig* config) 
{
    const uint32_t maxEncodedImageSize = qoi_get_encoded_image_size(image->width, image->height, image->channels);
    uint8_t* encodedImage = malloc(maxEncodedImageSize);
    memset(encodedImage, 0, maxEncodedImageSize);
    const uint32_t encodedImageSize = qoi_encode_image(image->data, image->width, image->height, image->channels, encodedImage);
    const uint32_t spriteWidth = config->spriteWidth > 0 ? config->spriteWidth : image->width;
    const uint32_t spriteHeight = config->spriteHeight > 0 ? config->spriteHeight : image->height;

    const size_t header_size = 3 * sizeof(uint32_t);

    size_t bufferSize = 0;
    bufferSize += sizeof(int);
    bufferSize += sizeof(int);
    bufferSize += sizeof(uint8_t);
    bufferSize += sizeof(uint8_t);
    bufferSize += sizeof(uint8_t);
    bufferSize += sizeof(uint8_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += encodedImageSize;
    bufferSize += sizeof(uint32_t);
    bufferSize += sizeof(uint32_t);

    const size_t total_size = header_size + bufferSize;

    uint8_t* buffer = malloc(total_size);
    memset(buffer, 0, total_size);
    
    char filename[256];
    get_filename(filepath, filename, sizeof(filename));

    int index = 0;
    write_uint32(buffer, &index, guid_create("texture"));
    write_uint32(buffer, &index, guid_create(filename));
    write_uint32(buffer, &index, bufferSize);
    write_int(buffer, &index, image->width);
    write_int(buffer, &index, image->height);
    write_uint8(buffer, &index, image->channels);
    write_uint8(buffer, &index, config->filterMethod);
    write_uint8(buffer, &index, config->wrapMethod);
    write_uint8(buffer, &index, config->generateMipmaps);
    write_uint32(buffer, &index, encodedImageSize);
    write_ptr(buffer, &index, encodedImage, encodedImageSize);
    write_uint32(buffer, &index, spriteWidth);
    write_uint32(buffer, &index, spriteHeight);

    char* configFilePath = change_file_ext(filepath, ".ted");

    FILE* file = NULL;
    file = fopen(configFilePath, "wb");
    if(file == NULL) {
        return;
    }
    fwrite(buffer, sizeof(uint8_t), total_size, file);
    fclose(file);

    free(buffer);
    free(encodedImage);
}

int pack_texture(const char *filepath)
{
    Image image = load_image_from_file(filepath);

    ImageConfig config;
    if(!load_config(filepath, &config)) 
    {
        config = creadefault_config(filepath);
    }

    convert_image(filepath, &image, &config);

    stbi_image_free(image.data);

    return 0;
}
