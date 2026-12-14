#include "Pipeline.hpp"
#include "device.hpp"
#include "game_object.hpp"
#include "camera.hpp"
#include <glm/gtc/constants.hpp>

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


        void createPipelinelayout();

        void createPipeline(VkRenderPass renderPass);
        
        public:

        void renderGameObjects(VkCommandBuffer commandBuffer , std::vector<GameObject> &gameObjects , const Camera &camera);

        RenderSystem(Device &device,VkRenderPass renderPass);

        ~RenderSystem();

        RenderSystem(const RenderSystem&) = delete;
        RenderSystem& operator=(const RenderSystem&) = delete;

    };
};