cmake_minimum_required(VERSION 3.10)
project(VisorArqueologico)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(PkgConfig REQUIRED)
pkg_check_modules(GLFW REQUIRED glfw3)

# Buscar GLM (header-only)
find_package(glm CONFIG REQUIRED)

include_directories(third_party)
# Incluir directorios
include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${GLFW_INCLUDE_DIRS}
    ${glm_INCLUDE_DIRS}
)

add_executable(visor
    src/main.cc
    src/Volume.cc
    src/MeshGenerator.cc
    src/Mesh.cc
    src/Camera.cc
    src/Shader.cc
    src/App.cc
    src/glad.c          # <--- AÑADIDO
)

target_link_libraries(visor
    ${OPENGL_LIBRARIES}
    ${GLFW_LIBRARIES}
)
