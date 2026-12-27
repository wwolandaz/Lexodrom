#pragma once
#include "laws.hpp"

namespace rg::random480 {
// Distances in the feedback network at SIZE code 3. Both rotating
// readers and their coarse/fine copies use the same scale as fixed taps.
struct Tap {
    int edge, span;
};
inline constexpr Tap taps[] = {
    {6, 1328},   {11, 1208},  {15, 1102},  {19, 542},   {20, 980},   {22, 1328},  {25, 466},
    {27, 896},   {28, 1208},  {31, 731},   {33, 1179},  {35, 1529},  {37, 1045},  {39, 1886},
    {41, 2195},  {43, 1352},  {45, 2557},  {49, 1813},  {51, 335},   {53, 2101},  {55, 2469},
    {57, 697},   {61, 284},   {63, 1074},  {65, 1357},  {67, 586},   {69, 1716},  {71, 874},
    {73, 1198},  {75, 2029},  {77, 1596},  {79, 2380},  {81, 1891},  {84, 2290},  {88, 2704},
    {93, 2558},  {119, 101},  {120, 40},   {127, 40},   {130, 45},   {132, 2558}, {139, 39},
    {145, 120},  {147, 2802}, {152, 46},   {154, 39},   {173, 247},  {178, 259},  {182, 130},
    {186, 1952}, {187, 130},  {189, 247},  {192, 1830}, {195, 259},  {198, 2290}, {201, 1956},
    {203, 2045}, {205, 1952}, {207, 1834}, {208, 1956}, {211, 1830}, {214, 2380}, {215, 1834},
    {217, 1952}, {219, 2115}, {221, 2290}, {223, 1830}, {224, 1952}, {227, 2045}, {230, 1102},
    {231, 1830}, {237, 2380}, {239, 980},  {241, 2115}};
inline constexpr Tap reflections[] = {{1, 8154},    {158, 4497}, {162, 20736}, {164, 2390},
                                      {168, 16444}, {194, 878},  {249, 13488}};
inline void early(int *p, int size, int spread, int predelay, bool independent) {
    const int length = size + 1;
    // Independent MODE holds the full reflection width at any SIZE.
    const int width = 28 + (independent ? spread : length * spread / 40);
    for (auto t : reflections) {
        const int overflow = t.edge == 1;
        const int delay = 45761 + overflow + 96 * predelay + width * t.span / 284;
        p[t.edge] = delay > 65535 ? overflow : delay;
    }
}

inline void geometry(int *p, int size, int spread, int predelay, bool independent) {
    const int length = size + 1;
    for (auto t : taps)
        p[t.edge] = (t.edge < 120 ? 271 : 270) + length * t.span / 4;
    early(p, size, spread, predelay, independent);
}

// The panel owns nominal addresses. The audio graph holds instantaneous
// positions. Keep gain and enable writes, but drop the old split addresses.
inline void recenter(Modulators &m, int *p, const int *desired, int *targets, int size) {
    m.spin.size = m.rotation.size = size;
    const int radius = m.spin.radius();
    for (int l = 0; l < 2; ++l) {
        auto &lane = m.rotation.lanes[l];
        auto &c = m.spin.channel[l];
        for (int j = 0; j < lane.count; ++j)
            for (auto &tap : lane.pairs[j].tap) {
                int keep = 0;
                for (int i = 0; i < c.count; ++i) {
                    auto w = c.pending[i];
                    if (w.edge != tap.delay && w.edge != tap.extraDelay)
                        c.pending[keep++] = w;
                }
                c.count = keep;
                const int delta = std::clamp(p[tap.delay] - tap.center, -radius, radius);
                tap.center = desired[tap.delay];
                for (int edge : {tap.delay, tap.extraDelay})
                    if (edge >= 0) {
                        targets[edge] = tap.center;
                        p[edge] = tap.center + delta;
                    }
            }
    }
    if (!m.frameIndex())
        m.spin.recall(m.rotation, p);
}
} // namespace rg::random480
