#pragma once
#include <vector>
#include <string>

class Volume {
public:
    Volume() = default;
    bool loadFromFolder(const std::string& folderPath);

    int getWidth()  const { return width; }
    int getHeight() const { return height; }
    int getDepth()  const { return depth; }

    bool isActive(int x, int y, int z) const;

private:
    int width = 0, height = 0, depth = 0;
    std::vector<bool> data;
};