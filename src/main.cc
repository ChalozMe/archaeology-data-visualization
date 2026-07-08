#include "Volume.hpp"
#include "MeshGenerator.hpp"
#include <iostream>

int main() {
    Volume vol;
    if (!vol.loadFromFolder("data/tomografias")) {
        return -1;
    }

    auto verts = MeshGenerator::generate(vol, false);
    std::cout << "Vértices generados: " << verts.size() << std::endl;
    if (!verts.empty()) {
        std::cout << "Primer vértice: (" 
                  << verts[0].position.x << ", "
                  << verts[0].position.y << ", "
                  << verts[0].position.z << ")" << std::endl;
    }
    return 0;
}
