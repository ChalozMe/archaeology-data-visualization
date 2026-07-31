#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>

class Mesh {
public:
    Mesh();
    ~Mesh();

    // Inicializa el cubo unitario (llamar una sola vez)
    void initCube();

    // Actualiza las posiciones de las instancias (vóxeles activos)
    void updateInstances(const std::vector<glm::vec3>& positions);

    // Dibuja todas las instancias
    void draw() const;

    size_t getInstanceCount() const { return instanceCount; }

private:
    GLuint vao, vbo, ebo, instanceVbo;
    GLsizei indexCount;
    size_t instanceCount = 0;
    bool initialized = false;

    void setupCube();
    void setupInstanceBuffer(size_t count);
};