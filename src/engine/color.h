#ifndef COLOR_H_
#define COLOR_H_

#include <stdint.h>

typedef struct Color
{
    float r, g, b, a;
} Color;

#define COLOR(R, G, B, A) (Color){ .r = R, .g = G, .b = B, .a = A }

#define COLOR_WHITE     (Color){ 1.f, 1.f, 1.f, 1.f }
#define COLOR_RED       (Color){ 1.f, 0.f, 0.f, 1.f }
#define COLOR_GREEN     (Color){ 0.f, 1.f, 0.f, 1.f }
#define COLOR_BLUE      (Color){ 0.f, 0.f, 1.f, 1.f }
#define COLOR_BLACK     (Color){ 0.f, 0.f, 0.f, 1.f }

#endif