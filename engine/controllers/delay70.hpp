#pragma once
#include <algorithm>

namespace rg {
// PCM70 Delay and Mod Delay. Measured panel scale, valid at 0..99%.
// Keep the half step until after the three diffusion ratios are applied.
struct Delay70 {
    static void gain(int *p, int g, bool diffuser, int polarity) {
        // Remainder flags select which rounded partial sums are needed.
        p[0] = (g >> 1) & 1;
        p[1] = g & 1;
        p[2] = (g >> 2) & 1;
        p[3] = (g & 3) != 0;
        if (diffuser)
            ++p;
        p[4] = (g >> 3) & 1;
        p[5] = (g & 7) != 0;
        p[8] = (g >> 4) & 1;
        p[9] = (g & 15) != 0;
        p[11] = g ? polarity : 0;
    }
    static void section(int *p, int lane, int percent) {
        const int halfSteps = 59 * percent / 92;
        int g = std::min(26, halfSteps * (5 - lane / 2) / 8);
        gain(p + 50 + 17 * lane, g, true, lane % 2 ? -1 : 1);
    }
    static void set(int *p, int key, int percent) {
        const int halfSteps = 59 * percent / 92;
        if (key == 3) {
            // At zero the write tap skips a further 1024 ring slots.
            p[64] = percent == 0 ? 64510 : 65534;
            for (int lane = 0; lane < 6; ++lane)
                section(p, lane, percent);
        } else {
            gain(p + (key == 4 ? 18 : 34), halfSteps / 2, false, 1);
        }
    }
};

// Average encoder cadence derived from silent multi-detent trials.
// One job in flight per control. A reversal completes the current pair
// group before turning back. No per-command timestamps in the player.
struct Encoder70 {
    struct Travel {
        int current = 0, goal = 0, next = 0, lane = 0, wait = 0;
        void request(int dest) {
            goal = dest;
            if (!lane && goal == current)
                wait = 0;
            else if (!wait)
                wait = 671;
        }
        void advance(int *p, int key, bool v3) {
            if (!wait || --wait)
                return;
            if (!lane)
                next = current + (goal > current ? 1 : -1);
            int elapsed = 0;
            if (key == 3) {
                if (!lane)
                    p[64] = next == 0 ? 64510 : 65534;
                Delay70::section(p, lane, next);
                // Two polarities per all-pass section. The third pair
                // starts around 47 (V2) or 49 (V3) frames into the job.
                const int pair = lane / 2;
                const int offset = v3 ? 8 : 7;
                auto onset = [=](int i) { return ((v3 ? 49 : 47) * i) / 2; };
                elapsed = onset(pair) + (lane % 2) * offset;
                if (++lane < 6) {
                    wait = onset(lane / 2) + (lane % 2) * offset - elapsed;
                    return;
                }
                lane = 0;
            } else
                Delay70::set(p, key, next);
            current = next;
            if (current != goal)
                wait = 1600 - elapsed;
        }
    };
    Travel edits[3]{};
    bool active = false, v3 = false;
    void tick(int *p) {
        active = false;
        for (int i = 0; i < 3; ++i) {
            edits[i].advance(p, i + 3, v3);
            active |= edits[i].wait != 0;
        }
    }
};
} // namespace rg
