# Notes: Ingo Wald (2007) — On fast Construction of SAH-based Bounding Volume Hierarchies

- **Reference:** Ingo Wald, IEEE/Eurographics Symposium on Interactive Ray Tracing (2007), pp. 33–40.
- **Scope covered so far:** Pages 1–3.

## 1. What problem does this paper attack?
This paper is focused on ray tracing building. It creates an algorithm that is 10x faster than the general ideas (kd-trees, grids), improving render performance, quality, time.

## 2. Why does fast BVH construction matter?
With estatic scenes, it's slower than the other constructions. But with dynamic scenes, BVH (Bounding Volume Hierarchies) is better in all performance, proving that the creation of the algorithm demonstrates it's benefits. Parallelization, improves at 4x the time, with 4 threads.

## 3. Concepts / terms I understood
- SAH: Surface Area  Heuristic
- Kd-Trees: another construction method, it's not better because of the properties of the data structure and the recursion time that it gets.
- BVH: Bounding Volume Hierarchy, what the paper focused on explaining and demostrating how this is the best data structure for ray tracing.
- bin: Paper focused concept, always mentioning the concept of the bin, binning, etc. With the idea of why BVH is better.
- Cost of build: Why rendering performance with the triangles it cost what it costs, and where the greedy heuristic aproach it's good to use.
- 

## 4. Concrete doubts / things I did NOT understand yet
- Pag. 4, sec. 3.3: Triangle-to-bin projection
- Pag. 4, sec. 3.4: Bin updates
- Pag. 4, sec. 3.6: In-place ID list partitioning
- Pag. 5, sec. 4.1: Mixed horizontal/vertical work sharing 


# Q-A:

### Nivel 1 — Contexto, problema y panorama general

1. ¿Cuál es el problema concreto que ataca Wald (2007) y por qué el *refitting* (incluso combinado con reestructuración selectiva) no alcanza para resolverlo en el caso general?
-
Entendí que ataca el armado 3D de estructuras, la construccion de objetos a pantalla, desde 0. No se que es el refitting
-
2. El paper ubica tres estructuras clásicas: *grids*, *kd-trees* y *BVHs*. ¿Qué compromiso (*trade-off*) tiene cada una entre costo de construcción y velocidad de *traversal*?
-
grids es mas rapida en tiempo, peor en calidad
BVH y kd-trees estan maso menos igual en tiempo (antes de lo planteado), e igual en calidad (BVH ligeramente mejor)
-
3. ¿Qué ventaja y qué desventaja concreta tiene el enfoque tipo BIH (*Bounding Interval Hierarchy*) de Wächter y Keller frente a un BVH construido con SAH?
-
Utiliza un enfoque rgeedy, obteniendo una ventaja en tiempo.
-
4. El paper habla de aceleraciones de hasta $10\times$. ¿$10\times$ más rápido en **qué métrica exacta** y **contra qué** métodos concretos? ¿El algoritmo busca mejorar la calidad del árbol respecto a un SAH completo?
-
Contra los métodos comunes de frontera que fueron analizados anteriormente. ni idea.
-
5. ¿Qué significa que la construcción sea *from-scratch* e *in-place*, y qué propiedad estructural del BVH garantiza que para $N$ triángulos nunca haya más de $2N - 1$ nodos?
-
from-scratch -> desde cero
in-place -> no ocupa más memoria que N triangulos
la propiedad es que a lo sumo BVH va a analizar una cara del triangulo, por cada nodo
-
6. Nombrá las tres propiedades estructurales de los BVHs que Wald usa en la Introducción para argumentar por qué el *binning* (nacido para *kd-trees*) funciona incluso mejor en BVHs.
-
(me fije en mis resumenes)
1. BVH tiene menos nodos que un kd-tree
2. no hace falta manejar casos donde los triangulos hacen "overlap" en un plano partido
3. el BVH tiene un limite de 2N-1 (numeros de triangulos) nodos
    . y cada triangulo es referenciado una sola vez
    . la construccion puede ser performada totalmente in-place
-
### Nivel 2 — Teoría del SAH y fundamentos del Binning

7. Explicá la fórmula del costo SAH $\text{Cost}(V \to \{L, R\}) = K_T + K_I\left(\frac{SA(V_L)}{SA(V)} N_L + \frac{SA(V_R)}{SA(V)} N_R\right)$. ¿Qué representa intuitivamente cada cociente de áreas superficiales y qué son $K_T$ y $K_I$?
-
es un costo, proporcional al triangulo y su posicion. K_T y K_I son constantes (si mal no recuerdo).
-
8. ¿Cuál es la diferencia fundamental ("dualidad") entre lo que significa **particionar** en un *kd-tree* y en un *BVH*? ¿Qué relación tienen $N_L + N_R$ y $N$ en cada estructura?
-
los dos particionan de formas distintas. ni idea
-
9. En un *kd-tree* hay $6N$ planos de corte razonables, pero en un BVH existen $2^N - 2$ particiones posibles de los triángulos. ¿Cómo vuelve tractable ese espacio de búsqueda un constructor SAH de BVH?
-
ni idea 
-
10. ¿Qué son los *perfect splits* en un *kd-tree*, por qué los constructores rápidos con *binning* los omiten, y por qué omitirlos **no** degrada a un BVH?
-
ni idea
-
11. ¿Por qué en la Sec. 3.1 Wald simplifica el costo de una partición $j$ a $\text{Cost}_j = A_{L,j} N_{L,j} + A_{R,j} N_{R,j}$? ¿Qué términos desaparecieron y por qué no cambia el óptimo?
-
no me acuerdo
-
12. Al ubicar los $K$ bins (Sec. 3.1), Wald subdivide uniformemente la caja de los **centroides** (`cb`) en vez de la caja total de los triángulos (`vb`), y sobre un solo eje. ¿Por qué usa `cb` y qué eje elige?
-
nunca termine de entender que son los centriodes.
ni idea porque usa cb
-
13. ¿Por qué Wald dice que asumir que el área de cada bin corresponde a su dominio espacial (como la relación lineal en *kd-trees*) sería una "grave aproximación" en BVH, y qué almacena en cada bin (`bb_i`) para evitarlo?
-
ni idea
-
### Nivel 3 — Mecánica del algoritmo single-thread (incluye tus dudas de Sec. 3.3, 3.4 y 3.6)

14. En el *Initial Setup* (Sec. 3.2), ¿qué se calcula una sola vez por triángulo y por qué después el algoritmo ya no vuelve a tocar los vértices originales?
-
ni idea
-
15. En la proyección de un centroide a un bin (Sec. 3.3), $\text{binID}_i = \frac{K(1 - \varepsilon)(c_{i,k} - cb_{\min,k})}{cb_{\max,k} - cb_{\min,k}}$, ¿para qué está el factor $(1 - \varepsilon)$ y por qué el pequeño corrimiento que produce en los demás bins no introduce errores en el cálculo del SAH?
-
ni idea
-
16. En la actualización de bins (Sec. 3.4), ¿por qué cada bin se inicializa con una "caja negativa" $[+\infty, -\infty]$ en vez de usar una bandera de "vacío"? ¿Cómo ayuda eso tanto al actualizar con SSE como al combinar (*merge*) bins después?
-
para calcular su posicion minima y maxima?
-
17. En la evaluación de planos (Sec. 3.5), el algoritmo hace **dos barridos lineales** sobre los bins (uno desde la izquierda y otro desde la derecha). ¿Por qué necesita dos barridos y cómo trata las particiones donde un lado queda vacío?
-
ni idea
-
18. En el particionamiento *in-place* del array de IDs (Sec. 3.6), explicá cómo se reordena el rango `[begin..end)` al estilo *quicksort* y qué datos extra se acumulan durante ese mismo recorrido para preparar la recursión.
-
ni idea
-
19. Si este método usa *binning*, ¿qué parte de la evaluación SAH sigue siendo **exacta** (sin aproximación) y cuál es el **único** efecto negativo que introduce el *binning* frente a un *sweep* completo?
-
ni idea
-
20. ¿Con cuántos bins $K$ observa Wald que la calidad ya es prácticamente óptima, y por qué concluye que en BVH no hace falta cambiar a un *sweep* exacto cuando quedan pocos triángulos (a diferencia de los *kd-trees*)?
-
ni idea
-
21. ¿Cuáles son las tres condiciones de terminación de la recursión (Sec. 3.8) y por qué la condición sobre los límites de los centroides (`cb`) es obligatoria cuando hacés *binning*?
-
ni idea
-
### Nivel 4 — Paralelización y memoria (incluye tu duda de Sec. 4.1)

22. En paralelización **vertical** (un hilo por sub-árbol), ¿cómo logra Wald que los hilos asignen nodos en el array global sin *locks* ni sincronización? Y ¿cuál es el cuello de botella estructural de usar solo paralelización vertical?
-
que cada uno trabaja en lo suyo (cada thread)
-
23. Explicá la paralelización **horizontal** (Sec. 4.1): cómo evitan colisiones de escritura al llenar los bins y cómo usan sumas prefijas (*prefix sums*) sobre $N_{L,i,t}$ y $N_{R,i,t}$ para que todos los hilos escriban los IDs particionados en paralelo sin sincronización.
-
n iidea
-
24. Al pasar de paralelización horizontal a vertical (Sec. 4.1.3), Wald usa un contador atómico para balanceo dinámico, pero igual escalaba mal al principio. ¿Qué problema ocurrió y qué cambio simple lo solucionó?
-
ni idea
-
25. Explicá el enfoque alternativo de **Grid-based binning** (Sec. 4.2): en qué idea de Wächter se apoya, por qué ejecuta muchas menos barreras de sincronización que el enfoque híbrido, y cómo se obtienen los *bounding boxes* de los niveles superiores del árbol.
-
ni idea
-
26. ¿Qué dos debilidades importantes tiene el *Grid-based binning* frente al enfoque híbrido? (Explicá en particular qué pasa en una escena tipo *teapot-in-a-stadium*).
-
ni idea
-
### Nivel 5 — Resultados, bottlenecks de hardware y lectura crítica

27. En la Tabla 1, el *binned build* de 1 hilo a veces consigue **mayor** rendimiento de render (por ejemplo, 101 % en *Blade*) que el *sweep* SAH completo ("gold standard"). ¿Cómo puede una aproximación producir un árbol más rápido que el algoritmo "exacto"?
-
ni idea
-
28. En la Sec. 5.1.4, tanto el enfoque híbrido como el de grilla dejan de escalar bien al pasar de 4 a 8 hilos (a veces incluso empeoran), pese a que `top` marca casi 800 % de CPU. ¿Cómo descarta Wald un bug o falta de paralelismo y concluye que chocaron contra el *memory bandwidth wall*?
-
ni idea
-
29. Sabiendo que la fase de *setup* consume entre el 20 % y el 25 % del tiempo total de construcción, Wald afirma que **ningún** algoritmo que calcule los AABBs de los triángulos (incluido *refitting*) puede ser más de $4\times$ más rápido que el suyo en ese hardware. ¿Cómo sale esa cuenta y qué supuesto oculto tiene?
-
ni idea
-
30. Pensando críticamente fuera del paper: Wald reconstruye **todo** desde cero cada frame asumiendo una "sopa de triángulos" arbitraria. ¿En qué tipo de escenarios dinámicos (por ejemplo, cambios locales chicos en una escena grande, o geometría ruidosa en CPU con memoria limitada) este enfoque deja de ser ideal, y qué compromisos habría que replantear?
-
ni idea
-