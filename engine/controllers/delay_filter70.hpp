#pragma once
#include <algorithm>
namespace rg {
// PCM70 Delay and Mod Delay. Each stage has a direct path and a signed feedback path.
// Some voices devote only three bits to feedback. Off selects the bypass.
struct DelayFilter70 {
    static void three(int *p, int g) {
        p[0] = (g >> 1) & 1;
        p[1] = g & 1;
        p[4] = g >> 2;
        p[5] = bool(g & 3);
    }
    static void five(int *p, int g, bool store = false) {
        p[0] = (g >> 1) & 1;
        p[1] = g & 1;
        p[2] = (g >> 2) & 1;
        p[3] = bool(g & 3);
        if (store)
            ++p;
        p[4] = (g >> 3) & 1;
        p[5] = bool(g & 7);
        p[8] = (g >> 4) & 1;
        p[9] = bool(g & 15);
    }
    // Low cut, five-bit direct arm and either five or three return bits.
    static void delay(int *p, int voice, int x) {
        // First and second section starts, in kernel_PCM70_delay coordinates.
        static constexpr int start[][2] = {{232, 264}, {393, 425}, {614, 646},
                                           {745, 770}, {862, 887}, {954, -1}};
        const int i = voice - 1;
        for (int pass = 0; pass < 2; ++pass) {
            if (start[i][pass] < 0)
                break;
            int *q = p + start[i][pass];
            bool store = pass ? voice != 2 : voice == 6;
            five(q, x ? 32 - x : 0, store);
            if (store)
                ++q;
            q[7] = x != 0;
            q[10] = x == 0;
            q[11] = x != 0;
            if (voice <= 3) {
                five(q + 16, x, false);
                q[27] = x ? -1 : 0;
            } else {
                int g = x / 4;
                three(q + 15, g);
                q[24] = g ? -1 : 0;
            }
        }
    }
    // Mod Delay quantizes low cut before the complement and bypass.
    static void mod(int *p, int voice, int x) {
        static constexpr int start[] = {219, 366, 574, 706, 838, 945};
        int g = (x + 1) / 4, complement = g ? 8 - g : 7;
        for (int pass = 0; pass < (voice == 6 ? 1 : 2); ++pass) {
            int *q = p + start[voice - 1] + 25 * pass;
            q[0] = g & 1;
            three(q + 3, g);
            q[10] = g ? (pass ? 1 : -1) : 0;
            if (!pass)
                q[11] = g ? -1 : 0;
            three(q + 14, complement);
        }
    }
    // High cut. The first three Delay voices have five-bit coefficients
    // on both arms. The remaining voices and Mod Delay have a three-bit
    // return. Voice 6 has one section. The other voices have two.
    static void high(int *p, bool modulated, int voice, int gain) {
        // Graph coordinates of the first multiplier, independent of the patch.
        constexpr int delayStart[] = {169, 330, 551, 696, 813, 930};
        constexpr int modStart[] = {168, 315, 523, 655, 787, 919};
        const int base = (modulated ? modStart : delayStart)[voice - 1];
        const int feedback = 32 - gain;
        if (!modulated && voice <= 3) {
            five(p + base, feedback);
            five(p + base + 15, gain);
            five(p + base + 31, feedback);
            five(p + base + 47, gain);
            return;
        }
        for (int pass = 0; pass < (voice == 6 ? 1 : 2); ++pass) {
            int *q = p + base + 24 * pass;
            five(q, gain);
            const int g = feedback / 4;
            three(q + 15, g);
            // The second pass has an intervening delay-memory write.
            q[23 + pass] = g != 0;
        }
    }
    // Apply the rails only at the multiplier. The panel keeps the raw
    // per-voice position when a bank move takes it outside 497..527.
    static void write(int *p, bool modulated, int key, int position) {
        const int voice = key % 10;
        if (!voice)
            return;
        const int step = std::clamp(position, 497, 527) - 497;
        if (key >= 40)
            high(p, modulated, voice, step + 1);
        else if (modulated)
            mod(p, voice, step);
        else
            delay(p, voice, step);
    }
};
} // namespace rg
