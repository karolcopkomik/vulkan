cmake_minimum_required(VERSION 3.20)

project(VulkanProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Vulkan REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(glm CONFIG REQUIRED)

add_executable(VulkanProject
    main.cpp
    app.cpp
    Window.cpp
    pipeline.cpp
    swap_chain.cpp
    device.cpp
    buffer.cpp
    model.cpp
    game_object.cpp
    renderer.cpp
    systems/render_system.cpp
    systems/poin_light_system.cpp
    camera.cpp
    keyboard_handler.cpp
    descriptors.cpp
)

target_link_libraries(VulkanProject PRIVATE
    Vulkan::Vulkan
    glfw
    glm::glm
)