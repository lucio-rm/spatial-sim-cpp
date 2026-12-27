#include "spatial/ply_parser.hpp"

#include "polyscope/curve_network.h"
#include "polyscope/point_cloud.h"
#include "polyscope/polyscope.h"
#include "imgui.h"

#include <algorithm>
#include <array>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

int main(int argc, char** argv) {
    const std::string path = (argc > 1) ? argv[1] : "data/raw/bun_zipper.ply";
    const auto res = spatial::load_ply_ascii(path);
    if (!res.ok) {
        std::cerr << "Error cargando PLY: " << res.error << '\n';
        return 1;
    }

    const auto& cloud = res.cloud;
    const std::size_t n = cloud.size();

    // 1. Convertir SoA -> arreglo de puntos para Polyscope y calcular AABB global
    std::vector<std::array<float, 3>> points(n);
    float min_x = std::numeric_limits<float>::infinity();
    float min_y = std::numeric_limits<float>::infinity();
    float min_z = std::numeric_limits<float>::infinity();
    float max_x = -std::numeric_limits<float>::infinity();
    float max_y = -std::numeric_limits<float>::infinity();
    float max_z = -std::numeric_limits<float>::infinity();

    for (std::size_t i = 0; i < n; ++i) {
        const float px = cloud.x[i];
        const float py = cloud.y[i];
        const float pz = cloud.z[i];
        points[i] = {px, py, pz};
        min_x = std::min(min_x, px); max_x = std::max(max_x, px);
        min_y = std::min(min_y, py); max_y = std::max(max_y, py);
        min_z = std::min(min_z, pz); max_z = std::max(max_z, pz);
    }

    // 2. 8 vértices y 12 aristas de la caja AABB
    const std::vector<std::array<float, 3>> corners = {
        {min_x, min_y, min_z}, {max_x, min_y, min_z},
        {max_x, max_y, min_z}, {min_x, max_y, min_z},
        {min_x, min_y, max_z}, {max_x, min_y, max_z},
        {max_x, max_y, max_z}, {min_x, max_y, max_z}
    };
    const std::vector<std::array<std::size_t, 2>> edges = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0}, // cara inferior
        {4, 5}, {5, 6}, {6, 7}, {7, 4}, // cara superior
        {0, 4}, {1, 5}, {2, 6}, {3, 7}  // columnas verticales
    };

    // 3. Inicializar Polyscope y registrar estructuras
    polyscope::init();
    auto* ps_cloud = polyscope::registerPointCloud("Stanford Bunny", points);
    ps_cloud->setPointRadius(0.002);

    auto* ps_aabb = polyscope::registerCurveNetwork("Global AABB", corners, edges);
    ps_aabb->setRadius(0.001);

    // 4. Botón/toggle en la UI (se ejecuta en cada frame)
    bool show_aabb = true;
    polyscope::state::userCallback = [&]() {
        if (ImGui::Checkbox("Mostrar AABB global", &show_aabb)) {
            ps_aabb->setEnabled(show_aabb);
        }
    };

    polyscope::show();
    return 0;
}
