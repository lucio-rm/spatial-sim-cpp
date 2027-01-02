#pragma once

#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>

namespace spatial {

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    constexpr float& operator[](int axis) {
        assert(axis >= 0 && axis < 3);
        return axis == 0 ? x : (axis == 1 ? y : z);
    }

    constexpr float operator[](int axis) const {
        assert(axis >= 0 && axis < 3);
        return axis == 0 ? x : (axis == 1 ? y : z);
    }
};

inline constexpr Vec3 operator+(const Vec3& a, const Vec3& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

inline constexpr Vec3 operator-(const Vec3& a, const Vec3& b) {
    return {a.x - b.x, a.y - b.y, a.z - b.z};
}

inline constexpr Vec3 operator*(const Vec3& v, float s) {
    return {v.x * s, v.y * s, v.z * s};
}

inline constexpr Vec3 operator*(float s, const Vec3& v) {
    return v * s;
}

inline constexpr Vec3 operator/(const Vec3& v, float s) {
    return {v.x / s, v.y / s, v.z / s};
}

inline constexpr float dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline constexpr Vec3 cross(const Vec3& a, const Vec3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

inline constexpr float length_sq(const Vec3& v) {
    return dot(v, v);
}

inline float length(const Vec3& v) {
    return std::sqrt(length_sq(v));
}

inline Vec3 normalize(const Vec3& v) {
    const float len = length(v);
    if (len == 0.0f) {
        return {0.0f, 0.0f, 0.0f};
    }
    return v / len;
}

struct AABB {
    // "Negative box" de Wald (2007) §3.4: crece sin chequear si está vacía
    Vec3 min{
        std::numeric_limits<float>::infinity(),
        std::numeric_limits<float>::infinity(),
        std::numeric_limits<float>::infinity()
    };
    Vec3 max{
        -std::numeric_limits<float>::infinity(),
        -std::numeric_limits<float>::infinity(),
        -std::numeric_limits<float>::infinity()
    };

    AABB() = default;
    explicit AABB(const Vec3& min_pt, const Vec3& max_pt) noexcept
        : min(min_pt), max(max_pt) {}

    bool empty() const noexcept {
        return min.x > max.x || min.y > max.y || min.z > max.z;
    }

    void expand(const Vec3& p) noexcept {
        min.x = std::min(min.x, p.x);
        min.y = std::min(min.y, p.y);
        min.z = std::min(min.z, p.z);
        max.x = std::max(max.x, p.x);
        max.y = std::max(max.y, p.y);
        max.z = std::max(max.z, p.z);
    }

    void expand(const AABB& other) noexcept {
        min.x = std::min(min.x, other.min.x);
        min.y = std::min(min.y, other.min.y);
        min.z = std::min(min.z, other.min.z);
        max.x = std::max(max.x, other.max.x);
        max.y = std::max(max.y, other.max.y);
        max.z = std::max(max.z, other.max.z);
    }

    Vec3 centroid() const noexcept {
        return 0.5f * (min + max);
    }

    Vec3 extent() const noexcept {
        return max - min;
    }

    int longest_axis() const noexcept {
        const Vec3 e = extent();
        if (e.x >= e.y && e.x >= e.z) return 0;
        if (e.y >= e.z) return 1;
        return 2;
    }

    float surface_area() const noexcept {
        if (empty()) {
            return 0.0f;
        }
        const Vec3 e = extent();
        return 2.0f * (e.x * e.y + e.y * e.z + e.z * e.x);
    }
};

struct Ray {
    Vec3 origin;
    Vec3 dir;
    Vec3 inv_dir;

    Ray(const Vec3& o, const Vec3& d) : origin(o), dir(normalize(d)) {
        constexpr float inf = std::numeric_limits<float>::infinity();
        inv_dir = {
            dir.x != 0.0f ? 1.0f / dir.x : inf,
            dir.y != 0.0f ? 1.0f / dir.y : inf,
            dir.z != 0.0f ? 1.0f / dir.z : inf
        };
    }
};

// Slab Method (intersección de 3 intervalos en X, Y, Z)
inline bool intersect_aabb(const Ray& ray, const AABB& box,
                           float t_min, float t_max, float& t_hit) {
    if (box.empty()) {
        return false;
    }
    for (int a = 0; a < 3; ++a) {
        if (ray.dir[a] == 0.0f) {
            if (ray.origin[a] < box.min[a] || ray.origin[a] > box.max[a]) {
                return false;
            }
            continue;
        }
        float t0 = (box.min[a] - ray.origin[a]) * ray.inv_dir[a];
        float t1 = (box.max[a] - ray.origin[a]) * ray.inv_dir[a];
        if (t0 > t1) {
            std::swap(t0, t1);
        }
        t_min = std::max(t_min, t0);
        t_max = std::min(t_max, t1);
        if (t_max < t_min) {
            return false;
        }
    }
    t_hit = t_min;
    return true;
}

// Intersección Rayo-Esfera: ||(O + tD) - C||^2 = r^2
inline bool intersect_sphere(const Ray& ray, const Vec3& center, float radius,
                             float t_min, float t_max, float& t_hit) {
    const Vec3 oc = ray.origin - center;
    const float a = dot(ray.dir, ray.dir);
    if (a == 0.0f) {
        return false;
    }
    const float h = dot(oc, ray.dir);
    const float c = dot(oc, oc) - radius * radius;
    const float disc = h * h - a * c;
    if (disc < 0.0f) {
        return false;
    }
    const float sqrt_d = std::sqrt(disc);
    const float t1 = (-h - sqrt_d) / a;
    if (t1 >= t_min && t1 <= t_max) {
        t_hit = t1;
        return true;
    }
    const float t2 = (-h + sqrt_d) / a;
    if (t2 >= t_min && t2 <= t_max) {
        t_hit = t2;
        return true;
    }
    return false;
}

} // namespace spatial
