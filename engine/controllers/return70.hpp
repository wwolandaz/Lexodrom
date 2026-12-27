#pragma once
#include "swing70.hpp"
#include "lock70.hpp"
namespace rg::return70 {
// A slow crossing of the first two readers, then a retreat of the
// second and fourth readers. Targets are nominal sample positions.
// Only steering uses the virtual position. Actual readers never jump.
constexpr int first = 1020, end = lock70::begin;
inline int ramp(int t, int begin, int span, int height) {
    if (t <= begin)
        return 0;
    return t >= begin + span ? height : (t - begin) * height / span;
}
inline int target(int i, int t) {
    using swing70::pulse;
    switch (i) {
    case 0:
        return 42 + ramp(t, 1020, 46, 132) + pulse(t, 1084, 5, 14, 30);
    case 1:
        return 235 - pulse(t, 1067, 7, 31, 133);
    case 2:
        return 239 - pulse(t, 1061, 4, 21, 62);
    default:
        return 238 - ramp(t, 1098, 39, 222);
    }
}
inline int draw(int i, int t, int &x, uint32_t variation) {
    constexpr uint32_t channels[] = {79175, 238177, 56662, 25365};
    if (t == first)
        x = (i == 0 ? 60 : i == 1 ? 220 : i == 2 ? 252 : 225) * 32;
    int dir;
    // The outer pair enters the periodic leg at opposite ends of
    // the page. First allow a three-turn run across the upper rail,
    // then track a linear fall and recovery. The fourth head follows
    // a steeper descent to the bottom. Only steer, never snap taps.
    if (i == 0 && t >= 1076) {
        int next = 240 - ramp(t + 1, 1084, 18, 144) + ramp(t + 1, 1102, 17, 92);
        dir = (t < 1079 || x / 32 < next) ? 1 : -1;
    } else if (i == 3 && t >= 1100) {
        int next = 226 - ramp(t + 1, 1100, 16, 162) - ramp(t + 1, 1116, 3, 16);
        dir = x / 32 < next ? 1 : -1;
    } else {
        int centre = target(i, t), velocity = target(i, t + 1) - centre;
        int chance = 50 + (centre - x / 32) / 2 + velocity * 3;
        if (centre > 232)
            chance += 15;
        if (centre < 28)
            chance -= 15;
        dir = late70::quantile(i, t, channels[i] ^ variation, variation) < chance ? 1 : -1;
    }
    x = swing70::position(x, dir);
    return dir;
}
} // namespace rg::return70
