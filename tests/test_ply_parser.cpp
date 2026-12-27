#include "spatial/ply_parser.hpp"

#include <gtest/gtest.h>
#include <string>

TEST(PlyParserTest, Valid10Points) {
    const std::string path = std::string(TEST_FIXTURES_DIR) + "/valid_10pts.ply";
    const auto res = spatial::load_ply_ascii(path);

    EXPECT_TRUE(res.ok);
    EXPECT_TRUE(res.error.empty());
    ASSERT_EQ(res.cloud.size(), std::size_t{10});

    // Punto 0: (0.0, 0.0, 0.0)
    EXPECT_FLOAT_EQ(res.cloud.x[0], 0.0f);
    EXPECT_FLOAT_EQ(res.cloud.y[0], 0.0f);
    EXPECT_FLOAT_EQ(res.cloud.z[0], 0.0f);

    // Punto 8: (0.5, 0.5, 0.5)
    EXPECT_FLOAT_EQ(res.cloud.x[8], 0.5f);
    EXPECT_FLOAT_EQ(res.cloud.y[8], 0.5f);
    EXPECT_FLOAT_EQ(res.cloud.z[8], 0.5f);

    // Punto 9: (-1.0, -2.0, -3.0)
    EXPECT_FLOAT_EQ(res.cloud.x[9], -1.0f);
    EXPECT_FLOAT_EQ(res.cloud.y[9], -2.0f);
    EXPECT_FLOAT_EQ(res.cloud.z[9], -3.0f);
}

TEST(PlyParserTest, EmptyFile) {
    const std::string path = std::string(TEST_FIXTURES_DIR) + "/empty.ply";
    const auto res = spatial::load_ply_ascii(path);

    EXPECT_FALSE(res.ok);
    EXPECT_FALSE(res.error.empty());
}

TEST(PlyParserTest, CorruptFile) {
    const std::string path = std::string(TEST_FIXTURES_DIR) + "/corrupt.ply";
    const auto res = spatial::load_ply_ascii(path);

    EXPECT_FALSE(res.ok);
    EXPECT_FALSE(res.error.empty());
}

TEST(PlyParserTest, NonExistentFile) {
    const std::string path = std::string(TEST_FIXTURES_DIR) + "/no_existe.ply";
    const auto res = spatial::load_ply_ascii(path);

    EXPECT_FALSE(res.ok);
    EXPECT_FALSE(res.error.empty());
}
