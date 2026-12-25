#include "spatial/ply_parser.hpp"

#include <cmath>
#include <fstream>
#include <sstream>
#include <string>

namespace spatial {

PlyLoadResult load_ply_ascii(const std::string& filepath) {
    // abrir el archivo
    archivo = filepath std::ifstream
    if archivo == none {
        return false, {}, "No se pudo abrir el archivo"
    }
    int contador = 0
    for linea in archivo::getline {
        
        if linea == "format" {
            if linea == "format ascii 1.0" {
                
            } else {
                return false, {}, "Error explícito de formato no soportado"
            }
        } else if linea == "element vertex" {
            // parsear cantidad de vertex_count
            vertex_count = cloud.reserve(vertex_count)
        }
        if linea == "end_header" or vertex_count == 0 {
            return false, {}, "Error, end_header or vertex_count = 0"
        }
        float x, y, z = std::istringstream(linea)
        if hay_error(x) or hay_error(y) or hay_error(z) {
            return false, {}, "Error en sacar la posicion del vertex"
        }
        cloud.push_back(x, y, z)
        contador += 1
    }
    if contador != vertex_count {
        return false, {}, "Error, se acabaron las lineas antes de llegar al vertex_count"
    } else {
        return {true, std::move(cloud), ""}
    }
}

bool hay_error(float punto) {
    return punto == None or std::isinfinite(punto)
}
} // namespace spatial