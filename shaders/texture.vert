#version 330 core
layout (location = 0) in vec3 pos;
layout (location = 1) in vec3 color;
layout (location = 2) in vec2 texCoord;

out vec3 ourColor;
out vec2 TexCoord;

uniform mat4 toWorldFromModel;
uniform mat4 toViewFromWorld;
uniform mat4 toClipFromView;

void main()
{
    gl_Position = toClipFromView * toViewFromWorld * toWorldFromModel * vec4(pos, 1.0);
    ourColor = color;
    TexCoord = texCoord;
}
