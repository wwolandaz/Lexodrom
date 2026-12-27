#pragma once
#include "laws.hpp"
namespace rg::scanCost70 {
// Measured for four T readers with stride 2 and one scan per update.
// Store time in thousandths of a frame. Spread 132 extra units over
// the 256 scans of a turn, avoiding long-term integer rounding drift.
inline int period(int left) {
    const int n = left ? left : 256;
    return 41362 + n * 132 / 256 - (n - 1) * 132 / 256;
}
inline int position(const ChorusHead &h, const ChorusState &s, const int *p) {
    return 32 * (p[h.a] & 255) + (p[h.b] - p[h.a]) * s.phase;
}
inline int movement(int before, int after) {
    // At this stride a stationary reader means a rejected address
    // update. Round the endpoints separately so travel telescopes.
    if (before == after)
        return -4962;
    auto cost = [](int x) { return (10875 * x + 256) / 512; };
    return cost(before) - cost(after);
}
} // namespace rg::scanCost70
