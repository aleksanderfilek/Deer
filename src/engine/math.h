#ifndef MATH_H_
#define MATH_H_

#include <math.h>
#include <stdbool.h>

#define EPSILON  1e-6
#define PI 3.141596f

#define min(a, b) (a < b ? a : b)
#define max(a, b) (a >= b ? a : b)
#define clamp(x, min, max) ((x < min)?min:(x > max)?max:x)
#define lerp(v0, v1, t) (v0 + t * (v1 - v0))
#define deg_2_rad(DEG) (DEG * PI) / 180.f 

typedef struct Vec2i
{
    int x, y;
} Vec2i;

#define Vec2i(X, Y) (Vec2i){ .x = X, .y = Y }
#define Vec2i_Zero Vec2i(0, 0)

static inline Vec2i add_v2i(const Vec2i a, const Vec2i b)
{
    return (Vec2i){ .x = a.x + b.x, .y = a.y + b.y };
}

static inline Vec2i sub_v2i(const Vec2i a, const Vec2i b)
{
    return (Vec2i){ .x = a.x - b.x, .y = a.y - b.y };
}

static inline bool equals_v2i(const Vec2i a, const Vec2i b) {
    return a.x == b.x && a.y == b.y;
}

typedef struct Vec2f
{
    float x, y;
} Vec2f;

#define Vec2f(X, Y) (Vec2f){ .x = X, .y = Y }
#define Vec2f_Zero Vec2f(0.f, 0.f)

static inline Vec2f add_v2f(const Vec2f a, const Vec2f b)
{
    return (Vec2f){ .x = a.x + b.x, .y = a.y + b.y };
}

static inline Vec2f sub_v2f(const Vec2f a, const Vec2f b)
{
    return (Vec2f){ .x = a.x - b.x, .y = a.y - b.y };
}

static inline Vec2f mul_scalar_v2f(const Vec2f vector, const float scalar)
{
    return (Vec2f){ .x = vector.x * scalar, .y = vector.y * scalar };
}

static inline float non_sqrt_length_v2f(const Vec2f a)
{
    return powf(a.x, 2.0f) + powf(a.y, 2.0f);
}

static inline float length_v2f(const Vec2f a)
{
    return sqrtf(non_sqrt_length_v2f(a));
}

static inline Vec2f normalized_v2f(const Vec2f a)
{
    const float length = length_v2f(a) + EPSILON;
    return (Vec2f){ .x = a.x / length, .y = a.y / length };
}

static inline Vec2f cast_v2i_to_v2f(const Vec2i a) 
{ 
    return (Vec2f){ .x = (float)a.x, .y = (float)a.y }; 
}

static inline Vec2i cast_v2f_to_v2f(const Vec2f a) 
{ 
    return (Vec2i){ .x = (int)a.x, .y = (int)a.y }; 
}

static inline float dot_product_v2f(const Vec2f a, const Vec2f b)
{
    return  a.x * b.x + a.y * b.y;
}

typedef struct Vec3i 
{
    int x, y, z;
} Vec3i;

#define Vec3i(X, Y, Z) (Vec3i){ .x = X, .y = Y, .z = Z }
#define Vec3i_Zero Vec3i(0, 0, 0)

typedef struct Vec3f 
{
    float x, y, z;
} Vec3f;

#define Vec3f(X, Y, Z) (Vec3f){ .x = X, .y = Y, .z = Z }

#define Vec3f_Zero       Vec3f(0, 0, 0)
#define Vec3f_Forward    Vec3f(0, 0, 1)
#define Vec3f_Right      Vec3f(1, 0, 0)
#define Vec3f_Up         Vec3f(0, 1, 0)

static inline Vec3f add_v3f(const Vec3f vec1, const Vec3f vec2)
{
    return Vec3f(
        vec1.x + vec2.x, 
        vec1.y + vec2.y,
        vec1.z + vec2.z);
}

static inline Vec3f sub_v3f(const Vec3f vec1, const Vec3f vec2)
{
    return Vec3f(
        vec1.x - vec2.x, 
        vec1.y - vec2.y,
        vec1.z - vec2.z);
}

static inline float dot_product_v3f(const Vec3f vec1, const Vec3f vec2)
{
    return vec1.x * vec2.x + vec1.y * vec2.y + vec1.z * vec2.z;
}

static inline Vec3f cross_product_v3f(const Vec3f vec1, const Vec3f vec2)
{
    return Vec3f(
        vec1.y * vec2.z - vec1.z * vec2.y,
        vec1.z * vec2.x - vec1.x * vec2.z,
        vec1.x * vec2.y - vec1.y * vec2.x
    );
}

static inline Vec3f mul_scalar_v3f(const Vec3f vec, const float value)
{
    return Vec3f(
        vec.x * value, 
        vec.y * value,
        vec.z * value);
}

static inline float non_sqrt_length_v3f(const Vec3f vec)
{
    return powf(vec.x, 2.0f) + powf(vec.y, 2.0f) + powf(vec.z, 2.0f);
}

static inline float length_v3f(const Vec3f vec)
{
    return sqrtf(non_sqrt_length_v3f(vec));
}

static inline Vec3f normalized_v3f(const Vec3f vec)
{
    const float length = length_v3f(vec) + EPSILON;
    return Vec3f(
        vec.x / length, 
        vec.y / length,
        vec.z / length);
}

typedef struct Vec4f
{
    float x, y, z, w; 
} Vec4f;

#define Vec4f(X, Y, Z, W) (Vec4f){ .x = X, .y = Y, .z = Z, .w = W }

typedef struct Aabb
{
    Vec2f min;
    Vec2f max;
} Aabb;

static inline Vec2f aabb_size(const Aabb Aabb)
{
    return sub_v2f(Aabb.max, Aabb.min);
}

static inline bool aabb_intersects(const Aabb box_a, const Aabb box_b)
{
    return box_a.min.x <= box_b.max.x && box_a.max.x >= box_b.min.x &&
         box_a.min.y <= box_b.max.y && box_a.max.y >= box_b.min.y;
}

static inline bool aabb_contains(const Aabb box_a, const Aabb box_b)
{
    return box_a.min.x <= box_b.min.x && box_a.max.x >= box_b.max.x &&
         box_a.min.y <= box_b.min.y && box_a.max.y >= box_b.max.y;
}

static inline bool aabb_contains_point(const Aabb box, const Vec2f point)
{
    return box.min.x <= point.x && box.min.y <= point.y && 
    box.max.x > point.x && box.max.y > point.y;
}

static inline bool aabb_contains_circle(const Aabb box, const Vec2f position, const float radius)
{
    const float x0 = position.x - radius;
    const float x1 = position.x + radius;
    const float y0 = position.y - radius;
    const float y1 = position.y + radius;

    return box.min.x <= x0 && box.max.x >= x1 &&
        box.min.y <= y0 && box.max.y >= y1;
}

#endif