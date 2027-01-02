# Notes: Ingo Wald (2007) — On fast Construction of SAH-based Bounding Volume Hierarchies

- **Reference:** Ingo Wald, IEEE/Eurographics Symposium on Interactive Ray Tracing (2007), pp. 33–40.
- **Status:** Full paper covered.

## 1. What problem does this paper attack?
This paper focuses on **from-scratch, per-frame BVH construction for highly dynamic scenes** (such as games or animations with severe motion/changing topology, like the *exploding dragon*, where simple BVH refitting degrades or fails). 

It introduces a **binned SAH** build algorithm for BVHs that is roughly **10x faster** to build than both traditional exact SAH sweep BVH builders and competing binned kd-tree builders (in single-threaded execution), while maintaining nearly identical rendering (ray traversal) performance. *(Note: Grids and spatial-median BIHs are still faster to build, but suffer from significantly worse ray traversal performance).*

## 2. Why does fast BVH construction matter, and why does binning work so well here?
In static scenes, offline build time does not matter much because the structure is built once, so an exact SAH sweep is fine. In dynamic scenes, **build time is added to every single frame**, so you must optimize both build speed and traversal efficiency simultaneously.

Binning works even better for BVHs than for kd-trees for three core architectural reasons:
1. **No "perfect splits" issue:** A BVH partitions *objects* (primitives), not space. Because triangles are assigned to one side using their AABB centroid and are never clipped by split planes, BVHs do not suffer from the quality loss of ignoring "perfect splits" (which is the main bottleneck in binned kd-trees).
2. **Exact 3D surface area evaluation:** Even though split candidates are discretized into $K$ bins along the widest centroid axis, each bin tracks the exact 3D bounding box ($bb_i$) of the triangles projecting into it. Thus, the surface areas $SA(V_L)$ and $SA(V_R)$ for the evaluated splits are completely exact, not linearly approximated.
3. **Bounded memory & in-place partitioning:** Every triangle is referenced once, bounding the tree to at most $2N - 1$ nodes. Memory is pre-allocated once, and triangle ID lists are partitioned completely *in-place* (using a quicksort-style pivot swap) with zero dynamic memory allocation.

## 3. Core concepts & Algorithmic pipeline
- **SAH (Surface Area Heuristic):** Top-down greedy heuristic that estimates the *expected ray traversal cost* (not build cost!) of splitting a volume $V$ into $L$ and $R$:
  $$\text{Cost}(V \to \{L, R\}) = K_T + K_I \left( \frac{SA(V_L)}{SA(V)} N_L + \frac{SA(V_R)}{SA(V)} N_R \right)$$
  For finding the best split inside a node, constants are dropped and it simplifies to minimizing $A_{L,j} N_{L,j} + A_{R,j} N_{R,j}$.
- **kd-trees vs. BVHs:** kd-trees partition space into disjoint halves (triangles overlapping a plane get duplicated, so $N_L + N_R > N$). BVHs partition the set of primitives ($N_L + N_R = N$), resulting in fewer nodes, lower memory footprint, and simpler updates.
- **Binning & Complexity:** Instead of sorting primitives to test all $O(N)$ planes (which takes $O(N \log N)$ per build with a large constant), centroids are projected into $K$ equidistant bins along the dominant axis (16 bins is nearly optimal; even 4–8 work well). Evaluating the $K - 1$ planes via a left-to-right and right-to-left accumulation sweep, plus partitioning the IDs, takes linear $O(N)$ time *per node* (keeping overall tree construction at $O(N \log N)$ across tree depth, but with a drastically smaller constant factor and no sorting).
- **SIMD / SSE Setup:** Triangle geometry is read only once during initial setup (14 SSE operations per triangle) to precompute 16-byte aligned AABBs ($tb_i$) and centroids ($c_i$). Empty bins are initialized to inverted "negative boxes" $[+\infty, -\infty]$ so `min`/`max` SSE instructions can grow boxes branchlessly without checking for emptiness.

## 4. Parallelization, Hardware Bottlenecks & Results (Pages 5–8)
- **Two parallelization strategies:**
  1. *Hybrid (Horizontal + Vertical):* Near the root (many triangles, few nodes), all threads cooperate *horizontally* on the same node using thread-local bins and prefix sums. Once sub-trees drop below a size threshold, threads switch to *vertical* parallelization (one thread per independent sub-tree, sorted by descending size with an atomic counter for dynamic load balancing). Produces the exact same tree as single-threaded binning.
  2. *Grid-based binning:* Subdivides the top levels *a priori* using a regular $2^{s_x} \times 2^{s_y} \times 2^{s_z}$ spatial-median grid in a single parallel pass, then builds the resulting sub-trees in parallel with binned SAH and refits the top levels. Uses far fewer synchronization barriers and builds faster on 8 threads, at the cost of slightly lower traversal quality near the root (and vulnerability to "teapot-in-a-stadium" distributions).
- **The Memory Wall (Hardware limitation on scalability):** Tested on an 8-core 2.6 GHz Xeon Clovertown with slow 533 MHz FBDIMM DDR2 RAM. Both parallel schemes scale well up to **3–4 threads** (achieving up to a **~4x speedup**), then hit a hard **memory bandwidth bottleneck**—even though CPU utilization hits ~780%, cores stall on cache misses and RAM bandwidth.
- **4x theoretical bound on that hardware:** Just the initial setup phase (computing one AABB and centroid per triangle) consumes 20–25% of total build time and stops scaling at 4 threads. This proves the full BVH build costs only ~4x the time of computing triangle bounds, meaning *no* algorithm that touches every triangle's AABB (even simple refitting) could be more than 4x faster on that machine.
- **End-to-end dynamic performance:** Rebuilding the 252K-triangle *exploding dragon* from scratch every frame takes a nearly constant **~20 ms** regardless of how chaotic the triangles become, achieving **13–21 FPS** at $1024 \times 1024$ (with Phong shading and shadows, display transfer off). Frame rate drops during the explosion are caused strictly by higher ray traversal cost, not BVH build degradation.

## 5. What this paper does NOT solve / Assumptions & Future Bottlenecks

Looking at the algorithm from a modern ray tracing and algorithmic perspective, Wald's 2007 binned BVH relies on strong assumptions and leaves several problems open (which motivated later papers like SBVH, LBVH, and PLOC):

1. **Large overlapping triangles & the "Centroid-only" flaw (Solved later by SBVH, Stich 2009):**
   - *Assumption:* Triangles are relatively small and well-behaved, so partitioning strictly by their AABB centroid produces tight, non-overlapping child bounding boxes.
   - *What it fails to solve:* Because it is strictly an object partition (never clipping triangles), a single huge diagonal triangle (e.g., a terrain quad next to detailed geometry) stretches the bounding box of whichever child it falls into. This creates massive **spatial overlap** between $V_L$ and $V_R$, forcing rays to traverse *both* children and destroying traversal performance.
2. **Dominant-axis-only myopia:**
   - *Assumption:* Splitting only along the axis where the *centroids'* bounding box is widest is "good enough".
   - *What it fails to solve:* Sometimes the widest axis has terrible, uniform overlap, while a narrower perpendicular axis has a clean empty gap between clusters of geometry. Testing only 1 axis instead of all 3 misses optimal splits in anisotropic scenes (modern builders usually bin across all 3 axes).
3. **Top-down recursive synchronization (Unsuitable for massive GPU parallelism):**
   - *Assumption:* Target hardware is a multi-core CPU with 4–16 threads.
   - *What it fails to solve:* Top-down recursion has terrible parallelism near the root (1 node, then 2, then 4) and hits the **memory bandwidth wall** immediately due to repeated global passes over the triangle ID array. The paper's *Grid-based* workaround sacrifices SAH quality at the top of the tree and breaks on **"teapot-in-a-stadium"** scenes (where 99% of triangles fall into a single grid cell). Massively parallel GPUs later moved to bottom-up/sorting approaches like **LBVH** (Morton codes) and **PLOC**.
4. **SAH itself is a greedy, myopic heuristic:**
   - *Assumption:* Rays are uniformly distributed in exterior space, infinitely long, and unoccluded (the standard mathematical premise behind $SA(V_L)/SA(V)$ probability).
   - *What it fails to solve:* Local greedy optimal splits do not guarantee a globally optimal tree. Furthermore, for interior scenes (cameras and point lights *inside* rooms) or short shadow/AO rays, surface area overestimates traversal probability compared to actual visibility.
5. **Triangle soup input (Ignoring scene hierarchy & temporal coherence):**
   - *Assumption:* The builder receives an unstructured "soup" of triangles every frame from scratch.
   - *What it fails to solve:* Real engines use **Two-Level BVHs (TLAS / BLAS)**—keeping rigid meshes in Bottom-Level BVHs and only rebuilding the Top-Level BVH over instances, combined with refitting for mild deformations, rather than paying a full $O(N \log N)$ from-scratch rebuild for millions of static/rigid triangles every frame.

---

## 6. Examples of SAH Cuts (How Binned SAH Chooses)

Recall the simplified binned cost function for a candidate split plane $j$ (between bin $B_j$ and $B_{j+1}$):
$$\text{Cost}_j = A_{L,j} \cdot N_{L,j} + A_{R,j} \cdot N_{R,j}$$
Where $N_L, N_R$ are triangle counts and $A_L, A_R$ are the **exact 3D surface areas** of the accumulated bin bounding boxes. Assume $K = 4$ bins ($B_1, B_2, B_3, B_4$), giving $K - 1 = 3$ candidate cuts.

### Example 1: Empty Space Cut ("Teapot in a Stadium" / Two Distant Clusters)
Imagine 100 tiny triangles clustered on the far left ($B_1$) and 2 large walls on the far right ($B_4$), with completely empty space in the middle ($B_2, B_3$ are empty).
- **Bin counts:** $n = [100, 0, 0, 2]$
- **Bin 3D areas (individual):** $B_1$ is very compact ($A = 10$), $B_2 = \emptyset$, $B_3 = \emptyset$, $B_4$ is huge ($A = 500$). Note that spanning from $B_1$ to $B_4$ creates a massive combined box of area $A_{\text{total}} = 2000$ because of the empty gap!

Let's evaluate the 3 cuts:
- **Cut 1 (after $B_1$):** $L = \{B_1\}$, $R = \{B_2, B_3, B_4\}$.
  - $N_L = 100, A_L = 10$ (tight around cluster).
  - $N_R = 2, A_R = 500$ (empty bins $B_2, B_3$ have $[+\infty, -\infty]$ boxes, so $A_R$ wraps *only* $B_4$!).
  - $\text{Cost}_1 = (10 \cdot 100) + (500 \cdot 2) = 1000 + 1000 = \mathbf{2000}$.
- **Cut 2 (after $B_2$, spatial median):** $L = \{B_1, B_2\}$, $R = \{B_3, B_4\}$.
  - Since $B_2$ and $B_3$ are empty, the accumulated boxes are identical to Cut 1: $\text{Cost}_2 = \mathbf{2000}$.
- **Cut 3 (after $B_3$):** Identical: $\text{Cost}_3 = \mathbf{2000}$.
- *(Comparison vs. Object Median)*: If you forced an object-median split (51 vs. 51 triangles), you would split *inside* the dense $B_1$ cluster, leaving the right half spanning across the giant empty gap ($A_R \approx 2000$ with $N_R = 51 \implies \text{Cost} \approx 102,000$).
- **How SAH chooses:** SAH immediately isolates the dense small cluster from the large sparse geometry, collapsing the dead empty space so rays passing through the middle miss *both* bounding boxes completely.

### Example 2: Uniform Distribution (Balanced Geometry)
Imagine a scanned statue mesh where triangles are evenly distributed across space.
- **Bin counts:** $n = [25, 25, 25, 25]$
- **Accumulated areas:** Left areas grow linearly $A_L = [30, 55, 80]$, Right areas shrink linearly $A_R = [80, 55, 30]$.

Let's evaluate the 3 cuts:
- **Cut 1 ($B_1 \mid B_2..B_4$):** $N_L = 25, A_L = 30 \quad\text{and}\quad N_R = 75, A_R = 80$.
  - $\text{Cost}_1 = (30 \cdot 25) + (80 \cdot 75) = 750 + 6000 = 6750$.
- **Cut 2 ($B_1..B_2 \mid B_3..B_4$):** $N_L = 50, A_L = 55 \quad\text{and}\quad N_R = 50, A_R = 55$.
  - $\text{Cost}_2 = (55 \cdot 50) + (55 \cdot 50) = 2750 + 2750 = \mathbf{5500}$ *(Winner!)*.
- **Cut 3 ($B_1..B_3 \mid B_4$):** Symmetrical to Cut 1: $\text{Cost}_3 = 6750$.
- **How SAH chooses:** When density and area scale uniformly, minimizing $A_L N_L + A_R N_R$ naturally converges to the **spatial and object median** (Cut 2), producing a well-balanced binary tree of minimal depth.

### Example 3: The "Sticking Out" Overlap Trap (When SAH Prefers Making a Leaf)
Suppose a node has $N = 4$ long, diagonal triangles whose centroids fall neatly into the 4 different bins ($n = [1, 1, 1, 1]$), **but** every single triangle is so wide that its AABB spans almost the entire parent volume ($A_{\text{parent}} = 100$, and each triangle has $A \approx 95$).
- **Full cost formula (including traversal constants, $K_T = 1, K_I = 1$):**
  - Cost of **NOT splitting (making a Leaf)**: $\text{Cost}_{\text{leaf}} = K_I \cdot N = 1 \cdot 4 = \mathbf{4.0}$.
  - Cost of **Cut 2 ($2 \text{ vs } 2$ triangles)**: Because triangles stick way out of their centroid's bin domain, the exact 3D bounds barely shrink: $A_L = 98, A_R = 98$.
  - $\text{Cost}_{\text{split}} = K_T + K_I \left( \frac{98}{100} \cdot 2 + \frac{98}{100} \cdot 2 \right) = 1 + (1.96 + 1.96) = \mathbf{4.92}$.
- **How SAH chooses:** Even though Cut 2 is the minimum among the $K - 1$ bin planes, **$\text{Cost}_{\text{split}} (4.92) > \text{Cost}_{\text{leaf}} (4.0)$** (Section 3.8 termination condition *c*). Because Wald tracks the *true 3D bin bounds* rather than assuming bins don't overlap, the builder detects that splitting gives zero spatial separation, **rejects all splits**, and terminates immediately by creating a 4-triangle leaf.
