#pragma once
#include "diffusion480.hpp"

namespace rg {
// Cost of the panel takeover up to the display return, modulo the
// 518-clock idle period. The inputs are controller phase and lateness
// relative to the timer interrupt, independent of the graph number.
struct RefreshCost {
    int shift, displayStart, carry;
    static RefreshCost estimate(int offset, int late, int batches) {
        // Empirical bins from quiet edits. These costs extrapolate
        // poorly when the command arrives on another scan slot.
        const bool large = batches == 3;
        if (offset == 0)
            return {0, 237, late >= 400 && late < 456 ? -138 : -42};
        if (offset == 17)
            return {14, 237, late < 176 ? -110 : 74};
        if (offset == 16)
            return {14, 237, -28};
        if (offset == 12)
            return {12, 237, -32};
        if (offset == 21)
            return {21, large ? 240 : 237, large ? 70 : -70};
        if (offset == 24)
            return {24, 237, -122};
        if (offset == 18 && late < 256)
            return {12, 239, -230};
        if (offset == 18)
            return {11, 240, 2};
        if (offset == 13)
            return {11, 240, -90};
        if (offset == 14) {
            const bool shortWait = (late >= 200 && late < 210) || (late >= 218 && late < 222);
            return {11, 240, shortWait ? -8 : late >= 252 ? 32 : 80};
        }
        return {offset, large ? 240 : 237, 0};
    }
};

// Display refresh uses a 250-interrupt cycle. The scan of the controls
// has 25 slots. Two display updates and a slower meter share this cycle.
inline int editedActivity(int job, int m, int start, bool early, int original) {
    const int j = job % 500, k = (j + m) % 500;
    const int deferred = m >= 16 ? 25 : 0;
    const bool mid = start < 100;
    if (j == start || j == start + 250)
        return 7 + (mid ? j == start + 250 : j == start);
    if (j == 30 || j == 280)
        return 9 + (j == 280);
    if (j == 187 - int(early))
        return 11;
    if (j == 437 - int(early))
        return 12;
    if (j == 409 + (original == 18))
        return 13 + (job >= 500);
    if (j == 414 + (original == 13))
        return 15 + (job >= 500);
    if (k % 25 == 2) {
        if (mid) {
            if (k == 427 || k % 250 == 27)
                return 1;
            if (k % 250 == 52 || k % 250 == 202)
                return 2;
            if (k == 402)
                return 4;
            if (k % 250 == 2 || k == 177)
                return 3;
            return 5;
        }
        if (k == 427 + deferred || (m == 21 && k % 250 == 27))
            return 1;
        if ((!deferred && k % 250 == 2) || k == 52 + (m == 24 ? 25 : 0) ||
            k == 302 + (m == 24 ? 25 : 0) || k == 202 + deferred || k == 452 + deferred)
            return 2;
        if (k == 402 + deferred && m != 14)
            return 4;
        if (k == 177 + deferred || k == 227 + deferred || k == (477 + deferred) % 500 ||
            k == 27 + (m == 24 ? 25 : 0) || k == 277 + (m == 24 ? 25 : 0) || (m == 14 && k == 402))
            return 3;
        return 5;
    }
    if ((m == 0 || m == 24) && j % 250 == 46)
        return 6;
    if (m == 14 && j == 430)
        return 6;
    if (m == 21 && (j == 203 || j == 453 || j == 430 || (start == 237 && j % 250 == 3)))
        return 6;
    if (k % 25 != 18)
        return 0;
    if (!m && (k % 250 == 43 || k == 193 || k % 250 == 243 || k == 418 || k == 443))
        return 0;
    if (m == 14 && k == 443)
        return 0;
    if ((m >= 9 && m <= 12) && k % 250 == 43)
        return 0;
    if (m >= 21 && (k % 250 == 18 || k % 250 == 218 || k == 443 || (m == 24 && k % 250 == 68)))
        return 0;
    return 6;
}
} // namespace rg
