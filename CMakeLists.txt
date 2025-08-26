cmake_minimum_required(VERSION 3.10)
project(OpenGLdemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

file(GLOB_RECURSE HEADERS "Headers/*.h")
file(GLOB_RECURSE CPP_SOURCES "Sources/*.cpp")
file(GLOB_RECURSE SHADERS "Shaders/*.glsl")

add_executable(OpenGLdemo ${HEADERS} ${CPP_SOURCES} ${SHADERS})
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)
target_link_libraries(OpenGLdemo PRIVATE GL glfw GLEW)
