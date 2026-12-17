#include "../Pipeline.hpp"
#include "../device.hpp"
#include "../game_object.hpp"
#include "../camera.hpp"
#include "../frame_info.hpp"
#include <glm/gtc/constants.hpp>

#include <memory>
#include <stdexcept>

namespace vw
{

    class PointLightSystem
    {
    private:
        Device& device;
        std::unique_ptr<Pipeline> pipeline;
        VkPipelineLayout pipelineLayout;
        std::vector<VkCommandBuffer> commandBuffers;


        void createPipelinelayout(VkDescriptorSetLayout globalSetLayout);

        void createPipeline(VkRenderPass renderPass);
        
        public:

        void update(FrameInfo &info, GlobalUbo &ubo);
        void render(FrameInfo &frameInfo);

        PointLightSystem(Device &device,VkRenderPass renderPass, VkDescriptorSetLayout globalSetLayout);

        ~PointLightSystem();

        PointLightSystem(const PointLightSystem&) = delete;
        PointLightSystem& operator=(const PointLightSystem&) = delete;

    };
};