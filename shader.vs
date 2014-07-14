#version 330

layout (location = 0) in vec3 Position;
attribute vec3 v_color;

uniform mat4 gWVP;

out vec3 Color;

void main()
{
    gl_Position = gWVP * vec4(Position, 1.0);
    Color = v_color;
}