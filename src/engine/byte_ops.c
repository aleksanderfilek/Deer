#include "byte_ops.h"

#include <string.h>

void write_uint8(uint8_t *bytes, int *currentPos, const uint8_t value)
{
    bytes[(*currentPos)++] = value;
}

uint8_t read_uint8(const uint8_t *bytes, int *currentPos)
{
    return bytes[(*currentPos)++];
}

void write_uint16(uint8_t *bytes, int *currentPos,  const uint16_t value)
{
    bytes[(*currentPos)++] = (0x0000ff00 & value) >> 8;
    bytes[(*currentPos)++] = (0x000000ff & value);
}

uint16_t read_uint16(const uint8_t *bytes, int *currentPos)
{
    const uint16_t a = bytes[(*currentPos)++];
    const uint16_t b = bytes[(*currentPos)++];
    return a << 8 | b;
}

void write_uint32(uint8_t *bytes, int *currentPos,  const uint32_t value)
{
    bytes[(*currentPos)++] = (0xff000000 & value) >> 24;
    bytes[(*currentPos)++] = (0x00ff0000 & value) >> 16;
    bytes[(*currentPos)++] = (0x0000ff00 & value) >> 8;
    bytes[(*currentPos)++] = (0x000000ff & value);
}

uint32_t read_uint32(const uint8_t *bytes, int *currentPos)
{
    const uint32_t a = bytes[(*currentPos)++];
    const uint32_t b = bytes[(*currentPos)++];
    const uint32_t c = bytes[(*currentPos)++];
    const uint32_t d = bytes[(*currentPos)++];
    return a << 24 | b << 16 | c << 8 | d;
}

void write_float(uint8_t *bytes, int *currentPos, const float value)
{
    uint32_t raw;
    memcpy(&raw, &value, sizeof(raw));   // float → uint32_t bits

    // convert to big-endian (network order)
    uint32_t be = ((raw >> 24) & 0xFF) |
                  ((raw >> 8)  & 0xFF00) |
                  ((raw << 8)  & 0xFF0000) |
                  ((raw << 24) & 0xFF000000);

    memcpy(bytes + *currentPos, &be, sizeof(be));
    *currentPos += sizeof(be);
}

float read_float(const uint8_t *bytes, int *currentPos)
{
    uint32_t be;
    memcpy(&be, bytes + *currentPos, sizeof(be));
    *currentPos += sizeof(be);

    // convert from big-endian to host order
    uint32_t raw = ((be >> 24) & 0xFF) |
                   ((be >> 8)  & 0xFF00) |
                   ((be << 8)  & 0xFF0000) |
                   ((be << 24) & 0xFF000000);

    float value;
    memcpy(&value, &raw, sizeof(value)); // bits → float
    return value;
}

void write_int(uint8_t *bytes, int *currentPos,  const int value)
{
    bytes[(*currentPos)++] = (0xff000000 & value) >> 24;
    bytes[(*currentPos)++] = (0x00ff0000 & value) >> 16;
    bytes[(*currentPos)++] = (0x0000ff00 & value) >> 8;
    bytes[(*currentPos)++] = (0x000000ff & value);
}

int read_int(const uint8_t *bytes, int *currentPos)
{
    const int a = bytes[(*currentPos)++];
    const int b = bytes[(*currentPos)++];
    const int c = bytes[(*currentPos)++];
    const int d = bytes[(*currentPos)++];
    return a << 24 | b << 16 | c << 8 | d;
}

void write_ptr(uint8_t *bytes, int *currentPos, const uint8_t *value,  const uint32_t size)
{
    memcpy(bytes + *currentPos, value, size);
    *currentPos += size;
}

void read_ptr(const uint8_t *bytes, int *currentPos, uint8_t *dest,  const uint32_t size)
{
    memcpy(dest, bytes + *currentPos, size);
	*currentPos += size;
}