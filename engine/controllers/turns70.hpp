#pragma once
#include "swing70.hpp"
#include <algorithm>
#include <cstdlib>
namespace rg::turns70 {
// Short coordinated turns of the Six Voice scanner. All coordinates
// refer to the nominal 16-sample stride. Only direction is sent to the
// reader, so a different speed or depth never moves a tap discontinuously.
constexpr int stride = 16;
inline int follow(int &guide, int target) {
    const int request = guide / 32 < target ? 1 : -1;
    guide = swing70::position(guide, request);
    return request;
}
// Direction requests repeat every 2048 turns. Around the second bend,
// the three guides share an eight-turn triangular swing. The lead
// reaches its crest one turn early, while the others descend together.
// Targets are expressed in samples on a nominal page. Only the sign of
// the error affects a real reader, including on live depth changes.
inline int swing(int t) {
    return 2 - std::abs(((t + 6) % 8) - 4);
}
// During the return the lead alternates between the lower edge and
// a one-stride margin. Two short retreats are separated by a hold.
// Both retreats use the same reflected position and preserve phase.
inline int lowerEdge(int t, int &guide) {
    const bool first = t > 396 && t < 405;
    const bool second = t >= 410 && t < 415;
    const int target = second ? 24 : first || t == 417 ? 20 : 0;
    return follow(guide, target);
}
inline int approach(int lane, int t, int &guide) {
    const int rise = std::max(0, t - 354);
    int target;
    if (lane == 0)
        target = std::min(108, 60 + 8 * swing(t + 1) + 8 * rise);
    else if (lane == 1)
        target = 140 - 6 * swing(t) + stride * std::max(0, t - 358);
    else
        target = std::max(148, 240 - 8 * (t - 339)) - 6 * swing(t);
    return follow(guide, target);
}
inline int releaseTarget(int t) {
    if (t < 385)
        return 112 - 6 * swing(t);
    return 128 + swing70::pulse(t, 389, 0, 2, 18);
}
// During separation the first reader returns to the low rail and
// the third makes a short excursion in the opposite direction.
inline int separate(int lane, int t, int &guide) {
    if (lane == 0) {
        const int retreat = 96 - 4 * std::max(0, t - 374) + 5 * swing(t);
        return follow(guide, std::min(4 + stride * (389 - t), retreat));
    }
    return follow(guide, releaseTarget(t));
}
// The trio turns together after the low point of the return crossing.
// Their low positions differ, but the upward slope is common.
inline int crossing(int lane, int t, int &guide) {
    const int centre = lane == 0 ? 116 : lane == 1 ? 84 : 154;
    const int rise = t < 1068 ? 0 : stride * (t - 1067);
    return follow(guide, centre + (rise < 40 ? rise : 40));
}
// At the second bend the first two voices approach opposite edges.
// V2 reflects at the top, then moves inwards by one nominal stride
// before returning. V1 stays close to the lower rail for four turns.
inline int opposite(int lane, int t, int &guide) {
    if (lane == 0)
        return follow(guide, 12);
    // With the guide at the upper rail, a positive request reflects.
    const int target = t == 388 ? 256 : t < 393 ? 234 : 248;
    return follow(guide, target);
}
} // namespace rg::turns70
