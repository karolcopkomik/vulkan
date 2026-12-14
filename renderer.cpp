#include "renderer.hpp"

namespace vw
{

        void Renderer::reCreateSwapChain()
        {
            auto extent = window.getExtent();
            while (extent.width == 0 || extent.height ==0)
            {
                extent = window.getExtent();
                glfwWaitEvents();
            }

            vkDeviceWaitIdle(device.device());

            if (!commandBuffers.empty())
            {
                freeComandBufers();
            }

            if(swapChain == nullptr)
            {
                swapChain = std::make_unique<SwapChain>(device,extent);
            }
            else
            {
                std::shared_ptr<SwapChain> oldSwapChain = std::move(swapChain);
                swapChain = std::make_unique<SwapChain>(device,extent , oldSwapChain);

                if(!oldSwapChain->compareSwapChainFormats(*swapChain))
                {
                    throw std::runtime_error("SwapChain format has changed");
                }
            }

            createCommandBuffers();
        };

        void Renderer::createCommandBuffers()
        {
            commandBuffers.resize(SwapChain::MAX_FRAMES_IN_FLIGHT);

            VkCommandBufferAllocateInfo allocInfo{};
            allocInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
            allocInfo.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;
            allocInfo.commandPool = device.getCommandPool();
            allocInfo.commandBufferCount = static_cast<uint32_t>(commandBuffers.size());

            if (vkAllocateCommandBuffers(device.device(), &allocInfo, commandBuffers.data()) != VK_SUCCESS)
            {
                throw std::runtime_error("failed to allocate command buffers!");
            }

            
        };

        void Renderer::freeComandBufers()
        {
            vkFreeCommandBuffers(
                device.device(),
                device.getCommandPool(),
                static_cast<uint32_t>(commandBuffers.size()),
                commandBuffers.data());
            commandBuffers.clear();
        };
        

        Renderer::Renderer(Window &window,Device &device) : window{window}, device{device}
        {
            reCreateSwapChain();
        }

        Renderer::~Renderer()
        {
            freeComandBufers();
        }

        VkCommandBuffer Renderer::beginFrame()
        {
            assert(!isFrameStarted && "Cannot call beginFrame while already in progress");
            auto result = swapChain->acquireNextImage(&currentImageIndex);

            if(result == VK_ERROR_OUT_OF_DATE_KHR)
            {
                reCreateSwapChain();
                return nullptr;
            }

            if (result != VK_SUCCESS && result != VK_SUBOPTIMAL_KHR)
            {
                throw std::runtime_error("failed to acquire swap chain image!");
            }

            isSwapChainSuboptimal = result == VK_SUBOPTIMAL_KHR;
            isFrameStarted = true;

            auto commandBuffer = getCurrentCommandBuffer();

            VkCommandBufferBeginInfo beginInfo{};
            beginInfo.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
            beginInfo.flags = 0;
            beginInfo.pInheritanceInfo = nullptr;

            if (vkBeginCommandBuffer(commandBuffer, &beginInfo) != VK_SUCCESS)
            {
                throw std::runtime_error("failed to begin recording command buffer!");
            }

            return commandBuffer;

        };
        void Renderer::endFrame()
        {
            assert(isFrameStarted && "Cannot call endFrame while it is not in process");
            auto commandBuffer = getCurrentCommandBuffer();

            if (vkEndCommandBuffer(commandBuffer) != VK_SUCCESS)
            {
                throw std::runtime_error("failed to record command buffer!");
            }

            auto result = swapChain->submitCommandBuffers(&commandBuffer, &currentImageIndex);

            if(result == VK_ERROR_OUT_OF_DATE_KHR || result == VK_SUBOPTIMAL_KHR ||
               window.wasResized() || isSwapChainSuboptimal)
            {
                window.resetWindowResizedFlag();
                isFrameStarted = false;
                isSwapChainSuboptimal = false;
                reCreateSwapChain();
                return;
            }

            if (result != VK_SUCCESS)
            {
                throw std::runtime_error("failed to submit command buffer!");
            }

            isFrameStarted = false;
            isSwapChainSuboptimal = false;
            currentFrameIndex = (currentFrameIndex+1)%SwapChain::MAX_FRAMES_IN_FLIGHT;
        };

        void Renderer::beginSwapChainRenderPass(VkCommandBuffer commandBuffer)
        {
            assert(isFrameStarted && "Cannot call beginSwapChainRenderPass if frame is not in progress");
            assert((commandBuffer == getCurrentCommandBuffer()) && "Cannot begin render pass on commandBuffer frome a diffrent frame");

            VkRenderPassBeginInfo renderPassInfo{};
            renderPassInfo.sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO;
            renderPassInfo.renderPass = swapChain->getRenderPass();
            renderPassInfo.framebuffer = swapChain->getFrameBuffer(currentImageIndex);
            renderPassInfo.renderArea.offset = {0, 0};
            renderPassInfo.renderArea.extent = swapChain->getSwapChainExtent();

            std::array<VkClearValue, 2> clearValues{};
            clearValues[0].color = {0.01f, 0.01f, 0.01f, 1.0f};
            clearValues[1].depthStencil = {1.0f, 0};
            renderPassInfo.clearValueCount = 2;
            renderPassInfo.pClearValues = clearValues.data();

            vkCmdBeginRenderPass(commandBuffer, &renderPassInfo, VK_SUBPASS_CONTENTS_INLINE);


            VkViewport viewPort{};
            viewPort.x = 0.0f;
            viewPort.y = 0.0f;
            viewPort.width = static_cast<float>(swapChain->getSwapChainExtent().width);
            viewPort.height = static_cast<float>(swapChain->getSwapChainExtent().height);
            viewPort.minDepth = 0.0f;
            viewPort.maxDepth = 1.0f;
            VkRect2D scissor{{0, 0}, swapChain->getSwapChainExtent()};
            vkCmdSetViewport(commandBuffer, 0, 1, &viewPort);
            vkCmdSetScissor(commandBuffer, 0, 1, &scissor);

        };
        void Renderer::endSwapChainRenderPass(VkCommandBuffer commandBuffer)
        {
            assert(isFrameStarted && "Cannot call endSwapChainRenderPass if frame is not in progress");
            assert((commandBuffer == getCurrentCommandBuffer()) && "Cannot end render pass on commandBuffer frome a diffrent frame");
            vkCmdEndRenderPass(commandBuffer);
        };
};