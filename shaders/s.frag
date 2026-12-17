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

struct PointLight
{
    vec4 position;
    vec4 color;
};

layout(set = 0,binding = 0) uniform GlobalUbo
{
    mat4 projectionMatrix;
    mat4 ViewMatrix;
    mat4 invView;
    vec4 ambientLightColor;
    PointLight pointLights[10];
    int numLights;
} ubo;

const float POWER = 128.0;

void main()
{
    vec3 diffuseLight = ubo.ambientLightColor.xyz * ubo.ambientLightColor.w;
    vec3 specularLight = vec3(0.0);
    vec3 surfaceNormal = normalize(fragNormalWorld);

    vec3 cameraPosWorld = ubo.invView[3].xyz;
    vec3 viewDirections = normalize(cameraPosWorld - fragPosWorld); 

    for(int i = 0; i < ubo.numLights; i++)
    {
        PointLight light = ubo.pointLights[i];
        vec3 directionTolight = light.position.xyz - fragPosWorld;
        float a = 1/dot(directionTolight,directionTolight);

        directionTolight = normalize(directionTolight);

        float cosAng = max(dot(surfaceNormal,directionTolight),0);
        vec3 intence = light.color.rgb * light.color.w * a;

        diffuseLight += intence * cosAng;

        //specular
        vec3 halfAngle = normalize(directionTolight + viewDirections);
        float BlinnTerm = dot(surfaceNormal, halfAngle);
        BlinnTerm = clamp(BlinnTerm, 0 , 1);
        BlinnTerm = pow(BlinnTerm, POWER);
        specularLight+= intence * BlinnTerm;
    }

    outColor = vec4(diffuseLight*fragColor + specularLight * fragColor, 1.0);
}