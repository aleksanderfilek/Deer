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
#define Vec2i_to_f(VEC) Vec2f((float)VEC.x, (float)VEC.y)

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

typedef union Mat4
{
    float f[16];
    Vec4f column[4];
} Mat4;

static inline Mat4 mat4_identity() {
    return (Mat4) {
        .column[0] = Vec4f(1.0f,0.0f,0.0f,0.0f),
        .column[1] = Vec4f(0.0f,1.0f,0.0f,0.0f),
        .column[2] = Vec4f(0.0f,0.0f,1.0f,0.0f),
        .column[3] = Vec4f(0.0f,0.0f,0.0f,1.0f)
    };
}

static inline Mat4 mat4_invert(const Mat4 matrix)
{
    Mat4 inv;

    inv.f[0] = matrix.f[5] * matrix.f[10] * matrix.f[15] -
        matrix.f[5] * matrix.f[11] * matrix.f[14] -
        matrix.f[9] * matrix.f[6] * matrix.f[15] +
        matrix.f[9] * matrix.f[7] * matrix.f[14] +
        matrix.f[13] * matrix.f[6] * matrix.f[11] -
        matrix.f[13] * matrix.f[7] * matrix.f[10];

    inv.f[4] = -matrix.f[4] * matrix.f[10] * matrix.f[15] +
        matrix.f[4] * matrix.f[11] * matrix.f[14] +
        matrix.f[8] * matrix.f[6] * matrix.f[15] -
        matrix.f[8] * matrix.f[7] * matrix.f[14] -
        matrix.f[12] * matrix.f[6] * matrix.f[11] +
        matrix.f[12] * matrix.f[7] * matrix.f[10];

    inv.f[8] = matrix.f[4] * matrix.f[9] * matrix.f[15] -
        matrix.f[4] * matrix.f[11] * matrix.f[13] -
        matrix.f[8] * matrix.f[5] * matrix.f[15] +
        matrix.f[8] * matrix.f[7] * matrix.f[13] +
        matrix.f[12] * matrix.f[5] * matrix.f[11] -
        matrix.f[12] * matrix.f[7] * matrix.f[9];

    inv.f[12] = -matrix.f[4] * matrix.f[9] * matrix.f[14] +
        matrix.f[4] * matrix.f[10] * matrix.f[13] +
        matrix.f[8] * matrix.f[5] * matrix.f[14] -
        matrix.f[8] * matrix.f[6] * matrix.f[13] -
        matrix.f[12] * matrix.f[5] * matrix.f[10] +
        matrix.f[12] * matrix.f[6] * matrix.f[9];

    inv.f[1] = -matrix.f[1] * matrix.f[10] * matrix.f[15] +
        matrix.f[1] * matrix.f[11] * matrix.f[14] +
        matrix.f[9] * matrix.f[2] * matrix.f[15] -
        matrix.f[9] * matrix.f[3] * matrix.f[14] -
        matrix.f[13] * matrix.f[2] * matrix.f[11] +
        matrix.f[13] * matrix.f[3] * matrix.f[10];

    inv.f[5] = matrix.f[0] * matrix.f[10] * matrix.f[15] -
        matrix.f[0] * matrix.f[11] * matrix.f[14] -
        matrix.f[8] * matrix.f[2] * matrix.f[15] +
        matrix.f[8] * matrix.f[3] * matrix.f[14] +
        matrix.f[12] * matrix.f[2] * matrix.f[11] -
        matrix.f[12] * matrix.f[3] * matrix.f[10];

    inv.f[9] = -matrix.f[0] * matrix.f[9] * matrix.f[15] +
        matrix.f[0] * matrix.f[11] * matrix.f[13] +
        matrix.f[8] * matrix.f[1] * matrix.f[15] -
        matrix.f[8] * matrix.f[3] * matrix.f[13] -
        matrix.f[12] * matrix.f[1] * matrix.f[11] +
        matrix.f[12] * matrix.f[3] * matrix.f[9];

    inv.f[13] = matrix.f[0] * matrix.f[9] * matrix.f[14] -
        matrix.f[0] * matrix.f[10] * matrix.f[13] -
        matrix.f[8] * matrix.f[1] * matrix.f[14] +
        matrix.f[8] * matrix.f[2] * matrix.f[13] +
        matrix.f[12] * matrix.f[1] * matrix.f[10] -
        matrix.f[12] * matrix.f[2] * matrix.f[9];

    inv.f[2] = matrix.f[1] * matrix.f[6] * matrix.f[15] -
        matrix.f[1] * matrix.f[7] * matrix.f[14] -
        matrix.f[5] * matrix.f[2] * matrix.f[15] +
        matrix.f[5] * matrix.f[3] * matrix.f[14] +
        matrix.f[13] * matrix.f[2] * matrix.f[7] -
        matrix.f[13] * matrix.f[3] * matrix.f[6];

    inv.f[6] = -matrix.f[0] * matrix.f[6] * matrix.f[15] +
        matrix.f[0] * matrix.f[7] * matrix.f[14] +
        matrix.f[4] * matrix.f[2] * matrix.f[15] -
        matrix.f[4] * matrix.f[3] * matrix.f[14] -
        matrix.f[12] * matrix.f[2] * matrix.f[7] +
        matrix.f[12] * matrix.f[3] * matrix.f[6];

    inv.f[10] = matrix.f[0] * matrix.f[5] * matrix.f[15] -
        matrix.f[0] * matrix.f[7] * matrix.f[13] -
        matrix.f[4] * matrix.f[1] * matrix.f[15] +
        matrix.f[4] * matrix.f[3] * matrix.f[13] +
        matrix.f[12] * matrix.f[1] * matrix.f[7] -
        matrix.f[12] * matrix.f[3] * matrix.f[5];

    inv.f[14] = -matrix.f[0] * matrix.f[5] * matrix.f[14] +
        matrix.f[0] * matrix.f[6] * matrix.f[13] +
        matrix.f[4] * matrix.f[1] * matrix.f[14] -
        matrix.f[4] * matrix.f[2] * matrix.f[13] -
        matrix.f[12] * matrix.f[1] * matrix.f[6] +
        matrix.f[12] * matrix.f[2] * matrix.f[5];

    inv.f[3] = -matrix.f[1] * matrix.f[6] * matrix.f[11] +
        matrix.f[1] * matrix.f[7] * matrix.f[10] +
        matrix.f[5] * matrix.f[2] * matrix.f[11] -
        matrix.f[5] * matrix.f[3] * matrix.f[10] -
        matrix.f[9] * matrix.f[2] * matrix.f[7] +
        matrix.f[9] * matrix.f[3] * matrix.f[6];

    inv.f[7] = matrix.f[0] * matrix.f[6] * matrix.f[11] -
        matrix.f[0] * matrix.f[7] * matrix.f[10] -
        matrix.f[4] * matrix.f[2] * matrix.f[11] +
        matrix.f[4] * matrix.f[3] * matrix.f[10] +
        matrix.f[8] * matrix.f[2] * matrix.f[7] -
        matrix.f[8] * matrix.f[3] * matrix.f[6];

    inv.f[11] = -matrix.f[0] * matrix.f[5] * matrix.f[11] +
        matrix.f[0] * matrix.f[7] * matrix.f[9] +
        matrix.f[4] * matrix.f[1] * matrix.f[11] -
        matrix.f[4] * matrix.f[3] * matrix.f[9] -
        matrix.f[8] * matrix.f[1] * matrix.f[7] +
        matrix.f[8] * matrix.f[3] * matrix.f[5];

    inv.f[15] = matrix.f[0] * matrix.f[5] * matrix.f[10] -
        matrix.f[0] * matrix.f[6] * matrix.f[9] -
        matrix.f[4] * matrix.f[1] * matrix.f[10] +
        matrix.f[4] * matrix.f[2] * matrix.f[9] +
        matrix.f[8] * matrix.f[1] * matrix.f[6] -
        matrix.f[8] * matrix.f[2] * matrix.f[5];

    float det = matrix.f[0] * inv.f[0] + matrix.f[1] * inv.f[4] + matrix.f[2] * inv.f[8] + matrix.f[3] * inv.f[12];

    if (det == 0.0f)
        return mat4_identity();

    det = 1.0f / det;
    for (int i = 0; i < 16; i++)
    {
        inv.f[i] *= det;
    }

    return inv;
}

static inline Mat4 mat4_multiply(const Mat4 matA, const Mat4 matB)
{
    Mat4 matrix;

    matrix.column[0].x = matA.column[0].x * matB.column[0].x + matA.column[1].x * matB.column[0].y + matA.column[2].x * matB.column[0].z + matA.column[3].x * matB.column[0].w;
    matrix.column[0].y = matA.column[0].y * matB.column[0].x + matA.column[1].y * matB.column[0].y + matA.column[2].y * matB.column[0].z + matA.column[3].y * matB.column[0].w;
    matrix.column[0].z = matA.column[0].z * matB.column[0].x + matA.column[1].z * matB.column[0].y + matA.column[2].z * matB.column[0].z + matA.column[3].z * matB.column[0].w;
    matrix.column[0].w = matA.column[0].w * matB.column[0].x + matA.column[1].w * matB.column[0].y + matA.column[2].w * matB.column[0].z + matA.column[3].w * matB.column[0].w;

    matrix.column[1].x = matA.column[0].x * matB.column[1].x + matA.column[1].x * matB.column[1].y + matA.column[2].x * matB.column[1].z + matA.column[3].x * matB.column[1].w;
    matrix.column[1].y = matA.column[0].y * matB.column[1].x + matA.column[1].y * matB.column[1].y + matA.column[2].y * matB.column[1].z + matA.column[3].y * matB.column[1].w;
    matrix.column[1].z = matA.column[0].z * matB.column[1].x + matA.column[1].z * matB.column[1].y + matA.column[2].z * matB.column[1].z + matA.column[3].z * matB.column[1].w;
    matrix.column[1].w = matA.column[0].w * matB.column[1].x + matA.column[1].w * matB.column[1].y + matA.column[2].w * matB.column[1].z + matA.column[3].w * matB.column[1].w;

    matrix.column[2].x = matA.column[0].x * matB.column[2].x + matA.column[1].x * matB.column[2].y + matA.column[2].x * matB.column[2].z + matA.column[3].x * matB.column[2].w;
    matrix.column[2].y = matA.column[0].y * matB.column[2].x + matA.column[1].y * matB.column[2].y + matA.column[2].y * matB.column[2].z + matA.column[3].y * matB.column[2].w;
    matrix.column[2].z = matA.column[0].z * matB.column[2].x + matA.column[1].z * matB.column[2].y + matA.column[2].z * matB.column[2].z + matA.column[3].z * matB.column[2].w;
    matrix.column[2].w = matA.column[0].w * matB.column[2].x + matA.column[1].w * matB.column[2].y + matA.column[2].w * matB.column[2].z + matA.column[3].w * matB.column[2].w;

    matrix.column[3].x = matA.column[0].x * matB.column[3].x + matA.column[1].x * matB.column[3].y + matA.column[2].x * matB.column[3].z + matA.column[3].x * matB.column[3].w;
    matrix.column[3].y = matA.column[0].y * matB.column[3].x + matA.column[1].y * matB.column[3].y + matA.column[2].y * matB.column[3].z + matA.column[3].y * matB.column[3].w;
    matrix.column[3].z = matA.column[0].z * matB.column[3].x + matA.column[1].z * matB.column[3].y + matA.column[2].z * matB.column[3].z + matA.column[3].z * matB.column[3].w;
    matrix.column[3].w = matA.column[0].w * matB.column[3].x + matA.column[1].w * matB.column[3].y + matA.column[2].w * matB.column[3].z + matA.column[3].w * matB.column[3].w;

    return matrix;
}

static inline Mat4 mat4_translate(const Vec3f translation)
{
    return (Mat4) {
        .column[0] = Vec4f(1.0f,0.0f,0.0f,0.0f),
        .column[1] = Vec4f(0.0f,1.0f,0.0f,0.0f),
        .column[2] = Vec4f(0.0f,0.0f,1.0f,0.0f),
        .column[3] = Vec4f(translation.x, translation.y, translation.z,1.0f)
    };
}

static inline Mat4 mat4_scale(const Vec3f scale)
{
    return (Mat4) {
        .column[0] = Vec4f(scale.x,0.0f,0.0f,0.0f),
        .column[1] = Vec4f(0.0f,scale.y,0.0f,0.0f),
        .column[2] = Vec4f(0.0f,0.0f,scale.z,0.0f),
        .column[3] = Vec4f(0.0f,0.0f,0.0f,1.0f)
    };
}

static inline Mat4 mat4_create_perspective_projection(const Vec2i size, const float FOV, const float near, const float far)
{
    const float aspectRatio = (float)size.x / (float)size.y;
    const float tg = tanf(FOV * 0.5f * PI / 180.0f);
    const float range = far - near;
    return (Mat4){
            .column[0] = Vec4f(1.0f / (aspectRatio * tg), 0.f, 0.f, 0.f),
            .column[1] = Vec4f(0.f, -1.0f / tg, 0.f, 0.f),
            .column[2] = Vec4f(0.f, 0.f, far / range, 1.f),
            .column[3] = Vec4f(0.f, 0.f, (-near * far) / range, 0.f)
        };
}

static inline Mat4 mat4_create_view(const Vec3f eye, const Vec3f target, const Vec3f upVector)
{
    const Vec3f zAxis = normalized_v3f(sub_v3f(target, eye));
    const Vec3f xAxis = normalized_v3f(cross_product_v3f(upVector, zAxis));
    const Vec3f yAxis = cross_product_v3f(xAxis, zAxis);

    return (Mat4){
        .column[0] = Vec4f(xAxis.x, xAxis.y, xAxis.z, 0.f),
        .column[1] = Vec4f(yAxis.x, yAxis.y, yAxis.z, 0.f),
        .column[2] = Vec4f(zAxis.x, zAxis.y, zAxis.z, 0.f),
        .column[3] = Vec4f(
            -dot_product_v3f(xAxis, eye), 
            -dot_product_v3f(yAxis, eye),
            -dot_product_v3f(zAxis, eye),
            1.f)
    };
}

#endif