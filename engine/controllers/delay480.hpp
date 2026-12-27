#pragma once
#include <algorithm>
#include <cmath>

namespace rg {
// Absolute detents shared by the 480L four-voice and six-band delays.
// All indices are scalar graph edges, including the pan and filter pairs.
struct Delay480 {
    static int pan(int x, bool left) {
        // Linear interpolation between Q16 sine anchors every 11.25 degrees.
        // The descending side has one measured one-code asymmetry.
        static constexpr int sine[] = {0, 12785, 25080, 36410, 46341, 54491, 60547, 64277, 65536};
        const int t = left ? 112 - x : x;
        const int n = std::min(t / 14, 7), f = t - 14 * n;
        const int y = ((14 - f) * sine[n] + f * sine[n + 1]) / (14 * 256);
        return std::min(255, y + int(left && t == 43));
    }
    static int feedback(int x) { return (x - 99) * 661 / 256; }
    static int amplitude(int x) {
        // Unit steps below -20 dB. Above that, 0.25 dB per detent.
        return x <= 26 ? x : std::min(255, int(std::round(256 * std::pow(10., (x - 106) / 80.))));
    }
    static void four(int *p, int key, int x, const int taps[4], int master) {
        constexpr int levels[] = {51, 57, 42, 45, 36, 43};
        constexpr int delay[] = {18, 25, 13, 19};
        constexpr int loops[] = {6, 10, 14, 9};
        if (key < 6)
            p[levels[key]] = amplitude(x);
        else if (key < 10 || key == 20) {
            for (int i = 0; i < 4; ++i)
                p[delay[i]] = std::min(65452, 4 * taps[i] * (master + 50) / 100);
        } else if (key < 12)
            p[key == 10 ? 52 : 58] = 65483 + x;
        else if (key < 16)
            p[loops[key - 12]] = feedback(x);
        else if (key < 18) {
            p[key == 16 ? 46 : 47] = pan(x, true);
            p[key == 16 ? 53 : 48] = pan(x, false);
        } else {
            const int roll = 4 * std::max(1, x);
            p[key == 18 ? 28 : 33] = 256 - roll;
            p[key == 18 ? 31 : 38] = roll;
        }
    }

    // Six Band LEVEL. Zero selects the separate full-scale multiplier.
    // Positive detents start at -24 dB and tighten to 1 dB near the top.
    static int bandLevel(int x) {
        if (!x)
            return 16;
        const int loss = x == 1 ? 24 : x <= 4 ? 18 - 3 * (x - 2) : x <= 8 ? 12 - 2 * (x - 4) : 12 - x;
        return int(std::round(15 * std::pow(10., -loss / 20.)));
    }

    // Integer fits to the measured FREQ BND detents, shared by both
    // sections of every band. For a ramp whose increment grows by one
    // per detent, the accumulated extra gain is n*(n-1)/2.
    static constexpr int rampSum(int n) { return n * (n - 1) / 2; }
    static constexpr int firstLoss(int x) {
        if (x < 6)
            return std::max(3, (5 * x + 10) / 4);
        if (x < 12) {
            const int n = x - 6;
            return 10 + rampSum(n) + (12 * n + 4) / 5;
        }
        if (x < 15)
            return 40 + 10 * (x - 12);
        if (x >= 22)
            return 256;
        // Three detents per octave. The loss roughly doubles, with a
        // convex correction in the first octave and concave above it.
        const int n = x < 18 ? x - 15 : x - 18;
        const int correction = x < 18 ? 6 + 3 * rampSum(n) : 16 + 3 * n * (3 - n) / 2;
        return 2 * firstLoss(x - 3) - correction;
    }
    static constexpr int drive(int x) {
        if (x < 6)
            return 3 + 3 * x / 2;
        if (x < 11) {
            const int n = x - 6;
            return 12 + rampSum(n) + 13 * n / 3;
        }
        if (x < 15) {
            const int n = x - 11;
            return 43 + 13 * n + 3 * rampSum(n) / 2;
        }
        const int n = x - 15;
        return std::min(255, 104 + (79 * n + 19 * rampSum(n) + 2) / 3);
    }
    static constexpr int secondLoss(int x) {
        if (x < 6)
            return x + 2;
        if (x < 12) {
            const int n = x - 6;
            return 8 + rampSum(n) + (11 * n + 3) / 5;
        }
        if (x < 16)
            return 36 + 10 * (x - 12);
        if (x >= 22)
            return 134;
        return std::min(124, 78 + 18 * (x - 16));
    }
    static void filter(int *p, int band, int x) {
        // Graph routing only: input trim and two sets of four gains.
        static constexpr int edges[][9] = {{113, 131, 135, 138, 143, 156, 159, 162, 167},
                                           {184, 191, 195, 198, 203, 216, 219, 0, 5},
                                           {22, 29, 33, 36, 41, 54, 57, 60, 65},
                                           {119, 137, 141, 144, 152, 161, 165, 169, 177},
                                           {192, 197, 201, 204, 212, 221, 3, 7, 15},
                                           {30, 35, 39, 42, 50, 59, 63, 67, 75}};
        const int a = 256 - firstLoss(x), b = drive(x), loss = secondLoss(x);
        const int *e = edges[band];
        p[e[0]] = x == 0 ? 0 : x == 22 ? 6 : x == 23 ? -5 : 15;
        for (int i : {1, 5}) {
            p[e[i]] = a;
            p[e[i + 1]] = b;
            p[e[i + 2]] = 256 - loss;
            // No return at zero. At code 15 the two rounded arms
            // differ by one unit from an exact complement.
            p[e[i + 3]] = x ? -loss - (x == 15) : 0;
        }
    }
    static void six(int *p, int key, int x) {
        constexpr int pans[][2] = {{92, 77}, {95, 87}, {99, 83}, {89, 100}, {97, 102}, {93, 106}};
        constexpr int levels[] = {110, 179, 17, 118, 189, 27};
        if (key < 12)
            filter(p, key - 6, x);
        else if (key < 18) {
            for (int i = 0; i < 2; ++i) {
                const int v = pan(x, i == 0) / 16;
                p[pans[key - 12][i]] = (!v && key % 3 == 0) ? 16 : v;
            }
        } else if (key < 24)
            p[levels[key - 18]] = bandLevel(x);
        else if (key < 26)
            p[key == 24 ? 120 : 130] = feedback(x);
        else
            p[key == 26 ? 117 : 126] = 402 + 4 * x - (key == 27);
    }
};
} // namespace rg
