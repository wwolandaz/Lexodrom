#pragma once
#include <algorithm>
#include <cmath>

namespace rg {
// Relex PCM70 ideal input rectifier, peak hold and 8-bit conversion.
// Master clocks are at 13 MHz. The capacitor falls toward -15 V.
struct Headroom {
    double volts = 0;
    static constexpr double fullScale = 6200. / 3920.;
    static double release(double v, int clocks) {
        return std::max(0., (v + 15.) * std::exp(-clocks / 28600000.) - 15.);
    }
    void step(int sample, bool overloaded) {
        volts = std::max(std::abs(double(sample)) * fullScale / 32768., release(volts, 384));
        if (overloaded)
            volts = 5;
    }
    int read(int offset = 0) const {
        const double value = offset ? release(volts, offset) : volts;
        return std::min(255, int(value * 256 / fullScale + 0.5));
    }
};
} // namespace rg
