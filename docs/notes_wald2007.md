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

