#pragma once
#include <algorithm>
namespace rg {
// PCM70 decay optimizer. The two halves of the graph pick up changes
// on opposite sides of an audio-frame boundary. Times in 13 MHz clocks.
struct GainBurst {
    static int interval(bool v3, bool plate, int lane, int base, int attenuation) {
        int clocks = (v3 ? 2840 : 2608) + (lane % 2 ? 0 : 528);
        const int gain = base - attenuation;
        if (gain == 16)
            clocks -= 64;
        if (gain <= 0)
            clocks -= 32;
        if (!plate && (lane == 2 || lane == 6 || lane == 8)) {
            clocks += 2372;
            if (base == 16)
                clocks -= 16;
            if (gain < 0)
                clocks += 28;
        }
        return clocks;
    }
    static int frame(int clock, bool plate, int lane) {
        const bool second = lane >= (plate ? 4 : 6);
        const int cut = plate ? 188 : 192;
        return clock / 384 + (!second || clock % 384 > cut);
    }
    static int schedule(int *out, int start, bool v3, int count, const int *base, int attenuation) {
        const bool plate = count == 10;
        int t = start;
        for (int i = 0; i < count; ++i) {
            if (i)
                t += interval(v3, plate, i, base[i], attenuation);
            out[i] = frame(t, plate, i);
        }
        return t;
    }
};
} // namespace rg
