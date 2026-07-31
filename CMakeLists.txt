cmake_minimum_required(VERSION 3.10)
project(ArchaeologicalViewer)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Buscar dependencias
find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

# GLM (matemáticas)
find_path(GLM_INCLUDE_DIR glm/glm.hpp)
if(NOT GLM_INCLUDE_DIR)
    message(FATAL_ERROR "GLM no encontrado. Instálalo o coloca en third_party/glm")
endif()

# Archivos fuente
set(SOURCES
    src/main.cc
    src/App.cc
    src/Camera.cc
    src/Mesh.cc
    src/MeshGenerator.cc 
    src/Shader.cc
    src/Volume.cc
    src/glad.c
    src/stb_image_impl.cc
)

set(HEADERS
    include/App.h
    include/Camera.h
    include/Mesh.h
    include/Shader.h
    include/Volume.h
    include/glad/glad.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/third_party
    ${GLM_INCLUDE_DIR}
)

target_link_libraries(${PROJECT_NAME}
    ${OPENGL_LIBRARIES}
    glfw
)

# Copiar shaders y datos al directorio de ejecución
file(COPY shaders/ DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/shaders)
file(COPY data/ DESTINATION ${CMAKE_CURRENT_BINARY_DIR}/data)