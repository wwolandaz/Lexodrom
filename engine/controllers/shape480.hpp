#pragma once
#include "panel.hpp"

namespace rg::shape480 {
// Q8 linear fits to settled gains. Each envelope has eight stages.
// The 8-bit and 4-bit outputs are quantizations of the same gain.
struct Line {
    int start, slope;
};
struct Curve8 {
    Line stage[8];
    int value(int segment, int offset) const {
        const auto &line = stage[segment];
        return (line.start + line.slope * offset) / 256;
    }
};
struct Gains {
    int direct, front, middle, rear, late;
};

inline Gains shape(int code) {
    constexpr Curve8 front{{{46006, 31},
                            {46980, -530},
                            {29984, -718},
                            {7002, -94},
                            {3967, 0},
                            {3967, 0},
                            {3967, 0},
                            {3967, 0}}};
    constexpr Curve8 middle{
        {{4, 19}, {624, 47}, {2111, 20}, {2804, -10}, {2431, 0}, {2501, -21}, {1817, -28}, {995, -8}}};
    constexpr Curve8 rear{
        {{17, 9}, {265, 12}, {615, 20}, {1234, 26}, {1919, 0}, {1919, 0}, {1919, 0}, {2009, -15}}};
    constexpr Curve8 late{{{12, 93},
                           {3015, 93},
                           {6017, 93},
                           {8999, 116},
                           {12721, 228},
                           {20019, 280},
                           {28984, 282},
                           {37888, 128}}};
    const int s = code / 32, x = code % 32;
    return {std::max(0, 1123 - 35 * code) / 256, front.value(s, x), middle.value(s, x),
            rear.value(s, x), code >= 254 ? 164 : late.value(s, x)};
}

inline Gains attack(int code) {
    // Plate uses a separate 100-position scale.
    constexpr int onset[] = {0, 12, 24, 38, 50, 63, 75, 88};
    constexpr Curve8 front{
        {{2943, 0}, {2941, -85}, {1811, -110}, {493, -25}, {127, 0}, {127, 0}, {127, 0}, {127, 0}}};
    constexpr Curve8 middle{{{31, 832},
                             {9999, 2001},
                             {34015, 832},
                             {43328, -333},
                             {40063, 0},
                             {37245, -914},
                             {25498, -1166},
                             {13951, -256}}};
    constexpr Curve8 rear{{{15, 416},
                           {5040, 410},
                           {10015, 832},
                           {22109, 1060},
                           {32239, -224},
                           {29736, -85},
                           {29480, 171},
                           {29327, -416}}};
    constexpr Curve8 late{
        {{127, 0}, {93, 36}, {273, 28}, {529, 28}, {829, 43}, {1357, 51}, {1920, 51}, {2397, 36}}};
    int s = 0;
    while (s < 7 && code >= onset[s + 1])
        ++s;
    int x = code - onset[s];
    return {std::max(0, 1135 - 96 * code) / 256, front.value(s, x), middle.value(s, x),
            rear.value(s, x), late.value(s, x)};
}

inline void apply(int *p, Role role, int code) {
    if (role == PlateAttack480) {
        const auto g = attack(code);
        p[84] = p[108] = g.direct;
        p[5] = p[16] = g.front;
        p[185] = p[193] = g.middle;
        p[198] = g.rear;
        p[222] = g.rear / 16;
        p[189] = g.late;
        return;
    }
    const auto g = shape(code);
    if (role == RandomShape480) {
        p[98] = p[100] = g.direct;
        p[197] = p[202] = g.front / 16;
        p[161] = p[167] = g.middle;
        p[3] = p[253] = g.rear;
        p[165] = p[170] = g.late / 16;
    } else if (role == RoomShape480) {
        p[89] = p[91] = g.direct;
        p[168] = p[174] = g.front;
        p[172] = p[178] = g.middle;
        p[176] = p[181] = g.rear;
        p[180] = g.late / 16;
        p[184] = g.late;
    } else {
        p[92] = p[98] = g.direct;
        p[167] = p[173] = g.front;
        p[171] = p[177] = g.middle;
        p[175] = p[180] = g.rear;
        p[179] = p[183] = g.late / 16;
    }
}
inline bool controls(Role r) {
    return r == HallShape480 || r == RoomShape480 || r == RandomShape480 || r == PlateAttack480;
}
inline void predelay(int *p, const Field &field, int code) {
    // Full-resolution panel units use four memory addresses per step.
    // Hall and Plate use 96. At the end of the available delay line
    // each tap selects a fixed input address rather than wrapping.
    int step = field.info.maximum == 255 ? 96 : 4;
    for (auto tap : field.preTaps) {
        int address = tap.origin + code * step;
        p[tap.edge] = address > 65535 ? tap.overflow : address;
    }
}
} // namespace rg::shape480
