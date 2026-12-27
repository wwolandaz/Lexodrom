#pragma once
namespace rg::shape300 {
// Hall and Plate share five gains. Only the middle envelope is an
// eight-bit weight. The other outputs are four-bit quantizers.
constexpr int middle(int x) {
    struct Line {
        int start, slope;
    };
    constexpr Line stage[] = {{3, 312},   {9999, 750},   {34011, 312},  {43965, -122},
                              {40063, 0}, {40011, -344}, {29014, -438}, {14997, -93}};
    // The panel reaches the final level one position early.
    if (x >= 253)
        return x == 253 ? 47 : 46;
    const auto line = stage[x / 32];
    return (line.start + line.slope * (x % 32)) / 256;
}
template <int... steps> constexpr int crossings(int x) {
    return (0 + ... + int(x >= steps));
}
constexpr int direct(int x) {
    return 4 - crossings<3, 11, 18, 25>(x);
}
constexpr int front(int x) {
    return 11 - crossings<36, 44, 52, 59, 66, 72, 78, 83, 89, 95, 127>(x);
}
constexpr int rear(int x) {
    return crossings<27, 53, 72, 85, 98, 108, 118>(x) - (x >= 239);
}
constexpr int late(int x) {
    return crossings<44, 88, 125, 145, 162, 177, 191, 206, 220, 248>(x);
}

// Machine A/B in the two-engine programs use a different set of gains.
constexpr int pairRise(int x) {
    return 9 + crossings<48, 111, 174, 238>(x);
}
constexpr int pairStep(int x) {
    return 9 - (x >= 166);
}
constexpr int pairFall(int x) {
    return 9 - crossings<12, 61, 109, 157, 206>(x);
}

// Hall shelf skips level 13 at the top of the scale.
constexpr int shelf(int x) {
    if (x < 13)
        return crossings<8, 11>(x);
    return x - 10 - (x >= 16) + (x >= 24);
}
} // namespace rg::shape300
