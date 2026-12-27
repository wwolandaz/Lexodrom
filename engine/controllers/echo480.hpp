#pragma once
#include <algorithm>
#include "mix480.hpp"
namespace rg::echo480ctl {
constexpr int address(int master, int voice) {
    return 1026 + 4 * std::min(15700, master + voice);
}
constexpr int feedback(int code) {
    return (code - 99) * 661 / 256;
}
constexpr int rolloff(int code) {
    return 4 * std::max(1, code);
}
// Nominal attenuation in half-dB units. The detents narrow from 6 to
// 3, 2, 1 and finally 0.5 dB. Zero is a separate mute position.
constexpr int levelLoss(int code) {
    if (code <= 2)
        return 96 - 12 * (code - 1);
    if (code <= 8)
        return 84 - 6 * (code - 2);
    if (code <= 15)
        return 48 - 4 * (code - 8);
    if (code <= 24)
        return 20 - 2 * (code - 15);
    return 26 - code;
}
// The measured scale halves in exactly 6 nominal dB. Apply the full
// halvings first, then at most eleven factors of 2^(-1/12). Quantize
// only once, before extracting the upper four bits for pre-echo.
constexpr int level(int code) {
    if (code <= 0)
        return 0;
    if (code >= 26)
        return 255;
    const int loss = levelLoss(code);
    double gain = 256 >> (loss / 12);
    constexpr double halfStep = 0.9438743126816935;
    for (int i = 0; i < loss % 12; ++i)
        gain *= halfStep;
    return int(gain + 0.5);
}
// Reverb pre-echo readers use a family-specific ring origin. Every
// panel step advances the address by 96 frames. The two-frame bias
// belongs to the decoded read coordinate, including the shortest tap.
constexpr int preDelay(int origin, int code) {
    return origin + 2 + 96 * code;
}
// The reverb taps keep only the high nibble of the Echo level.
constexpr int preLevel(int code) {
    return level(code) / 16;
}
template <class Read> void apply(int *p, int key, Read value) {
    constexpr int taps[] = {10, 17, 15, 25, 23, 33}, levels[] = {38, 48, 46, 56, 54, 64};
    constexpr int wet[] = {62, 82, 68, 85, 72, 90}, dry[] = {76, 70, 80, 74, 84, 78};
    constexpr int returns[] = {197, 206, 204, 4, 2, 7};
    const int x = value(key);
    if (key <= 6) {
        for (int i = 0; i < 6; i++)
            if (!key || key == i + 1)
                p[taps[i]] = address(value(0), value(i + 1));
    } else if (key == 7) {
        auto g = mix480::gains(x);
        p[92] = p[96] = g.dry;
        p[95] = p[97] = g.wet;
    } else if (key < 14)
        p[levels[key - 8]] = level(x);
    else if (key < 20) {
        auto g = mix480::pan(x);
        p[wet[key - 14]] = g.wet;
        p[dry[key - 14]] = g.dry;
    } else if (key < 26)
        p[returns[key - 20]] = feedback(x);
    else if (key == 27) {
        const int g = rolloff(x);
        p[9] = p[16] = g;
        p[6] = p[11] = 256 - g;
    }
}
} // namespace rg::echo480ctl
