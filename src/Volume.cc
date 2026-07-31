#include "Volume.h"
#include <iostream>
#include <filesystem>
#include <algorithm>
#include <stb_image.h>

bool Volume::loadFromFolder(const std::string& folderPath) {
    namespace fs = std::filesystem;
    std::vector<fs::path> files;
    for (const auto& entry : fs::directory_iterator(folderPath)) {
        if (entry.is_regular_file()) {
            std::string ext = entry.path().extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            if (ext == ".png" || ext == ".jpg" || ext == ".jpeg") {
                files.push_back(entry.path());
            }
        }
    }
    if (files.empty()) {
        std::cerr << "[Volume] No se encontraron imágenes en " << folderPath << std::endl;
        return false;
    }
    std::sort(files.begin(), files.end());

    int w, h, channels;
    unsigned char* img = stbi_load(files[0].string().c_str(), &w, &h, &channels, 1);
    if (!img) {
        std::cerr << "[Volume] Error al cargar " << files[0] << std::endl;
        return false;
    }
    width = w;
    height = h;
    depth = static_cast<int>(files.size());
    data.assign(static_cast<size_t>(width) * height * depth, false);

    // Cargar todas las imágenes
    for (int z = 0; z < depth; ++z) {
        if (z > 0) {
            img = stbi_load(files[z].string().c_str(), &w, &h, &channels, 1);
            if (!img || w != width || h != height) {
                std::cerr << "[Volume] Error o dimensiones inconsistentes en " << files[z] << std::endl;
                return false;
            }
        }
        // Umbral: > 128 -> activo
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                bool active = img[y * width + x] > 128;
                data[static_cast<size_t>(z) * width * height + y * width + x] = active;
            }
        }
        stbi_image_free(img);
        img = nullptr;
    }

    std::cout << "[Volume] Cargado: " << width << "x" << height << "x" << depth << std::endl;
    return true;
}

bool Volume::isActive(int x, int y, int z) const {
    if (x < 0 || x >= width || y < 0 || y >= height || z < 0 || z >= depth)
        return false;
    return data[static_cast<size_t>(z) * width * height + y * width + x];
}