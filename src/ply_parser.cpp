/*
Implementá load_ply_ascii(const std::string& filepath) usando <fstream>, <sstream> y <cmath>. El flujo limpio es:

Abrí el archivo con std::ifstream. Si no abre, devolvé {false, {}, "No se pudo abrir el archivo"}.
Leé la primera línea y verificá que sea "ply". Si no, error.
Recorré línea por línea hasta "end_header":
Si empieza con "format ", verificá que sea "format ascii 1.0" (si es binario u otro, devolvé error explícito de formato no soportado).
Si empieza con "element vertex ", parseá la cantidad vertex_count.
Si termina el archivo sin "end_header" o vertex_count == 0, devolvé error.
Hacé cloud.reserve(vertex_count) para evitar realocaciones en memoria.
Leé exactamente vertex_count líneas:
De cada línea sacá float x, y, z con std::istringstream (lo que venga después en la misma línea, como confidence e intensity, se ignora solo).
Verificá que la lectura de los 3 floats no falló y que std::isfinite(x) && std::isfinite(y) && std::isfinite(z) (esto atrapa NaN e Inf).
Guardá con cloud.push_back(x, y, z).
Si se acabaron las líneas antes de llegar a vertex_count, devolvé error. Si no, devolvé {true, std::move(cloud), ""}.

*/