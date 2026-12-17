#include "Window.hpp"
#include "device.hpp"
#include "renderer.hpp"
#include "game_object.hpp"
#include "systems/render_system.hpp"
#include <glm/gtc/constants.hpp>
#include "descriptors.hpp"

#include <memory>
#include <stdexcept>

namespace vw
{
    class app
    {
    private:
        int width = 800;
        int height = 600;
        Window window{width, height, "Vulkan Window"};
        Device device{window};
        Renderer renderer{window,device};
        std::unique_ptr<SwapChain> swapChain;
        std::vector<VkCommandBuffer> commandBuffers;
        GameObject::Map gameObjects;
        std::unique_ptr<DescriptorPool> globalPool{};

        void loadGameObjects();

        public:

        app();

        ~app();

        app(const app&) = delete;
        app& operator=(const app&) = delete;

        void run();
    };
};