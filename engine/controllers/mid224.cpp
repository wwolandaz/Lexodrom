#include "vintage.hpp"
#include <algorithm>
#include <cstdlib>

#include "decay224.hpp"
namespace rg {
int Vintage::midScan() {
    const int delta = midRaw - midLatch;
    if (delta >= 0 && delta <= 2)
        return delta == 0 ? 462 : delta == 1 ? 494 : 516;
    const bool up = delta > 0;
    midLatch = midRaw - 2 * up;
    const auto *band = spec->midBands;
    if (!midPicked && (band->from ? midLatch < spec->mid : midLatch > spec->mid)) {
        missed = true;
        const int cost = spec->route.law == MidRoute::Short ? 19 : (spec->bass == 132 ? 7 : 42);
        return spec->miss[0] + cost + 61 * up;
    }
    for (int i = 1; i < spec->midCount && spec->midBands[i].from <= midRaw; ++i)
        ++band;
    midPicked = true;
    previousMid = mid;
    mid = midLatch;
    midCost = band->update;
    midDisplay = band->display;
    return band->scan;
}

void Vintage::applyMid(int64_t at, int work) {
    using namespace decay224;
    if (mid == previousMid)
        return;
    const auto &route = spec->route;
    const auto law = route.law;
    const int channels = spec->count - 12;
    const int v = step(mid), bass = step(code);
    const int difference = bass - v;
    const bool negative = difference < 0;
    const int first = 3381 + 9 * (mid < 8) + 16 * negative - 17 * rising;
    for (int i = 0; i < channels; ++i) {
        auto e = spec->gain[i];
        const int t = first + 391 * i;
        post(at + t, e, (negative ? -1 : 1) * std::abs(bass - step(previousMid)));
        post(at + t + 174, e, difference);
    }
    const bool direct = law == MidRoute::Direct;
    int timeToLevel = first + 391 * channels + (direct ? 525 : 1366 + 9 * (mid < 8));
    if (law == MidRoute::Extended && mid >= 192)
        timeToLevel -= 10;
    for (int i = 0; i < (direct ? 1 : 3) * channels; ++i) {
        const auto &out = route.output[i];
        post(at + timeToLevel, {out.parameter, out.latch}, out.sign * (direct ? v : level(i, v)));
        if (direct)
            timeToLevel += 255;
        else if (law == MidRoute::Short)
            timeToLevel += 1086 + 10 * (i == 2) + (i == 3 ? (mid < 64 ? 10 : -10) : 0);
        else
            timeToLevel += 1086 - 10 * (i == 3) - 10 * (i == 0 && mid >= 128 && mid < 192) +
                           10 * (i == 2 && mid < 192);
    }
    // Four all-pass sections. On the one-channel variants the last
    // two sections keep their initial settings during this adjustment.
    // Once both controls are active the direct and extended networks
    // can also drop below their diffusion limits.
    const int sum = (code + mid) / 16;
    const int correction = 10 * ((sum == 6 || sum == 7 || sum == 8) - (sum >= 10));
    for (int i = 0; i < 2 * channels; ++i) {
        const int g = sectionGain(i);
        int offset;
        if (channels == 2)
            offset = i < 2 ? 4001 - 726 * i - correction : 1471 - 726 * (i - 2);
        else
            offset = (spec->gain[1].latch == 198 ? 6475 : 6425) - (i ? 1852 : correction);
        const auto *edges = spec->gain + channels + 3 * i;
        post(at + work - offset, edges[0], g);
        post(at + work - offset + 207, edges[1], 32 - g * g / 32);
        post(at + work - offset + 414, edges[2], -g);
    }
}
} // namespace rg
