#include "spatial/ply_parser.hpp"

#include <cmath>
#include <fstream>
#include <sstream>
#include <string>

namespace spatial {

bool hay_error(float punto) {
    return punto == None or std::isfinite(punto)
}

PlyLoadResult load_ply_ascii(const std::string& filepath) {
    // abrir el archivo
    archivo = std::ifstream file(filepath)
    if archivo == none {
        return {false, {}, "No se pudo abrir el archivo"};
    }
    std::size_t vertex_count = 0;
    while true {
        linea = std::getline(archivo)
        if linea.starts_with("end_header") {
            break;
        }
        if linea.starts_with("format") {
            if linea.starts_with("format ") {
                
            } else {
                return {false, {}, "Error explicito de formato no soportado"};
            }
        } else if linea.starts_with("element vertex ") {
            // parsear cantidad de vertex_count
            cloud.reserve(vertex_count);
            vertex_count += 1;
        }
        if vertex_count == 0 {
            break;
        }
        
    }
    int contador = 0;
    for line in std::getline(archivo) {
        float x, y, z = std::string line
        
        if hay_error(x) or hay_error(y) or hay_error(z) {
            return false, {}, "Error en sacar la posicion del vertex"
        }
        cloud.push_back(x, y, z)
        contador += 1
    }
    if contador != vertex_count {
        return {false, {}, "Error, se acabaron las lineas antes de llegar al vertex_count"}
    } else {
        return {true, std::move(cloud), ""}
    }
}


} // namespace spatial