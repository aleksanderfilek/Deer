#ifndef CAMERA_H_
#define CAMERA_H_

#include "math.h"
#include "uniform_block.h"

typedef struct Camera
{
    UniformBlock uniform_block;
    const Vec2i* window_size;

    Mat4 perspective_mat;
    Mat4 view_mat;
    Mat4 perspective_view_mat;
    Mat4 inv_perspective_view_mat;

    Aabb frustrum;
} Camera;

typedef struct Engine Engine;
void camera_init(Camera *camera, Engine *engine);
void camera_deinit(Camera *camera);

void camera_set_position_and_scale(Camera *camera, const Vec2f position, const float scale);

#endif