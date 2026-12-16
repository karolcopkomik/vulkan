#include "app.hpp"
#include "camera.hpp"
#include "keyboard_handler.hpp"
#include "buffer.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <utility>
#include <chrono>

namespace vw
{

    struct GlobalUbo
    {
        glm::mat4 projectionView;
        glm::vec3 lightDir = glm::normalize(glm::vec3(1.f,-3.f,-1.f));
    };
    

    void app::loadGameObjects()
        {
            std::shared_ptr<Model> model = Model::creatModelFomeFile(device,"models/smooth_vase.obj");

            auto cube = GameObject::creatGameObject();
            cube.model = model;
            cube.color = {1.f, 1.f, 1.f};
            cube.transform.translation = {.0f,0.f,2.5f};
            cube.transform.scale = {2.5f,2.5f,2.5f};
            gameObjects.push_back(std::move(cube));
        }
        

        app::app()
        {
            loadGameObjects();
        }

        app::~app(){};

        void app::run()
        {
            std::vector<std::unique_ptr<Buffer>> uboBuffer(SwapChain::MAX_FRAMES_IN_FLIGHT);
            for(auto& buffer : uboBuffer)
            {
                buffer = std::make_unique<Buffer>(device,sizeof(GlobalUbo),1,VK_BUFFER_USAGE_UNIFORM_BUFFER_BIT,VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT,device.properties.limits.minUniformBufferOffsetAlignment);
                buffer->map();
            }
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

                    int frameIndex =renderer.getFrameIndex();
                    
                    FrameInfo frameInfo
                    {
                        frameIndex,
                        frameTime,
                        commandBuffer,
                        camera
                    };

                    //update
                    GlobalUbo ubo{};
                    ubo.projectionView = camera.getProjection()*camera.getView();
                    uboBuffer[frameIndex]->writeToBuffer(&ubo);
                    uboBuffer[frameIndex]->flush();



                    //render
                    renderer.beginSwapChainRenderPass(commandBuffer);
                    renderSystem.renderGameObjects(frameInfo, gameObjects);
                    renderer.endSwapChainRenderPass(commandBuffer);
                    renderer.endFrame();
                }

            }

            vkDeviceWaitIdle(device.device());
        };
};