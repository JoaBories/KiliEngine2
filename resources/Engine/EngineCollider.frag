#version 330 core

out vec4 outColor;

uniform vec4 uColor;

in vec2 uv;

void main()
{
    vec2 border = abs(uv - 0.5f);
    if (border.x < 0.49f && border.y < 0.49f)
    {
        discard;
    }
    
    outColor = uColor;
}