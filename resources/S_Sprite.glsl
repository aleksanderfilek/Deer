#vertex
#version 430 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normals;
layout (location = 2) in vec2 uvs;

layout (std140, binding = 1) uniform Camera
{
    mat4 PerspectiveViewMat;
};

struct PerObjectData {
    vec4 Rect;
    vec2 Pos;
};

layout (std430, binding = 2) restrict readonly buffer PerObjectSSBO
{
    PerObjectData o[];
};

out vec2 texCoords;

void main()
{
    gl_Position = PerspectiveViewMat * (vec4(o[gl_InstanceID].Pos, 0.0, 0.0) + vec4(position, 1.0));

    vec4 rect = o[gl_InstanceID].Rect;
    vec2 coords;
    coords.x = uvs.x * rect.z + rect.x;
    coords.y = uvs.y * rect.w + rect.y;
    texCoords = coords;
}

#fragment
#version 430 core
layout (location = 0) out vec4 o_Color;

in vec2 texCoords;

uniform sampler2D baseTexture;

void main()
{
    o_Color = texture(baseTexture, texCoords);
}
