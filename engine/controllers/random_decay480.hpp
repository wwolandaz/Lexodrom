#pragma once
#include "decay300.hpp"
#include <algorithm>
#include <cmath>

namespace rg::random480 {
// Each of the four recirculating low-pass sections splits 16 units
// between the new sample and filter memory. Neither leg reaches zero.
inline void loopCut(int *p, int code) {
    const int q = std::max(1, code / 4);
    p[5] = p[10] = p[172] = p[177] = q;
    p[2] = p[7] = p[169] = p[174] = 16 - q;
}

// The bass split has three resolution bands, with knots at 28 and 44.
// Both channels use the same quantized pole, even at unity BASS MULT.
inline void crossover(int *p, int code) {
    const int q = std::max(1, code) + std::max(0, code - 28) + 2 * std::max(0, code - 44);
    p[236] = p[244] = q;
    p[240] = p[243] = 256 - q;
}

// The two input poles use complementary Q8 gains. The lowest two
// positions coincide. RT HF CUT is a separate filter in the loop.
inline void cutoff(int *p, int code) {
    const int direct = 4 * std::max(1, code);
    p[104] = p[105] = 256 - direct;
    p[106] = p[111] = direct;
}

// Selecting the extra RT position on a running program closes the
// two wet sends. The host switches six multipliers to pass-through
// and bypasses the low-pass stages. Keep the delay memories and dry mix.
// These are the settled targets. HoldRamp handles entry over time.
inline void hold(int *p) {
    p[129] = p[138] = 0;
    p[0] = p[248] = 0;
    for (int edge : {157, 163, 193, 199, 245, 250})
        p[edge] = 256;
    p[2] = p[7] = p[169] = p[174] = 0;
    p[5] = p[10] = p[172] = p[177] = 16;
    for (int edge : {12, 17, 18, 24, 179, 184, 185, 191})
        p[edge] = 0;
}

// MODE 0..9 couples the time scale to the room length. At 10..19
// the time is independent, so loss per pass follows the line length.
// The calibration is shared across all six recirculating branches.
inline void decay(int *p, int size, bool independent, int rt, int bass) {
    constexpr int tenths[] = {2, 4, 6, 8, 10, 12, 15, 20, 30, 40};
    // At initial recall RT 64 wraps to a short effective duration. In linked mode
    // both 512 and 516 truncate to 51 before the exponential.
    const int duration = rt == 64 ? 516 : Decay300::duration(rt);
    const int mid = independent ? duration : duration / 10;
    const int low = mid * tenths[bass] / 10;
    // At 48 kHz a 16-sample block is 1/3 ms. With 60 dB loss
    // per RT, each block contributes 1/RT to the decimal exponent.
    // Quantize the path length before division. The half-unit offset
    // is an empirical fit to integer gain boundaries in independent MODE.
    constexpr double halfUnit = 0.5 / 65536;
    const int blocks = independent ? 53 * (size + 1) / 4 : 53;
    const double loss = blocks * std::log(10.0);
    const double gain = std::pow(10.0, -double(blocks) / mid - (independent ? halfUnit : 0.0));
    for (int edge : {157, 163, 193, 199, 245, 250})
        p[edge] = int(256 * gain);
    // Low-band correction is signed and quantized separately. Truncate
    // low time before evaluating the difference over three passes.
    const double delta = std::expm1(3 * loss * (1. / mid - 1. / low));
    p[0] = p[248] = rt == 64 ? 0 : std::clamp(int(16 * gain * delta), -15, 15);
}
} // namespace rg::random480
