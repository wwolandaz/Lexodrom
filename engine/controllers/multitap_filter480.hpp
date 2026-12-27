#pragma once
#include <algorithm>
#include <cmath>
#include "mix480.hpp"

namespace rg::multitap480 {
// FEEDBACK LVL. Each group of six attenuation units halves the gain.
// The lower end has wider steps. The final step below unity is 1/2.
inline int feedback(int x) {
    if (!x)
        return 0;
    const double loss = x == 1    ? 48
                        : x <= 4  ? 48 - 3 * x
                        : x == 5  ? 32
                        : x <= 8  ? 48 - 3 * x
                        : x <= 15 ? 40 - 2 * x
                        : x <= 24 ? 25 - x
                        : x == 25 ? 0.5
                                  : 0;
    return std::min(255, int(std::lround(256 * std::exp2(-loss / 6))));
}

// A live ramp occupies the same service loop as the moving readers.
// Estimate the delay in samples. Unity wet has a separate ramp, and
// its small final dry step can take an extra pass through the loop.
inline int service(int key, int from, int to, bool busy) {
    if (key == 6)
        return std::max(1, from) == std::max(1, to) ? 45 : 1296;
    if (key != 9)
        return 0;
    const auto a = mix480::gains(from), b = mix480::gains(to);
    if (to == 255) {
        if (a.dry <= 4)
            return busy ? 2950 : 2140;
        return 1690;
    }
    if (from == 255 && b.dry <= 4)
        return 1540;
    return 1319;
}

// These writes touch only the stationary part of the graph. The forty
// moving readers and their gain envelopes are owned by Spin480.
inline void apply(int *p, int key, int code) {
    switch (key) {
    case 6:
        p[76] = p[79] = 4 * std::max(1, code);
        p[75] = p[81] = 256 - p[76];
        break;
    case 9: {
        const auto gain = mix480::gains(code);
        p[64] = p[70] = gain.dry;
        p[67] = p[71] = gain.wet;
        break;
    }
    case 7:
        p[138] = p[150] = 100 + 96 * code;
        break;
    case 8:
        p[143] = p[153] = feedback(code);
        break;
    case 11:
        p[59] = p[66] = 39001 + 96 * code;
        break;
    case 12:
        p[82] = p[94] = 16 - code / 4;
        p[83] = p[96] = -(code / 4);
        break;
    case 13:
        p[88] = p[105] = 16 - code / 4;
        p[95] = p[106] = -(code / 4);
        break;
    }
}
} // namespace rg::multitap480
