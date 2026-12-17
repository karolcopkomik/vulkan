#pragma once

#include "camera.hpp"

#include <vulkan/vulkan.h>

namespace vw
{
    
    #define MAX_LIGHTS 10

    struct PoinLight
    {
        glm::vec3 position{};
        glm::vec3 color{};

    };

    struct GlobalUbo
    {
        glm::mat4 projection{1.f};
        glm::mat4 View{1.f};
        glm::vec4 ambientLightColor={1.f,1.f,1.f,0.02f};
        glm::vec3 lightPos{-1.f};
        PointLight lights[MAX_LIGHTS];
        int numb_of_lights;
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
