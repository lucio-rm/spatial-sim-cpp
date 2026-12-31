/*

(sumarlo a unit_tests en CMakeLists.txt).

**Tests obligatorios en `tests/test_geometry.cpp`:**
- `Vec3`: `dot`, `cross` de ejes canónicos, `normalize` de vector cero (sin `NaN`).
- `AABB`: caja vacía da `surface_area() == 0.0f`; expandir puntos; `longest_axis()`.
- `Ray–AABB`: impacto frontal exacto, rayo que erra, **rayo paralelo dentro del slab**, **rayo paralelo fuera del slab**, **origen dentro de la AABB**, rayo apuntando al revés (`t < 0` debe dar miss).
- `Ray–Sphere`: impacto frontal exacto, tangente ($\Delta = 0$), miss, origen dentro de la esfera, esfera detrás del rayo.



*/
