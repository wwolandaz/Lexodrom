#pragma once
#include <algorithm>
namespace rg::random480 {
// Approximate the running RT transition using sample time at 48 kHz.
// A short send and feedback crossfade precedes the slow HF opening.
struct HoldRamp {
    int elapsed = 0, level = 0, mid = 0, bass = 0, hf = 0;
    void start(const int *p) {
        elapsed = 1;
        level = p[129];
        mid = p[157];
        bass = p[0];
        hf = p[2];
    }
    static int move(int from, int to, int time, int length) {
        return from + (to - from) * std::clamp(time, 0, length) / length;
    }
    void advance(int *p) {
        // The controller moves in steps. Update at most once per 32 frames.
        const int t = elapsed - 1;
        if (!(t % 32))
            write(p, t);
        if (t >= 720000)
            elapsed = 0;
        else
            ++elapsed;
    }
    void write(int *p, int t) const {
        if (t <= 4160) {
            p[129] = move(level, 0, t - 320, 2432);
            p[138] = move(level, 0, t - 400, 2000);
            constexpr int path[] = {157, 163, 193, 199, 245, 250};
            for (int j = 0; j < 6; ++j) {
                const int delay = 960 + 160 * (j / 2) - 288 * (j % 2);
                p[path[j]] = move(mid, 256, t - delay, 2760);
            }
            p[0] = p[248] = move(bass, 0, t - 672, 2000);
        }
        const int steps = std::max(0, t - 1200) / 6000;
        const int direct = std::min(16, 16 - hf + std::max(0, t - 4960) / 6000);
        const int history = direct == 16 ? 0 : std::max(1, hf - steps);
        p[2] = p[7] = p[169] = p[174] = history;
        p[5] = p[10] = p[172] = p[177] = direct;
        const int scatter = std::max(0, 128 - std::max(0, t - 1024) / 5600);
        p[12] = p[17] = p[179] = p[184] = scatter / 2;
        p[18] = p[24] = p[185] = p[191] = -scatter;
    }
};
} // namespace rg::random480
