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
        glm::vec4 ambientLightColor={1.f,1.f,1.f,0.02f};
        glm::vec3 lightPos{-1.f};
        uint32_t padding;
        alignas(16) glm::vec4 lightColor{1.f};
    };
    

    void app::loadGameObjects()
        {
            std::shared_ptr<Model> model = Model::creatModelFomeFile(device,"models/smooth_vase.obj");

            auto cube = GameObject::creatGameObject();
            cube.model = model;
            cube.color = {1.f, 1.f, 1.f};
            cube.transform.translation = {0.5f,0.5f,0.f};
            cube.transform.scale = {3.f,1.5f,3.f};
            gameObjects.emplace(cube.getId(),std::move(cube));

            std::shared_ptr<Model> model1 = Model::creatModelFomeFile(device,"models/flat_vase.obj");

            auto cube1 = GameObject::creatGameObject();
            cube1.model = model1;
            cube1.color = {1.f, 1.f, 1.f};
            cube1.transform.translation = {-0.5f,0.5f,0.f};
            cube1.transform.scale = {3.f,1.5f,3.f};
            gameObjects.emplace(cube1.getId(),std::move(cube1));

            std::shared_ptr<Model> quadModel = Model::creatModelFomeFile(device,"models/quad.obj");

            auto quad = GameObject::creatGameObject();
            quad.model = quadModel;
            quad.color = {0.f, 0.5f, 0.f};
            quad.transform.translation = {0.f,0.5f,0.f};
            quad.transform.scale = {3.f,1.f,3.f};
            gameObjects.emplace(quad.getId(),std::move(quad));
        }
        

        app::app()
        {
            globalPool = DescriptorPool::Builder(device).setMaxSets(SwapChain::MAX_FRAMES_IN_FLIGHT).addPoolSize(VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER,SwapChain::MAX_FRAMES_IN_FLIGHT).build();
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

            auto globalSetLayout = DescriptorSetLayout::Builder(device).addBinding(0, VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, VK_SHADER_STAGE_ALL_GRAPHICS).build();

            std::vector<VkDescriptorSet> globalDescriptorSet(SwapChain::MAX_FRAMES_IN_FLIGHT);
            for(int i = 0; i < globalDescriptorSet.size(); i++)
            {
                auto bufferInfo = uboBuffer[i]->descriptorInfo();
                DescriptorWriter(*globalSetLayout,*globalPool).writeBuffer(0,&bufferInfo).build(globalDescriptorSet[i]);
            }


            auto currentTime = std::chrono::high_resolution_clock::now();
            RenderSystem renderSystem{device,renderer.getSwapChainRenderPass(), globalSetLayout->getDescriptorSetLayout()};
            Camera camera{};
            camera.setViewTarget(glm::vec3(-1.f,-2.f,2.f), glm::vec3(0.0,0.0f,2.5f));
            

            auto viewerObject =GameObject::creatGameObject();
            viewerObject.transform.translation.z = -2.5f;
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

                camera.setPerspectiveProjection(glm::radians(50.f),aspect, 0.1f,100.f);

                if(auto commandBuffer = renderer.beginFrame())
                {

                    int frameIndex =renderer.getFrameIndex();
                    
                    FrameInfo frameInfo
                    {
                        frameIndex,
                        frameTime,
                        commandBuffer,
                        camera,
                        globalDescriptorSet[frameIndex],
                        gameObjects                     
                    };


                    //update
                    GlobalUbo ubo{};
                    ubo.projectionView = camera.getProjection()*camera.getView();
                    uboBuffer[frameIndex]->writeToBuffer(&ubo);
                    uboBuffer[frameIndex]->flush();



                    //render
                    renderer.beginSwapChainRenderPass(commandBuffer);
                    renderSystem.renderGameObjects(frameInfo);
                    renderer.endSwapChainRenderPass(commandBuffer);
                    renderer.endFrame();
                }

            }

            vkDeviceWaitIdle(device.device());
        };
};