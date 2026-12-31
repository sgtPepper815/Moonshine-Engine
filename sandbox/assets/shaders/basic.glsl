#type vertex
#version 450 core

layout(location = 0) in vec2 aPosition;
layout(location = 1) in vec4 aColor;

layout(std140, binding = 0) uniform Camera
{
    mat4 uViewProjection;
};

out vec4 vColor;

void main()
{
    vColor = aColor;
    gl_Position = uViewProjection * vec4(aPosition, 0.0, 1.0);
}

#type fragment
#version 450 core

in vec4 vColor;

layout(location = 0) out vec4 oColor;

uniform vec4 uTint;

void main()
{
    oColor = vColor * uTint;
}
