#include "Mesh.h"
#include <iostream>

Mesh::Mesh() : vao(0), vbo(0), vertexCount(0) {
    // NO hacer nada de OpenGL aquí porque el contexto puede no estar activo
}

Mesh::~Mesh() {
    if (vao) glDeleteVertexArrays(1, &vao);
    if (vbo) glDeleteBuffers(1, &vbo);
}

void Mesh::setData(const float* vertices, size_t count, GLenum drawType) {
    // Si no tenemos VAO/VBO, los creamos ahora
    if (vao == 0) {
        glGenVertexArrays(1, &vao);
    }
    if (vbo == 0) {
        glGenBuffers(1, &vbo);
    }

    vertexCount = count / 6;
    if (vertexCount == 0) return;

    glBindVertexArray(vao);

    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, count * sizeof(float), vertices, drawType);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

void Mesh::draw() const {
    if (vertexCount == 0 || vao == 0) return;
    glBindVertexArray(vao);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, static_cast<GLsizei>(vertexCount));
    glBindVertexArray(0);
}
