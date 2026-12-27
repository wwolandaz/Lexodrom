#pragma once
#include "turns70.hpp"
namespace rg::rail70 {
// Late Six Voice swing. Each interval is measured in direction clocks
// (256 scans). Use the same nominal guide on all six programs. It only
// selects a direction, never an audio address or a feedback gain.
inline int steer(int lane, int t, int &x) {
    using turns70::follow;
    if (lane == 2) {
        // Leave the upper rail in two stages. A reflection here would
        // reverse the fractional address for the whole next descent.
        if (t >= 592 && t < 598)
            return follow(x, t < 595 ? 224 : 184);
        // The third reader makes a short excursion above the low edge
        // during the overlap, then returns to the edge and releases.
        if (t >= 703 && t < 716)
            return follow(x, t < 708 ? 56 : t < 715 ? 0 : 36);
        return 0;
    }
    if (lane > 1 || t < 696 || t >= 712)
        return 0;
    // The first pair approaches from opposite sides of a short swing.
    // After one shared return, the second voice joins two clocks later.
    if (t < 702) {
        const int target = lane == 1 ? 248 : (t == 696 || t == 701 ? 256 : 234);
        return follow(x, target);
    }
    if (t < 702 + 2 * lane)
        return 0;
    return follow(x, t == 709 ? 232 : 256);
}
} // namespace rg::rail70
