#include "render_system.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

namespace vw
{

    struct SimplePushConstantData
    {
        glm::mat4 modelMatrix{1.f};
        glm::mat4 normalMatrix{1.f};
    };

        void RenderSystem::createPipelinelayout(VkDescriptorSetLayout globalSetLayout)
        {

            VkPushConstantRange pushConstantRange;
            pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
            pushConstantRange.offset = 0;
            pushConstantRange.size = sizeof(SimplePushConstantData);

            std::vector<VkDescriptorSetLayout> descriptorSetLayouts{globalSetLayout};
            
            VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
            pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
            pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
            pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
            pipelineLayoutInfo.pushConstantRangeCount = 1;
            pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

            if (vkCreatePipelineLayout(device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS)
            {
                throw std::runtime_error("failed to create pipeline layout!");
            }
        };

        void RenderSystem::createPipeline(VkRenderPass renderPass)
        {
            assert(pipelineLayout != nullptr && "Cannot  creat pipeline pipeline layout");
            PipelineConfigInfo pipelineConfig = Pipeline::defaultPipelineConfigInfo();
            pipelineConfig.renderPass = renderPass;
            pipelineConfig.pipelineLayout = pipelineLayout;
            pipeline = std::make_unique<Pipeline>(&device, "shaders/s.vert.spv", "shaders/s.frag.spv", pipelineConfig);
        };

        void RenderSystem::renderGameObjects(FrameInfo &frameInfo)
        {
            pipeline->bind(frameInfo.commandBuffer);

            vkCmdBindDescriptorSets(frameInfo.commandBuffer,VK_PIPELINE_BIND_POINT_GRAPHICS,pipelineLayout,0,1,&frameInfo.globalDescriptorSet,0,nullptr);

            for(auto& kv : frameInfo.gameObjects)
            {
                auto& obj = kv.second;
                if (!obj.model) continue;

                 SimplePushConstantData push{};
                    push.modelMatrix = obj.transform.mat4();
                    push.normalMatrix = obj.transform.normalMatrix();
                    vkCmdPushConstants(frameInfo.commandBuffer, pipelineLayout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT , 0 , sizeof(SimplePushConstantData), &push);
                    obj.model->bind(frameInfo.commandBuffer);
                    obj.model->Draw(frameInfo.commandBuffer);
            }
        };
        

        RenderSystem::RenderSystem(Device& device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout) : device{device}
        {
            createPipelinelayout(globalSetLayout);
            createPipeline(renderPass);
        }

        RenderSystem::~RenderSystem()
        {
            vkDeviceWaitIdle(device.device());
            if (!commandBuffers.empty())
            {
                vkFreeCommandBuffers(
                    device.device(),
                    device.getCommandPool(),
                    static_cast<uint32_t>(commandBuffers.size()),
                    commandBuffers.data());
            }
            pipeline.reset();
            vkDestroyPipelineLayout(device.device(), pipelineLayout, nullptr);

        }
};