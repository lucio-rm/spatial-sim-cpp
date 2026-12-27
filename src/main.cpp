#include "spatial/ply_parser.hpp"

#include <chrono>
#include <iostream>

int main() {
    const auto t0 = std::chrono::steady_clock::now();
    const auto result = spatial::load_ply_ascii("data/raw/bun_zipper.ply");
    const auto t1 = std::chrono::steady_clock::now();

    if (!result.ok) {
        std::cerr << "Error cargando PLY: " << result.error << '\n';
        return 1;
    }

    const double elapsed_ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    std::cout << "Puntos cargados: " << result.cloud.size()
              << " en " << elapsed_ms << " ms\n";
    return 0;
}
