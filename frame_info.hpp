#pragma once

#include "camera.hpp"

#include <vulkan/vulkan.h>

namespace vw
{
    
    #define MAX_LIGHTS 10

    struct PointLight
    {
        glm::vec4 position{};
        glm::vec4 color{};
    };

    struct GlobalUbo
    {
        glm::mat4 projection{1.f};
        glm::mat4 View{1.f};
        glm::mat4 interseView{1.f};
        glm::vec4 ambientLightColor={1.f,1.f,1.f,0.02f};
        PointLight lights[MAX_LIGHTS];
        int numLights = 0;
    };

    struct FrameInfo
    {
        int frameIndex;
        float frameTime;
        VkCommandBuffer commandBuffer;
        Camera &camera;
        VkDescriptorSet globalDescriptorSet;
        GameObject::Map &gameObjects;
    };
    
} // namespace vw
