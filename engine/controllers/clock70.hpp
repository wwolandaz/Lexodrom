#pragma once
#include <cstdint>

namespace rg {
struct Motion;
// Factory phase of the three free-running clocks. All controller times
// are in 3.25 MHz units (96 per frame). Only the first poll is specified.
struct PollPhase {
    int start = 0, phase = 0;
    bool ready = false, pending = false, completing = false;
};

// Slow logarithmic headroom scan shared by the meter and STOP detector.
struct LevelMeter {
    int average = 16, held = 23;
    bool track(int energy) {
        average = (7 * average + energy) / 8;
        if (energy > held || (energy >= 207 && energy >= average) || energy - average >= 40)
            held = energy;
        return energy == held;
    }
    void release() { held = held > 3 ? held - 3 : 0; }
};

struct RoomClock {
    static constexpr int peakCycles = 13;
    static constexpr int trackingCycles = 146, releaseCycles = 277;
    bool observePeak(int value) {
        if (value < highest)
            return false;
        highest = value;
        return true;
    }
    int64_t now = 0, poll = 0, interrupt = 169, publication = 0;
    int phase = 0, job = 0, adc = 0, highest = 0;
    int64_t nextStep = 0;
    int filter = 0, detent = 0, destination = 0;
    int before = 0, lanes = 0;
    int64_t grant[12]{};
    void applyFilter(int *p, bool plate);
    void rotate(int key, int from, int to);
    void filterStep(Motion &m, int64_t keyTime, int64_t valueTime);
    void step(Motion &m, int sample);
    LevelMeter meter;
    struct Update {
        int64_t frame;
        int lane, gain, attenuation;
    };
    Update queue[72]{};
    int first = 0, end = 0;
    void reset(PollPhase init, bool v3);
    void advance(int limit);
    void finish(int duration);
    bool message();
    int run(Motion &motion, bool mail, int sample);
    int service(Motion &motion);
    int burst(const Motion &motion, int offset, int level);
};
} // namespace rg
