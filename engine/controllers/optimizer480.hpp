#pragma once
#include "mid480.hpp"
#include "size480.hpp"
#include <algorithm>
#include <cmath>

namespace rg::optimizer480 {
inline void early(int *p, bool room, int code, int size, int spread, int predelay) {
    const bool independent = code >= 10;
    const int length = size480::length(size);
    // Linked mode shortens the reflection fan with SIZE. All seven
    // addresses move together. The Room/Plate graph has one extra edge.
    const int width = 28 + (independent ? spread : spread * length / 160);
    constexpr int edge[] = {160, 168, 172, 174, 176, 178, 181};
    constexpr int span[] = {878, 4497, 13488, 2390, 20736, 8154, 16444};
    for (int i = 0; i < 7; i++) {
        const int address = 40961 + 96 * predelay + width * span[i] / 284;
        p[edge[i] + int(room)] = address > 65535 ? 0 : address;
    }
}

// Both filters use complementary Q8 gains. Positions 0 and 1 coincide.
inline void filters(int *p, bool room, int cutoff, int crossover) {
    const int input = 4 * std::max(1, cutoff);
    const int split = 4 * std::max(1, crossover);
    const int k = room ? 100 : 106;
    p[k] = p[k + 1] = 256 - input;
    p[k + 2] = p[k + 7] = input;
    if (room) {
        p[28] = p[30] = split;
        p[32] = p[33] = 256 - split;
    } else {
        p[213] = p[217] = split;
        p[219] = p[220] = 256 - split;
    }
}
} // namespace rg::optimizer480
