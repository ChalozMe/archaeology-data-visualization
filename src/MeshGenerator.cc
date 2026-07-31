#include "MeshGenerator.h"

std::vector<glm::vec3> MeshGenerator::generate(const Volume& vol,
                                               bool cutActive,
                                               char axis,
                                               float cutPos) {
    std::vector<glm::vec3> positions;
    int w = vol.getWidth();
    int h = vol.getHeight();
    int d = vol.getDepth();

    int limitX = w, limitY = h, limitZ = d;
    if (cutActive) {
        if (axis == 'X') limitX = static_cast<int>(cutPos * w);
        else if (axis == 'Y') limitY = static_cast<int>(cutPos * h);
        else if (axis == 'Z') limitZ = static_cast<int>(cutPos * d);
    }

    for (int z = 0; z < limitZ; ++z) {
        for (int y = 0; y < limitY; ++y) {
            for (int x = 0; x < limitX; ++x) {
                if (vol.isActive(x, y, z)) {
                    // Convertir a coordenadas centradas en el volumen
                    positions.emplace_back(x + 0.5f, y + 0.5f, z + 0.5f);
                }
            }
        }
    }
    return positions;
}