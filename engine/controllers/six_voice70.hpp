#pragma once
#include <algorithm>
#include "delay70.hpp"

namespace rg::six70 {
// Three signed feedback multipliers on each side. The negative branch
// crosses each threshold earlier. Fit the panel in Q8 before truncating
// the signed magnitude to the three available gain bits.
inline int feedbackGain(int percent) {
    const int q = 167 * percent;
    const int mag = percent < 0 ? (-q + 255) / 256 + 1 : q / 256;
    return std::min(7, mag / 8) * (percent < 0 ? -1 : 1);
}
inline void feedback(int *p, int voice, int percent) {
    const int start = (voice < 3 ? 34 : 718) + 9 * (voice % 3);
    int *v = p + start;
    const int gain = feedbackGain(std::clamp(percent, -97, 97));
    const int g = gain < 0 ? -gain : gain;
    v[0] = (g >> 1) & 1;
    v[1] = g & 1;
    v[4] = (g >> 2) & 1;
    v[5] = (g & 3) != 0;
    v[8 + (voice % 3 == 2)] = (gain > 0) - (gain < 0);
}
inline void diffusion(int *p, int percent) {
    // At zero the two banks bypass their all-pass chains.
    p[14] = percent ? 64780 : 65534;
    p[699] = percent ? 64156 : 65535;
    const int halves = 59 * percent / 92;
    constexpr int ratios[] = {6, 5, 3};
    for (int base : {584, 777})
        for (int i = 0; i < 3; ++i) {
            const int g = std::min(26, halves * ratios[i] / 8);
            Delay70::gain(p + base + 34 * i, g, true, 1);
            Delay70::gain(p + base + 34 * i + 17, g, true, -1);
        }
}
inline int beatLength(int bpm, int ticks) {
    const int unit = 84637 / bpm;
    return std::min(ticks, 14848 / unit) * unit;
}
inline void beat(int *p, int voice, int bpm, int ticks) {
    p[90 + 17 * voice] = (voice < 3 ? 62460 : 47612) - beatLength(bpm, ticks);
}
} // namespace rg::six70
