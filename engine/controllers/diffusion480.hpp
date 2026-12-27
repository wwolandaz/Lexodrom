#pragma once
#include <algorithm>
#include <cstdlib>

namespace rg {
// 480L all-pass sections. A detent selects a truncated Q8 fraction.
// Half and full precision paths clip at the same internal magnitude.
struct Diffuser480 {
    static int unit(int ratio) { return std::abs(ratio) <= 112 ? 256 : 128; }
    static int magnitude(int ratio, int percent) {
        const int fraction = 256 * percent / 100;
        return std::min(96 * 256, fraction * (std::abs(ratio) * unit(ratio) / 256));
    }
    static int gain(int ratio, int percent) {
        return (ratio < 0 ? -1 : 1) * (magnitude(ratio, percent) / unit(ratio));
    }
    struct Ramp {
        int edge = 0, sign = 0, scale = 0, value = 0, target = 0, step = 0, wait = 0;
        void start(int index, int current, int ratio, int percent, int latency) {
            edge = index;
            sign = ratio < 0 ? -1 : 1;
            scale = unit(ratio);
            value = std::abs(current) * scale;
            target = magnitude(ratio, percent);
            // On interruption the accumulator starts at the published
            // integer coefficient, even if the next gain is fractional.
            step = (std::abs(target - value) / 64) | 1;
            wait = value == target ? 0 : latency + 1;
        }
        int next() {
            value += std::clamp(target - value, -step, step);
            return sign * (value / scale);
        }
    };
    Ramp slots[12]{};
    int count = 0;
    void tick(int *edges) {
        // Aggregate service estimate from independent running edits.
        // One pass visits four or six coefficients per lane.
        bool busy = false;
        const int interval = 2 + 9 * (count / 2);
        for (int i = 0; i < count; ++i) {
            auto &s = slots[i];
            if (!s.wait)
                continue;
            if (!--s.wait) {
                edges[s.edge] = s.next();
                if (s.target != s.value)
                    s.wait = interval;
            }
            busy |= s.wait != 0;
        }
        if (!busy)
            count = 0;
    }
};
} // namespace rg
