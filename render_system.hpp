#include "Pipeline.hpp"
#include "device.hpp"
#include "game_object.hpp"
#include "camera.hpp"
#include <glm/gtc/constants.hpp>
#include "frame_info.hpp"

#include <memory>
#include <stdexcept>

namespace vw
{
    class RenderSystem
    {
    private:
        Device& device;
        std::unique_ptr<Pipeline> pipeline;
        VkPipelineLayout pipelineLayout;
        std::vector<VkCommandBuffer> commandBuffers;


        void createPipelinelayout(VkDescriptorSetLayout globalSetLayout);

        void createPipeline(VkRenderPass renderPass);
        
        public:

        void renderGameObjects(FrameInfo &frameInfo , std::vector<GameObject> &gameObjects);

        RenderSystem(Device &device,VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout);

        ~RenderSystem();

        RenderSystem(const RenderSystem&) = delete;
        RenderSystem& operator=(const RenderSystem&) = delete;

    };
};