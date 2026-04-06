#include "camera.h"

#include "engine.h"

#include <assert.h>

#define CAMERA_UNIFORM_BLOCK_ID 1

#define CAMERA_UNIFORM_PERSPECTIVE_VIEW_MAT 0

void camera_init(Camera *camera, Engine *engine)
{
    assert(camera != 0);
    assert(engine != 0);

    camera->window_size = &engine->window.config.size;
    
    uniform_block_create(&camera->uniform_block, CAMERA_UNIFORM_BLOCK_ID, sizeof(Mat4));
    uniform_block_define_property(&camera->uniform_block, CAMERA_UNIFORM_PERSPECTIVE_VIEW_MAT, sizeof(Mat4));

    camera_set_position_and_scale(camera, Vec2f_Zero, 1.f);
}

void camera_deinit(Camera *camera)
{
    assert(camera != 0);

    uniform_block_destroy(&camera->uniform_block);
}

static Mat4 calc_perspective_mat(const Vec2i window_size, const float width)
{
    const float ascpectRatio = (float)window_size.x / (float)window_size.y;
    const float height = width / ascpectRatio;

    return (Mat4){
        .column[0] = Vec4f(2.f/width, 0.f, 0.f, 0.f),
        .column[1] = Vec4f(0.f, 2.f/height, 0.f, 0.f),
        .column[2] = Vec4f(0.f, 0.f, 1.f, 0.f),
        .column[3] = Vec4f(0.f, 0.f, 0.f, 1.f)
    };
}

static Mat4 calc_view_mat(const Vec2f position, const float scale)
{
    return (Mat4){
        .column[0] = Vec4f(scale, 0.f, 0.f, 0.f),
        .column[1] = Vec4f(0.f, scale, 0.f, 0.f),
        .column[2] = Vec4f(0.f, 0.f, 1.f, 0.f),
        .column[3] = Vec4f(-scale * position.x, -scale * position.y, 0.f, 1.f)
    };
}

void camera_set_position_and_scale(Camera *camera, const Vec2f position, const float scale)
{
    assert(camera != 0);
    assert(scale > 0.f);

    // TODO: calc on init or window size changed 
    camera->perspective_mat = calc_perspective_mat(*camera->window_size, 10.f);

    camera->view_mat = calc_view_mat(position, scale);
    camera->perspective_view_mat = mat4_multiply(camera->perspective_mat, camera->view_mat);
    camera->inv_perspective_view_mat = mat4_invert(camera->perspective_view_mat);

    uniform_block_set_property(&camera->uniform_block, CAMERA_UNIFORM_PERSPECTIVE_VIEW_MAT, &camera->perspective_view_mat);
}
