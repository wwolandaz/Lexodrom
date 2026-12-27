#pragma once
#include "decay300.hpp"
#include <cmath>
namespace rg::gains300 {

// 300L TDC and Ambience HF ROLLOFF use two four-bit multipliers per pole.
// The input saturates at code 14. At 15 only the history changes,
// so the last pair sums to 15 rather than 16.
struct Treble {
    int history, input;
};
constexpr Treble treble(int code) {
    return {15 - code, code == 15 ? 15 : code + 1};
}

// 300L and 480L Ambience use one time scale. Discard the low digit before
// evaluating the exponential. The loss 575.6 is a fit to the common
// Q8 quantization interval (575.48317, 575.73490], not a ROM constant.
inline int ambienceRT(int code) {
    const int time = Decay300::duration(code) / 10;
    return static_cast<int>(256.0 * std::exp(-575.6 / time));
}

// Both all-pass sections use the same signed pair twice. The divisor
// carries the polarity of the edge. Integer division drops the low bit
// of odd magnitudes before applying the sign on the half-gain branch.
constexpr int pairAllpass(int code, int divisor) {
    return code / divisor;
}

// Direct and cross feedback and both flange gains share this Q8 scale
// on both sides of Dual Mono and Cascade.
constexpr int pairFeedback(int code) {
    // Signed Q8 with truncation toward zero and no unity bit.
    const int q = (code - 99) * 256 / 99;
    return q < -255 ? -255 : q > 255 ? 255 : q;
}

struct Crossover {
    int add, gain, feedback;
};
// Hall XOV uses the same Q8 split on both channels. Truncate once,
// then complement the quantized gain so the two weights sum to 255.
constexpr Crossover hallCrossover(int code) {
    const int q = 256 * (code + 1) / 63;
    const int gain = q < 255 ? q : 255;
    return {0, gain, 255 - gain};
}
constexpr Crossover pairCrossover(int code) {
    // The first step is at 3. Codes 59..62 stay at 15/0, with
    // the extra summing input disabled across the entire range.
    const int gain = (code + 1) / 4;
    return {0, gain, 15 - gain};
}
// Only some inputs have a separate unity bit. The others retain the
// original eight-bit magnitude even in the top four codes.
struct Split {
    int byte, unity;
    constexpr explicit Split(int q) : byte(q >= 252 ? 0 : q), unity(q >= 252) {}
};

constexpr Split highCut(int code) {
    return Split(4 * (code + 1));
}
constexpr int highCutReturn(int code) {
    return 252 - 4 * code;
}

struct Mix {
    int wet, dry;
};
constexpr Mix mix(int code) {
    // Eight chords of a quarter sine. Effective Q16 anchors fitted to
    // byte measurements, not unique. Truncate each signed slope before
    // taking the high byte (e.g. dry at code 62, wet at code 115).
    constexpr int q[] = {0, 12785, 25080, 36410, 46341, 54491, 60547, 64275, 65535};
    const int segment = code / 16, offset = code % 16;
    auto interpolate = [&](int a, int b) { return (q[a] + (q[b] - q[a]) * offset / 16) / 256; };
    return {interpolate(segment, segment + 1), code == 127 ? 0 : interpolate(8 - segment, 7 - segment)};
}
} // namespace rg::gains300
