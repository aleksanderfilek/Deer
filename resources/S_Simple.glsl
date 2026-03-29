#vertex
#version 420 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normals;
layout (location = 2) in vec2 uvs;

void main()
{
    gl_Position = vec4(position, 1.0);
}

#fragment
#version 420 core
layout (location = 0) out vec4 o_Color;

void main()
{
    o_Color = vec4(1.0, 0.0, 0.0, 1.0);
}
