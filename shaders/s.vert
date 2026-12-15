#version 450

layout(location = 0) in vec3 pos;

layout(location = 1) in vec3 col;

layout(location = 2) in vec3 normal;

layout(location = 3) in vec2 uv;

layout(location = 0) out vec3 fragColor;

layout(push_constant) uniform Push
{
    mat4 transform;
    mat4 normalMatrix;
} push;

const vec3 dirL=normalize(vec3(1.0,-3.0,-1.0));
const float ambient = 0.02;

void main()
{
    gl_Position = push.transform * vec4(pos,1);

    vec3 normalWorlSapce = normalize(mat3(push.normalMatrix)*normal);

    float lI = ambient + max(dot(normalWorlSapce,dirL),0);

    fragColor = col * lI;
}