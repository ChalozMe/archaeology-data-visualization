cmake_minimum_required(VERSION 3.10)
project(VisorArqueologico)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

# GLEW (puedes usar glad también)
find_package(GLEW REQUIRED)

# GLM (no requiere compilación, solo include)
find_package(glm REQUIRED)

# STB Image - lo incluimos como código fuente (descarga stb_image.h)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/third_party)  # donde pongas stb_image.h

add_executable(visor
    src/main.cc
    src/Volume.cc
    src/MeshGenerator.cc
    src/Mesh.cc
    src/Camera.cc
    src/Shader.cc
    src/App.cc
)

target_include_directories(visor PRIVATE ${GLFW_INCLUDE_DIRS} ${GLEW_INCLUDE_DIRS} ${GLM_INCLUDE_DIRS})
target_link_libraries(visor ${OPENGL_LIBRARIES} ${GLFW_LIBRARIES} ${GLEW_LIBRARIES})
