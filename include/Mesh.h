#pragma once
#include <glad/glad.h>
#include <cstddef>

class Mesh {
public:
    Mesh();
    ~Mesh();

    void setData(const float* vertices, size_t count, GLenum drawType = GL_STATIC_DRAW);
    void draw() const;
    size_t getVertexCount() const { return vertexCount; }

private:
    void initGL();
    bool initialized;
    GLuint vao, vbo;
    size_t vertexCount;
};
