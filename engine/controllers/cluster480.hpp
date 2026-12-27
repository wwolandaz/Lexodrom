#pragma once
#include <algorithm>
#include "wander_source.hpp"
#include <cstdlib>

namespace rg::multiPulse480 {
// An empirical envelope for the shared Multi Tap source. Phase advances
// once when a reader has faded out, not once per audio sample. The two
// lanes start at the same origin but can be at different phases at recall.
// The ordinary radius and boundary rules are applied after this proposal.
using Draw = WanderLaw::Draw;

inline Draw launch(unsigned turn) {
    // A four-request dip and recovery repeats eighteen requests later.
    // The inward lobe doubles in magnitude each step before the rebound.
    const int phase = int(turn % 18);
    if (turn < 24 && phase < 4) {
        if (phase < 2)
            return {5 + 51 * phase, phase != 0};
        return {53 + 3 * (phase - 2), false};
    }
    if (turn < 8) {
        const int octave = turn - 4;
        return {std::min(61, 1 + (8 << octave)), octave == 3};
    }
    if (turn < 14) {
        const int group = (turn - 8) / 3;
        const int leg = (turn - 8) % 3;
        return {leg == 0 ? 35 * group : (leg == 1 ? 16 >> group : 39), false};
    }
    if (turn < 18) {
        const int i = (turn - 14) / 2;
        return (turn & 1) ? Draw{39 - 4 * i, true} : Draw{51 + 2 * i, false};
    }
    if (turn < 24)
        return {(turn & 1) ? 60 : 16, bool(turn & 1)};
    // Six triplets. A zero outward proposal still tests the boundary.
    const int group = (turn - 24) / 3;
    if (turn % 3 == 0)
        return {group < 4 ? 0 : 15, group < 4};
    if (turn % 3 == 1)
        return {17, true};
    return group < 3 ? Draw{19 + (3 * group + 1) / 2, bool(group & 1)} : Draw{group - 3, true};
}

// A narrow inward peak recurs after fifteen requests. The shoulders
// differ by four samples. It straddles both the release and recovery.
inline Draw inward(int phase) {
    return {56 - 18 * std::abs(phase) - 2 * phase, false};
}

inline Draw release(unsigned turn) {
    // Rise by 21.5 samples per request, then fall by 16.
    if (turn < 46) {
        const int offset = int(turn) - 42;
        return {offset <= 2 ? 15 + 43 * offset / 2 : 58 - 16, false};
    }
    if (turn < 49)
        return {turn % 3 == 1 ? 61 : (turn % 3 == 2 ? 34 : 1), true};

    // Seven-request groups. The first two have a positive crest,
    // then the crest gives way to the recurring inward peak.
    const int phase = (turn - 49) % 7, group = (turn - 49) / 7;
    if ((group & 1) && phase < 2)
        return {1 + 46 * phase, false};
    if (group == 0 && phase == 1)
        return {34, true};
    if (group == 2 && phase >= 1 && phase <= 3)
        return inward(phase - 2);
    if (turn % 16 == 3)
        return {0, false};
    if (group < 2 && phase >= 4 - (group & 1) && phase <= 5)
        return {std::max(24, 40 - 11 * (5 - phase)), true};
    if (phase == 0)
        return {54 - 15 * (group / 2), false};
    if (phase == 2)
        return {52 + 2 * group, false};
    if (phase == 6)
        return {51 - 17 * (group / 2), false};
    return {39, false};
}

inline Draw recovery(unsigned turn) {
    if (turn < 88) {
        const unsigned phase = (turn - 72) % 5;
        if (phase == 0 && turn < 87)
            return {31 - 7 * int((turn / 5) % 2), true};
        if (turn >= 82) {
            if (turn & 1)
                return {36 * int(phase == 0), false};
            return {25 + 7 * int(phase == 4), true};
        }
        if (phase == 1)
            return {turn < 77 ? 40 : 32, turn < 77};
        if (turn >= 79)
            return inward(int(turn) - 80);
        if (phase == 2)
            return {8, false};
        return {39 + 15 * int(phase - 3), false};
    }
    const unsigned phase = (turn - 88) % 3;
    const bool odd = ((turn - 88) / 3) % 2;
    if (!phase)
        return {odd ? 25 : 29, true};
    if (phase == 1)
        return {40, turn < 94};
    return {odd ? 49 : 51, false};
}

inline Draw cycle(unsigned turn) {
    // The reference exhibits an eleven-request period with alternating
    // shallow/deep excursions. Reverse the middle pair every two periods.
    const unsigned phase = (turn - 100) % 11, group = (turn - 100) / 11;
    // A zero outward stroke leaves an approaching tap below the lower bound.
    if (phase == 1 || phase == 4 || phase == 6 || phase == 8)
        return {0, true};
    if (phase == 2 || phase == 5) {
        const int depth = 33 + 16 * int(group % 2) - int(group / 4);
        return {depth + (phase == 2 ? 2 : 0), group % 4 >= 2};
    }
    if (phase == 0 || phase == 3)
        return {phase == 0 ? 16 : 8, false};
    return {phase == 9 ? 54 : (phase == 10 ? 24 : 40), phase != 9};
}

inline Draw descent(unsigned turn) {
    // Six groups alternate long and short downward strokes. Every other
    // group ends with a hold. Zero distance has a sign at a boundary.
    if (turn < 190) {
        const unsigned phase = (turn - 166) % 8;
        if (phase % 4 == 0)
            return {54, false};
        if (phase % 4 == 1)
            return {18, false};
        if (phase % 4 == 2) {
            int group = (turn - 166) / 8;
            return {phase == 2 ? group : 19 + 2 * group, phase == 2 || (group & 1)};
        }
        return {phase == 3 ? 16 : 0, false};
    }
    // Alternating directions give way to a predominantly inward run.
    if (turn < 194)
        return {24, bool(turn & 1)};
    if (turn < 202) {
        const bool tick = (turn - 194) % 3 == 0 && turn > 194;
        return {tick ? 1 : 40, tick};
    }
    // Return pulse in nine-request groups. Only the first has a
    // two-step positive crest.
    const int phase = (turn - 202) % 9;
    if (phase == 0 || phase == 2)
        return {int(phase == 2 && turn > 210), true};
    if (phase <= 3)
        return {15, false};
    if (phase == 4 || phase == 5)
        return {29 + 11 * (phase - 4), phase == 4 || turn < 211};
    return {48, phase == 8};
}

inline Draw draw(unsigned turn, uint32_t random) {
    if (turn < 42)
        return launch(turn);
    if (turn < 72)
        return release(turn);
    if (turn < 100)
        return recovery(turn);
    if (turn < 166)
        return cycle(turn);
    if (turn < 224)
        return descent(turn);
    auto proposal = multi480.draw(random);
    // Retain the ordinary magnitude distribution. Give the source a
    // negative drift for the measured interval only. Beyond that interval
    // fall back to the stationary model rather than extrapolate the bias.
    if (turn < 640)
        proposal.positive = ((random >> 12) & 255u) < (turn < 312 ? 122u : 98u);
    return proposal;
}
} // namespace rg::multiPulse480
