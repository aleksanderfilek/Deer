#include "user_interface.h"
#include "engine.h"

#include <assert.h>
#include <string.h>

static void default_update_transform(Control *control);
static void canvas_update_transform(Control *control);
static void vertical_stack_update_transform(Control *control);
static void horizontal_stack_update_transform(Control *control);

typedef void (*UpdateTransformFunc)(Control *control);
static const UpdateTransformFunc update_transform_funcs[] = {
    canvas_update_transform,
    vertical_stack_update_transform,
    horizontal_stack_update_transform,
    default_update_transform,
    default_update_transform
};

static void control_update_transform(Control *control)
{
    assert(control != 0);
    assert(control->type < CONTROL_TYPE_COUNT);

    update_transform_funcs[(int)control->type](control);
}

static Vec2f calc_point_position_and_size(const float parent_position, 
    const float parent_size, 
    const float position,
    const float size, 
    const uint8_t anchor_index, 
    const float pivot)    
{
    static const float anchorValues[] = { 0.f, 0.5f, 1.f };
    const float anchor = anchorValues[anchor_index];

    const float absolute_position = parent_position + anchor * parent_size + position - pivot * size;

    return Vec2f(absolute_position, size);
}

static Vec2f calc_stretch_position_and_size(const float parent_position, 
    const float parent_size, 
    const float padding_first,
    const float padding_second) 
{
    const float position = parent_position + padding_first;
    const float size = parent_size - padding_first - padding_second;
    
    return Vec2f(position, size);
}

void default_update_transform(Control *control)
{
    const Vec2f parent_position = control->parent ? control->parent->absolute_position : Vec2f_Zero;
    const Vec2f parent_size = control->parent ? control->parent->absolute_size : Vec2f_Zero;

    const Vec2f axis_x = (control->horizontal_anchor == CONTROL_HORIZONTAL_ANCHOR_STRETCH) ? 
        calc_stretch_position_and_size(parent_position.x, parent_size.x, (float)control->transform.stretch.left, (float)control->transform.stretch.right):
        calc_point_position_and_size(parent_position.x, parent_size.x, (float)control->transform.point.pos_x, (float)control->transform.point.width, (uint8_t)control->horizontal_anchor, control->pivot.x);

    const Vec2f axis_y = (control->vertical_anchor == CONTROL_VERTICAL_ANCHOR_STRETCH) ? 
        calc_stretch_position_and_size(parent_position.y, parent_size.y, (float)control->transform.stretch.top, (float)control->transform.stretch.bottom):
        calc_point_position_and_size(parent_position.y, parent_size.y, (float)control->transform.point.pos_y, (float)control->transform.point.height, (uint8_t)control->vertical_anchor, control->pivot.y);

    control->absolute_position = Vec2f(axis_x.x, axis_y.x);
    control->absolute_size = Vec2f(axis_x.y, axis_y.y);
}

void canvas_update_transform(Control *control)
{
    default_update_transform(control);

    CanvasControl* canvas_control = (CanvasControl*)control;
    for(uint32_t i = 0; i < canvas_control->children_count; ++i) 
    {
        control_update_transform(canvas_control->children[i]);
    }
}

void vertical_stack_update_transform(Control *control)
{
    default_update_transform(control);

    VerticalStackControl* stack_control = (VerticalStackControl*)control;
    float offset_y = 0.f;
    for(uint32_t i = 0; i < stack_control->base.children_count; ++i) 
    {
        Control *child = stack_control->base.children[i];
        
        if(child->visibility == CONTROL_VISIBILITY_COLLAPSED) 
        {
            continue;
        }

        child->transform.point.pos_y = offset_y;
        child->horizontal_anchor = stack_control->child_horizontal_anchor;
        child->vertical_anchor = CONTROL_VERTICAL_ANCHOR_TOP;

        control_update_transform(child);

        offset_y += child->absolute_size.y + stack_control->spacing;
    }
}

void horizontal_stack_update_transform(Control *control)
{
    default_update_transform(control);

    HorizontalStackControl* stack_control = (HorizontalStackControl*)control;
    float offset_x = 0.f;
    for(uint32_t i = 0; i < stack_control->base.children_count; ++i) 
    {
        Control* child = stack_control->base.children[i];
        
        if(child->visibility == CONTROL_VISIBILITY_COLLAPSED) 
        {
            continue;
        }

        child->transform.point.pos_x = offset_x;
        child->horizontal_anchor = CONTROL_HORIZONTAL_ANCHOR_LEFT;
        child->vertical_anchor = stack_control->child_vertical_anchor;

        control_update_transform(child);

        offset_x += child->absolute_size.x + stack_control->spacing;
    }
}

static void canvas_updade_hover_state(Control *control, const Vec2f *mouse_position);
static void default_updade_hover_state(Control *control, const Vec2f *mouse_position);

typedef void (*UpdateHoverStateFunc)(Control*, const Vec2f*);
static const UpdateHoverStateFunc update_hover_state_funcs[] = {
    canvas_updade_hover_state,
    canvas_updade_hover_state,
    canvas_updade_hover_state,
    default_updade_hover_state,
    default_updade_hover_state
};


static void control_updade_hover_state(Control *control, const Vec2f *mouse_position)
{
    assert(control != 0);
    assert(control->type < CONTROL_TYPE_COUNT);
    assert(mouse_position != 0);

    update_hover_state_funcs[(int)control->type](control, mouse_position);
}

static void canvas_updade_hover_state(Control *control, const Vec2f *mouse_position)
{
    default_updade_hover_state(control, mouse_position);

    // TODO: propagate unhover when this control unhovers and don't call control_updade_hover_state
    CanvasControl *canvas_control = (CanvasControl*)control;
    for(uint32_t i = 0; i < canvas_control->children_count; ++i) 
    {
        control_updade_hover_state(canvas_control->children[i], mouse_position);
    }
}

static void default_updade_hover_state(Control *control, const Vec2f *mouse_position)
{
    const Aabb area = (Aabb){ 
        .min = control->absolute_position,
        .max = add_v2f(control->absolute_position, control->absolute_size)
    };
    const bool hovered = aabb_contains_point(area, *mouse_position);

    if(control->hovered != hovered) 
    {
        control->hovered = hovered;

        if(hovered) 
        {
            event_broadcast(&control->hovered_event, control);
        }
        else 
        {
            event_broadcast(&control->unhovered_event, control);
        }
    }
}

static bool canvas_process_input(Control *control);
static bool default_process_input(Control *control);

typedef bool (*ProcessInputFunc)(Control*);
static const ProcessInputFunc process_input_funcs[] = {
    canvas_process_input,
    canvas_process_input,
    canvas_process_input,
    default_process_input,
    default_process_input
};

static bool control_process_input(Control *control)
{
    assert(control != 0);
    assert(control->type < CONTROL_TYPE_COUNT);

    return process_input_funcs[(int)control->type](control);
}

bool default_process_input(Control *control)
{
    if(!control->hovered) 
    {
        return false;
    }

    if(control->clicked_event.func == 0) 
    {
        return false;
    }

    event_broadcast(&control->clicked_event, control);

    return true;
}

bool canvas_process_input(Control *control)
{
    if(!control->hovered) 
    {
        return false;
    }

    CanvasControl *canvas_control = (CanvasControl*)control;
    for(int i = canvas_control->children_count - 1; i >= 0; --i) 
    {
        if(control_process_input(canvas_control->children[i])) 
        {
            return true;
        }
    }

    return default_process_input(control);
}

void control_init(ControlPtr control, const ControlType type)
{
    assert(control != 0);
    assert(type < CONTROL_TYPE_COUNT);

    Control *parent = ((Control*)control)->parent;

    switch (type)
    {
    case CONTROL_TYPE_CANVAS:
        memset(control, 0, sizeof(CanvasControl));
        break;
    case CONTROL_TYPE_VERTICAL_STACK:
        memset(control, 0, sizeof(VerticalStackControl));
        break;
    case CONTROL_TYPE_HORIZONTAL_STACK:
        memset(control, 0, sizeof(HorizontalStackControl));
        break;
    case CONTROL_TYPE_IMAGE:
        memset(control, 0, sizeof(ImageControl));
        break;
    case CONTROL_TYPE_LABEL:
        memset(control, 0, sizeof(LabelControl));
        break;
    default:
        break;
    }

    ((Control*)control)->type = type;
    ((Control*)control)->parent = parent;
}

void control_set_visibility(ControlPtr control, const ControlVisibility visibility)
{
    Control *casted_control = control;
    casted_control->visibility = visibility;
    control_update_transform(casted_control);
}

void control_set_horizontal_anchor(ControlPtr control, const ControlHorizontalAnchor anchor)
{
    Control *casted_control = control;
    casted_control->horizontal_anchor = anchor;
    control_update_transform(casted_control);
}

void control_set_vertical_anchor(ControlPtr control, const ControlVerticalAnchor anchor)
{
    Control *casted_control = control;
    casted_control->vertical_anchor = anchor;
    control_update_transform(casted_control);
}

void control_set_transform(ControlPtr control, const ControlTransform transform)
{
    Control *casted_control = control;
    casted_control->transform = transform;
    control_update_transform(casted_control);
}

void control_set_pivot(ControlPtr control, const Vec2f pivot)
{
    assert(pivot.x >= 0.f && pivot.x <= 1.f && pivot.y >= 0.f && pivot.y <= 1.f);

    Control *casted_control = control;
    casted_control->pivot = pivot;
    control_update_transform(casted_control);
}

void control_set_hovered_event(ControlPtr control, const Event hovered_event)
{
    Control *casted_control = control;
    casted_control->hovered_event = hovered_event;
    control_update_transform(casted_control);
}

void control_set_unhovered_event(ControlPtr control, const Event unhovered_event)
{
    Control *casted_control = control;
    casted_control->unhovered_event = unhovered_event;
    control_update_transform(casted_control);
}

void control_set_clicked_event(ControlPtr control, const Event clicked_event)
{
    Control *casted_control = control;
    casted_control->clicked_event = clicked_event;
    control_update_transform(casted_control);
}

static void canvas_render(const Control* control, UIRenderer *renderer);
static void image_render(const Control* control, UIRenderer *renderer);
static void label_render(const Control* control, UIRenderer *renderer);

typedef void (*RenderFunc)(const Control*, UIRenderer*);
static const RenderFunc render_funcs[] = {
    canvas_render,
    canvas_render,
    canvas_render,
    image_render,
    label_render
};

void control_render(const ControlPtr control, UIRenderer *renderer)
{
    assert(control != 0);

    const Control *casted_control = control;
    assert(casted_control->type < CONTROL_TYPE_COUNT);

    if(casted_control->visibility != CONTROL_VISIBILITY_VISIBLE)
    {
        return;
    }

    return render_funcs[(int)casted_control->type](casted_control, renderer);
}

void canvas_render(const Control* control, UIRenderer *renderer)
{
    const CanvasControl *canvas = (CanvasControl*)control;
    for(uint32_t i = 0; i < canvas->children_count; ++i)
    {
        control_render(canvas->children[i], renderer);
    }
}

void image_render(const Control* control, UIRenderer *renderer)
{
    ImageControl *image = (ImageControl*)control;

    if(image->sprite.texture == 0)
    {
        return;
    }

    uirenderer_push_cmd(
        renderer, 
        image->sprite.texture, 
        control->absolute_position,
        control->absolute_size,
        image->sprite.rect, 
        image->sprite.color);
}

void label_render(const Control* control, UIRenderer *renderer)
{
    const LabelControl* label = (LabelControl*)control;
    if(label->text.const_str == 0) 
    {
        return;
    }

    const uint32_t textLength = strlen(label->text.const_str);
    
    const float scale = (float)label->text.size / (float)label->text.font->size;

    Vec2f position = control->absolute_position;
    const Vec2f size = mul_scalar_v2f(Vec2i_to_f(label->text.font->texture.sprite_size), scale);
    for(uint32_t i = 0; i < textLength; ++i) 
    {
        const char character = label->text.const_str[i];
        const Vec4f spriteRect = texture_get_sprite_rect(&label->text.font->texture, (uint32_t)character);

        uirenderer_push_cmd(
            renderer, 
            &label->text.font->texture, 
            position,
            size,
            spriteRect, 
            label->text.color);

        position.x += font_get_char_advance(label->text.font, character) * scale;
    }
}

void canvas_control_set_children(ControlPtr canvas, ControlPtr *children, const uint32_t count)
{
    CanvasControl *control = canvas;
    control->children = children;
    control->children_count = count;

    for(uint32_t i = 0; i < control->children_count; ++i)
    {
        Control *child = (Control*)control->children[i];
        child->parent = (Control*)canvas;
    }
}

void vertical_stack_control_set_spacing(ControlPtr stack, uint32_t spacing)
{
    VerticalStackControl *control = (VerticalStackControl*)stack;
    control->spacing = spacing;
}

void vertical_stack_control_set_child_anchor(ControlPtr stack, ControlHorizontalAnchor anchor)
{
    VerticalStackControl *control = (VerticalStackControl*)stack;
    control->child_horizontal_anchor = anchor;
}

void horizontal_stack_control_set_spacing(ControlPtr stack, uint32_t spacing)
{
    HorizontalStackControl *control = (HorizontalStackControl*)stack;
    control->spacing = spacing;
}

void horizontal_stack_control_set_child_anchor(ControlPtr stack, ControlVerticalAnchor anchor)
{
    HorizontalStackControl *control = (HorizontalStackControl*)stack;
    control->child_vertical_anchor = anchor;
}

void image_control_set_sprite(ControlPtr image, const ImageSprite sprite)
{
    ImageControl *control = (ImageControl*)image;
    control->sprite = sprite;
}

void label_control_set_text(ControlPtr label, const LabelText text)
{
    LabelControl *control = (LabelControl*)label;
    control->text = text;
}

void label_control_set_str(ControlPtr label, char *str)
{
    LabelControl *control = (LabelControl*)label;
    control->text.str = str;
}

void label_control_set_const_str(ControlPtr label, const char *const_str)
{
    LabelControl *control = (LabelControl*)label;
    control->text.const_str = const_str;
}

typedef struct UIRenderInstanceData
{
    Vec2f position;
    Vec2f size;
    Vec4f rect;
    Color color;
} UIRenderInstanceData;

void uirenderer_push_cmd(UIRenderer *renderer, Texture *texture, const Vec2f position, const Vec2f size, const Vec4f rect, const Color color)
{
    RenderCmd cmd;
    cmd.shader = renderer->shader;
    cmd.mesh = renderer->mesh;
    cmd.texture = texture;
    
    const UIRenderInstanceData data = {
        .position = position,
        .size = size,
        .rect = rect,
        .color = color
    };

    cmd.data = arena_push(renderer->basic_renderer.arena, sizeof(UIRenderInstanceData));
    ((UIRenderInstanceData*)cmd.data)[0] = data; 

    cmd.count = 1;

    renderer_push_cmd(&renderer->basic_renderer, &cmd);
}

void user_interface_init(UserInterface *user_interface, Engine *engine, Arena *arena)
{
    assert(user_interface != 0);
    assert(engine != 0);
    assert(arena != 0);

    user_interface->engine = engine;
    user_interface->arena = arena;
    user_interface->window_size = user_interface->engine->window.config.size;

    // render_target_create(user_interface->window_size, false);
    renderer_init(&user_interface->renderer.basic_renderer, user_interface->arena, sizeof(UIRenderInstanceData), 100, false);

    user_interface->renderer.shader = resource_manager_find(
        &engine->resource_manager,
        guid_create("S_UserInterface"));
    assert(user_interface->renderer.shader != 0);

    user_interface->renderer.mesh = resource_manager_find(
        &engine->resource_manager,
        guid_create("M_Plane"));
    assert(user_interface->renderer.mesh != 0);

    user_interface->widget_head = 0;
    user_interface->widget_tail = 0;
}

void user_interface_deinit(UserInterface *user_interface)
{
    assert(user_interface != 0);

    renderer_deinit(&user_interface->renderer.basic_renderer);
    // render_target_destroy(&user_interface->render_target);
}

void user_interface_push_widget(UserInterface *user_interface, ControlPtr widget)
{
    assert(user_interface != 0);
    assert(widget != 0);

    WidgetListElement *widget_list_element = arena_push(user_interface->arena, sizeof(WidgetListElement));
    widget_list_element->widget = widget;
    widget_list_element->previous = user_interface->widget_tail;
    widget_list_element->next = 0;

    if(user_interface->widget_tail != 0)
    {
        user_interface->widget_tail->next = widget_list_element;
    }
    user_interface->widget_tail = widget_list_element;

    if(user_interface->widget_head == 0) 
    {
        user_interface->widget_head = widget_list_element;
    }

    widget_list_element->widget->base.parent = 0;
    control_set_transform(widget_list_element->widget, 
            (ControlTransform){ 
                .point = (ControlTransformPoint){
                    .pos_x = 0.f, 
                    .pos_y = 0.f, 
                    .width = user_interface->window_size.x, 
                    .height = user_interface->window_size.y
                }
        });
}

void user_interface_pop_widget(UserInterface *user_interface, const ControlPtr widget)
{
    assert(user_interface != 0);
    assert(widget != 0);
    assert(user_interface->widget_tail != 0);
    assert(user_interface->widget_tail->widget == widget);

    WidgetListElement *widget_list_element = user_interface->widget_tail;

    if(user_interface->widget_tail->previous != 0)
    {
        user_interface->widget_tail->previous->next = 0;
    }

    user_interface->widget_tail =  user_interface->widget_tail->previous;
    if(user_interface->widget_tail == 0)
    {
        user_interface->widget_head = 0;
    }

    arena_pop(user_interface->arena, widget_list_element);
}

static bool is_window_resized(UserInterface* user_interface)
{
    return !equals_v2i(user_interface->window_size, user_interface->engine->window.config.size);
}

static void handle_window_size_change(UserInterface* user_interface)
{
    user_interface->window_size = user_interface->engine->window.config.size;
    // render_target_resize(&user_interface->render_target, user_interface->window_size);

    WidgetListElement *widget_list_element = user_interface->widget_head;
    while(widget_list_element != 0) 
    {
        control_set_transform(widget_list_element->widget, 
            (ControlTransform){ 
                .point = (ControlTransformPoint){
                    .pos_x = 0.f, 
                    .pos_y = 0.f, 
                    .width = user_interface->window_size.x, 
                    .height = user_interface->window_size.y
                }
        });

        widget_list_element = widget_list_element->next;
    }
}

static void update_hover_state(UserInterface* user_interface)
{
    const Vec2f mousePosition = input_get_mouse_position(&user_interface->engine->input);

    WidgetListElement *widget_list_element = user_interface->widget_tail;
    while(widget_list_element != 0) 
    {
        control_updade_hover_state(&widget_list_element->widget->base, &mousePosition);
        widget_list_element = widget_list_element->previous;
    }
}

static void process_input(UserInterface* user_interface)
{
    const bool clicked = input_is_mouse_button_down(&user_interface->engine->input, MOUSE_LEFT);
    if(!clicked) 
    {
        return;
    }

    WidgetListElement *widget_list_element = user_interface->widget_tail;    
    while(widget_list_element != 0) 
    {
        if(control_process_input(&widget_list_element->widget->base)) 
        {
            return;
        }
        widget_list_element = widget_list_element->previous;
    }
}

void user_interface_update(UserInterface *user_interface)
{
    assert(user_interface != 0);

    if(is_window_resized(user_interface))
    {
        handle_window_size_change(user_interface);
    }

    update_hover_state(user_interface);
    process_input(user_interface);
}

void user_interface_draw(UserInterface *user_interface)
{
    assert(user_interface != 0);

    // render_target_bind(&user_interface->render_target);
    // render_target_clear(&user_interface->render_target);

    WidgetListElement *widget_list_element = user_interface->widget_tail;
    while(widget_list_element != 0) 
    {
        control_render(widget_list_element->widget, &user_interface->renderer);

        widget_list_element = widget_list_element->previous;
    }

    renderer_render(&user_interface->renderer.basic_renderer);
    renderer_flush(&user_interface->renderer.basic_renderer);

    // render_target_blit_buffer(&user_interface->render_target, 0, user_interface->window_size);
}
