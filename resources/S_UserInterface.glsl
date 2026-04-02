#vertex
#version 450
layout (location = 0) in vec3 v_position;
layout (location = 1) in vec3 v_normals;
layout (location = 2) in vec2 v_texCoords;

layout (std140, binding = 0) uniform Window
{
	vec2 WindowSize;
};

struct PerObjectData {
    vec2 position;
    vec2 size;
    vec4 rect;
    vec4 color;
};

layout (std430, binding = 2) restrict readonly buffer PerObjectSSBO
{
    PerObjectData o[];
};

out VS_OUT
{
    vec2 TexCoords;
    vec4 Color;
} vs_out;

void main()
{
    const vec2 obj_pos = o[gl_InstanceID].position;
    const vec2 obj_size = o[gl_InstanceID].size;
    const vec4 obj_rect = o[gl_InstanceID].rect;
    const vec4 obj_color = o[gl_InstanceID].color;

    vec2 pixelPosition;
    pixelPosition.x = v_position.x * obj_size.x + obj_pos.x;
    pixelPosition.y = v_position.y * obj_size.y + obj_pos.y;
    float x = (pixelPosition.x * 2.0 / WindowSize.x) - 1;
    float y = (pixelPosition.y * (-2.0) / WindowSize.y) + 1;
    gl_Position = vec4(x, y, 0.0, 1.0);

    vec2 texCoords;
    texCoords.x = v_position.x * obj_rect.z + obj_rect.x;
    texCoords.y = v_position.y * obj_rect.w + obj_rect.y;
    vs_out.TexCoords = texCoords;
    
    vs_out.Color = obj_color;
}

#fragment
#version 450
layout (location = 0) out vec4 o_Color;

uniform sampler2D baseTexture;

in VS_OUT
{
    vec2 TexCoords;
    vec4 Color;
} fs_in;

void main()
{
	o_Color = texture(baseTexture, fs_in.TexCoords) * fs_in.Color;
}
