#pragma once
#include <algorithm>
#include <cstdlib>

namespace rg {
// Dual Mono leaky peak envelope, in panel modulation units.
struct Envelope300 {
    enum Source { Off, CrossDelay, LeftRate };
    int peak[2]{}, level[2]{};

    static int magnitude(int x) {
        // Truncate the signed 20-bit output before taking its magnitude.
        return std::min(2047, x < 0 ? (255 - x) / 256 : x / 256);
    }
    void capture(int left, int right) {
        peak[0] = std::max(peak[0], magnitude(left));
        peak[1] = std::max(peak[1], magnitude(right));
    }
    static int compressed(int x) {
        // The boundaries at powers of two are discontinuous in Relex.
        if (x < 16)
            return x / 2;
        if (x < 32)
            return 4 + x / 4;
        if (x < 48)
            return 2 + x / 4;
        if (x < 64)
            return 8 + x / 8;
        if (x >= 1024)
            return std::min(31, 25 + x / 256);
        int base = 14;
        while (x >= 128) {
            x /= 2;
            base += 4;
        }
        return base + 4 * ((x >> 5) & 1) + ((x >> 4) & 1);
    }
    void read() {
        for (int i = 0; i < 2; ++i) {
            level[i] += compressed(peak[i]) - level[i] / 4;
            peak[i] = 0;
        }
    }
};
} // namespace rg
