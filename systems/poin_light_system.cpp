#include "poin_light_system.hpp"
#include <map>

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

namespace vw
{

    
        struct PointLightPushConstants
        {
            glm::vec4 position{};
            glm::vec4 color{};
            float radius;
        };

        void PointLightSystem::createPipelinelayout(VkDescriptorSetLayout globalSetLayout)
        {

            VkPushConstantRange pushConstantRange;
            pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
            pushConstantRange.offset = 0;
            pushConstantRange.size = sizeof(PointLightPushConstants);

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

        void PointLightSystem::createPipeline(VkRenderPass renderPass)
        {
            assert(pipelineLayout != nullptr && "Cannot  creat pipeline pipeline layout");
            PipelineConfigInfo pipelineConfig = Pipeline::defaultPipelineConfigInfo();
            Pipeline::EnableAlphaBlending(pipelineConfig);
            pipelineConfig.renderPass = renderPass;
            pipelineConfig.pipelineLayout = pipelineLayout;
            pipeline = std::make_unique<Pipeline>(&device, "shaders/l.vert.spv", "shaders/l.frag.spv", pipelineConfig);
        };

        void PointLightSystem::update(FrameInfo &frameInfo, GlobalUbo &ubo)
        {

            int lightIndex = 0;
            for(auto& kv : frameInfo.gameObjects)
            {
                auto& obj = kv.second;
                if(obj.pointLight == nullptr) continue;
                if(lightIndex >= MAX_LIGHTS) break;

                ubo.lights[lightIndex].position = glm::vec4(obj.transform.translation,1.f);
                ubo.lights[lightIndex].color = glm::vec4(obj.color,obj.pointLight->lightIntensity);
                lightIndex++;
            }

            ubo.numLights = lightIndex;

        };

        void PointLightSystem::render(FrameInfo &frameInfo)
        {

            // sort lights
            std::map<float, GameObject::id_t> sorted;
            for(auto& kv : frameInfo.gameObjects)
            {
                auto& obj = kv.second;
                if(obj.pointLight == nullptr) continue;

                auto offset = frameInfo.camera.getPosition() - obj.transform.translation;
                float disSquared = glm::dot(offset, offset);
                sorted[disSquared] = obj.getId();

            }

            pipeline->bind(frameInfo.commandBuffer);

            vkCmdBindDescriptorSets(frameInfo.commandBuffer,VK_PIPELINE_BIND_POINT_GRAPHICS,pipelineLayout,0,1,&frameInfo.globalDescriptorSet,0,nullptr);

            for(auto it = sorted.rbegin();it!=sorted.rend();  ++it)
            {
                auto& obj = frameInfo.gameObjects.at(it->second);
                if(obj.pointLight == nullptr) continue;

                PointLightPushConstants push{};
                push.position = glm::vec4(obj.transform.translation,1.f);
                push.color = glm::vec4(obj.color,obj.pointLight->lightIntensity);
                push.radius = obj.transform.scale.x;
                vkCmdPushConstants(frameInfo.commandBuffer,pipelineLayout,VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,0,sizeof(PointLightPushConstants),&push);
                vkCmdDraw(frameInfo.commandBuffer, 6, 1, 0, 0);
            }

        };
        

        PointLightSystem::PointLightSystem(Device& device, VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout) : device{device}
        {
            createPipelinelayout(globalSetLayout);
            createPipeline(renderPass);
        }

        PointLightSystem::~PointLightSystem()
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