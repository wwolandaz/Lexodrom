#pragma once
#include "mix480.hpp"
#include <algorithm>

namespace rg::glide480 {
// Both signed feedback pairs have a centre detent and truncate
// towards zero. The negative wet polarity belongs to the Glide graph.
inline void apply(int *p, int key, int code) {
    switch (key) {
    case 2:
    case 3:
    case 4:
    case 5: {
        constexpr int feedback[] = {52, 53, 57, 63};
        p[feedback[key - 2]] = (code - 99) * 661 / 256;
        break;
    }
    case 6: {
        auto gain = mix480::gains(code);
        p[26] = p[27] = gain.dry;
        p[28] = p[29] = -gain.wet;
        break;
    }
    case 10:
    case 14:
        p[key == 10 ? 24 : 25] = 50002 + 4 * code;
        break;
    case 15:
        p[42] = p[44] = 4 * std::max(1, code);
        p[46] = p[47] = 256 - p[42];
        break;
    case 16:
    case 17: {
        auto gain = mix480::pan(code);
        // Each source has a direct and a crossed path.
        p[key == 16 ? 18 : 23] = gain.dry;
        p[key == 16 ? 22 : 19] = gain.wet;
        break;
    }
    }
}
} // namespace rg::glide480
