#version 450

layout(location = 0) in vec3 fragColor;
layout(location = 1) in vec3 fragPosWorld;
layout(location = 2) in vec3 fragNormalWorld;

layout(location = 0) out vec4 outColor;


layout(push_constant) uniform Push
{
    mat4 modelMatrix;
    mat4 normalMatrix;
} push;

layout(set = 0,binding = 0) uniform GlobalUbo
{
    mat4 projectionMatrix;
    mat4 ViewMatrix;
    vec4 ambientLightColor;
    vec3 lightPos;
    vec4 color;
} ubo;

void main()
{
    vec3 directionTolight = ubo.lightPos - fragPosWorld;

    float a = 1/dot(directionTolight,directionTolight);

    vec3 lightColor = ubo.color.rgb * ubo.color.w * a;

    vec3 ambient = ubo.ambientLightColor.rgb * ubo.ambientLightColor.w;

    vec3 diffuseLight = lightColor * max(dot(normalize(fragNormalWorld),normalize(directionTolight)),0);

    outColor = vec4((diffuseLight+ ambient)*fragColor, 1.0);
}