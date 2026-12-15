#include "render_system.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

namespace vw
{

    struct SimplePushConstantData
    {
        glm::mat4 transform{1.f};
        glm::mat4 normalMatrix{1.f};
    };

        void RenderSystem::createPipelinelayout()
        {

            VkPushConstantRange pushConstantRange;
            pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
            pushConstantRange.offset = 0;
            pushConstantRange.size = sizeof(SimplePushConstantData);

            
            VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
            pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
            pipelineLayoutInfo.setLayoutCount = 0;
            pipelineLayoutInfo.pSetLayouts = nullptr;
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

        void RenderSystem::renderGameObjects(VkCommandBuffer commandBuffer , std::vector<GameObject> &gameObjects, const Camera &camera)
        {
            pipeline->bind(commandBuffer);

            auto projectionView = camera.getProjection() * camera.getView();

            for(auto& obj : gameObjects)
            {
                 SimplePushConstantData push{};
                    auto modelMatrix = obj.transform.mat4();
                    push.transform = projectionView * modelMatrix;
                    push.normalMatrix = obj.transform.normalMatrix();
                    vkCmdPushConstants(commandBuffer, pipelineLayout, VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT , 0 , sizeof(SimplePushConstantData), &push);
                    obj.model->bind(commandBuffer);
                    obj.model->Draw(commandBuffer);
            }
        };
        

        RenderSystem::RenderSystem(Device& device, VkRenderPass renderPass) : device{device}
        {
            createPipelinelayout();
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