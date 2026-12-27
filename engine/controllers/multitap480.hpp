#pragma once
#include "spin480.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>

namespace rg::multitap480 {
// 480L Multi Tap levels follow the host ROM law, without storing ROM bytes.
// Nine knots sit 4 dB apart from -32 dB to 0 dB. Adjacent knots are
// interpolated every 32 coordinate units, then the raw gains are scaled by
// an integer RMS-like norm of the first count-1 pairs.
inline int knot(int k) {
    return int(std::lround(65535.0 * std::pow(10.0, (k - 8) / 5.0)));
}
inline int interp(int coord) {
    if (coord >= 256)
        return knot(8);
    const int bin = coord >> 5, rem = coord & 31;
    const int cur = knot(bin), nxt = knot(bin + 1);
    return cur + ((rem * (nxt - cur)) >> 5);
}
inline int norm(uint32_t sum) {
    int guess = 0x12c;
    while (sum > uint32_t(guess) * uint32_t(guess))
        guess += guess / 8;
    return guess;
}
inline int level(int count, int slope, int index) {
    if (count == 1)
        return 254;
    const int number = count - 1;
    const int code = slope >= 254 ? 256 : slope;
    int raw[10];
    for (int i = 0; i < count; ++i) {
        const int coord = i * (2 * code - 256) / number + 256 - code;
        raw[i] = interp(coord) >> 4;
    }
    uint32_t sum = 0;
    for (int i = 0; i < number; ++i)
        sum += uint32_t(raw[i]) * uint32_t(raw[i]);
    const int scale = norm(sum);
    return std::min(254, (raw[index] << 8) / scale);
}

inline Spin480::Phase initial(int lane, int i) {
    constexpr int start[2][10][2] = {{{127, 127},
                                      {255, 7},
                                      {239, 8},
                                      {207, 47},
                                      {191, 63},
                                      {175, 79},
                                      {159, 95},
                                      {143, 111},
                                      {127, 127},
                                      {143, 111}},
                                     {{255, 15},
                                      {239, 15},
                                      {223, 31},
                                      {207, 47},
                                      {191, 63},
                                      {175, 79},
                                      {159, 95},
                                      {143, 111},
                                      {127, 127},
                                      {111, 143}}};
    return {{start[lane][i][0] * 256, start[lane][i][1] * 256}, -1};
}
} // namespace rg::multitap480

namespace rg::multitap480 {
// Short factory programs omit the last readers. Their coordinates follow
// the same two interleaved delay chains, except at the stereo wrap.
inline void extend(SpinLane &lane, int l, int first) {
    for (int i = first; i < 10; ++i) {
        auto &pair = lane.pairs[i];
        int edge = 8 * (i - 3) + (l ? 13 : 7), lag = (l ? 157 : 160) - 4 * (i - 3);
        pair.tap[0] = {edge, lag, edge - 4, 0};
        pair.tap[1] = {-edge - 4, lag - 2, edge, 0};
        if (l && i == 9) {
            pair.tap[0] = {63, 133, 57, 0};
            pair.tap[1] = {-66, 131, 63, 0};
        }
    }
}

// SPIN zero at recall uses all ten parked pairs, including readers which
// the running controller would mute. These are DSP gains, distinct from
// the starting Q8 oscillator states.
inline void park(SpinLane &lane, int l, int *p, bool stopped) {
    // Short factory programs describe only the active pairs. Parking also
    // touches the inactive pairs, whose gain indices are one-based.
    if (lane.pairs[9].tap[0].gain == 0)
        extend(lane, l, lane.count);
    constexpr int gain[2][10][2] = {{{128, 128},
                                     {0, 248},
                                     {16, 247},
                                     {48, 208},
                                     {64, 192},
                                     {80, 176},
                                     {96, 160},
                                     {112, 144},
                                     {128, 128},
                                     {112, 144}},
                                    {{0, 240},
                                     {16, 240},
                                     {32, 224},
                                     {48, 208},
                                     {64, 192},
                                     {80, 176},
                                     {96, 160},
                                     {112, 144},
                                     {128, 128},
                                     {144, 112}}};
    for (int i = 0; i < 10; i++)
        for (int h = 0; h < 2; h++) {
            const auto &t = lane.pairs[i].tap[h];
            p[t.delay] = t.delay < 100 ? 101 : 100;
            p[std::abs(t.gain) - 1] = stopped ? (t.gain < 0 ? -1 : 1) * gain[l][i][h] : 0;
        }
}

inline void start(Spin480 &spin, Spin480Spec &spec, int *p, bool motionEdit = false) {
    spin.lead = 0;
    spin.selectSource(spin.channel[0].uniform, spin.initialSeed);
    for (int l = 0; l < 2; ++l) {
        auto &lane = spec.lanes[l];
        auto &c = spin.channel[l];
        c.turn = 0;
        c.clusterSeed = 0x545209d3u;
        c.speed = Spin480::velocity(spin.rate);
        c.depth = spin.depth;
        c.index = c.side = c.part = c.count = c.rateWait = c.depthWait = 0;
        c.time = 0;
        park(lane, l, p, !c.speed);
        for (int i = 0; i < 10; ++i)
            c.phases[i] = initial(l, i);
        if (!c.speed)
            continue;
        c.phases[0].curve(0, lane.pairs[0].level, c.speed);
        // Approximate controller-only preroll, in 1/80 sample ticks.
        // No audio is consumed and the delay memory is left untouched.
        const int ticks = motionEdit && spec.multiClock && c.useCluster
                              ? spec.multiClock->duration(spin.rate, spin.depth, spec.rate, l)
                              : 2665600 - 2700 * l + 460 * (10 - lane.count);
        const int frames = (ticks + 79) / 80;
        c.time = 80 * frames - ticks;
        while (c.time < 80 * frames) {
            c.publishMulti(p, c.time / 80);
            c.advance(lane, true, c.speed, spin.radius(), p);
        }
        c.publishMulti(p, frames - 1);
        c.time -= 80 * frames;
        for (int i = 0; i < c.count; ++i)
            c.pending[i].due -= frames;
    }
}
} // namespace rg::multitap480
