#pragma once
#include <algorithm>
#include <cstdint>

namespace rg {
// Each rotating pair has two read taps. Gain coordinates are signed,
// one-based indices so that negative polarity also works on edge zero.
struct SpinTap {
    int gain, lag, delay, center, extraGain = 0, extraDelay = -1;
};
struct SpinPair {
    int level, x, y, sense;
    SpinTap tap[2];
};
struct SpinLane {
    int count, first, time, side;
    bool partial;
    SpinPair pairs[10];
};
// Shared by Random Hall and Ambience. The two fastest full octaves
// contain four shorter timing regions. Zero parks both lanes.
inline constexpr int spinClockBand(int rate) {
    if (rate == 36 || rate == 38)
        return 7;
    if (rate == 37)
        return 8;
    if (rate == 45)
        return 9;
    if (rate == 46)
        return 10;
    return rate / 8;
}
// Controller time before audio reset, in 1/80 of a sample. The measured
// startup budget depends on the panel range and on the preset, not on the
// individual random steps. Both lanes then run the same phase equations.
struct HallClock {
    struct Budget {
        int a, b;
    };
    Budget spin[11];  // seven speed octaves followed by four timing exceptions
    Budget wander[5]; // four depth slopes, with a size limit on the last
    Budget duration(int rate, int depth, int factoryRate, int factoryDepth, int size) const;
};
// Spatial coefficients for the recall response at a moving boundary.
// A clipped factory address hides the free floor and the rebound distance.
struct SpanContact {
    int lane, reader, floor;
    int earlier = -1, rise = 0, recovery = 0;
};
struct SpanClock {
    // Clock budgets by population count of the span (0, 2..8).
    int ticks[2][8];
    const SpanContact *contacts = nullptr;
    int count = 0;
    const int (*wrapped)[4] = nullptr;
};
// Controller time from loading the patch to the first audio frame.
// Offsets are in 1/80-frame ticks relative to a common time origin.
// The clock has one calibration per speed octave or depth slope.
struct MultiClock {
    struct Offset {
        int left, right;
    };
    Offset speed[7], depth[4];
    int duration(int rate, int wander, int factoryRate, int lane) const {
        const int slope = (wander > 10) + (wander > 30) + (wander > 50);
        const auto &v = rate == factoryRate ? depth[slope] : speed[rate / 8];
        return 2660000 + (lane ? v.right : v.left);
    }
};
// Both controllers start before the first audio frame. A change in
// slope or a radius clipped by SIZE can change the recall duration.
struct AmbienceClock {
    struct Budget {
        int a, b;
    };
    Budget speed[11];
    struct Offset {
        int16_t a, b;
    };
    // Relative to the full-wet scan in the measured SPIN band, 1/80 frame.
    struct MixClock {
        int speedBand;
        Offset delta[12];
    };
    MixClock mix{};
    Budget lowRolloff{}; // codes 0..3, before the filter's first regular bin
    Budget slope[4]{};
    int limitedSlope = -1;
    Budget limited{};
    Budget duration(int dial, bool clipped) const {
        const int band = (dial > 10) + (dial > 30) + (dial > 50);
        return clipped && band == limitedSlope ? limited : slope[band];
    }
};
struct Spin480Spec {
    int rate, wander, size;
    bool multitap;
    SpinLane lanes[2];
    const HallClock *clock = nullptr;
    const SpanClock *span = nullptr;
    const MultiClock *multiClock = nullptr;
    const AmbienceClock *ambienceClock = nullptr;
};
struct Spin480 {
    // Q8 phase velocity doubles every eight encoder detents.
    static int velocity(int rate) { return rate ? (8 + (rate & 7)) << (1 + rate / 8) : 0; }
    static int range(int dial) {
        int v = std::min(dial, 10);
        for (int i = 0; i < 3; ++i)
            v += std::clamp(dial - 10 - i * 20, 0, i == 2 ? 255 : 20) << (i + 1);
        return v;
    }
    struct Phase {
        int q[2], sense;
        // Measured response to a *level* bin. The upper leg has a
        // piecewise slope, while the lower leg travels at fixed speed.
        // The final bins occur on oversized startup levels in Ambience.
        static int increment(int bin, int scale) {
            static constexpr int k[] = {8,  16, 24,  33,  42,  52,  62,  73,
                                        85, 98, 113, 130, 149, 171, 197, 228};
            return scale * (bin >= 16 ? 255 : k[std::max(0, bin)]) >> 8;
        }
        int first() const { return (q[0] >> 8) < (q[1] >> 8); }
        bool curve(int h, int level, int speed) {
            // Oversized Ambience weights enter the next, quieter
            // 24-bin curve. Each bank reduces the level by 32.
            const int bin = q[1 - h] >> 11;
            const int bank = bin / 24;
            const int peak = std::max(0, (level | 31) - 32 * bank);
            return applyCurve(h, level, increment(bin % 24, (speed * peak) >> 8));
        }
        bool applyCurve(int h, int level, int delta) {
            int sign = h ? -sense : sense;
            q[h] = std::max(0, q[h] + sign * delta);
            if (sign > 0 && (q[h] >> 8) > level) {
                q[h] = level * 256;
                return true;
            }
            return false;
        }
        bool linear(int h, int level, int speed) { return applyLinear(h, level, (speed * level) >> 8); }
        bool applyLinear(int h, int level, int v) {
            q[1 - h] += (h ? sense : -sense) * v;
            if (q[1 - h] >= 0)
                return false;
            q[1 - h] = 0;
            q[h] = level * 256;
            sense = -sense;
            return true;
        }
    };
    struct Channel {
        Phase phases[10]{};
        int index = 0, side = 0, part = 0;
        int predelay = 0, length = 0;
        int speed = 0, depth = 0;
        int rateWait = 0, depthWait = 0;
        struct Move {
            int value, cost;
        };
        static Move choose(int before, int center, int radius, bool multi, int step, bool positive);
        int center(const SpinLane &lane, bool multi) const;
        int commit(const SpinTap &tap, bool multi, int low, Move move, int *p);
        void delay(int64_t at, int edge, int value, int *p);
        int64_t time = 0;
        bool uniform = false;
        uint32_t turn = 0, clusterSeed = 0x545209d3u;
        bool wrapPending = false;
        bool useCluster = true;
        uint32_t seed = 0;
        struct Publication {
            int64_t due;
            int edge, value;
        };
        Publication pending[8]{};
        int count = 0;
        void start(const SpinLane &lane, unsigned l, bool multi);
        void queue(int64_t at, int edge, int value);
        void publish(int *p, int64_t frame);
        void publishMulti(int *p, int64_t frame);
        void gain(const SpinTap &tap, int value);
        int wander(const SpinLane &lane, int radius, bool multi, int *p);
        static int gap(int side, bool up, bool wide, bool multi, bool zero);
        static int interval(const SpinLane &lane, int index, int prior, int side, bool up, bool reset,
                            bool multi);
        void advance(const SpinLane &lane, bool multi, int speed, int radius, int *p);
    };
    int rate = 0, depth = 0, size = -1;
    int radius() const {
        const int distance = range(depth);
        return size < 0 ? distance : std::min(distance, 125 * (size + 1) / 4);
    }
    Channel channel[2]{};
    int lead = 0;
    bool recalled = false;
    uint32_t initialSeed = 0;
    void recall(const Spin480Spec &spec, int *p);
    void selectSource(bool, uint32_t);
    void start(const Spin480Spec &spec, const char *id = nullptr);
    void request(const Spin480Spec &spec, bool isRate, int value);
    void sample(const Spin480Spec &spec, int64_t frame, int *p);
};
} // namespace rg
