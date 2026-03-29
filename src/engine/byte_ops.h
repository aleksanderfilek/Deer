#ifndef BYTE_OPS_H_
#define BYTE_OPS_H_

#include <stdint.h>

void write_uint8(uint8_t *bytes, int *currentPos, const uint8_t value);
uint8_t read_uint8(const uint8_t *bytes, int *currentPos);
void write_uint16(uint8_t *bytes, int *currentPos,  const uint16_t value);
uint16_t read_uint16(const uint8_t *bytes, int *currentPos);
void write_uint32(uint8_t *bytes, int *currentPos,  const uint32_t value);
uint32_t read_uint32(const uint8_t *bytes, int *currentPos);
void write_float(uint8_t *bytes, int *currentPos,  const float value);
float read_float(const uint8_t *bytes, int *currentPos);
void write_int(uint8_t *bytes, int *currentPos,  const int value);
int read_int(const uint8_t *bytes, int *currentPos);
void write_ptr(uint8_t *bytes, int *currentPos, const uint8_t *value,  const uint32_t size);
void read_ptr(const uint8_t *bytes, int *currentPos, uint8_t *dest,  const uint32_t size);

#endif