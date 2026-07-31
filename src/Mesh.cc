#include "Mesh.h"
#include <iostream>

// Definición del cubo unitario (centrado en origen, tamaño 1)
// 6 caras, 4 vértices por cara, normales por cara
static const float cubeVertices[] = {
    // posiciones (3) y normales (3)
    // Cara +Z
    -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
     0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,
    // Cara -Z
    -0.5f, -0.5f, -0.5f,  0.0f, 0.0f,-1.0f,
     0.5f, -0.5f, -0.5f,  0.0f, 0.0f,-1.0f,
     0.5f,  0.5f, -0.5f,  0.0f, 0.0f,-1.0f,
    -0.5f,  0.5f, -0.5f,  0.0f, 0.0f,-1.0f,
    // Cara +X
     0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f,
    // Cara -X
    -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f, -0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f,  0.5f,  0.5f, -1.0f, 0.0f, 0.0f,
    -0.5f, -0.5f,  0.5f, -1.0f, 0.0f, 0.0f,
    // Cara +Y
    -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
     0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f,
     0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,
    -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f,
    // Cara -Y
    -0.5f, -0.5f, -0.5f,  0.0f,-1.0f, 0.0f,
     0.5f, -0.5f, -0.5f,  0.0f,-1.0f, 0.0f,
     0.5f, -0.5f,  0.5f,  0.0f,-1.0f, 0.0f,
    -0.5f, -0.5f,  0.5f,  0.0f,-1.0f, 0.0f,
};

static const unsigned int cubeIndices[] = {
    // +Z
    0, 1, 2,  0, 2, 3,
    // -Z
    4, 6, 5,  4, 7, 6,
    // +X
    8, 9,10,  8,10,11,
    // -X
    12,14,13, 12,15,14,
    // +Y
    16,17,18, 16,18,19,
    // -Y
    20,22,21, 20,23,22,
};

Mesh::Mesh() : vao(0), vbo(0), ebo(0), instanceVbo(0), indexCount(36), instanceCount(0) {}

Mesh::~Mesh() {
    if (initialized) {
        glDeleteVertexArrays(1, &vao);
        glDeleteBuffers(1, &vbo);
        glDeleteBuffers(1, &ebo);
        glDeleteBuffers(1, &instanceVbo);
    }
}

void Mesh::initCube() {
    if (initialized) return;
    setupCube();
    initialized = true;
}

void Mesh::setupCube() {
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    glGenBuffers(1, &ebo);

    glBindVertexArray(vao);

    // VBO de vértices del cubo
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(cubeVertices), cubeVertices, GL_STATIC_DRAW);

    // Atributo posición (location = 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Atributo normal (location = 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // EBO
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(cubeIndices), cubeIndices, GL_STATIC_DRAW);

    // VBO de instancias (se crea y llena después)
    glGenBuffers(1, &instanceVbo);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVbo);
    // Atributo de instancia: posición (location = 2, vec3)
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(2);
    glVertexAttribDivisor(2, 1); // Avanza una instancia por vértice

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Mesh::updateInstances(const std::vector<glm::vec3>& positions) {
    if (!initialized) {
        std::cerr << "[Mesh] No inicializado, llama a initCube() primero." << std::endl;
        return;
    }
    instanceCount = positions.size();
    if (instanceCount == 0) return;

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, instanceVbo);
    glBufferData(GL_ARRAY_BUFFER, instanceCount * sizeof(glm::vec3), positions.data(), GL_DYNAMIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Mesh::draw() const {
    if (!initialized || instanceCount == 0) return;
    glBindVertexArray(vao);
    glDrawElementsInstanced(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0, static_cast<GLsizei>(instanceCount));
    glBindVertexArray(0);
}