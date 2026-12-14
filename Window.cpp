#include "Window.hpp"

namespace vw
{

    Window::Window(int width, int height, const char* title) : width(width), height(height), title(title){Init();}

    void Window::Init()
    {
        glfwInit();
        glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_TRUE);

        window = glfwCreateWindow(width, height, title, nullptr, nullptr);
        glfwSetWindowUserPointer(window, this);
        glfwSetFramebufferSizeCallback(window, frameBuforResizedCallBack);
    }

    Window::~Window()
    {
        glfwDestroyWindow(window);
        glfwTerminate();
    }

    void Window::createWindowSurface(VkInstance instance, VkSurfaceKHR* surface)
    {
        if (glfwCreateWindowSurface(instance, window, nullptr, surface) != VK_SUCCESS)
        {
            throw std::runtime_error("failed to create window surface!");
        }
    }

    void Window::frameBuforResizedCallBack(GLFWwindow *window, int width, int height)
    {
        auto vwWindow = reinterpret_cast<Window*>(glfwGetWindowUserPointer(window));
        vwWindow->frameBafferResized = true;
        vwWindow->width = width;
        vwWindow->height = height;
    };

};