#version 330 core
layout(location = 0) in vec3 vPos;

uniform mat4 uTransform;
uniform mat4 uViewProjMatrix;

void main()
{
    gl_Position = uViewProjMatrix * uTransform * vec4(vPos, 1.0);
}