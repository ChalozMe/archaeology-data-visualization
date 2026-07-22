#include "MeshGenerator.h"
#include <glm/gtc/constants.hpp>
#include <unordered_map>

std::vector<Vertex> MeshGenerator::generate(const Volume& vol,
                                            bool cutActive,
                                            char axis,
                                            float cutPos) {
    std::vector<Vertex> vertices;
    int w = vol.getWidth();
    int h = vol.getHeight();
    int d = vol.getDepth();

    int limitX = w, limitY = h, limitZ = d;
    if (cutActive) {
        if (axis == 'X') limitX = static_cast<int>(cutPos * w);
        else if (axis == 'Y') limitY = static_cast<int>(cutPos * h);
        else if (axis == 'Z') limitZ = static_cast<int>(cutPos * d);
    }

    // Definición de las 6 caras y sus normales
    struct Face {
        int dx, dy, dz;
        glm::vec3 normal;
        glm::vec3 v0, v1, v2, v3; // 4 vértices del quad
    };

    glm::vec3 corners[8] = {
        {-0.5f, -0.5f, -0.5f}, // 0
        { 0.5f, -0.5f, -0.5f}, // 1
        { 0.5f,  0.5f, -0.5f}, // 2
        {-0.5f,  0.5f, -0.5f}, // 3
        {-0.5f, -0.5f,  0.5f}, // 4
        { 0.5f, -0.5f,  0.5f}, // 5
        { 0.5f,  0.5f,  0.5f}, // 6
        {-0.5f,  0.5f,  0.5f}  // 7
    };

    Face faces[6] = {
        { 0, 0, 1,  glm::vec3(0,0,1),  corners[4], corners[5], corners[6], corners[7] }, // +Z
        { 0, 0,-1,  glm::vec3(0,0,-1), corners[0], corners[1], corners[2], corners[3] }, // -Z
        { 1, 0, 0,  glm::vec3(1,0,0),  corners[5], corners[1], corners[2], corners[6] }, // +X
        {-1, 0, 0,  glm::vec3(-1,0,0), corners[0], corners[4], corners[7], corners[3] }, // -X
        { 0, 1, 0,  glm::vec3(0,1,0),  corners[3], corners[7], corners[6], corners[2] }, // +Y
        { 0,-1, 0,  glm::vec3(0,-1,0), corners[0], corners[1], corners[5], corners[4] }  // -Y
    };

    for (int z = 0; z < limitZ; ++z) {
        for (int y = 0; y < limitY; ++y) {
            for (int x = 0; x < limitX; ++x) {
                if (!vol.isActive(x, y, z)) continue;

                for (const auto& face : faces) {
                    int nx = x + face.dx;
                    int ny = y + face.dy;
                    int nz = z + face.dz;

                    bool exposed = false;
                    if (nx < 0 || nx >= w || ny < 0 || ny >= h || nz < 0 || nz >= d) {
                        exposed = true;
                    } else if (cutActive) {
                        if (axis == 'X' && nx >= limitX) exposed = true;
                        else if (axis == 'Y' && ny >= limitY) exposed = true;
                        else if (axis == 'Z' && nz >= limitZ) exposed = true;
                        else if (!vol.isActive(nx, ny, nz)) exposed = true;
                    } else {
                        if (!vol.isActive(nx, ny, nz)) exposed = true;
                    }

                    if (exposed) {
                        glm::vec3 basePos(x + 0.5f, y + 0.5f, z + 0.5f);
                        
                        // Generar 2 triángulos por quad (6 vértices)
                        // Triángulo 1: v0, v1, v2
                        // Triángulo 2: v0, v2, v3
                        glm::vec3 quadVerts[4] = {
                            basePos + face.v0,
                            basePos + face.v1,
                            basePos + face.v2,
                            basePos + face.v3
                        };
                        
                        // Primer triángulo (v0, v1, v2)
                        for (int i = 0; i < 3; ++i) {
                            Vertex v;
                            v.position = quadVerts[i];
                            v.normal = face.normal;
                            vertices.push_back(v);
                        }
                        
                        // Segundo triángulo (v0, v2, v3)
                        int idx[3] = {0, 2, 3};
                        for (int i = 0; i < 3; ++i) {
                            Vertex v;
                            v.position = quadVerts[idx[i]];
                            v.normal = face.normal;
                            vertices.push_back(v);
                        }
                    }
                }
            }
        }
    }
    return vertices;
}
