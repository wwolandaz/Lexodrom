#pragma once
#include "rt_scale.hpp"
#include "size480.hpp"
#include <algorithm>
#include <cmath>

namespace rg::optimizer480 {
inline int duration(int rt) {
    return rtTime(rt);
}

struct Feedback {
    int midQ8, lowQ8;
    void write(int *p, bool room) const {
        const int g = midQ8 / 256, b = lowQ8 / 256;
        p[185] = -g;
        p[186] = g;
        if (room) {
            p[34] = p[37] = p[213] = p[217] = g;
            p[40] = p[42] = b;
        } else {
            p[6] = p[10] = p[221] = p[224] = g;
            p[227] = p[229] = b;
        }
    }
};

// For each trip through the loop, attenuation is 10^(-blocks/time).
// Low-band feedback compensates for the specified trips relative to the mid
// band. Keep the fractional part until both gains have been calculated.
inline Feedback loop(int blocks, int mid, int bass, int passes) {
    constexpr int tenths[] = {2, 4, 6, 8, 10, 12, 15, 20, 30, 40};
    const int low = mid * tenths[bass] / 10;
    const double gain = 65535 * std::pow(10., -double(blocks) / mid);
    const double tilt = std::expm1(passes * blocks * std::log(10.) * (1. / mid - 1. / low));
    return {int(gain), int(std::clamp(gain * tilt, -65535., 65535.))};
}

inline Feedback feedback(int code, int size, int rt, int bass) {
    const bool independent = code >= 10;
    const int blocks = independent ? 53 * size480::length(size) / 16 : 53;
    return loop(blocks, duration(rt) / (independent ? 1 : 10), bass, 3);
}
} // namespace rg::optimizer480
