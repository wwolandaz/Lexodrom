#pragma once
#include "hall_wander.hpp"
#include <algorithm>

namespace rg {
// Ambience uses a short initial distribution, then a revolving population.
// The signs are part of the proposal, even at zero (asymmetric limits).
// Each population is sampled without replacement. No tap history, preset
// parameters or original sequence are needed to generate a rank.
struct AmbienceWander {
    using Draw = WanderLaw::Draw;
    struct Population {
        int negative;
        struct Side {
            int offset16;           // shift of the within-bin midpoint, in sixteenths
            unsigned char mass[8];  // exact magnitudes 0 through 6 and 256
            unsigned char band[32]; // remaining counts in 16-sample bands
        } side[2];
        Draw quantile(int rank) const {
            const bool up = rank >= negative;
            if (up)
                rank -= negative;
            const auto &s = side[up];
            for (int j = 0; j < 8; ++j) {
                if (rank < s.mass[j])
                    return {j == 7 ? 256 : j, up};
                rank -= s.mass[j];
            }
            int band = 0;
            while (rank >= s.band[band])
                rank -= s.band[band++];
            const int first = band == 0 ? 7 : band == 16 ? 1 : 0;
            const int fraction = (2 * rank + 1) * 8 * (16 - first) / s.band[band];
            const int within = std::clamp(first + (fraction + s.offset16) / 16, first, 15);
            return {16 * band + within, up};
        }
    };
    static constexpr Population initial{
        76,
        {{-8, {4, 0, 0, 0, 0, 0, 0, 0}, {0, 9,  3, 4, 0, 1, 3, 1, 13, 0, 0, 1, 5, 5, 1, 0,
                                         1, 14, 2, 1, 0, 0, 0, 1, 4,  0, 0, 0, 2, 0, 1, 0}},
         {0, {1, 0, 0, 0, 0, 0, 1, 2}, {1, 6, 4, 2, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 2, 0,
                                        6, 0, 0, 5, 2, 0, 7, 2, 0, 0, 1, 1, 1, 1, 3, 2}}}};
    static constexpr Population recurring{
        655,
        {{-16, {17, 4, 3, 4, 1, 7, 4, 6}, {16, 28, 54, 11, 6,  1, 5, 21, 16, 3, 12, 4, 45, 17, 34, 15,
                                           83, 35, 51, 18, 11, 3, 1, 30, 4,  5, 8,  4, 41, 4,  12, 11}},
         {7, {5, 9, 4, 2, 0, 0, 8, 14}, {17, 28, 48, 20, 12, 7, 9, 17, 2, 8, 9, 14, 25, 2,  20, 7,
                                         36, 28, 45, 62, 20, 2, 5, 21, 4, 2, 3, 3,  69, 14, 11, 13}}}};
    static constexpr int intro = 127, period = 1280;
    static constexpr uint32_t initialKey = 41524, cycleKey = 2001;
    static Draw first(unsigned index, uint32_t key) {
        // A permutation of 128 ranks with the unused rank bypassed.
        unsigned r = HallWander::stratum<8, 16>(index, key);
        if (r == intro)
            r = HallWander::stratum<8, 16>(r, key);
        return initial.quantile(r);
    }
    static Draw repeat(unsigned index, uint32_t key) {
        return recurring.quantile(HallWander::stratum<40, 32>(index, key));
    }
    static Draw next(int &phase, uint32_t seed) {
        const int i = phase;
        phase = i + 1 == intro + period ? intro : i + 1;
        const uint32_t shift = seed ^ defaultWander;
        return i < intro ? first(i, initialKey ^ shift) : repeat(i - intro, cycleKey ^ shift);
    }
};
} // namespace rg
