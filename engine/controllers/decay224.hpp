#pragma once
#include <algorithm>
namespace rg::decay224 {
constexpr int step(int code) {
    return std::max(1, code / 8);
}
constexpr int difference(int bass, int mid) {
    return step(bass) - step(mid);
}
constexpr int diffusion(int bass, int mid, int limit) {
    const int average = std::max(1, (bass + mid) / 16);
    return std::min(limit, limit == 19 ? 3 * average / 2 : 5 * average / 4);
}
// Thresholds in mid detents for each successive gain increment.
// The two banks with three returns per channel share all four slopes.
template <int N> constexpr int gain(int floor, int v, const int (&thresholds)[N]) {
    for (int t : thresholds)
        floor += v >= t;
    return floor;
}
constexpr int level(int band, int v) {
    switch (band) {
    case 0:
    case 3:
        return gain(12, v, {2, 3, 4, 5, 6, 6, 7, 8, 9, 11, 12, 14, 15, 16, 19, 21, 23, 26, 29});
    case 1:
        return gain(19, v, {2, 4, 5, 7, 8, 10, 12, 13, 15, 16, 20, 24, 30});
    case 4:
        return gain(16, v, {2, 3, 4, 5, 6, 6, 7, 8, 9, 11, 13, 15, 18, 22, 26, 30});
    default:
        return gain(15, v, {2, 3, 4, 5, 6, 7, 8, 9, 11, 12, 14, 16, 18, 21, 24, 28, 31});
    }
}
constexpr int auxiliary(int v) {
    return gain(23, v, {3, 4, 6, 7, 8, 12, 16, 24, 28});
}
} // namespace rg::decay224
