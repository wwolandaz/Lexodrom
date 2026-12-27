#pragma once
#include "panel.hpp"
#include <algorithm>
#include <cmath>

namespace rg::cascade70 {
// C2 is code 486. Infer the frequency to 0.01 Hz before rounding the
// period to whole samples. The upper rail has a measured 13-sample
// period, one shorter than continuing the equal-tempered curve.
inline int period(int position) {
    const int note = std::clamp(position, 475, 549);
    if (note == 549)
        return 13;
    const int centihz = int(std::lround(44000. * std::exp2((note - 519) / 12.)));
    return (3385400 + centihz / 2) / centihz;
}
constexpr int resonance(int position) {
    // Q5 with a signed floor, including a small negative bias at 512.
    // Express the floor as a positive division over the 194-step range.
    const int offset = std::clamp(position, 415, 609) - 512;
    return std::clamp((17 * offset + 32 * 52 - 2) / 52 - 32, -31, 31);
}
constexpr int feedback(int position) {
    return 25 * (position - 462) / 78;
}
inline void multiply(int *p, int edge, int gain) {
    Binding{edge + 1, edge,     edge + 2, edge + 4,  edge + 8,
            edge + 3, edge + 5, edge + 9, edge + 11, edge + 11}
        .write(p, std::abs(gain), gain < 0 ? -1 : 1);
}
inline bool handles(Role r) {
    return r == CascadePitch70 || r == CascadeResonance70 || r == CascadeFeedback70;
}
inline void write(int *p, Role role, int key, int position) {
    if (role == CascadeFeedback70) {
        multiply(p, key == 3 ? 41 : 57, (key == 3 ? -1 : 1) * feedback(position));
        return;
    }
    if (key % 10 == 0)
        return;
    const int voice = key % 10 - 1;
    // Each bank contains three identical resonators separated by 1088
    // delay samples. A stereo sum separates the two banks in the graph.
    const int edge = 87 + 80 * voice + (voice >= 3 ? 120 : 0);
    if (role == CascadePitch70)
        p[edge] = 65533 - 1088 * voice - period(position);
    else
        multiply(p, edge + 3, resonance(position));
}
} // namespace rg::cascade70
