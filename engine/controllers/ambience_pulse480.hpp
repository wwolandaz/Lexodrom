#pragma once
#include "wander_source.hpp"

namespace rg::ambiencePulse480 {
using Draw = WanderLaw::Draw;
constexpr unsigned intro = 127, period = 1280;

// Empirical opening envelope in units of one faded-out tap. The same
// contour is scanned independently on each lane, including before recall.
inline Draw opening(unsigned t) {
    if (t < 3)
        return {t ? 285 + 154 * int(t - 1) : 1, t == 2};
    if (t < 26) {
        // The second attack comes three turns late. Each attack has
        // two inward steps followed by a rebound around half scale.
        if (t >= 8 && t < 11)
            return {t == 10 ? 472 : 257 - 3 * (int(t) - 8), true};
        int age = int(t) - (t < 8 ? 3 : 11), group = age / 5;
        switch (age % 5) {
        case 0:
            return {t < 8 ? 458 : 466 + 4 * group - 19 * (group & 1), false};
        case 1:
            return {155, false};
        case 2:
            return {257, true};
        case 3:
            return {t < 8 ? 242 : (group & 1) ? 254 : 198 + 8 * group, true};
        default:
            return {t < 8 ? 148 : 336 - 40 * (group & 1), t > 15};
        }
    }
    if (t < 32) {
        int i = int(t) - 26;
        if (i & 1)
            return {i == 5 ? 29 : 336 - 47 * (i / 2), i == 3};
        return {i == 4 ? 2 : 50 + 53 * (i / 2), i == 0};
    }
    // Six cycles, with a descending pair of shoulders. A zero draw
    // consumes one turn and still runs the asymmetric boundary test.
    int phase = int(t) - 32 - int(t >= 39);
    int cycle = phase / 11, beat = phase % 11;
    int pair = cycle / 2;
    switch (beat) {
    case 0:
        return {17, true};
    case 1:
        return {pair == 2 ? 128 : 256 + 128 * pair, pair == 1};
    case 2:
        return {71 - pair + 32 * (cycle & 1), false};
    case 3:
        return {1, true};
    case 4:
        return {80, true};
    case 5:
        return {cycle ? 0 : 256, cycle != 0};
    case 6:
        if (t == 38)
            return {183, true};
        break;
    }
    // The first cycle has an extra crest, shifting its last four beats.
    int leg = beat - 6;
    if (leg == 2)
        return {2, false};
    return {(leg & 1) ? 301 - 32 * (leg - 1) : 196 - 5 * leg, bool(leg & 1)};
}

// A second run of six double crests. The two shoulders move by one
// unit per pair of cycles. The zero is a descending step at a boundary.
inline Draw doubleCrest(unsigned age) {
    const int cycle = age / 11, beat = age % 11, pair = cycle / 2;
    const int shoulder = 71 + 32 * (cycle & 1) - pair;
    switch (beat) {
    case 0:
        return {33, true};
    case 1:
    case 4:
        return {pair == 1 ? 384 : 256 - 64 * pair, pair == 1};
    case 2:
        return {shoulder, false};
    case 3:
        return {17, true};
    case 5:
        return {shoulder - 4, false};
    case 6:
        return {1, true};
    case 7:
        return {80, true};
    case 8:
        return {0, false};
    case 9:
        return {237, true};
    default:
        return {176, false};
    }
}

// A proposal's direction and upper range determine the two low bits
// of the following magnitude. The three populations differ in drift,
// spread, probability of a zero low byte and near-zero travel.
struct Population {
    int transition[4][4];
    int weight[4][10]; // low byte zero, 1..3, then eight 32-unit bands
};
inline constexpr Population bridge = {{{0, 1, 2, 3}, {2, 1, 2, 1}, {3, 1, 6, 1}, {0, 3, 2, 1}},
                                      {{0, 0, 1, 2, 0, 0, 0, 0, 1, 1},
                                       {0, 0, 0, 2, 1, 2, 0, 0, 0, 1},
                                       {0, 0, 5, 1, 1, 0, 0, 2, 1, 2},
                                       {2, 0, 0, 0, 3, 1, 0, 0, 0, 0}}};
inline constexpr Population firstPass = {{{2, 4, 6, 8}, {5, 10, 4, 9}, {10, 6, 2, 5}, {3, 9, 10, 8}},
                                         {{1, 0, 2, 12, 0, 0, 0, 0, 0, 5},
                                          {0, 2, 1, 4, 8, 2, 0, 1, 5, 6},
                                          {4, 1, 2, 2, 3, 4, 0, 1, 4, 1},
                                          {1, 1, 3, 3, 11, 5, 5, 0, 1, 0}}};
inline constexpr Population late = {
    {{64, 55, 28, 91}, {60, 115, 63, 85}, {69, 68, 55, 70}, {46, 84, 116, 44}},
    {{42, 20, 20, 57, 18, 5, 4, 6, 52, 15},
     {20, 35, 51, 20, 26, 38, 8, 7, 75, 42},
     {2, 7, 56, 46, 23, 26, 11, 23, 51, 17},
     {13, 11, 76, 36, 49, 25, 4, 6, 35, 35}}};

inline Draw propose(const Population &pop, uint32_t &state) {
    const unsigned prev = state & 3;
    uint32_t r = nextWander(state);
    const auto &line = pop.transition[prev];
    int ticket = int((uint64_t(r) * (line[0] + line[1] + line[2] + line[3])) >> 32);
    unsigned mode = 0;
    while (ticket >= line[mode]) {
        ticket -= line[mode];
        ++mode;
    }
    const auto &w = pop.weight[mode];
    const int atom = prev ? w[1] : w[0];
    const int pool = prev ? pop.transition[1][mode] + pop.transition[2][mode] + pop.transition[3][mode]
                          : pop.transition[0][mode];
    r = nextWander(r);
    int value = prev;
    if (!atom || int((uint64_t(r) * pool) >> 32) >= atom) {
        int total = 0;
        for (int j = 2; j < 10; j++)
            total += w[j];
        r = nextWander(r);
        ticket = int((uint64_t(r) * total) >> 32);
        int band = 0;
        while (ticket >= w[2 + band]) {
            ticket -= w[2 + band];
            ++band;
        }
        const int offset = band ? int((r >> 12) & 7) : 1 + int(((r >> 12) & 65535) * 7 >> 16);
        value += 32 * band + 4 * offset;
    }
    state = (r & ~3u) | mode;
    return {int(128 * (mode & 2)) + value, !(mode & 1)};
}

// One phase per statistical region, shared by both lanes, every spin
// speed and all programs. The initial 127 requests are made only once.
inline Draw next(uint32_t &turn, uint32_t &state) {
    unsigned i = turn++;
    if (turn == intro + period)
        turn = intro;
    if (i < 98)
        return opening(i);
    if (i == 98)
        state = 240208u;
    if (i == intro)
        state = 428482u;
    if (i >= 228 && i < 294)
        return doubleCrest(i - 228);
    if (i == 294)
        state = 51605u;
    return propose(i < intro ? bridge : i < 228 ? firstPass : late, state);
}
} // namespace rg::ambiencePulse480
