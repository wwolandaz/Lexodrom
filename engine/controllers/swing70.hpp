#pragma once
#include "late_chorus70.hpp"
namespace rg::swing70 {
// Empirical envelope for the first three voices. One unit of t spans
// 256 scanner ticks. A sweep repeats with the direction clock even
// when the real audio heads run at different depths and speeds.
// Desired centre of travel for the first trio, in samples on one page.
// A pulse has a flat top followed by a linear return on each side.
inline int pulse(int t, int centre, int top, int slope, int height) {
    const int d = t < centre ? centre - t : t - centre;
    return d <= top ? height : d >= top + slope ? 0 : height * (top + slope - d) / slope;
}
inline int centre(int lane, int t) {
    if (lane == 0) {
        // Broad first crossing, return to the lower edge and a shorter
        // crossing that locks to the upper edge for the last excursion.
        return 20 + pulse(t, 265, 42, 70, 102) + pulse(t, 360, 6, 22, 61) + pulse(t, 557, 52, 35, 84) +
               pulse(t, 709, 30, 22, 224);
    }
    if (lane == 1) {
        return 239 - pulse(t, 349, 9, 18, 100) - pulse(t, 548, 25, 59, 24);
    }
    // Two separated dips. The last three increasingly deep dips occur
    // closer together. The last one reaches the opposite edge.
    return 237 - pulse(t, 258, 10, 32, 94) - pulse(t, 386, 22, 27, 123) - pulse(t, 539, 10, 32, 117) -
           pulse(t, 637, 12, 32, 179) - pulse(t, 710, 6, 35, 218);
}
} // namespace rg::swing70

namespace rg::swing70 {
constexpr int first = late70::first, end = 768;
inline int position(int x, int h) {
    x += 512 * h;
    return x > 8160 ? 16322 - x : x < 0 ? -x - 2 : x;
}
// Use the same guide for every depth, with the usual shared pair draws.
// Only the direction requests are periodic. The audio taps never reset.
inline int draw(int lane, int t, int previous, int &x, uint32_t variation) {
    constexpr uint32_t stream[] = {130328, 57772, 14436};
    if (t == first)
        x = 32 * (lane == 0 ? 28 : lane == 1 ? 252 : 226);
    const int goal = centre(lane, t);
    const int slope = centre(lane, t + 1) - goal;
    const int error = goal - x / 32;
    int chance = 50 + 3 * slope + (lane == 0 ? error * 3 / 8 : error * 5 / 8);
    // Near a rail the guide spends several turns reflecting in place.
    if (goal >= 230)
        chance += 14;
    if (goal <= 25)
        chance -= 12;
    if (lane == 2 && t < 210)
        chance -= 17 * previous;
    // Change the third stream at the transition to the three deep dips.
    const uint32_t channel = lane == 2 && t < 494 ? 4722 : stream[lane];
    const int q = late70::quantile(lane, t, channel ^ variation, variation);
    const int h = q < chance ? 1 : -1;
    x = position(x, h);
    return h;
}
} // namespace rg::swing70
