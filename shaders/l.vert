#version 450

const vec2 OFFSETS[6] = vec2[](
  vec2(-1.0, -1.0),
  vec2(-1.0, 1.0),
  vec2(1.0, -1.0),
  vec2(1.0, -1.0),
  vec2(-1.0, 1.0),
  vec2(1.0, 1.0)
);

layout(location = 0) out vec2 fragOffset;

layout(set = 0,binding = 0) uniform GlobalUbo
{
    mat4 projectionMatrix;
    mat4 ViewMatrix;
    vec4 ambientLightColor;
    vec3 lightPos;
    vec4 color;
} ubo;

const float LightRadius = 0.1;


void main()
{
    fragOffset = OFFSETS[gl_VertexIndex];
    vec3 cameraRightWorld = vec3(ubo.ViewMatrix[0][0],ubo.ViewMatrix[1][0],ubo.ViewMatrix[2][0]);
    vec3 cameraUpWorld = vec3(ubo.ViewMatrix[0][1],ubo.ViewMatrix[1][1],ubo.ViewMatrix[2][1]);

    vec3 positionWorld = ubo.lightPos.xyz + (LightRadius * fragOffset.x * cameraRightWorld) + (LightRadius * fragOffset.y * cameraUpWorld);

    gl_Position = ubo.projectionMatrix * ubo.ViewMatrix * vec4(positionWorld,1);

}