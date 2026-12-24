#pragma once
#include <cstddef>
#include <vector>

namespace spatial {

struct PointCloudSoA {
    std::vector<float> x;
    std::vector<float> y;
    std::vector<float> z;

    std::size_t size() const noexcept { return x.size(); }
    bool empty() const noexcept { return x.empty(); }

    void reserve(std::size_t n) {
        x.reserve(n);
        y.reserve(n);
        z.reserve(n);
    }

    void push_back(float px, float py, float pz) {
        x.push_back(px);
        y.push_back(py);
        z.push_back(pz);
    }
};

} // namespace spatial
