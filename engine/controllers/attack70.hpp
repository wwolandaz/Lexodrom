#pragma once
#include "motion.hpp"

namespace rg::attack70 {

// ATTACK 0..99. The top detent reaches the end of the last ramp.
// Interior codes advance one unit per 0.39 percent, truncated before
// splitting the range into thirds. Round the weighted sum only once.
constexpr int phaseFor(int percent) {
    const int code = percent == 99 ? 255 : percent * 100 / 39;
    return 3 * code;
}

constexpr int ramp(int phase, int a, int b, int c, int d) {
    const int left = phase < 256 ? a : phase < 512 ? b : c;
    const int right = phase < 256 ? b : phase < 512 ? c : d;
    const int fraction = phase % 256;
    return (left * (256 - fraction) + right * fraction + 128) / 256;
}

struct Gains {
    int rise, cross, decay;
};
constexpr Gains gains(int percent) {
    const int phase = phaseFor(percent);
    return {ramp(phase, 1, 5, 15, 31), ramp(phase, 31, 29, 18, 0) >> 2, ramp(phase, 10, 15, 20, 0)};
}

// Chamber and Plate use a single three-bit gain in both channels.
// All start values 28..31 quantize to 7 throughout the first segment.
// Choose 31 for the full-scale endpoint. Quantize only after rounding.
constexpr int roomGain(int percent) {
    return ramp(phaseFor(percent), 31, 28, 20, 0) >> 2;
}

inline void writeRoom(int *p, int percent, bool plate) {
    const int value = roomGain(percent);
    if (plate) {
        ShortGain{867, 866, 870, 871, 879}.write(p, value);
        ShortGain{1838, 1837, 1841, 1842, 1849}.write(p, value);
    } else {
        ShortGain{906, 905, 909, 910, 919}.write(p, value);
        ShortGain{1825, 1824, 1828, 1829, 1836}.write(p, value);
    }
}

inline void writeHall(int *p, int percent) {
    const auto g = gains(percent);
    const int coarse = g.decay >> 2;
    Binding{934, 933, 938, 943, 949, 939, 944, 950, -1, -1}.write(p, g.rise, 1);
    Binding{1858, 1857, 1862, 1868, 1874, 1863, 1869, 1875, -1, -1}.write(p, g.rise, 1);
    ShortGain{979, 978, 982, 983, 988}.write(p, g.cross);
    ShortGain{1893, 1892, 1896, 1897, 1901}.write(p, g.cross);
    ShortGain{990, 989, 993, 994, 999}.write(p, coarse);
    ShortGain{1001, 1000, 1004, 1005, 1010}.write(p, coarse, -1);
    ShortGain{1903, 1902, 1906, 1907, 1912}.write(p, coarse);
    Binding{1914, 1913, 1917, 1921, 1927, 1918, 1922, 1928, 1934, 1942}.write(p, g.decay, -1);
}
} // namespace rg::attack70
