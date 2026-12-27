#pragma once
#include "osc300.hpp"
#include <cstdint>

namespace rg {
// Cascade uses a different pot from the two independent mono inputs.
// Interpolate the eight equal-power sections before applying input level.
// Q15 trims fitted to input levels 17, 21 and 25, then checked at pan 51.
inline int cascadeWeight(int position, bool right, int amplitude) {
    if (position == 50)
        return amplitude;
    if (position == 100)
        return right ? 361 * amplitude / 256 : 0;
    constexpr int sine[] = {0, 6392, 12540, 18205, 23170, 27245, 30273, 32138, 32767};
    const int phase = 8 * position;
    const int j = phase / 101, frac = phase % 101;
    const int first = right ? j : 8 - j, second = first + (right ? 1 : -1);
    const int64_t q = sine[first] * (101 - frac) + sine[second] * frac;
    return int(q * (right ? 46285 : 46287) * amplitude / (101LL * 32768 * 32768));
}
inline void cascadeInput300(int *p, int base, int balance, int level) {
    const int amplitude = Osc300::amplitude(level);
    for (int lane = 0; lane < 2; ++lane) {
        const int k = base + 18 * lane;
        const int gain = cascadeWeight(balance, lane != 0, amplitude);
        // The addend carries unity. A residual can add up to 105/256.
        p[k + 1] = int(gain > 251);
        p[k] = p[k + 1] ? std::max(0, gain - 256) : gain;
    }
}
} // namespace rg
