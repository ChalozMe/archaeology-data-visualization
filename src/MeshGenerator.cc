#include "MeshGenerator.hpp"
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

    // Precalculamos el límite de corte
    int limitX = w, limitY = h, limitZ = d;
    if (cutActive) {
        if (axis == 'X') limitX = static_cast<int>(cutPos * w);
        else if (axis == 'Y') limitY = static_cast<int>(cutPos * h);
        else if (axis == 'Z') limitZ = static_cast<int>(cutPos * d);
    }

    // Definición de las 6 caras del voxel, tmb las normales
    struct Face {
        int dx, dy, dz;
        glm::vec3 normal;
        glm::vec3 v0, v1, v2, v3;
    };

    glm::vec3 corners[8] = {
        {-0.5f, -0.5f, -0.5f},
        { 0.5f, -0.5f, -0.5f}, 
        { 0.5f,  0.5f, -0.5f}, 
        {-0.5f,  0.5f, -0.5f}, 
        {-0.5f, -0.5f,  0.5f}, 
        { 0.5f, -0.5f,  0.5f}, 
        { 0.5f,  0.5f,  0.5f}, 
        {-0.5f,  0.5f,  0.5f}  
    };

    // Índices por cara, sentido anti-horario
    Face faces[6] = {
        { 0, 0, 1,  glm::vec3(0,0,1),  corners[4], corners[5], corners[6], corners[7] }, // +Z
        { 0, 0,-1,  glm::vec3(0,0,-1), corners[0], corners[1], corners[2], corners[3] }, // -Z
        { 1, 0, 0,  glm::vec3(1,0,0),  corners[5], corners[1], corners[2], corners[6] }, // +X
        {-1, 0, 0,  glm::vec3(-1,0,0), corners[0], corners[4], corners[7], corners[3] }, // -X
        { 0, 1, 0,  glm::vec3(0,1,0),  corners[3], corners[7], corners[6], corners[2] }, // +Y
        { 0,-1, 0,  glm::vec3(0,-1,0), corners[0], corners[1], corners[5], corners[4] }  // -Y
    };

    // Recorremos solo los vóxeles que cumplen el corte
    for (int z = 0; z < limitZ; ++z) {
        for (int y = 0; y < limitY; ++y) {
            for (int x = 0; x < limitX; ++x) {
                if (!vol.isActive(x, y, z)) continue;

                // Comprobar cara
                for (const auto& face : faces) {
                    int nx = x + face.dx;
                    int ny = y + face.dy;
                    int nz = z + face.dz;

                    // Si el vecino fuera o → la cara está expuesta
                    bool exposed = false;
                    if (nx < 0 || nx >= w || ny < 0 || ny >= h || nz < 0 || nz >= d) {
                        exposed = true;
                    } else {
                        if (cutActive) {
                            if (axis == 'X' && nx >= limitX) exposed = true;
                            else if (axis == 'Y' && ny >= limitY) exposed = true;
                            else if (axis == 'Z' && nz >= limitZ) exposed = true;
                            else if (!vol.isActive(nx, ny, nz)) exposed = true;
                        } else {
                            if (!vol.isActive(nx, ny, nz)) exposed = true;
                        }
                    }

                    if (exposed) {
                        // Añadir los 4 vertex
                        glm::vec3 basePos(x + 0.5f, y + 0.5f, z + 0.5f); // centro del voxel
                        for (const glm::vec3& corner : {face.v0, face.v1, face.v2, face.v3}) {
                            Vertex v;
                            v.position = basePos + corner;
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
