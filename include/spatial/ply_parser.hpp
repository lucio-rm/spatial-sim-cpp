#pragma once
#include "spatial/point_cloud.hpp"
#include <string>

namespace spatial {

struct PlyLoadResult {
    bool ok = false;
    PointCloudSoA cloud;
    std::string error;
};

// Soporta: PLY ASCII 1.0 con al menos propiedades float x, y, z en element vertex.
PlyLoadResult load_ply_ascii(const std::string& filepath);

} // namespace spatial

