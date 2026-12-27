#pragma once
#include <algorithm>
namespace rg {
// One physical level may feed two successive stereo multiplier stages.
struct VoiceRoute {
    int voice, offset, edge[9];
    static constexpr int gain(int position) {
        // Count detents down from FULL. The five-bit taper uses nearest
        // rounding above the first knee and truncation on the quiet ramps.
        const int n = std::clamp(530 - position, 0, 35);
        if (n < 7)
            return 31 - (7 * n + 2) / 5;
        if (n < 16)
            return 28 - n;
        if (n < 21)
            return (70 - 2 * n) / 3;
        if (n < 25)
            return 30 - n;
        return (36 - n) / 2;
    }
    void write(int *p, int position) const {
        // Bit planes and enables for partial sums with nonzero remainders.
        const int g = gain(position);
        constexpr int mask[] = {2, 1, 4, 3, 8, 7, 16, 15, 31};
        for (int i = 0; i < 9; ++i)
            p[edge[i]] = (g & mask[i]) != 0;
    }
};
struct VoiceRamp {
    int current = 0, origin = 0, goal = 0, remaining = 0, step = 0, steps = 0;
    void target(int next, int latency) {
        if (next == goal)
            return;
        goal = next;
        origin = current;
        step = 0;
        // Encoder travel is grouped into scan passes. The phase is
        // estimated from independent trials, not sample exact.
        steps = std::min(3, std::abs(next - current));
        remaining = steps ? latency + 1 : 0;
    }
    void advance(const VoiceRoute &route, int *p, int period) {
        if (!remaining || --remaining)
            return;
        current = origin + (goal - origin) * ++step / steps;
        route.write(p, current);
        if (step < steps)
            remaining = period;
    }
};
} // namespace rg
