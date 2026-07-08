#include "Volume.hpp"
#include <iostream>
#include <filesystem>
#include <algorithm>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

bool Volume::loadFromFolder(const std::string& folderPath) {
    namespace fs = std::filesystem;
    
    std::vector<fs::path> files;
    for (const auto& entry : fs::directory_iterator(folderPath)) {
        if (entry.is_regular_file()) {
            std::string ext = entry.path().extension().string();
            std::transform(ext.begin(), ext.end(), ext.begin(), ::tolower);
            if (ext == ".png") {
                files.push_back(entry.path());
            }
        }
    }
    if (files.empty()) {
        std::cerr << "No se encontraron imágenes PNG en " << folderPath << std::endl;
        return false;
    }

    std::sort(files.begin(), files.end());

    int w, h, channels;
    unsigned char* img = stbi_load(files[0].string().c_str(), &w, &h, &channels, 1); // 1 = grises
    if (!img) {
        std::cerr << "Error al cargar " << files[0] << std::endl;
        return false;
    }
    width = w;
    height = h;
    depth = static_cast<int>(files.size());
    data.assign(static_cast<size_t>(width) * height * depth, false);

    //copiar 1ra img
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            bool active = img[y * width + x] > 128; // umbral
            data[static_cast<size_t>(0) * width * height + y * width + x] = active;
        }
    }
    stbi_image_free(img);

    //Cargar el resto
    for (int z = 1; z < depth; ++z) {
        img = stbi_load(files[z].string().c_str(), &w, &h, &channels, 1);
        if (!img || w != width || h != height) {
            std::cerr << "Error o dimensiones inconsistentes en " << files[z] << std::endl;
            return false;
        }
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                bool active = img[y * width + x] > 128;
                data[static_cast<size_t>(z) * width * height + y * width + x] = active;
            }
        }
        stbi_image_free(img);
    }

    std::cout << "Volumen cargado: " << width << "x" << height << "x" << depth << std::endl;
    return true;
}

bool Volume::isActive(int x, int y, int z) const {
    if (x < 0 || x >= width || y < 0 || y >= height || z < 0 || z >= depth)
        return false;
    return data[static_cast<size_t>(z) * width * height + y * width + x];
}
