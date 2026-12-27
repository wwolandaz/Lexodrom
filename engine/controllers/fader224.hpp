#pragma once
#include <cstring>
#include "tone224.hpp"
namespace rg {
// Timing in panel ticks. The fader is sampled once per nine inputs. A
// movement uses the display on the next two passes, then resumes refresh.
// Values are the observed extra scan cost and the second service cost.
struct Fader224 {
    struct Timing {
        int threshold, scan, second, first = 3137;
    };
    int raw = 2, latch = 0, work = 0;
    Timing service{};
    int poll() {
        int delta = raw - latch;
        if (delta >= 0 && delta <= 2)
            return delta == 2 ? 0 : delta == 1 ? -22 : -54;
        latch = raw - 2 * (delta > 0);
        work = 2;
        return service.scan - 15 * (raw >= service.threshold) - 61 * (delta < 0);
    }
    int extra(int &decay, int period, int &refresh, int &display) {
        if (!work)
            return 0;
        if (--work)
            return service.first;
        refresh = 8;
        display = 11;
        if (period == 256)
            return service.second;
        int elapsed = decay == period ? 0 : 59;
        decay = period;
        return service.second + elapsed;
    }
};
// F3..F5 share a display. A missed pickup uses the next two passes,
// an accepted movement does both jobs on the first pass. Only the
// variable cost of updating the gains is averaged per route.
struct ToneClock224 {
    struct Input {
        int idle = 0, scan = 0;
        bool pending = false, picked = false;
    } input[3];
    Fader224 display;
    void move(int i, int raw, int oldLatch, bool picked, const tone224::Route &route,
              Fader224::Timing timing) {
        auto &s = input[i];
        const int delta = raw - oldLatch;
        s.idle = delta <= 0 ? -54 : delta == 1 ? -22 : 0;
        if (delta >= 0 && delta <= 2)
            return;
        s.pending = true;
        s.picked = picked;
        s.scan = route.scan + 61 * (delta > 0) + route.update * picked;
        display.service = timing;
    }
    int poll(int i) {
        auto &s = input[i];
        if (!s.pending)
            return s.idle;
        s.pending = false;
        combined = s.picked;
        display.work = s.picked ? 1 : 2;
        return s.scan;
    }
    int finish(int &decay, int period, int &refresh, int &counter) {
        const int first = display.work == 1 && combined ? display.service.first : 0;
        if (display.work)
            combined = false;
        return first + display.extra(decay, period, refresh, counter);
    }
    bool combined = false;
};
} // namespace rg
