#pragma once
#include "panel.hpp"
#include <cstdlib>
namespace rg::newer70 {
// PCM70 delay in native frames, t = number of clicks above zero.
// At 13 MHz / 384, one millisecond is 1625 / 48 frames. The first
// region is quadratic. Preserve the observed quantization exceptions
// (relative delays only, measured on a single tap, see before_scale.tsv).
constexpr int reflectionLength(int t) {
    if (t < 98) {
        const int rounded = (65 * t * (t + 4) + 243) / 384;
        return rounded +
               (t == 15 || t == 16 || t == 45 || t == 46 || t == 54 || t == 55 || t == 72 || t == 97) -
               (t == 85 || t == 88);
    }
    if (t == 159)
        return 4096;
    const int ms = t < 148 ? t - 48 : t < 198 ? 2 * t - 196 : t < 248 ? 4 * t - 592 : 8 * t - 1584;
    const int bias = t < 114 ? 0 : t < 248 ? 18 : 16;
    return (ms * 1625 + bias) / 48 -
           (t == 102 || t == 109 || t == 185 || t == 267 || t == 271 || t == 272 || t == 278);
}
} // namespace rg::newer70

namespace rg::newer70 {
// Per tap: two low bits, high bit, low remainder and signed send.
// Only these five edges belong to the reflection level. Never propagate
// incidental decay or modulation state from a recalled snapshot.
inline void reflectionGain(int *p, bool hall, bool plate, int key, int x) {
    static constexpr int halls[][5] = {{1011, 1012, 1015, 1016, 1021},
                                       {1022, 1023, 1026, 1027, 1031},
                                       {1945, 1946, 1949, 1950, 1954},
                                       {1955, 1956, 1959, 1960, 1962}};
    static constexpr int chambers[][5] = {
        {871, 872, 875, 876, 881},       {882, 883, 886, 887, -892},
        {893, 894, 897, 898, 904},       {1796, 1797, 1800, 1801, 1805},
        {1806, 1807, 1810, 1811, -1815}, {1816, 1817, 1820, 1821, 1823}};
    static constexpr int plates[][5] = {
        {833, 834, 838, 839, -844},      {845, 846, 849, 850, -855},
        {856, 857, 860, 861, 865},       {1808, 1809, 1813, 1814, -1818},
        {1819, 1820, 1823, 1824, -1828}, {1829, 1830, 1833, 1834, 1836}};
    const int i = key % 10 - 1;
    if (i < 0 || i >= (hall ? 4 : 6))
        return;
    auto q = hall ? halls[i] : plate ? plates[i] : chambers[i];
    const int gain = VoiceRoute::gain(x) / 4;
    p[q[0]] = (gain >> 1) & 1;
    p[q[1]] = gain & 1;
    p[q[2]] = gain >> 2;
    p[q[3]] = (gain & 3) != 0;
    p[std::abs(q[4])] = gain ? (q[4] < 0 ? -1 : 1) : 0;
}
} // namespace rg::newer70

#include <cstring>
namespace rg {
inline bool reflectionBank(const Panel &panel, int key) {
    if (key % 10)
        return false;
    const int child = panel.index(key + 1);
    return child >= 0 && std::strstr(panel.spec.fields[child].info.name, " RFL");
}
} // namespace rg

namespace rg::newer70 {
inline int delayEdge(bool hall, bool plate, int key) {
    static constexpr int h[] = {1006, 1017, 1938, 1951};
    static constexpr int c[] = {866, 877, 888, 1792, 1802, 1812};
    static constexpr int p[] = {828, 840, 851, 1804, 1815, 1825};
    return (hall ? h : plate ? p : c)[key % 10 - 1];
}
inline void applyTap(int *out, const Preset &preset, const rd_control &f, int x, bool hall,
                     bool plate) {
    if (f.minimum == 495)
        reflectionGain(out, hall, plate, f.key, x);
    else {
        const int edge = delayEdge(hall, plate, f.key);
        out[edge] =
            preset.initial[edge] + reflectionLength(f.initial - 400) - reflectionLength(x - 400);
    }
}
} // namespace rg::newer70
