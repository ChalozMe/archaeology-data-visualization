#include "Mesh.h"
#include <iostream>

Mesh::Mesh() : initialized(false), vao(0), vbo(0), vertexCount(0) {}

Mesh::~Mesh() {
    if (initialized) {
        glDeleteVertexArrays(1, &vao);
        glDeleteBuffers(1, &vbo);
    }
}

void Mesh::initGL() {
    if (initialized) return;
    glGenVertexArrays(1, &vao);
    glGenBuffers(1, &vbo);
    initialized = true;
}

void Mesh::setData(const float* vertices, size_t count, GLenum drawType) {
    if (!vertices || count == 0) {
        vertexCount = 0;
        return;
    }

    initGL();

    vertexCount = count / 6;  // cada vértice: pos(3) + normal(3)
    if (vertexCount == 0) return;

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, count * sizeof(float), vertices, drawType);

    // Posición
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Mesh::draw() const {
    if (!initialized || vertexCount == 0) return;
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLES, 0, static_cast<GLsizei>(vertexCount));
    glBindVertexArray(0);
}
