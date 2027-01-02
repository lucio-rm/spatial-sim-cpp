#include "spatial/geometry.hpp"

#include <cmath>
#include <gtest/gtest.h>
#include <limits>

using namespace spatial;

TEST(GeometryTest, Vec3BasicOps) {
    const Vec3 i{1.0f, 0.0f, 0.0f};
    const Vec3 j{0.0f, 1.0f, 0.0f};
    const Vec3 k = cross(i, j);

    EXPECT_FLOAT_EQ(dot(i, j), 0.0f);
    EXPECT_FLOAT_EQ(dot(i, i), 1.0f);
    EXPECT_FLOAT_EQ(k.x, 0.0f);
    EXPECT_FLOAT_EQ(k.y, 0.0f);
    EXPECT_FLOAT_EQ(k.z, 1.0f);

    const Vec3 zero{0.0f, 0.0f, 0.0f};
    const Vec3 n = normalize(zero);
    EXPECT_TRUE(std::isfinite(n.x) && std::isfinite(n.y) && std::isfinite(n.z));
    EXPECT_FLOAT_EQ(n.x, 0.0f);
    EXPECT_FLOAT_EQ(n.y, 0.0f);
    EXPECT_FLOAT_EQ(n.z, 0.0f);
}

TEST(GeometryTest, AABBEmptyExpandAndAxes) {
    AABB empty_box;
    EXPECT_TRUE(empty_box.empty());
    EXPECT_FLOAT_EQ(empty_box.surface_area(), 0.0f);

    AABB box;
    box.expand({0.0f, 0.0f, 0.0f});
    box.expand({2.0f, 5.0f, 3.0f});
    EXPECT_FALSE(box.empty());
    EXPECT_EQ(box.longest_axis(), 1);
    EXPECT_FLOAT_EQ(box.surface_area(), 2.0f * (2.0f * 5.0f + 5.0f * 3.0f + 3.0f * 2.0f));
}

TEST(GeometryTest, RayAABBAllEdgeCases) {
    AABB box;
    box.expand({-1.0f, -1.0f, -1.0f});
    box.expand({1.0f, 1.0f, 1.0f});

    constexpr float kInf = std::numeric_limits<float>::infinity();
    float t_hit = 0.0f;

    // Impacto frontal exacto
    EXPECT_TRUE(intersect_aabb(Ray({0.0f, 0.0f, -5.0f}, {0.0f, 0.0f, 1.0f}), box, 0.0f, kInf, t_hit));
    EXPECT_FLOAT_EQ(t_hit, 4.0f);

    // Miss
    EXPECT_FALSE(intersect_aabb(Ray({5.0f, 0.0f, -5.0f}, {0.0f, 0.0f, 1.0f}), box, 0.0f, kInf, t_hit));

    // Rayo paralelo dentro del slab (incluso justo sobre la cara x = -1 para probar 0 * inf)
    EXPECT_TRUE(intersect_aabb(Ray({-1.0f, 0.0f, -5.0f}, {0.0f, 0.0f, 1.0f}), box, 0.0f, kInf, t_hit));
    EXPECT_FLOAT_EQ(t_hit, 4.0f);

    // Rayo paralelo fuera del slab
    EXPECT_FALSE(intersect_aabb(Ray({-2.0f, 0.0f, -5.0f}, {0.0f, 0.0f, 1.0f}), box, 0.0f, kInf, t_hit));

    // Origen dentro de la AABB
    EXPECT_TRUE(intersect_aabb(Ray({0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}), box, 0.0f, kInf, t_hit));
    EXPECT_FLOAT_EQ(t_hit, 0.0f);

    // Rayo apuntando al revés (caja detrás)
    EXPECT_FALSE(intersect_aabb(Ray({0.0f, 0.0f, -5.0f}, {0.0f, 0.0f, -1.0f}), box, 0.0f, kInf, t_hit));
}

TEST(GeometryTest, RaySphereAllEdgeCases) {
    const Vec3 center{0.0f, 0.0f, 0.0f};
    const float radius = 1.0f;
    constexpr float kInf = std::numeric_limits<float>::infinity();
    float t_hit = 0.0f;

    // Impacto frontal exacto
    EXPECT_TRUE(intersect_sphere(Ray({0.0f, 0.0f, -5.0f}, {0.0f, 0.0f, 1.0f}), center, radius, 0.0f, kInf, t_hit));
    EXPECT_FLOAT_EQ(t_hit, 4.0f);

    // Tangente (discriminante == 0)
    EXPECT_TRUE(intersect_sphere(Ray({1.0f, 0.0f, -5.0f}, {0.0f, 0.0f, 1.0f}), center, radius, 0.0f, kInf, t_hit));
    EXPECT_FLOAT_EQ(t_hit, 5.0f);

    // Miss
    EXPECT_FALSE(intersect_sphere(Ray({2.0f, 0.0f, -5.0f}, {0.0f, 0.0f, 1.0f}), center, radius, 0.0f, kInf, t_hit));

    // Origen dentro de la esfera (t1 < 0 descartado, toma t2 = 1.0)
    EXPECT_TRUE(intersect_sphere(Ray({0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 1.0f}), center, radius, 0.0f, kInf, t_hit));
    EXPECT_FLOAT_EQ(t_hit, 1.0f);

    // Esfera detrás del rayo
    EXPECT_FALSE(intersect_sphere(Ray({0.0f, 0.0f, -5.0f}, {0.0f, 0.0f, -1.0f}), center, radius, 0.0f, kInf, t_hit));
}
