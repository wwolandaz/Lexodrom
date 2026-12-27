#pragma once
#include "decay300.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>

namespace rg {
// The same six-stage reverb occurs on either side of Dual Mono and
// Cascade. Layouts express graph indices, in acoustic path order.
struct PairRoom300 {
    int first, second, direct;
    int feedback[7];
    int delay[53];
    void geometry(int *p, int size, int spread, int predelay, bool linked, int spreadSize = -1) const {
        constexpr int spans[] = {65,   20,   140,  66,   5402, 279,  150,  1000, 279,  1228, 1000,
                                 1850, 2135, 1228, 1850, 2578, 2135, 2847, 2578, 3702, 3928, 2847,
                                 141,  3702, 4552, 4980, 3928, 4552, 403,  4980, 887,  1496, 1911,
                                 2233, 2637, 3152, 3426, 3951, 4216, 4762, 5027, 473,  906,  1304,
                                 1735, 2044, 2520, 2868, 3242, 3850, 4382, 4878, 5271};
        static_assert(sizeof spans == sizeof delay);
        const int length = 16 + size;
        for (std::size_t i = 0; i < 53; ++i)
            p[delay[i]] = spans[i] * length / 16;
        const int width = linked ? spread : spread * (spreadSize < 0 ? length : 16 + spreadSize) / 160;
        const int origin = 49153 + 96 * predelay;
        p[direct] = origin;
        p[first] = origin + 8154 * width / 256;
        p[second] = origin + 4497 * width / 256;
    }
    void decay(int *p, int size, int rt, int bass, bool linked) const {
        const auto g = Decay300::loop(Decay300::Network::Pair, size + 16, rt, bass, linked);
        for (int j = 0; j < 7; ++j)
            p[feedback[j]] = j == 2 ? g.low : (j == 0 || j == 4 ? -g.mid : g.mid);
    }
};
inline constexpr PairRoom300 dualLeft{
    32,
    98,
    156,
    {37, 72, 76, 95, 123, 153, 183},
    {4,   10,  18,  24,  36,  40,  52,  61,  66,  80,  86,  94,  102, 104, 114, 122, 126, 134,
     144, 152, 160, 162, 170, 174, 182, 186, 188, 196, 204, 206, 214, 218, 222, 226, 230, 234,
     238, 242, 246, 250, 254, 258, 264, 268, 272, 276, 280, 284, 288, 292, 296, 300, 304}};
inline constexpr PairRoom300 dualRight{
    34,
    100,
    158,
    {39, 73, 79, 97, 125, 155, 185},
    {5,   14,  19,  28,  38,  41,  56,  64,  69,  81,  90,  96,  103, 108, 118, 124, 129, 135,
     148, 154, 161, 166, 172, 178, 184, 187, 192, 200, 205, 210, 216, 220, 224, 228, 232, 236,
     240, 244, 248, 252, 256, 260, 266, 270, 274, 278, 282, 286, 290, 294, 298, 302, 306}};
inline constexpr PairRoom300 reverbDelay{
    31,
    91,
    143,
    {38, 64, 71, 88, 112, 141, 166},
    {4,   14,  19,  26,  37,  40,  51,  56,  60,  73,  82,  87,  93,  96,  106, 111, 115, 124,
     132, 140, 147, 148, 154, 157, 165, 168, 171, 180, 185, 188, 193, 196, 199, 205, 208, 212,
     215, 218, 221, 224, 227, 230, 235, 238, 241, 244, 247, 250, 253, 256, 259, 262, 265}};
inline constexpr PairRoom300 delayReverb{
    35,
    91,
    145,
    {39, 68, 72, 90, 114, 142, 167},
    {8,   15,  21,  27,  38,  42,  51,  58,  61,  75,  83,  89,  95,  97,  107, 113, 116, 125,
     136, 141, 147, 150, 155, 161, 166, 170, 172, 181, 187, 189, 194, 197, 203, 206, 210, 213,
     216, 219, 222, 225, 228, 231, 236, 239, 242, 245, 248, 251, 254, 257, 260, 263, 266}};
} // namespace rg
