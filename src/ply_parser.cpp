#include "spatial/ply_parser.hpp"

#include <cmath>
#include <fstream>
#include <sstream>
#include <string>
#include <utility>

namespace spatial {

PlyLoadResult load_ply_ascii(const std::string& filepath) {
    std::ifstream file(filepath);
    if (!file.is_open()) {
        return {false, {}, "No se pudo abrir el archivo"};
    }

    std::string line;
    // 1. Verificar que la primera línea sea exactamente "ply"
    if (!std::getline(file, line)) {
        return {false, {}, "Archivo vacio"};
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }
    if (line != "ply") {
        return {false, {}, "El archivo no empieza con 'ply'"};
    }

    // 2. Leer header hasta "end_header"
    bool is_ascii = false;
    bool seen_end_header = false;
    std::size_t vertex_count = 0;

    while (std::getline(file, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line == "end_header") {
            seen_end_header = true;
            break;
        }
        if (line.starts_with("format ")) {
            if (line != "format ascii 1.0") {
                return {false, {}, "Formato PLY no soportado (solo ascii 1.0)"};
            }
            is_ascii = true;
        } else if (line.starts_with("element vertex ")) {
            std::istringstream iss(line);
            std::string kw_element, kw_vertex;
            long long count = 0;
            if (!(iss >> kw_element >> kw_vertex >> count) || count <= 0) {
                return {false, {}, "Cantidad de vertices invalida"};
            }
            vertex_count = static_cast<std::size_t>(count);
        }
    }

    if (!seen_end_header || !is_ascii || vertex_count == 0) {
        return {false, {}, "Header PLY incompleto o sin vertices"};
    }

    // 3. Reservar memoria y leer exactamente vertex_count líneas
    PointCloudSoA cloud;
    cloud.reserve(vertex_count);

    for (std::size_t i = 0; i < vertex_count; ++i) {
        if (!std::getline(file, line)) {
            return {false, {}, "El archivo termino antes de completar vertex_count"};
        }
        std::istringstream iss(line);
        float x = 0.0f, y = 0.0f, z = 0.0f;
        if (!(iss >> x >> y >> z)) {
            return {false, {}, "Error al parsear coordenadas x, y, z"};
        }
        if (!std::isfinite(x) || !std::isfinite(y) || !std::isfinite(z)) {
            return {false, {}, "Coordenada no finita (NaN o Inf)"};
        }
        cloud.push_back(x, y, z);
    }

    return {true, std::move(cloud), ""};
}

} // namespace spatial
