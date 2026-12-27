#pragma once
#include <algorithm>
namespace rg {
// Multi Tap starts scanning before the audio clock starts. A tap still at
// park has not supplied evidence for a move. A moved tap can sit against
// either boundary with a small residual. Carry that residual to the new
// radius. If the first move no longer clips, estimate its magnitude by
// the midpoint of the 0..63 proposal range.
inline int recallTap(int position, int parked, int center, int oldRadius, int radius,
                     bool approaching = false) {
    if (oldRadius == radius || position == parked)
        return position;
    const int lo = std::max(0, center - radius), hi = center + radius;
    const int oldLo = std::max(0, center - oldRadius);
    constexpr int halfStep = 32;
    if (position < center) {
        if (position < parked && position != oldLo)
            return std::max(lo, position);
        if (oldLo > parked && lo < parked)
            return std::max(lo, parked - halfStep);
        return std::clamp(lo + position - oldLo, lo, hi);
    }
    // For a positive move below the radius the controller jumps to
    // the far edge. At small radii that first move stays near park.
    if (approaching && oldRadius > parked + 63 && radius <= parked)
        return std::min(hi, parked + halfStep);
    return std::clamp(hi + position - center - oldRadius, lo, hi);
}
} // namespace rg
