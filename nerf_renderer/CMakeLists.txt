cmake_minimum_required(VERSION 3.20)
project(nerf_renderer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Vulkan REQUIRED)
find_package(Threads REQUIRED)

set(SOURCES
    src/nerf_renderer.cpp
    src/mlp_network.cpp
    src/volume_sampler.cpp
)

add_executable(nerf_renderer ${SOURCES})

target_include_directories(nerf_renderer PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${Vulkan_INCLUDE_DIRS}
)

target_link_libraries(nerf_renderer
    Vulkan::Vulkan
    Threads::Threads
)

target_compile_definitions(nerf_renderer PRIVATE
    VK_USE_PLATFORM_MACOS_MVK
)
