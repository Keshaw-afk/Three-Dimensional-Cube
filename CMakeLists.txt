cmake_minimum_required(VERSION 3.30)
project(ThreeDCube)

find_package(glfw3 REQUIRED)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(ThreeDCube main.cpp
                          src/glad.c
                          src/shader.cpp)

target_compile_definitions(ThreeDCube PRIVATE SHADER_PATH="${CMAKE_SOURCE_DIR}/shaders")
target_compile_definitions(ThreeDCube PRIVATE ASSETS_PATH="${CMAKE_SOURCE_DIR}/assets")

target_include_directories(ThreeDCube PRIVATE include)
target_link_libraries(ThreeDCube PRIVATE glfw dl)
