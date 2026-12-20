# Workload Specification — v0.1.0

## 1. Input Primitives
- **Geometry:** 3D point cloud stored in contiguous Structure of Arrays (SoA): `x[]`, `y[]`, `z[]` (`float`, 32-bit IEEE 754).
- **Point radius:** Uniform radius `r > 0` per point for ray-sphere intersection and sphere-cloud collision queries.
- **Validation:** Reject `NaN` / `Inf` coordinates, empty clouds, or malformed `.ply` headers explicitly.

## 2. Primary Queries
1. **Ray Casting (Closest Hit):** Given `Ray(origin, dir)` with `||dir|| = 1`, return the closest intersected point index and hit distance `t >= 0` (or miss).
2. **Exact k-NN:** Given query point `q` and integer `k >= 1`, return the `k` closest point indices ordered by squared Euclidean distance.

## 3. Correctness & Precision
- **Ground truth:** Brute-force $O(N)$ oracle.
- **Tolerance:** Floating-point distance error `<= 1e-5` relative to the oracle; 0 missed hits on deterministic seeded test suites.

## 4. Scene Scales
- **Small:** 10k – 50k points (e.g., Stanford Bunny: 35,947 points — fits in L2/L3 cache).
- **Medium:** 200k – 500k points (single room scan).
- **Large:** 1M – 5M points (dense LiDAR / full room — exceeds 20 MiB L3 cache).

## 5. Metrics Reported in Benchmarks
- Load time (ms), BVH build time (ms), query latency (p50/p95/p99), throughput (MRays/s), and peak memory (MB).
