#version 440 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;

uniform mat4 rotation;
uniform mat4 translation;
uniform mat4 scaling;

out vec3 color;

void main()
{
    gl_Position = scaling * translation * rotation *  vec4(aPos , 1.0);
    color = aColor;
}