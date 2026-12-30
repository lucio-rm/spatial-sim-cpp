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
