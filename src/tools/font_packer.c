#include "font_packer.h"

#include "utils.h"
#include "ini.h"

#include "SDL3/SDL.h"
#include "SDL3_ttf/SDL_ttf.h"

#include "engine/resources.h"
#include "engine/byte_ops.h"
#include "engine/qoi.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

#define PATH_SIZE 2048
#define NAME_SIZE 256

typedef struct FontConfig {
    uint32_t charactersCount;
    uint32_t size;
    TextureFilterMethod tex_filterMethod;
    TextureWrapMethod tex_wrapMethod;
} FontConfig;

typedef struct CharacterData {
    int advance;
} CharacterData;

typedef struct Bitmap {
    int charWidth;
    int charHeight;
    SDL_Surface* surface;
} Bitmap;

typedef struct FontData {
    FontConfig config;
    int ascent;
    int descent;
    int height;
    int lineskip;
    CharacterData* characters;
    Bitmap bitmap;
} FontData;

static const char* filterMethodStr[] = {
    "TEX_FILTER_NEAREST", 
    "TEX_FILTER_LINEAR"
};

static TextureFilterMethod ConvertStringToFilterMethod(const char* string) {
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

static TextureWrapMethod ConvertStringToWrapMethod(const char* string) {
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

static bool Config_Load(const char* fontPath, FontConfig* config) {
    char filterMethod[64];
    char wrapMethod[64];
    int charactersCount;
    int size; 

    Ini_Variable variables[] = {
        { .name = "CharactersCount", .type = INI_INT, .value = &charactersCount },
        { .name = "Size", .type = INI_INT, .value = &size },
        { .name = "TEX_FilterMethod", .type = INI_STRING, .value = filterMethod, ._strSize = 64 },
        { .name = "TEX_WrapMethod", .type = INI_STRING, .value = wrapMethod, ._strSize = 64 }
    };
    const int variablesCount = sizeof(variables) / sizeof(Ini_Variable);

    char* configFilePath = change_file_ext(fontPath, ".ini");
    const bool bSuccess = Ini_parseFile(configFilePath, variablesCount, variables);
    free(configFilePath);
    if(!bSuccess)
    {
        return false;
    }

    config->charactersCount = charactersCount;
    config->size = size;
    config->tex_filterMethod = ConvertStringToFilterMethod(filterMethod);
    config->tex_wrapMethod = ConvertStringToWrapMethod(wrapMethod);
    return true;
}

static void Config_SaveToFile(const char* filePath, const FontConfig* config) {
    FILE* file = NULL;
    file = fopen(filePath, "w");

    if(file == NULL) {
        return;
    }

    fprintf(file, "CharactersCount = %d\n", config->charactersCount);
    fprintf(file, "Size = %d\n", config->size);
    fprintf(file, "TEX_FilterMethod = %s\n", filterMethodStr[config->tex_filterMethod]);
    fprintf(file, "TEX_WrapMethod = %s\n", wrapMethodStr[config->tex_wrapMethod]);

    fclose(file);
}

static void Config_CreateDefault(const char* dir, const char* name, FontConfig* config) {
    config->charactersCount = 128;
    config->size = 16;

    char configPath[PATH_SIZE] = { '\0' };
    sprintf(configPath, "%s%s.ini", dir, name);
    Config_SaveToFile(configPath, config);
}

static void GetFileNameAndDir(const char* fontPath, char* name, char* dir) {
    const char* dot = strrchr(fontPath, '.');
    const char* slash = strrchr(fontPath, '/');
    slash = slash != NULL ? slash + 1: fontPath;
    const size_t nameLength = dot - slash;

    strncpy(name, slash, nameLength);
    strncpy(dir, fontPath, slash - fontPath);
}

static void SaveFontToFile(const FontData* fontData, const char* dir, const char* name) {

    const uint32_t maxEncodedImageSize = qoi_get_encoded_image_size(fontData->bitmap.surface->w, fontData->bitmap.surface->h, 4);
    uint8_t* encodedImage = malloc(maxEncodedImageSize);
    memset(encodedImage, 0, maxEncodedImageSize);
    const uint32_t encodedImageSize = qoi_encode_image(fontData->bitmap.surface->pixels, fontData->bitmap.surface->w, fontData->bitmap.surface->h, 4, encodedImage);

    const size_t charactersDataSize = sizeof(uint32_t) * fontData->config.charactersCount;
    uint32_t* charactersData = malloc(charactersDataSize);
    for(uint32_t i = 0; i < fontData->config.charactersCount; ++i) {
        charactersData[i] = fontData->characters[i].advance;
    }

    const size_t header_size = 3 * sizeof(uint32_t);

    size_t bufferSize = 0;
    bufferSize += sizeof(uint32_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += sizeof(uint32_t);
    bufferSize += charactersDataSize;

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

    int index = 0;
    write_uint32(buffer, &index, guid_create("font"));
    write_uint32(buffer, &index, guid_create(name));
    write_uint32(buffer, &index, bufferSize);
    write_uint32(buffer, &index, (uint32_t)fontData->ascent);
    write_uint32(buffer, &index, (uint32_t)fontData->descent);
    write_uint32(buffer, &index, (uint32_t)fontData->height);
    write_uint32(buffer, &index, (uint32_t)fontData->lineskip);
    write_uint32(buffer, &index, (uint32_t)fontData->config.size);
    write_uint32(buffer, &index, (uint32_t)fontData->config.charactersCount);
    write_ptr(buffer, &index, (uint8_t*)charactersData, charactersDataSize);

    write_int(buffer, &index, fontData->bitmap.surface->w);
    write_int(buffer, &index, fontData->bitmap.surface->h);
    write_uint8(buffer, &index, 4);
    write_uint8(buffer, &index, fontData->config.tex_filterMethod);
    write_uint8(buffer, &index, fontData->config.tex_wrapMethod);
    write_uint8(buffer, &index, false);
    write_uint32(buffer, &index, encodedImageSize);
    write_ptr(buffer, &index, encodedImage, encodedImageSize);
    write_uint32(buffer, &index, fontData->bitmap.charWidth);
    write_uint32(buffer, &index, fontData->bitmap.charHeight);

    char outPath[PATH_SIZE] = { '\0' };
    sprintf(outPath, "%s%s.ted", dir, name);

    FILE* file = NULL;
    file = fopen(outPath, "wb");
    if(file == NULL) {
        return;
    }
    fwrite(buffer, sizeof(uint8_t), total_size, file);
    fclose(file);

    free(buffer);
    free(encodedImage);
}

int pack_font(const char *filepath)
{ 
    char fontName[NAME_SIZE] = { '\0' };
    char dirPath[PATH_SIZE] = { '\0' };
    GetFileNameAndDir(filepath, fontName, dirPath);
    
    FontData fontData;
    if(!Config_Load(filepath, &fontData.config)) {
        Config_CreateDefault(dirPath, fontName, &fontData.config);
    }

    if(!TTF_Init()) {
        return 0;
    }

    TTF_Font* font = TTF_OpenFont(filepath, fontData.config.size);

    fontData.ascent = TTF_GetFontAscent(font);
    fontData.descent = abs(TTF_GetFontDescent(font));
    fontData.height = TTF_GetFontHeight(font);
    fontData.lineskip = TTF_GetFontLineSkip(font);
    fontData.characters = calloc(fontData.config.charactersCount, sizeof(CharacterData));

    int maxCharacterWidth = -1;
    for(uint32_t i = 0; i < fontData.config.charactersCount; ++i) {
        int minx, maxx, miny, maxy, advance;
        if(TTF_GetGlyphMetrics(font, (Uint32)i, &minx, &maxx, &miny, &maxy, &advance)) {
            fontData.characters[i].advance = abs(advance);

            const int width = maxx - minx;
            if(maxCharacterWidth < width) {
                maxCharacterWidth = width;
            }
        }
    }

    fontData.bitmap.charWidth = maxCharacterWidth + 4;
    fontData.bitmap.charHeight = fontData.height + 4;

    const int horizontalChars = 16;
    const int verticalChars = fontData.config.charactersCount / horizontalChars;
    const int surfaceWidth = fontData.bitmap.charWidth * horizontalChars;
    const int surfaceHeight = fontData.bitmap.charHeight * verticalChars;
    fontData.bitmap.surface = SDL_CreateSurface(surfaceWidth, surfaceHeight, SDL_PIXELFORMAT_RGBA32);
    for(int y = 0; y < verticalChars; ++y) {
        for(int x = 0; x < horizontalChars; ++x) {
            const int index = y * horizontalChars + x;
            if((uint32_t)index == fontData.config.charactersCount) {
                goto stop_drawing;
            }

            const SDL_Color color = { 255, 255, 255 ,255};
            TTF_RenderGlyph_Blended(font, index, color);
            SDL_Surface* glyphSurface = TTF_RenderGlyph_Blended(font, index, color);

            const SDL_Rect destRect = {
                .x = x * fontData.bitmap.charWidth + 2,
                .y = y * fontData.bitmap.charHeight + 2,
                .w = glyphSurface->w,
                .h = glyphSurface->h
            };
            SDL_BlitSurface(glyphSurface, NULL, fontData.bitmap.surface, &destRect);

            SDL_DestroySurface(glyphSurface);
        }
    }

stop_drawing:
    SaveFontToFile(&fontData, dirPath, fontName);

    SDL_DestroySurface(fontData.bitmap.surface);
    free(fontData.characters);
    TTF_CloseFont(font);
    TTF_Quit();
    
    return 0;
}
