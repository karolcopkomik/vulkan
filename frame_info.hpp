#pragma once

#include "camera.hpp"

#include <vulkan/vulkan.h>

namespace vw
{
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
