#pragma once
#include <vector>
#include <glm/glm.hpp>
#include "Volume.h"

class MeshGenerator {
public:
    // Devuelve las posiciones de los vóxeles activos dentro del corte
    static std::vector<glm::vec3> generate(const Volume& vol,
                                           bool cutActive = false,
                                           char axis = 'Z',
                                           float cutPos = 0.5f);
};