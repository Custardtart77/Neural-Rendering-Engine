cmake_minimum_required(VERSION 3.20)
project(Neural-Rendering-Engine)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Vulkan REQUIRED)

add_subdirectory(nerf_renderer)
