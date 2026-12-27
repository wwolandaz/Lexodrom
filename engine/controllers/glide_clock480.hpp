#pragma once
#include <algorithm>
namespace rg::glide480 {
// Clock offsets in whole audio frames relative to the factory start.
// Calibrated for the two observed initial pan layouts. The pan code
// ends a chord at a multiple of 14. MIX has a separate path at knots.
// The two calculations run on the controller before audio reset.
inline int panOffset(int x, bool right, bool crossed, int lane) {
    const bool full = right != crossed;
    if (x == 112)
        return full ? 0 : 8 + crossed + 15 * lane;
    const int chord = x ? (x - 1) / 14 : -1;
    if (!full) {
        if (!crossed || !x || chord == 2 || chord == 3)
            return 0;
        return -lane - (chord == 6);
    }
    if (!crossed)
        return -15 - (chord == 0 || chord == 4 || chord == 5 || chord == 6);
    if (chord == 0 || chord == 5)
        return -15 - lane;
    if (chord == 1 || chord == 7)
        return -16 - lane;
    return chord == 2 ? -15 : -16;
}
inline int mixOffset(int x, bool crossed, int lane) {
    if (x == 255)
        return 0;
    const int chord = x / 32;
    const bool knot = x % 32 == 0;
    if (crossed) {
        if (knot)
            return -14 - (chord == 1 || chord == 2 || chord == 3 || chord == 7);
        if (chord == 4 || chord == 6)
            return -18 + 2 * lane;
        return -14 - (chord == 2);
    }
    if (knot && chord == 2)
        return -13 - lane;
    if (knot || chord == 1 || chord == 2 || chord == 3 || chord == 7)
        return -15 - lane;
    return -16;
}
// Extra pre-audio service for the short initial transfer. Both motors
// start at the same address. Their wait times depend on which side of
// the active window holds that address and whether the turn is limited.
inline int approach(int pd, int width, int travel, bool crossed, int lane) {
    if (pd >= 550)
        return 0;
    if (4 * pd <= std::max(width, travel) + 10)
        return crossed ? 0 : -3;
    const int span = std::max(0, width - travel);
    const int delta = 4 * pd - 1000;
    const int sweep = travel + 2 * span;
    if (delta + span <= 0)
        return (crossed ? -2 : -5 - lane) - (span - delta < sweep);
    if (delta <= span)
        return crossed ? 0 : -4;
    if (delta + span < sweep)
        return crossed ? -1 : -4;
    if (delta + span < 2 * sweep)
        return crossed ? (lane ? 0 : 2) : -3;
    return crossed ? (lane ? 0 : 2) : -1 - lane;
}
// Combining setup costs is an approximation. Do not apply these
// offsets to edits once a head is already running.
template <class Dial> inline int offset(Dial dial, bool crossed, int lane) {
    int shift = mixOffset(dial(6), crossed, lane);
    shift += panOffset(dial(16), false, crossed, lane);
    shift += panOffset(dial(17), true, crossed, lane);
    if (!crossed && dial(4) >= 99)
        shift -= 2;
    if (crossed && lane && (dial(4) < 99 || dial(5) < 99 || dial(15) == 0))
        shift--;
    return shift;
}
} // namespace rg::glide480
