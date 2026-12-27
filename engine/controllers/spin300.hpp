#pragma once
#include "spin480.hpp"
#include <array>
#include "hall_persistence.hpp"

namespace rg {
// Independent graph coordinates. Two lanes each own four pairs of taps.
struct Spin300Spec {
    bool hall;
    int size, rate, wander;
    // Optional preset calibration by SIZE in units of eight proposals.
    using ScanOffsets = std::array<uint8_t, 64>;
    const ScanOffsets *scanOffsets = nullptr;
};

struct Spin300 {
    struct Tap {
        int delay, gain, duplicate = -1, feedback = -1;
    };
    struct Channel {
        Spin480::Phase phase[4]{};
        bool uniform = false;
        uint32_t seed = 314159u;
        // Negative disables the corresponding population sampler.
        int hallPhase = -1;
        bool parkedLaunch = false;
        int ambiencePhase = -1;
        unsigned cycleOffset = 0;
        HallPersistence residence[8]{};
        int64_t clock = 0;
        int pair = 0;
        bool atRecall = true;
        int speed = 0, radius = 0;
        // A command interrupts the running scan. Other lane keeps its own clock.
        struct Service {
            int64_t at;
            int duration, speed, radius, notice;
        } service{};
        struct Level {
            int value = 0, target = 0, step = 0;
            bool waiting = false, release = false;
        } level;
        // The target stays visible to the panel throughout a Hall resize.
        // The scanner sees the previous geometry until each pair switches.
        struct Resize {
            enum Stage { Idle, Narrow, Accelerate, Sweep, Restore } stage = Idle;
            bool stationary = false;
            unsigned visited = 0;
            int remaining = 0;
            int previous[8]{}, speed = 0, radius = 0;
            int64_t begin = 0, finish = 0, change[4]{};
        } resize;
        void serviceSize(int lane);
        void fade(bool hall, int lane);
        int64_t wrap = -1;
        int64_t publication(int64_t at) const;
        void mergePending();
        void request(int64_t at, int duration, int nextSpeed, int nextRadius, int notice);
        struct Write {
            int64_t at;
            int index, value;
        };
        Write queue[16]{};
        int cursor = 0, count = 0;
        void post(int64_t at, int index, int value);
        void gain(const Tap &, int64_t at, int v);
        void delay(const int *p, int64_t at, int index, int value, int interval);
        int move(const Tap &, int lane, int side, int center, int radius, int64_t at, const int *p);
        void advance(bool hall, int lane, const int *center, const int *p);
        void sample(bool hall, int lane, const int *center, int64_t tick, int *p);
    };
    Channel channels[2]{};
    const Spin300Spec::ScanOffsets *scanOffsets = nullptr;
    int size = 0, rate = 0, wander = 0;
    bool motionRequested = false;
    int center[2][8]{};
    int range() const;
    void resize(bool hall, int value, bool live = false);
    void editSize(bool hall, int value, int decay, int64_t frame);
    void volume(bool hall, int value, int64_t frame, const int *p);
    void request(const Spin300Spec &, bool isRate, int value, int64_t frame);
    void start(const Spin300Spec &);
    void sample(const Spin300Spec &, int64_t tick, int *p);
};
} // namespace rg
