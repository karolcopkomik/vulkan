#pragma once


#define GLFW_INCLUDE_VULKAN

#include <GLFW/glfw3.h>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

namespace vw
{

    class Window
    {
        private:
            GLFWwindow* window;
            int width;
            int height;
            const char* title;
            bool frameBafferResized = false;
            static void frameBuforResizedCallBack(GLFWwindow *window, int width, int height);

        public:
            void Init();
            Window(int width, int height, const char* title);
            ~Window();
            bool shouldClose() { return glfwWindowShouldClose(window); }
            void createWindowSurface(VkInstance instance, VkSurfaceKHR* surface);
            VkExtent2D getExtent() { return {static_cast<uint32_t>(width), static_cast<uint32_t>(height)}; }
            bool wasResized(){return frameBafferResized;};
            void resetWindowResizedFlag(){frameBafferResized = false;};
            GLFWwindow *getGLFWWindowPointer() const {return window;}
            
    };

};