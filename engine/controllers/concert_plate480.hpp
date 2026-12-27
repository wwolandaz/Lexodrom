#pragma once
#include "mid480.hpp"
#include "mix480.hpp"

namespace rg::concertPlate480 {
inline void concertFilters(int *p, int cutoff, int crossover, int rtCut) {
    const int a = 4 * std::max(1, cutoff);
    const int b = 4 * std::max(1, crossover);
    const int c = 4 * std::max(1, rtCut);
    p[78] = p[83] = 256 - a;
    p[81] = p[87] = a;
    p[12] = p[18] = 256 - b;
    p[19] = p[25] = b;
    p[36] = p[41] = 256 - c;
    p[39] = c;
    p[45] = -c;
}
inline void plateFilters(int *p, int cutoff, int crossover, int rtCut) {
    const int a = 4 * std::max(1, cutoff);
    const int b = 4 * std::max(1, crossover);
    const int c = 4 * std::max(1, rtCut);
    p[107] = 256 - a;
    p[112] = a;
    // At codes 61..63 a zero feedback nibble selects the bypass
    // branch. The graph represents this selector as 16.
    const int history = (256 - a) / 16;
    p[118] = history ? history : 16;
    p[120] = a / 16;
    p[205] = p[214] = b;
    p[211] = p[219] = 256 - b;
    p[177] = p[183] = c;
    p[179] = p[187] = (256 - c) / 16;
}

inline void definition(int *p, int code) {
    // Quantize percent first. Each diffuser takes a signed half,
    // quarter or full share of the resulting coefficient.
    const int percent = 256 * code / 100;
    const int gain = std::min(128, 160 * percent / 256);
    for (int edge : {139, 150, 171, 182})
        p[edge] = -gain;
    for (int edge : {3, 13, 155, 166, 187, 198})
        p[edge] = -gain / 2;
    for (int edge : {131, 141, 163, 173})
        p[edge] = gain / 2;
    for (int edge : {5, 147, 157, 179, 189, 209})
        p[edge] = gain / 4;
}
inline void depth(int *p, int code) {
    // Three sections of 21 steps. All weights use the same fraction.
    const int section = std::min(code / 21, 2), x = code - 21 * section;
    auto gain = [&](int a, int b, int c, int d) {
        const int knots[] = {a, b, c, d};
        return ((21 - x) * knots[section] + x * knots[section + 1]) / 21;
    };
    p[51] = p[57] = gain(248, 232, 144, 0);
    p[56] = p[61] = gain(80, 120, 160, 0);
    p[59] = p[64] = -p[56];
    p[62] = p[70] = gain(8, 40, 120, 248);
}
inline void concertDecay(int *p, int rt, int bass) {
    const auto f = optimizer480::loop(80, optimizer480::duration(rt) / 10, bass, 1);
    p[23] = p[32] = f.midQ8 / 256;
    p[26] = p[34] = f.lowQ8 / 4096;
}
inline void plateDecay(int *p, int size, bool independent, int rt, int bass) {
    const int blocks = independent ? 53 * size480::length(size) / 16 : 53;
    const int time = optimizer480::duration(rt) / (independent ? 1 : 10);
    const auto f = optimizer480::loop(blocks, time, bass, 5);
    p[12] = p[172] = p[216] = p[224] = f.midQ8 / 256;
    p[176] = -p[12];
    p[1] = p[220] = f.lowQ8 / 256;
}
inline void plateMix(int *p, int code) {
    auto g = mix480::gains(code);
    p[119] = p[124] = g.dry;
    p[123] = p[128] = g.wet;
}
} // namespace rg::concertPlate480
