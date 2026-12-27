#pragma once
#include "swing70.hpp"
namespace rg::bend70 {
// The third voice approaches the middle of its page by repeatedly
// reversing, then crosses back with longer runs in the same direction.
constexpr int start = 340, limit = 428;
inline int steer(int t, int previous, int &x, uint32_t variation) {
    int target = 237 - swing70::pulse(t, 386, 22, 27, 113);
    int slope = 237 - swing70::pulse(t + 1, 386, 22, 27, 113) - target;
    const int persistence = t < 376 ? -18 : t < 396 ? -4 : 16;
    int chance = 50 + 3 * slope + (target - x / 32) * 3 / 4 + previous * persistence;
    int h = late70::quantile(2, t, 1710019u ^ variation, variation) < chance ? 1 : -1;
    x = swing70::position(x, h);
    return h;
}
} // namespace rg::bend70
