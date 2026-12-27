#pragma once
#include <cstdint>
namespace rg::late70 {
// A turn is requested every 256 ticks. Only the request clock repeats.
constexpr int first = 148, cycle = 2048;
constexpr uint32_t factory = 0x291fe235u;
// One calibration shared by all six programs.
constexpr uint32_t stream[] = {185556, 189098, 768064, 117905, 127744, 44811};
// Empirical marginal forward probabilities, percent per turn.
constexpr int bias(int lane, int t) {
    switch (lane) {
    case 0:
        return t < 640 ? 45 : t < 720 ? 70 : t < 1040 ? 45 : t < 1260 ? 62 : 48;
    case 1:
        return t < 1040 ? 66 : t < 1152 ? 53 : t < 1220 ? 38 : t < 1450 ? 68 : t < 1660 ? 50 : 64;
    case 2:
        return t < 210 ? 61 : t < 560 ? 56 : t < 750 ? 50 : 69;
    case 3:
        return t < 1050 ? 65 : t < 1270 ? 30 : 66;
    case 4:
        return t < 512 ? 64 : t < 1024 ? 56 : 65;
    case 5:
        return t < 384    ? 51
               : t < 512  ? 38
               : t < 768  ? 61
               : t < 1088 ? 48
               : t < 1280 ? 68
               : t < 1792 ? 57
                          : 50;
    default:
        return 50;
    }
}
inline int percentile(int t, uint32_t channel) {
    uint32_t v = channel + uint32_t(t) * 0x9e3779b9u;
    v = (v ^ (v >> 16)) * 0x7feb352du;
    v = (v ^ (v >> 15)) * 0x846ca68bu;
    v ^= v >> 16;
    return int((uint64_t(v) * 100) >> 32);
}
// Among the first three voices, the first pair tends to
// separate on the return leg, the inner pair tends to turn together.
// Counter-based draws keep the statistics independent of scan order.
inline int quantile(int lane, int t, uint32_t channel, uint32_t variation) {
    if (lane < 3) {
        int link = percentile(t, 0x31ce8e71u ^ variation);
        bool separate = t >= 768 && t < 1040;
        const int share12 = t < 768 ? 26 : separate ? 32 : 18;
        const int share23 = t < 768 ? 20 : 22;
        if (lane < 2 && link < share12) {
            int q = percentile(t, 0xd650515bu ^ variation);
            return !lane && separate ? 99 - q : q;
        }
        if (lane > 0 && link >= 100 - share23)
            return percentile(t, stream[2] ^ variation);
    }
    if (lane == 3 || lane == 4) {
        // The back pair shares about a quarter of its direction draws.
        if (percentile(t, 0x29f64b0du ^ variation) < 27)
            return percentile(t, 0xb849b769u ^ variation);
    }
    return percentile(t, channel);
}
inline int draw(int lane, int t, int previous, uint32_t variation) {
    const int persistence = lane == 2                            ? (t < 210   ? -19
                                                                    : t < 750 ? -4
                                                                              : -2)
                            : lane == 3 && t >= 1050 && t < 1270 ? 11
                                                                 : 0;
    return quantile(lane, t, stream[lane] ^ variation, variation) <
                   bias(lane, t) + previous * persistence
               ? 1
               : -1;
}
} // namespace rg::late70
