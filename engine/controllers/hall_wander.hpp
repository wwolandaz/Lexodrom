#pragma once
#include "wander_source.hpp"
namespace rg {
// Eight interleaved proposal slots. Tap order can drift across slots.
// With zero offset the first 1280 draws cover the original first-pass histogram.
struct HallWander {
    static constexpr unsigned intro = 127, period = 1280;
    static WanderLaw::Draw next(int &phase, unsigned offset = 0, bool parked = false) {
        // One permutation key per rotation slot, shared across both lanes.
        constexpr uint32_t start[] = {32077, 55112, 1463937, 257863, 16555, 108693, 106077, 85931};
        unsigned i = phase;
        phase = i + 1 == period + intro ? intro : i + 1;
        // Permute only the first eight rotations on a live zero-depth
        // launch. This preserves every signed draw and the recurring cycle.
        // Shared seed calibrated on short-reader boundary crossings.
        if (parked && i < 64)
            i = stratum<8, 8>(i, 42807084);
        // Rotate only the recurring ranks. The cursor used for timing
        // and continuation stays in its original coordinate system.
        if (offset && i >= intro)
            i = intro + (i - intro + offset) % period;
        // The initial 127 proposals do not recur. Complete the repeating
        // cycle with a separate shuffle matched to its stationary moments.
        if (i >= period) {
            i -= period;
            return sample(i % 8, i / 8, 2679 + 256 * (i % 8));
        }
        // At most three exchanges per 64 draws, applied in reverse
        // order to map the output position back to its original rank.
        // No exchange crosses the join at 127 or the end of the cycle.
        // These are permutation parameters, independent of preset and SIZE.
        constexpr unsigned char exchange[][3][2] = {
            {{0, 0}, {0, 0}, {0, 0}},       {{58, 57}, {0, 0}, {0, 0}},
            {{10, 54}, {0, 0}, {0, 0}},     {{4, 38}, {8, 40}, {40, 43}},
            {{24, 52}, {8, 40}, {5, 15}},   {{12, 52}, {35, 37}, {27, 60}},
            {{6, 50}, {44, 59}, {18, 23}},  {{38, 62}, {27, 37}, {18, 56}},
            {{14, 36}, {35, 37}, {36, 56}}, {{36, 59}, {29, 45}, {11, 35}},
            {{34, 45}, {2, 4}, {20, 36}},   {{47, 55}, {18, 33}, {16, 24}},
            {{10, 19}, {27, 54}, {0, 48}},  {{27, 49}, {10, 39}, {10, 13}},
            {{29, 35}, {2, 4}, {30, 49}},   {{45, 49}, {20, 36}, {20, 57}},
            {{12, 60}, {37, 53}, {4, 50}},  {{45, 49}, {38, 51}, {6, 25}},
            {{4, 34}, {9, 27}, {12, 26}},   {{27, 53}, {30, 54}, {27, 52}}};
        // Preserve correlation across successive visits to one tap.
        // Exchange ranks of the same slot within the stationary portion.
        constexpr unsigned short cluster[][2] = {{859, 987}, {835, 427},   {883, 995},  {923, 963},
                                                 {955, 707}, {1003, 1067}, {859, 1179}, {899, 195}};
        for (const auto &pair : cluster) {
            if (i == pair[0] || i == pair[1])
                i ^= pair[0] ^ pair[1];
        }
        for (int j = 2; j >= 0; --j) {
            const auto &pair = exchange[i / 64][j];
            if (i % 64 == pair[0] || i % 64 == pair[1])
                i ^= pair[0] ^ pair[1];
        }
        unsigned scan = i / 8;
        // The shortest tap is sensitive to the initial bank crossings.
        // Permute the remaining 152 strata independently of the first eight.
        // Balance full-cycle residence without disturbing early rotations.
        if (scan >= 24)
            scan = 24 + stratum<17, 8>(scan - 24, 1076);
        if (i % 8 == 2 && scan >= 8)
            scan = 8 + stratum<19, 8>(scan - 8, 42908);
        return sample(i % 8, scan, start[i % 8]);
    }
    static uint32_t mix(uint32_t x) {
        x = (x ^ (x >> 16)) * 0x7feb352du;
        x = (x ^ (x >> 15)) * 0x846ca68bu;
        return x ^ (x >> 16);
    }
    template <unsigned width = 10, unsigned height = 16>
    static unsigned stratum(unsigned scan, uint32_t start) {
        // Alternating shifts of a 10 x 16 grid are bijections.
        unsigned x = scan % width, y = scan / width;
        for (unsigned j = 0; j < 3; j++) {
            x = (x + mix(start + 32 * j + y) % width) % width;
            y = (y + mix(start + 32 * j + 16 + x)) & (height - 1);
        }
        return width * y + x;
    }
    // Signed distribution of proposed distances in 16-sample bins.
    // Zero and half-scale have a separate point mass for each sign.
    static constexpr int weights[2][32] = {{37, 34, 52, 13, 6,  2, 6, 18, 29, 3, 12, 5, 48, 18, 30, 14,
                                            73, 44, 47, 18, 11, 3, 1, 28, 8,  5, 7,  3, 40, 4,  13, 10},
                                           {39, 30, 51, 22, 10, 7,  9,  16, 2,  8,  6,
                                            13, 24, 2,  22, 7,  38, 23, 44, 57, 21, 2,
                                            12, 23, 4,  2,  1,  3,  59, 15, 9,  14}};
    static WanderLaw::Draw sample(unsigned slot, unsigned scan, uint32_t start) {
        int rank = 8 * stratum(scan, start) + slot;
        const int sign = rank >= 665;
        if (sign)
            rank -= 665;
        if ((rank -= sign ? 5 : 19) < 0)
            return {0, bool(sign)};
        if ((rank -= sign ? 15 : 4) < 0)
            return {256, bool(sign)};
        int bin = 0;
        while (bin < 31 && rank >= weights[sign][bin])
            rank -= weights[sign][bin++];
        const int skip = (bin == 0 || bin == 16);
        // Midpoints within each bin. Proposals do not depend on SIZE.
        return {16 * bin + skip + (2 * rank + 1) * (16 - skip) / (2 * weights[sign][bin]), bool(sign)};
    }
};
} // namespace rg
