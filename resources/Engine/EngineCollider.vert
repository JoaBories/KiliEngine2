#version 330 core
layout(location = 0) in vec3 vPos;
layout(location = 2) in vec2 vUv;

uniform mat4 uTransform;
uniform mat4 uViewProjMatrix;

out vec2 uv;

void main()
{
    gl_Position = uViewProjMatrix * uTransform * vec4(vPos, 1.0);
    uv = vUv;
}