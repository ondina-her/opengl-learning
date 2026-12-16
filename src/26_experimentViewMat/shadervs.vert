#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 2) in vec2 aTexCoord;

out vec2 ourTexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    //experiment with view matrix
    gl_Position = projection * view * model * vec4(aPos, 1.0);//multiply from right to left, first model, then view, then projection
    ourTexCoord = aTexCoord;
}

