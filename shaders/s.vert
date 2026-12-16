#version 450

layout(location = 0) in vec3 pos;

layout(location = 1) in vec3 col;

layout(location = 2) in vec3 normal;

layout(location = 3) in vec2 uv;

layout(location = 0) out vec3 fragColor;

layout(set = 0,binding = 0) uniform GlobalUbo
{
    mat4 projectionViewMatrix;
    vec4 ambientLightColor;
    vec3 lightPos;
    vec4 color;
} ubo;

layout(push_constant) uniform Push
{
    mat4 modelMatrix;
    mat4 normalMatrix;
} push;

void main()
{
    vec4 positionWorld = push.modelMatrix * vec4(pos,1);
    gl_Position = ubo.projectionViewMatrix * positionWorld;

    vec3 normalWorlSapce = normalize(mat3(push.normalMatrix)*normal);

    vec3 directionTolight = ubo.lightPos - positionWorld.xyz;

    float a = 1/dot(directionTolight,directionTolight);

    vec3 lightColor = ubo.color.rgb * ubo.color.w * a;

    vec3 ambient = ubo.ambientLightColor.rgb * ubo.ambientLightColor.w;

    vec3 diffuseLight = lightColor * max(dot(normalWorlSapce,directionTolight),0);


    

    fragColor = (diffuseLight+ ambient)*col;
}