#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "Volume.hpp"

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
};

class MeshGenerator {
public:
    // Genera un vector de vértices -> filtro de corte
    static std::vector<Vertex> generate(const Volume& vol,
                                        bool cutActive = false,
                                        char axis = 'Z',
                                        float cutPos = 0.5f);
};
