#pragma once
#include "reflection.hpp"
#include "panel.hpp"
#include "bindings.hpp"
#include "filter70.hpp"
#include "motion.hpp"
#include "attack70.hpp"
#include <algorithm>
#include <cstring>
namespace rg {
Stereo kernel_PCM70_hall(Dsp &, uint32_t, int, int);
Stereo kernel_PCM70_chamber(Dsp &, uint32_t, int, int);
Stereo kernel_PCM70_plate(Dsp &, uint32_t, int, int);
Stereo kernel_PCM70_cascade(Dsp &, uint32_t, int, int);
Stereo kernel_PCM70_six_voice(Dsp &, uint32_t, int, int);
Stereo kernel_PCM70_mod_delay(Dsp &, uint32_t, int, int);
namespace newer70 {
struct Bit {
    int edge, source, mask;
};
#include "filter_edges.inc"
#include "shape_edges.inc"
template <size_t N> inline void apply(int *p, const Bit (&edges)[N], const int *g) {
    for (auto b : edges)
        p[b.edge] = (g[b.source] & std::abs(b.mask)) ? (b.mask < 0 ? -1 : 1) : 0;
}
enum Action {
    Unused,
    Crossover,
    High,
    Diffuser,
    Definition,
    Chorus,
    Master,
    Soft,
    Stop,
    Attack,
    RevTime,
    Slope,
    HallRT
};
inline Action action(const Preset &pr, const rd_control &f) {
    if (pr.info.model != 70)
        return Unused;
    if (f.key == 2 && f.minimum == 448 && f.maximum == 575)
        return Soft;
    if ((f.key == 14 || f.key == 15) && std::strstr(f.name, " STOP"))
        return Stop;
    if (std::strstr(f.name, "XOVER "))
        return Crossover;
    if (std::strstr(f.name, "RT HC "))
        return High;
    if (std::strstr(f.name, "DIFFUSION "))
        return Diffuser;
    if (std::strstr(f.name, "DEFINITION "))
        return Definition;
    if (std::strstr(f.name, "ATTACK "))
        return Attack;
    if (std::strstr(f.name, "REV TIME "))
        return RevTime;
    if (std::strstr(f.name, "LO SLOPE ") || std::strstr(f.name, "MD SLOPE "))
        return Slope;
    if (pr.graph.process == kernel_PCM70_hall &&
        (std::strstr(f.name, "RT LOW ") || std::strstr(f.name, "RT MID ")))
        return HallRT;
    if (f.key == 4 && f.minimum == 506 && f.maximum == 518)
        return Chorus;
    if (std::strstr(f.name, " MST"))
        return Master;
    return Unused;
}
inline void writeCross(int *p, int base, int diff) {
    const int mag = std::abs(diff);
    p[base] = (mag >> 1) & 1;
    p[base + 1] = mag & 1;
    p[base + 4] = mag >> 2;
    p[base + 5] = (mag & 3) != 0;
    p[base + 13] = (diff > 0) - (diff < 0);
}
inline void attack(int *p, Kernel kernel, int percent) {
    percent = std::clamp(percent, 0, 99);
    if (kernel == kernel_PCM70_hall)
        attack70::writeHall(p, percent);
    else
        attack70::writeRoom(p, percent, kernel == kernel_PCM70_plate);
}
inline void decayLimits(int percent, int &outer, int &inner) {
    const int level = (63 - 59 * std::clamp(percent, 0, 99) / 92) / 2;
    outer = std::min(16, level * 5 / 4);
    inner = std::min(16, level * 3 / 4);
}
inline int hallDefGain(int percent) {
    percent = std::clamp(percent, 0, 99);
    int gain = std::min(8, 2 * (99 - percent) / 5);
    // Three measured detents sit one step off the linear tail.
    if (percent == 87)
        gain = 5;
    if (percent == 89)
        gain = 3;
    if (percent == 94)
        gain = 1;
    return gain;
}
inline void applyHallDef(int *p, int percent) {
    static constexpr Bit extra[] = {{22, 1, 1},   {59, 1, 1},   {303, 1, 1},  {339, 1, 1},
                                    {377, 1, 1},  {413, 1, 1},  {1070, 1, 1}, {1104, 1, 1},
                                    {1401, 1, 1}, {1437, 1, 1}, {1475, 1, 1}, {1511, 1, 1}};
    int g[] = {0, hallDefGain(percent)};
    apply(p, hallDef, g);
    apply(p, extra, g);
}
inline void applyDecayGains(int *p, Kernel kernel, int mid, int percent, Motion &m) {
    bool hall = kernel == kernel_PCM70_hall, plate = kernel == kernel_PCM70_plate;
    const Binding *links = hall ? hallGains : plate ? plateGains : roomGains;
    int count = hall ? 8 : plate ? 10 : 12;
    int defOuter, defInner;
    decayLimits(percent, defOuter, defInner);
    mid = std::max(0, mid);
    for (int i = 0; i < count; i++) {
        const bool outer = hall || plate || i % 6 < 2;
        int gain = std::min(outer ? defOuter : defInner, (outer ? 5 : 3) * mid / 4);
        gain = std::min(16, gain);
        if (m.spec && i < m.spec->gainCount)
            m.gains[i] = gain;
        links[i].write(p, std::max(0, gain - m.gainStep), i % 2 ? -1 : 1);
    }
}
inline void revTime(int *p, int code, int definition, Motion &m) {
    const int mid = std::clamp(code - 496, 0, 32);
    const bool inf = mid == 32;
    static constexpr int live[] = {23,   32,   37,   38,   44,   55,   200,  466,  587,
                                   1028, 1035, 1040, 1041, 1047, 1059, 1226, 1419, 1531};
    static constexpr int freeze[] = {207, 217, 473, 480, 594, 606, 1233, 1243, 1426, 1438, 1538, 1549};
    for (int edge : live)
        p[edge] = !inf;
    for (int edge : freeze)
        p[edge] = inf;
    const int time = inf ? 0 : mid;
    for (auto &b : chamberMid)
        b.write(p, time, 1);
    applyDecayGains(p, kernel_PCM70_chamber, inf ? 32 : mid, definition, m);
    // Factory DEFINITION on the infinite programs keeps a +7 crossover
    // until MID 24, then 5,3,2,1,0. The same tail appears on 2-44.
    static constexpr int crossTail[] = {7, 5, 3, 2, 1, 0, 0, 0, 0};
    writeCross(p, 484, inf ? 0 : crossTail[std::max(0, mid - 24)]);
}
inline void slope(int *p, int low, int mid, int definition, Motion &m) {
    low = std::clamp(low, 0, 31);
    mid = std::clamp(mid, 0, 31);
    for (int i = 0; i < 6; ++i) {
        int value = 5 * mid / 8;
        if (i == 1)
            value = 2 * mid;
        else if (i >= 2 && i != 3)
            value = (2 * mid) & 31;
        chamberMid[i].write(p, i == 1 ? (value & 31) : value, i == 3 ? -1 : 1);
        if (i == 1) {
            p[473] = p[480] = mid >= 16;
            p[466] = mid < 16;
        }
        if (i == 2) {
            p[587] = mid < 16;
            p[594] = p[606] = mid >= 16;
        }
        if (i == 4) {
            p[1419] = mid < 16;
            p[1426] = p[1438] = mid >= 16;
        }
        if (i == 5) {
            p[1531] = mid < 16;
            p[1538] = p[1549] = mid >= 16;
        }
    }
    // Row 1211 uses the negative polarity, including the paired additive signs.
    p[1235] = p[1245] = p[1234];
    applyDecayGains(p, kernel_PCM70_chamber, mid, definition, m);
    writeCross(p, 484, RoomDecay::difference(false, low, mid));
    // MD SLOPE 16/17 switches a bank of selectors in the chamber graph.
    static constexpr int off[] = {728, 750, 783, 805, 838, 860, 1656, 1686, 1706, 1736, 1756, 1786};
    static constexpr int on[] = {732, 754, 787, 809, 842, 864, 1660, 1690, 1710, 1740, 1760, 1790};
    for (int edge : off)
        p[edge] = mid < 17;
    for (int edge : on)
        p[edge] = mid >= 17;
}
inline void hallBands(int *p, int low, int mid) {
    for (auto &b : hallRawMid)
        b.write(p, mid, 1);
    const int diff = low - mid;
    for (auto &b : hallLow)
        b.write(p, std::abs(diff), diff < 0 ? -1 : 1);
}
inline void hallRT(int *p, int low, int mid, int definition, Motion &m) {
    low = std::clamp(low, 0, 31);
    mid = std::clamp(mid, 0, 31);
    applyDecayGains(p, kernel_PCM70_hall, mid, definition, m);
    hallBands(p, low, mid);
}
// Both arms of the input low-pass sum to unity (32/32).
inline void highCut(int *p, Kernel kernel, int key, int x) {
    if (kernel == kernel_PCM70_hall) {
        Binding{81, 80, 84, 89, 95, 85, 90, 96, -1, -1}.write(p, x, 1);
        Binding{117, 116, 120, 126, 132, 121, 127, 133, -1, -1}.write(p, 32 - x, 1);
    } else if (kernel == kernel_PCM70_chamber) {
        Filter70::set(p, false, 6, x - 1);
    } else {
        auto section = [&](int base) {
            for (int b : {base, base + 15}) {
                Binding{b + 1, b, b + 2, b + 4, b + 8, b + 3, b + 5, b + 9, -1, -1}.write(
                    p, b == base ? 32 - x : x, 1);
            }
        };
        if (kernel == kernel_PCM70_cascade) {
            for (int i = 0; i < 3; ++i)
                section(106 + 360 * (key - 5) + 80 * i);
        } else if (kernel == kernel_PCM70_six_voice) {
            section(62);
            section(746);
        }
    }
}
// XOVER is one-based on every Chamber panel, including when SOFT
// offsets the displayed range. Quantize the complement after subtraction.
inline void chamberCrossover(int *p, int step) {
    Binding{403, 402, 407, 412, 418, 408, 413, 419, -1, -1}.write(p, step, 1);
    ShortGain{440, 439, 443, 444, 449}.write(p, (32 - step) / 4);
}
inline void frequency(int *p, Kernel kernel, bool high, int x) {
    // Chamber RT HC uses x directly on both full multipliers and
    // a saturated quarter of its complement on the short pair.
    const int quarter = (32 - x) / 4;
    const int g[] = {x, 32 - x, (x + 3) / 4, quarter, x / 4, std::min(7, quarter)};
    if (kernel == kernel_PCM70_hall) {
        if (high)
            apply(p, hallHigh, g);
        else
            apply(p, hallCross, g);
    } else if (kernel == kernel_PCM70_plate) {
        if (high)
            apply(p, plateHigh, g);
        else
            apply(p, plateCross, g);
    } else if (high)
        apply(p, roomHigh, g);
    else
        chamberCrossover(p, x);
}
inline void diffusion(int *p, Kernel kernel, int percent) {
    if (kernel != kernel_PCM70_hall) {
        Filter70::set(p, kernel == kernel_PCM70_plate, 20, percent);
        return;
    }
    int half = 59 * percent / 92;
    int g[] = {std::min(26, 5 * half / 8), std::min(26, 6 * half / 8)};
    apply(p, hallDiff, g);
}
inline void definition(int *p, Kernel kernel, int percent, int mid, Motion &m) {
    applyDecayGains(p, kernel, mid, percent, m);
    if (kernel == kernel_PCM70_hall)
        applyHallDef(p, percent);
}
inline void chorus(Modulators &m, int x, int initial) {
    const int n = x > 512 ? x - 512 : x - 506;
    if (m.frameIndex() && m.factoryPhase && m.chorusVoices > 0 && m.spec.factoryChorus) {
        m.bankCount = n;
        m.bankTriangle = x > 512;
        m.bankEdited = x != initial;
        m.bankWait = 680;
    } else
        m.latchBank(n, x > 512, x != initial);
}
} // namespace newer70
} // namespace rg
