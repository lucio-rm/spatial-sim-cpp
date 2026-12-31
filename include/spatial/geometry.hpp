/*

(podés poner Vec3, AABB, Ray e intersecciones inline/constexpr acá, o declarar en .hpp e implementar en src/geometry.cpp y sumarlo a spatial_core en CMakeLists.txt).

**Qué tenés que implementar:**
1. **`struct Vec3`** (`float x, y, z`):
   - Operadores `+`, `-`, `*` (escalar), `/` (escalar), indexación `operator[](int axis)` (muy útil para recorrer ejes `0, 1, 2` en el BVH).
   - Funciones: `dot(a, b)`, `cross(a, b)`, `length_sq(v)`, `length(v)`, `normalize(v)` (ojo: si `length == 0`, no dividas por cero ni devuelvas `NaN`).
2. **`struct AABB`**:
   - Dos campos: `Vec3 min` inicializado en `+infinity` y `Vec3 max` en `-infinity` (exactamente la *"negative box"* de Wald 2007, sección 3.4).
   - Métodos:
     - `expand(const Vec3& p)` y `expand(const AABB& other)` (merge usando `std::min` / `std::max` por componente).
     - `centroid()`: `0.5f * (min + max)`.
     - `extent()`: `max - min`.
     - `longest_axis()`: devuelve `0`, `1` o `2` según qué componente de `extent()` es mayor.
     - `surface_area()`: $2(dx \cdot dy + dy \cdot dz + dz \cdot dx)$. **Ojo:** si la caja está vacía (`min > max` en algún eje), devolvé `0.0f` (nunca un área positiva falsa por multiplicar dos negativos).
3. **`struct Ray`**:
   - `Vec3 origin`, `Vec3 dir` (normalizada), `Vec3 inv_dir` (`1.0f / dir.x`, etc.).
   - Precomputar `inv_dir` una vez por rayo reemplaza divisiones lentas por multiplicaciones dentro del bucle caliente del BVH.
4. **Intersección Rayo–AABB (*Slab Method*):**
   - Firma sugerida: `bool intersect_aabb(const Ray& ray, const AABB& box, float t_min, float t_max, float& t_hit)` (o devolver `std::optional<float>`).
   - Idea: la AABB es la intersección de 3 "rebanadas" (*slabs*) en X, Y, Z. Para cada eje $a \in \{0, 1, 2\}$:
     $$t_0 = (\text{min}_a - o_a) \cdot \text{inv\_dir}_a, \quad t_1 = (\text{max}_a - o_a) \cdot \text{inv\_dir}_a$$
     Si $t_0 > t_1$, hacés `std::swap(t_0, t_1)`. Actualizás `t_min = std::max(t_min, t_0)` y `t_max = std::min(t_max, t_1)`. Si al terminar `t_max >= t_min`, hay choque.
   - **Trampa IEEE-754 que tenés que resolver:** si el rayo es paralelo a una cara (`dir[a] == 0.0f`), `inv_dir[a]` es $\pm\infty$. Si justo `origin[a] == min[a]`, en punto flotante `0.0f * inf = NaN`. Manejá explícitamente el caso `dir[a] == 0.0f` (si el origen está fuera de `[min[a], max[a]]`, devolvés `false` directo; si está dentro, ese eje no restringe el intervalo).
5. **Intersección Rayo–Esfera (para consultar puntos con radio $r > 0$):**
   - Un punto del rayo es $P(t) = O + t D$. Intersecta la esfera de centro $C$ y radio $r$ cuando $\|O + t D - C\|^2 = r^2$.
   - Llamando $oc = O - C$, te queda la cuadrática:
     $$a t^2 + 2 h t + c = 0 \quad \text{con } a = D \cdot D,\; h = oc \cdot D,\; c = oc \cdot oc - r^2$$
   - Discriminante simplificado: $\Delta = h^2 - a c$. Si $\Delta < 0$, no hay choque. Si $\Delta \ge 0$, las raíces son $t_1 = \frac{-h - \sqrt{\Delta}}{a}$ y $t_2 = \frac{-h + \sqrt{\Delta}}{a}$. Devolvés la menor raíz que caiga en `[t_min, t_max]` (así manejás bien cuando el origen está *dentro* de la esfera: $t_1 < 0$ se descarta y se toma $t_2$).


*/
