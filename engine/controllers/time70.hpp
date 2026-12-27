#pragma once
#include "six_voice70.hpp"
#include "panel.hpp"

namespace rg::time70 {
inline bool handles(Role role) {
    return role == CascadeBeat || role == VoiceBeat || role == VoiceTime || role == DelayBeat ||
           role == DelayTime || role == ModBeat || role == ModTime;
}
// The bottom part of the panel is quadratic. Above 50 ms the step
// doubles at 100, 200 and 400 ms. Convert at 1625/48 samples per ms.
constexpr int nominal(int n) {
    if (n < 98)
        return (n + 2) * (n + 2) * 1625 / 9600;
    const int ms = n <= 148   ? n - 48
                   : n <= 198 ? 2 * (n - 98)
                   : n <= 248 ? 4 * (n - 148)
                              : 8 * (n - 198);
    return std::min(30326, (ms * 1625 + 18) / 48);
}
constexpr int samples(int n) {
    // Calibration of the shared time scale. Two individual stops
    // fall outside the one-sample rounding band.
    if (n == 159)
        return 4096;
    if (n == 310)
        return 30333;
    constexpr int earlier[] = {85,  88,  91,  94,  98,  102, 103, 104, 105, 109, 110,
                               111, 112, 185, 267, 271, 272, 278, 284, 290, 296, 302};
    constexpr int later[] = {15, 16, 45, 54, 55, 72};
    for (int k : earlier)
        if (k == n)
            return nominal(n) - 1;
    for (int k : later)
        if (k == n)
            return nominal(n) + 1;
    return nominal(n);
}
inline void set(int *p, Role role, int voice, int value, int master) {
    const bool chorus = role == VoiceBeat || role == VoiceTime;
    const bool mod = role == ModBeat || role == ModTime;
    int frames;
    if (role == CascadeBeat) {
        constexpr int taps[] = {70, 150, 230, 430, 510, 590};
        const int unit = 84637 / master;
        const int raw = unit * std::min(value - 500, 26112 / unit);
        // Half a page rounds down. At the lowest page the graph reads
        // from the upper half of the ring (BPM 65 and 78).
        const int offset = 26238 - ((raw + 127) & ~255);
        const int address = offset < 256 ? offset + 32768 : offset;
        p[taps[voice]] = address;
        if (voice == 2 || voice == 5)
            p[voice == 2 ? 38 : 54] = address;
        return;
    }
    if (role == VoiceBeat || role == DelayBeat || role == ModBeat) {
        const int bpm = master;
        if (chorus) {
            six70::beat(p, voice, bpm, value - 500);
            return;
        }
        frames = (84637 / bpm) * (value - 500);
        // Overflow wraps to the last calibrated delay. At 64 BPM,
        // 23 ticks (30406) still fit while 24 ticks select 30326.
        if (frames >= 30720)
            frames = 30326;
    } else {
        const int n = std::clamp(value - (chorus ? 386 : 355) + master, 0, chorus ? 252 : 315);
        frames = samples(n);
    }
    constexpr int delay[] = {149, 310, 531, 676, 792, 909};
    constexpr int moving[] = {149, 296, 504, 636, 768, 900};
    const int tap = chorus ? 90 + 17 * voice : (mod ? moving : delay)[voice];
    p[tap] = (chorus ? (voice < 3 ? 62460 : 47612) : 64510) - frames;
}
} // namespace rg::time70
