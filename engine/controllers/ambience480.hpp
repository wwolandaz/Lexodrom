#pragma once
#include "panel.hpp"
#include "mix480.hpp"

namespace rg::ambience480 {
// Four all-pass pairs, ordered by edge in the Ambience graph.
// Diffuser480 applies Q8 truncation before scaling each signed weight.
inline constexpr std::initializer_list<Curve> diffusion = {
    {92, DiffuserGain, {}, -192}, {104, DiffuserGain, {}, 192}, {106, DiffuserGain, {}, -192},
    {112, DiffuserGain, {}, -80}, {117, DiffuserGain, {}, 192}, {119, DiffuserGain, {}, 160},
    {122, DiffuserGain, {}, -80}, {128, DiffuserGain, {}, 160},
};

// Both input paths use the same four-sample detent (1/12 ms at 48 kHz).
// These are ring coordinates. The right wet reader runs one slot earlier.
// Even the last position remains within the same 16-bit address range.
constexpr int inputAddress(int code) {
    return 60537 + 4 * code;
}
inline void predelay(int *p, int code) {
    p[134] = inputAddress(code);
    p[145] = p[134] - 1;
}
inline void dryDelay(int *p, int code) {
    p[121] = p[129] = inputAddress(code);
}

// REVERB LEVEL controls the late return. Both four-bit multipliers
// use the upper three bits of the seven-bit panel code.
inline void reverbLevel(int *p, int code) {
    p[1] = p[226] = code / 16;
}

// ROLLOFF is a stereo one-pole filter with complementary four-bit weights.
inline void rolloff(int *p, int code) {
    const int feed = std::max(1, code / 4);
    p[220] = p[234] = 16 - feed;
    p[223] = p[237] = feed;
}

// The seven pairs start in the same parked state across all rooms.
// A stored rate is already driving both scans before the first audio block.
inline void preroll(Spin480 &s, const Spin480Spec &spec, int rate, int *p, int factorySize,
                    bool lowRolloff = false, int mix = 255) {
    constexpr int parked[2][7][2] = {
        {{127, 144}, {15, 112}, {159, 159}, {223, 175}, {15, 64}, {15, 48}, {223, 223}},
        {{159, 160}, {223, 159}, {127, 191}, {223, 175}, {239, 191}, {239, 191}, {239, 191}}};
    // A stored rate starts with the unfaded upper legs. The first
    // update clamps those above the pair level, consuming scan time.
    constexpr int upper[2][7] = {{239, 127, 159, 175, 175, 191, 223},
                                 {191, 159, 191, 175, 191, 191, 191}};
    s.rate = rate;
    s.lead = 0;
    // Each measured axis crosses the others at the factory settings.
    // Keep the estimate for combinations outside the single-axis sweeps.
    AmbienceClock::Budget budget{2898000, 2895400};
    if (const auto *clock = spec.ambienceClock; clock && s.size == factorySize) {
        if (lowRolloff && rate && rate == spec.rate && s.depth == spec.wander)
            budget = clock->lowRolloff;
        else if (s.depth == spec.wander && rate)
            budget = clock->speed[spinClockBand(rate)];
        else if (rate == spec.rate && rate)
            budget = clock->duration(s.depth, s.radius() < Spin480::range(s.depth));
        if (mix != 255 && rate && spinClockBand(rate) == clock->mix.speedBand &&
            s.depth == spec.wander) {
            const auto delta = clock->mix.delta[mix480::clockBand(mix)];
            budget.a += delta.a;
            budget.b += delta.b;
        }
    }
    s.selectSource(s.channel[0].uniform, s.initialSeed);
    for (int l = 0; l < 2; ++l) {
        auto &c = s.channel[l];
        const auto &lane = spec.lanes[l];
        c.turn = 0;
        c.wrapPending = false;
        c.clusterSeed = 0x545209d3u;
        c.index = c.part = c.count = c.rateWait = c.depthWait = 0;
        c.side = 1;
        c.depth = s.depth;
        c.speed = Spin480::velocity(rate);
        c.time = 0;
        for (int j = 0; j < 7; ++j) {
            auto &pair = lane.pairs[j];
            c.phases[j].sense = -1;
            for (int h = 0; h < 2; ++h) {
                const auto &tap = pair.tap[h];
                p[tap.delay] = tap.center;
                p[tap.gain - 1] = parked[l][j][h];
                c.phases[j].q[h] = (rate && h ? upper[l][j] : parked[l][j][h]) * 256;
            }
        }
        if (!rate)
            continue;
        // Measured common pre-roll, in 1/80-sample clocks. Individual
        // scans still depend on the decisions made at each reflection.
        const int ticks = l ? budget.b : budget.a;
        const int frames = (ticks + 79) / 80;
        c.time = 80 * frames - ticks;
        c.phases[0].curve(c.side, lane.pairs[0].level, c.speed);
        // A single scan can drain gain, low and high address writes.
        // Publish them in insertion order even if all are already due.
        while (c.time < 80 * frames) {
            c.publishMulti(p, c.time / 80);
            c.advance(lane, false, c.speed, s.radius(), p);
        }
        // At MIX recall the published graph already includes writes due
        // in frame zero. Consume them once, before the first sample.
        c.publishMulti(p, mix != 255 ? frames : frames - 1);
        c.time -= 80 * frames;
        for (int j = 0; j < c.count; ++j)
            c.pending[j].due -= frames;
    }
}

// Restoring the factory setting before rendering also restores the
// in-flight taps and the relative phase of the two source readers.
inline void restoreRate(Modulators &motion, int *p, const int *factory, bool lowRolloff = false,
                        int mix = 255) {
    auto &s = motion.spin;
    const auto seed = s.initialSeed;
    const bool uniform = s.channel[0].uniform;
    s = {};
    s.start(motion.rotation, motion.spec.id);
    if (lowRolloff || mix != 255) {
        // ROLLOFF keeps the published factory state. A changed MIX can
        // move both the scan and the reader positions before frame zero.
        int scratch[paramCount]{};
        const int lead = s.lead;
        preroll(s, motion.rotation, s.rate, mix == 255 ? scratch : p, motion.spec.spin->size,
                lowRolloff, mix);
        s.lead = lead;
    }
    s.selectSource(uniform, seed);
    if (mix != 255)
        return;
    for (const auto &lane : motion.rotation.lanes)
        for (int j = 0; j < lane.count; ++j)
            for (const auto &tap : lane.pairs[j].tap) {
                p[tap.delay] = factory[tap.delay];
                p[tap.gain - 1] = factory[tap.gain - 1];
            }
}

inline void recallRate(Modulators &motion, int rate, int *p, int mix = 255) {
    const int factorySize = motion.spec.spin ? motion.spec.spin->size : motion.rotation.size;
    preroll(motion.spin, motion.rotation, rate, p, factorySize, false, mix);
}

// Distances at the largest room, relative to the corresponding write
// head. Two parts of the graph use adjacent frames of the same ring.
struct Tap {
    int edge, span;
};
inline constexpr Tap taps[] = {
    // Early reflections and feedback
    {0, 18070},
    {2, 42000},
    {5, 22220},
    {10, 24840},
    {15, 28980},
    {17, 18350},
    {20, 21760},
    {22, 32310},
    {24, 25480},
    {26, 35940},
    {29, 37600},
    {31, 29230},
    {33, 16550},
    {35, 32510},
    {37, 36270},
    {39, 20310},
    {41, 39530},
    {43, 24090},
    {45, 16570},
    {47, 27520},
    {49, 30570},
    {51, 20060},
    {53, 33550},
    {56, 37410},
    {58, 22980},
    {61, 26670},
    {63, 41730},
    {65, 41990},
    {67, 41990},
    {69, 30350},
    {73, 34620},
    {75, 37490},
    {76, 48960},
    {78, 40600},
    {83, 49590},
    {85, 49370},
    {93, 15800},
    {100, 50050},
    {101, 48980},
    {105, 49990},
    {107, 15800},
    {113, 49600},
    {115, 49380},
    {118, 50800},
    {125, 50060},
    // Rotating readers
    {150, 4940},
    {158, 5000},
    {160, 4300},
    {164, 5990},
    {166, 4600},
    {168, 7710},
    {170, 5430},
    {172, 8280},
    {174, 7190},
    {176, 8480},
    {178, 7530},
    {180, 9030},
    {182, 7830},
    {184, 9900},
    {186, 8030},
    {188, 3400},
    {190, 8610},
    {192, 3500},
    {194, 3510},
    {196, 5290},
    {198, 3750},
    {200, 9930},
    {202, 5610},
    {204, 10610},
    {206, 6360},
    {208, 11780},
    {210, 10170},
    {213, 10840},
    // Late taps
    {215, 11930},
    {219, 11990},
    {222, 12600},
    {227, 42000},
};

constexpr int address(Tap tap, int size) {
    const int scale = 4 + 32 * size / 9;
    return (tap.edge < 150 ? 1561 : 1560) + tap.span * scale / 160;
}
constexpr bool rotating(int edge) {
    return edge >= 150 && edge <= 213;
}
inline void geometry(int *p, int size) {
    for (auto tap : taps)
        p[tap.edge] = address(tap, size);
}

// Gain edge (one-based), publication lag and delay edge are properties
// of the algorithm. SIZE supplies the centers and the scan supplies Q8.
constexpr void centers(Spin480Spec &spec, int size) {
    for (auto &lane : spec.lanes)
        for (int j = 0; j < lane.count; ++j)
            for (auto &tap : lane.pairs[j].tap)
                for (auto t : taps)
                    if (t.edge == tap.delay) {
                        tap.center = address(t, size);
                        break;
                    }
}
constexpr Spin480Spec rotation(int rate, int depth, int size, const AmbienceClock &clock) {
    Spin480Spec spec{rate,
                     depth,
                     size,
                     false,
                     {{7,
                       0,
                       0,
                       1,
                       false,
                       {
                           {144, 0, 0, -1, {{158, 117, 150, 0}, {164, 115, 158, 0}}},
                           {112, 0, 0, -1, {{168, 113, 164, 0}, {172, 111, 168, 0}}},
                           {192, 0, 0, -1, {{192, 101, 188, 0}, {196, 99, 192, 0}}},
                           {112, 0, 0, -1, {{200, 97, 196, 0}, {204, 95, 200, 0}}},
                           {64, 0, 0, -1, {{176, 109, 172, 0}, {180, 107, 176, 0}}},
                           {48, 0, 0, -1, {{184, 105, 180, 0}, {188, 103, 184, 0}}},
                           {64, 0, 0, -1, {{208, 93, 204, 0}, {212, 91, 208, 0}}},
                       }},
                      {7,
                       0,
                       0,
                       1,
                       false,
                       {
                           {160, 0, 0, -1, {{166, 115, 160, 0}, {170, 113, 166, 0}}},
                           {128, 0, 0, -1, {{174, 111, 170, 0}, {178, 109, 174, 0}}},
                           {192, 0, 0, -1, {{198, 99, 194, 0}, {202, 97, 198, 0}}},
                           {112, 0, 0, -1, {{206, 95, 202, 0}, {210, 93, 206, 0}}},
                           {80, 0, 0, -1, {{182, 107, 178, 0}, {186, 105, 182, 0}}},
                           {80, 0, 0, -1, {{190, 103, 186, 0}, {194, 101, 190, 0}}},
                           {80, 0, 0, -1, {{213, 91, 210, 0}, {219, 89, 213, 0}}},
                       }}},
                     nullptr,
                     nullptr,
                     nullptr,
                     &clock};
    centers(spec, size);
    return spec;
}

// Keep the phase, next draw, gain publications and all delay history.
// Drop split address writes calculated around a superseded center.
inline void recenter(Modulators &m, int *p, const int *desired, int *targets, int size) {
    if (!m.spec.spin && !m.ambience)
        return;
    m.spin.size = m.rotation.size = size;
    const int radius = m.spin.radius();
    for (int l = 0; l < 2; ++l) {
        auto &lane = m.rotation.lanes[l];
        auto &c = m.spin.channel[l];
        int keep = 0;
        for (int i = 0; i < c.count; ++i) {
            const auto write = c.pending[i];
            bool stale = false;
            for (int j = 0; j < lane.count; ++j)
                for (const auto &tap : lane.pairs[j].tap)
                    stale |= tap.delay == write.edge;
            if (!stale)
                c.pending[keep++] = write;
        }
        c.count = keep;
        for (int j = 0; j < lane.count; ++j)
            for (auto &tap : lane.pairs[j].tap) {
                const int edge = tap.delay;
                const int offset = std::clamp(p[edge] - tap.center, -radius, radius);
                targets[edge] = tap.center = desired[edge];
                p[edge] = tap.center + offset;
            }
    }
}
} // namespace rg::ambience480
