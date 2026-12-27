#pragma once
#include <cstdint>
namespace rg {
// A draw is proposed before the model applies its own radius and reflections.
// Each row contains weights for 8 equal magnitude intervals per sign, followed
// by the mass at zero, one and half scale. No event history is stored.
struct WanderLaw {
    int width;
    int bins[16];
    int zero, one, half;
    int zeroUp = 2; // quarter units, direction matters at a boundary
    struct Draw {
        int step;
        bool positive;
    };
    constexpr int total() const {
        int n = zero + one + half;
        for (int x : bins)
            n += x;
        return n;
    }
    Draw draw(uint32_t x) const {
        int code = int((uint64_t(x) * total()) >> 32);
        if ((code -= zero) < 0)
            return {0, int((x >> 10) & 3) < zeroUp};
        if ((code -= one) < 0)
            return {1, (x & 512) != 0};
        if ((code -= half) < 0)
            return {4 * width, (x & 512) != 0};
        int i = 0;
        while (i < 15 && code >= bins[i]) {
            code -= bins[i];
            ++i;
        }
        int bin = i % 8;
        int first = bin * width + (bin == 0 ? 2 : bin == 4 ? 1 : 0);
        // The upper bits select the interval. Use a separate fraction
        // from the same draw to spread positions within the interval.
        return {first + int(((x >> 5) & 65535) * ((bin + 1) * width - first) >> 16), i >= 8};
    }
};
// Coarse weights from 300-51, 480-101 and 480-48. Adjust the outer
// bins for the mean absolute step and second moment across factory runs.
// Exact masses are removed from their intervals before smoothing.
inline constexpr WanderLaw room300{
    64, {84, 14, 40, 72, 98, 24, 14, 26, 100, 18, 20, 30, 110, 42, 10, 46}, 20, 4, 18};
inline constexpr WanderLaw space480{
    64, {20, 36, 18, 20, 14, 24, 6, 8, 46, 14, 2, 24, 20, 14, 10, 8}, 17, 15, 16};
inline constexpr WanderLaw multi480{
    8, {14, 37, 39, 10, 58, 15, 50, 13, 11, 11, 12, 51, 14, 23, 17, 13}, 70, 39, 10, 3};
inline uint32_t nextWander(uint32_t x) {
    return 1664525u * x + 1013904223u;
}
constexpr uint32_t defaultWander = 314159u;
} // namespace rg
