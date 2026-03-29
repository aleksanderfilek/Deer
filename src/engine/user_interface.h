#ifndef USER_INTERFACE_H_
#define USER_INTERFACE_H_

#include "color.h"
#include "event.h"
#include "math.h"

#include <stdint.h>

typedef enum ControlType 
{
    CONTROL_TYPE_CANVAS = 0,
    CONTROL_TYPE_VERTICAL_STACK,
    CONTROL_TYPE_HORIZONTAL_STACK,
    CONTROL_TYPE_IMAGE,
    CONTROL_TYPE_LABEL,
    CONTROL_TYPE_COUNT
} ControlType;

typedef enum ControlHorizontalAnchor 
{
    CONTROL_HORIZONTAL_ANCHOR_LEFT = 0,
    CONTROL_HORIZONTAL_ANCHOR_CENTER,
    CONTROL_HORIZONTAL_ANCHOR_RIGHT,
    CONTROL_HORIZONTAL_ANCHOR_STRETCH
} ControlHorizontalAnchor;

typedef enum ControlVerticalAnchor 
{
    CONTROL_VERTICAL_ANCHOR_TOP = 0,
    CONTROL_VERTICAL_ANCHOR_CENTER,
    CONTROL_VERTICAL_ANCHOR_BOTTOM,
    CONTROL_VERTICAL_ANCHOR_STRETCH
} ControlVerticalAnchor;

typedef enum ControlVisibility 
{
    CONTROL_VISIBILITY_VISIBLE = 0,
    CONTROL_VISIBILITY_HIDDEN,
    CONTROL_VISIBILITY_COLLAPSED
} ControlVisibility;

typedef struct Control Control;

typedef struct ControlEventArgs
{
    Control *caller;
} ControlEventArgs;

typedef struct ControlTransformPoint
{
    float pos_x;
    float pos_y;
    float width;
    float height;
} ControlTransformPoint;

typedef struct ControlTransformStretch
{
    float bottom;
    float left;
    float right;
    float top;
} ControlTransformStretch;

typedef union ControlTransform
{
    ControlTransformPoint point;
    ControlTransformStretch stretch;
} ControlTransform;

typedef void* ControlPtr;

typedef struct Control 
{
    ControlType type;
    ControlVisibility visibility;
    ControlHorizontalAnchor horizontal_anchor;
    ControlVerticalAnchor vertical_anchor;
    ControlTransform transform;

    Vec2f pivot;
    Control* parent;

    Vec2f absolute_position;
    Vec2f absolute_size;
    
    bool hovered;
    Event hovered_event;
    Event unhovered_event;
    Event clicked_event;
} Control;

void control_init(ControlPtr control, const ControlType type);
void control_set_visibility(ControlPtr control, const ControlVisibility visibility);
void control_set_horizontal_anchor(ControlPtr control, const ControlHorizontalAnchor anchor);
void control_set_vertical_anchor(ControlPtr control, const ControlVerticalAnchor anchor);
void control_set_transform(ControlPtr control, const ControlTransform transform);
void control_set_pivot(ControlPtr control, const Vec2f pivot); 
void control_set_hovered_event(ControlPtr control, const Event hovered_event);
void control_set_unhovered_event(ControlPtr control, const Event unhovered_event);
void control_set_clicked_event(ControlPtr control, const Event clicked_event);

//typedef struct SpriteRenderer SpriteRenderer;
// void DrawControl(const Control* control, const SpriteRenderer* renderer);

typedef struct CanvasControl 
{
    Control base;
    ControlPtr *children;
    uint32_t children_count;
} CanvasControl;

void canvas_control_set_children(ControlPtr canvas, ControlPtr *children, const uint32_t count);

typedef struct VerticalStackControl 
{
    CanvasControl base;
    uint32_t spacing;
    ControlHorizontalAnchor child_horizontal_anchor;
} VerticalStackControl;

void vertical_stack_control_set_spacing(ControlPtr stack, uint32_t spacing);

typedef struct HorizontalStackControl 
{
    CanvasControl base;
    uint32_t spacing;
    ControlVerticalAnchor child_vertical_anchor;
} HorizontalStackControl;

void horizontal_stack_control_set_spacing(ControlPtr stack, uint32_t spacing);

typedef struct Texture Texture;

typedef struct ImageSprite
{
    Texture *texture;
    Vec4f rect;
    Color color;
} ImageSprite;

typedef struct ImageControl 
{
    Control base; 
    ImageSprite sprite;
} ImageControl;

void image_control_set_sprite(ControlPtr image, const ImageSprite sprite);

typedef struct Font Font;

typedef struct LabelText
{
    Font *font;
    uint32_t size;
    union
    {
        char *str;
        const char *const_str;
    };
    Color color;
} LabelText;

typedef struct LabelControl 
{
    Control base; 
    LabelText text;
} LabelControl;

void label_control_set_text(ControlPtr label, const LabelText text);
void label_control_set_str(ControlPtr label, char *str);
void label_control_set_const_str(ControlPtr label, const char *const_str);

typedef struct Engine Engine;

typedef struct WidgetListElement WidgetListElement;
typedef struct WidgetListElement 
{
    CanvasControl *widget;
    WidgetListElement *next;
    WidgetListElement *previous;
} WidgetListElement;

typedef struct Arena Arena;

typedef struct UserInterface 
{
    Engine *engine;
    Arena *arena;
    //SpriteRenderer renderer;
    Vec2i window_size;

    WidgetListElement *widget_head;
    WidgetListElement *widget_tail;
} UserInterface;

void user_interface_init(UserInterface* user_interface, Engine* engine, Arena *arena);
void user_interface_deinit(UserInterface* user_interface);

void user_interface_push_widget(UserInterface* user_interface, CanvasControl* widget);
void user_interface_pop_widget(UserInterface* user_interface, const CanvasControl* widget);

void user_interface_update(UserInterface* user_interface);
void user_interface_draw(const UserInterface* user_interface);

#endif