#include "app.hpp"
#include "camera.hpp"
#include "keyboard_handler.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <utility>
#include <chrono>

namespace vw
{
    std::unique_ptr<Model> createCubeModel(Device& device, glm::vec3 offset) {
    Model::Builder modelBuilder{};
    modelBuilder.vertices = {
        // left face (white)
        {{-.5f, -.5f, -.5f}, {.9f, .9f, .9f}},
        {{-.5f, .5f, .5f}, {.9f, .9f, .9f}},
        {{-.5f, -.5f, .5f}, {.9f, .9f, .9f}},
        {{-.5f, .5f, -.5f}, {.9f, .9f, .9f}},
    
        // right face (yellow)
        {{.5f, -.5f, -.5f}, {.8f, .8f, .1f}},
        {{.5f, .5f, .5f}, {.8f, .8f, .1f}},
        {{.5f, -.5f, .5f}, {.8f, .8f, .1f}},
        {{.5f, .5f, -.5f}, {.8f, .8f, .1f}},
    
        // top face (orange, remember y axis points down)
        {{-.5f, -.5f, -.5f}, {.9f, .6f, .1f}},
        {{.5f, -.5f, .5f}, {.9f, .6f, .1f}},
        {{-.5f, -.5f, .5f}, {.9f, .6f, .1f}},
        {{.5f, -.5f, -.5f}, {.9f, .6f, .1f}},
    
        // bottom face (red)
        {{-.5f, .5f, -.5f}, {.8f, .1f, .1f}},
        {{.5f, .5f, .5f}, {.8f, .1f, .1f}},
        {{-.5f, .5f, .5f}, {.8f, .1f, .1f}},
        {{.5f, .5f, -.5f}, {.8f, .1f, .1f}},
    
        // nose face (blue)
        {{-.5f, -.5f, 0.5f}, {.1f, .1f, .8f}},
        {{.5f, .5f, 0.5f}, {.1f, .1f, .8f}},
        {{-.5f, .5f, 0.5f}, {.1f, .1f, .8f}},
        {{.5f, -.5f, 0.5f}, {.1f, .1f, .8f}},
    
        // tail face (green)
        {{-.5f, -.5f, -0.5f}, {.1f, .8f, .1f}},
        {{.5f, .5f, -0.5f}, {.1f, .8f, .1f}},
        {{-.5f, .5f, -0.5f}, {.1f, .8f, .1f}},
        {{.5f, -.5f, -0.5f}, {.1f, .8f, .1f}},
    };
        for (auto& v : modelBuilder.vertices) {
            v.pos += offset;
        }
        
        modelBuilder.indices = {0,  1,  2,  0,  3,  1,  4,  5,  6,  4,  7,  5,  8,  9,  10, 8,  11, 9,
                                12, 13, 14, 12, 15, 13, 16, 17, 18, 16, 19, 17, 20, 21, 22, 20, 23, 21};
        
        return std::make_unique<Model>(device, modelBuilder);
    }

    void app::loadGameObjects()
        {
            std::shared_ptr<Model> model = createCubeModel(device, {0.f,0.f,0.f});

            auto cube = GameObject::creatGameObject();
            cube.model = model;
            cube.color = {1.f, 1.f, 1.f};
            cube.transform.translation = {.0f,0.f,2.5f};
            cube.transform.scale = {0.5f,0.5f,0.5f};
            gameObjects.push_back(std::move(cube));
        }
        

        app::app()
        {
            loadGameObjects();
        }

        app::~app(){};

        void app::run()
        {
            auto currentTime = std::chrono::high_resolution_clock::now();
            RenderSystem renderSystem{device,renderer.getSwapChainRenderPass()};
            Camera camera{};
            camera.setViewTarget(glm::vec3(-1.f,-2.f,2.f), glm::vec3(0.0,0.0f,2.5f));

            auto viewerObject =GameObject::creatGameObject();
            KeyboardHandler cameraControler{};


            while (!window.shouldClose())
            {

                auto newTime = std::chrono::high_resolution_clock::now();
                float frameTime = std::chrono::duration<float, std::chrono::seconds::period>(newTime-currentTime).count();
                currentTime = newTime;

                cameraControler.moveInPlaneXZ(window.getGLFWWindowPointer(),frameTime,viewerObject);
                camera.setViewXYZ(viewerObject.transform.translation,viewerObject.transform.rotation);
                
                glfwPollEvents();

                float aspect = renderer.getAspectRatio();

                camera.setPerspectiveProjection(glm::radians(50.f),aspect, 0.1f,10.f);

                if(auto commandBuffer = renderer.beginFrame())
                {
                    renderer.beginSwapChainRenderPass(commandBuffer);
                    renderSystem.renderGameObjects(commandBuffer, gameObjects , camera);
                    renderer.endSwapChainRenderPass(commandBuffer);
                    renderer.endFrame();
                }

            }

            vkDeviceWaitIdle(device.device());
        };
};