#include "Window.hpp"
#include "device.hpp"
#include "swap_chain.hpp"
#include <glm/gtc/constants.hpp>

#include <memory>
#include <stdexcept>
#include <cassert>

namespace vw
{
    class Renderer
    {
    private:
        Window& window;
        Device& device;
        std::unique_ptr<SwapChain> swapChain;
        std::vector<VkCommandBuffer> commandBuffers;

        void createCommandBuffers();

        void freeComandBufers();

        void reCreateSwapChain();

        uint32_t currentImageIndex = 0;

        int currentFrameIndex = 0;

        bool isFrameStarted = false;
        bool isSwapChainSuboptimal = false;

        
        
        public:

        VkCommandBuffer beginFrame();
        void endFrame();

        void beginSwapChainRenderPass(VkCommandBuffer commandBuffer);
        void endSwapChainRenderPass(VkCommandBuffer commandBuffer);

        bool isFrameInProgres() const {return isFrameStarted;};

        int getFrameIndex(){assert(isFrameStarted && "Cannot get frame index when frame is not in process");return currentFrameIndex;}

        VkRenderPass getSwapChainRenderPass() const {return swapChain->getRenderPass();};

        float getAspectRatio() const { return swapChain->extentAspectRatio(); };

        VkCommandBuffer getCurrentCommandBuffer()
        {
            assert(isFrameStarted && "Cannot get command Buffer when frame not in progress");
            return commandBuffers[currentFrameIndex];
        };

        Renderer(Window &window, Device &device);

        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;
    };
}