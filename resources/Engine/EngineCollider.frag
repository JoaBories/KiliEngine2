#version 330 core

out vec4 outColor;

uniform vec4 uColor;

in vec2 uv;

void main()
{
    outColor = uColor;
}