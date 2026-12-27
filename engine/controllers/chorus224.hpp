#pragma once
#include <cstdlib>
#include "fader224.hpp"
#include <algorithm>
#include <cstdint>
namespace rg::chorus224 {
// The five head interpolators sample a common random phase on each turn.
// Odd phase multipliers preserve the uniform marginal of a full-period
// 32-bit stream. Fit once from cold start head reversals, see pool.cpp and balance.cpp.
inline int direction(uint32_t state, int voice) {
    // Phase calibration covers the first 34 changes, not arbitrary
    // later choices. The same oscillator continues after startup.
    struct Voice {
        uint32_t rate, origin;
    };
    static constexpr Voice voices[] = {
#include "voices.inc"
    };
    auto v = voices[voice];
    return (state * v.rate + v.origin) >> 31 ? 1 : -1;
}

// F6 service runs on the same clock as the five interpolators. No delay
// memory access here. The absolute edit path owns the audio read address.
struct Scan {
    Fader224 &fader;
    int &target, &distance;
    bool &picked;
    int &fade, &fine;
    static int digits(int x) {
        return 35 * ((x % 100) / 10) + 77 * (x >= 10) - 78 * (x >= 100) +
               5 * ((x >> 4) + (x & 15) >= 16);
    }
    int poll() {
        const int delta = fader.raw - fader.latch;
        if (delta >= 0 && delta <= 2)
            return fader.poll();
        bool up = delta > 0;
        int code = fader.raw - 2 * up;
        if (!picked && code > 0)
            return fader.poll();
        const bool pickup = !picked;
        picked = true;
        fader.work = 3;
        fader.latch = code;
        int x = std::min(136, code);
        int change = x - target;
        target = x;
        int cost = digits(x) - 15 * (code > 136);
        if (!change)
            return cost + 29897 + 36 * pickup;
        distance = change * 34;
        if (std::abs(change) <= 2) {
            if (!fade)
                fine = distance;
            return cost + (up ? 31054 : 30993);
        }
        fade = fade ? 67 - fade : 66;
        fine = 0;
        return cost + (up ? 31044 : 31017);
    }
    int tick() {
        if (fade) {
            --fade;
            if (!fade) {
                if (std::abs(distance) <= 68)
                    fine = distance;
                return 228;
            }
            if (fade == 33)
                return 522;
            return fade > 33 ? 144 : 234;
        }
        if (!fine)
            return 0;
        int cost = fine > 0 ? 378 : (fine < distance + 17 ? 367 : 388);
        fine += fine > 0 ? -1 : 1;
        return cost;
    }
};
} // namespace rg::chorus224
