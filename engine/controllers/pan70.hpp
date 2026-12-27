#pragma once
#include "panel.hpp"
#include <algorithm>

namespace rg::pan70 {
// The two stereo sums use the same bit planes. The first voice has a
// memory write between the low and high bits. Later Cascade voices omit it.
inline void full(int *p, int base, int value, bool first) {
    int hi = base + (first ? 5 : 4);
    Binding{base + 1, base, base + 2, hi, hi + 4, base + 3, hi + 1, hi + 5, -1, -1}.write(p, value, 1);
    p[hi + 7] = value != 0;
}
inline void coarse(int *p, int base, int value, int enable) {
    const int g = value >> 2;
    p[base] = (g >> 1) & 1;
    p[base + 1] = g & 1;
    p[base + 4] = g >> 2;
    p[base + 5] = (g & 3) != 0;
    p[base + enable] = g != 0;
}
inline void write(int *p, Role family, int voice, int code) {
    const int percent = std::clamp(code - 462, 0, 100);
    const int right = 255 * percent / 800;
    const int left = std::min(31, 32 - right);
    const bool six = family == SixPan70, mod = family == ModPan70, cascade = family == CascadePan70;
    if (voice == 1) {
        full(p, cascade ? 313 : six ? 435 : mod ? 446 : 473, left, true);
        full(p, cascade ? 673 : six ? 981 : mod ? 986 : 980, right, true);
    } else if (cascade) {
        full(p, 330 + 16 * (voice - 2), left, false);
        full(p, 690 + 16 * (voice - 2), right, false);
    } else {
        const int offset = 9 * (voice - 2);
        coarse(p, (six ? 451 : mod ? 462 : 489) + offset, left, voice == 6 ? (six ? 7 : 9) : 8);
        coarse(p, (six ? 997 : mod ? 1002 : 1005) + offset, right, voice == 6 ? 7 : 8);
    }
}
inline bool handles(Role family) {
    return family == SixPan70 || family == DelayPan70 || family == ModPan70 || family == CascadePan70;
}
} // namespace rg::pan70
