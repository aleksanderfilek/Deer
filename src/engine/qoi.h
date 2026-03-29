#ifndef QOI_H_
#define QOI_H_

#include <stdint.h>

typedef struct QoiEncodedImage
{
    uint32_t byteLength;
    uint8_t* data;
}QoiEncodedImage;

uint32_t qoi_get_encoded_image_size(const uint32_t width, const uint32_t height, const uint8_t channels);
uint32_t qoi_encode_image(const uint8_t *data, const uint32_t width, const uint32_t height, const uint8_t channels, uint8_t *encodedImage);
uint32_t qoi_get_decoded_image_size(const uint32_t width, const uint32_t height, const uint8_t channels);
void qoi_decode_image(const uint8_t* data, const uint32_t size, const uint32_t width, const uint32_t height,const uint8_t channels, uint8_t* decodedImage);

#endif