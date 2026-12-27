#pragma once
#include "diffusion480.hpp"
#include <cstdint>

namespace rg {
// One controller receives two or three pairs. All times are 3.84 MHz
// ticks relative to the edit. No gain list or frame sequence is stored.
struct DiffClock480 {
    struct Pair {
        int posted = 0, accepted = 0, work = 0, entry = 0;
    };
    struct Slot {
        Diffuser480::Ramp ramp;
        int latch = 0, cost = 0, passes = 0, finish = 0;
    };
    Pair pairs[3]{};
    Slot slots[6]{};
    int count = 0, interrupt = 0, paid = 0, wait = 0, passes = 0, release = 0;
    int pass = 0, index = 0, clock = 0, request = 0, next = 0, slot = 0;
    int64_t origin = 0;
    bool running = false;
    void prepare(const Diffuser480 &r, bool second, int64_t frame);
    void alignDisplay(int scanPhase, int newOffset);
    bool schedule(int closing);
    bool advance();
    void publish(int64_t frame, int *p);
};
} // namespace rg
