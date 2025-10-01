cmake_minimum_required(VERSION 3.10)
project(m3)

set(CMAKE_CXX_STANDARD 23)

# Include GLM and GLAD headers
include_directories(
        ${CMAKE_SOURCE_DIR}/libs/glad/include
        ${CMAKE_SOURCE_DIR}/libs/glm
)

# Add GLFW (from source)
add_subdirectory(${CMAKE_SOURCE_DIR}/libs/glfw-3.4)

# Add GLAD source as a library
add_library(glad STATIC ${CMAKE_SOURCE_DIR}/libs/glad/src/glad.c)

# Add executable
add_executable(m3 main.cpp
)

# Find OpenGL
find_package(OpenGL REQUIRED)

# Link libraries
target_link_libraries(m3 PRIVATE glfw glad OpenGL::GL)
