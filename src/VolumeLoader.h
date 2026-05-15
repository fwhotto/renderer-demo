#pragma once
#include <array>
#include <optional>
#include <string>
#include <vector>

struct VolumeData {
    std::vector<float>    pixels;   // flat, x-fastest, raw HU floats
    std::array<int, 3>    size;     // voxels per axis
    std::array<double, 3> spacing;  // mm per voxel
    float                 minVal;
    float                 maxVal;
};

namespace VolumeLoader {
std::optional<VolumeData> load(const std::string &path);
}
