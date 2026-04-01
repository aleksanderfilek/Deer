#vertex
#version 420 core
layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normals;
layout (location = 2) in vec2 uvs;

out vec2 texCoords;

void main()
{
    gl_Position = vec4(position, 1.0);
    texCoords = uvs;
}

#fragment
#version 420 core
layout (location = 0) out vec4 o_Color;

in vec2 texCoords;

uniform sampler2D baseTexture;

void main()
{
    o_Color = texture(baseTexture, texCoords);
}
