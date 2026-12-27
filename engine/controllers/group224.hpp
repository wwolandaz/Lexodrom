#pragma once
#include "fader224.hpp"
#include <cstdint>
#include <cstddef>
namespace rg {
struct FaderBand {
    int from, scan, work, idle, refresh, display;
};
struct FaderScale {
    int key;
    const FaderBand *bands;
    size_t count;
};
struct TravelBand {
    int from, scan, work, refresh = 0, display = 0;
};
struct GroupHead {
    int edge, latch, sum, phase;
};
struct GroupSpec {
    int words, decay, period, refresh, display;
    const GroupHead *heads;
    FaderScale sliders[2];
    const TravelBand *travel;
    size_t bands;
    int primary, secondary; // recalled panel codes
    const int (*levels)[32] = nullptr;
};
// Shared fractional-delay controller for 224X programs with 4..9 heads.
class Group224 {
    struct Head {
        int base, phase;
        bool forward = true;
    };
    struct Change {
        int64_t frame;
        int edge, value;
    };
    struct Slider {
        int raw = 0, idle = 1979;
        bool pending = false;
    };
    struct PanelClock {
        int latch, raw;
        bool changed = false;
        int poll(int key, int &step, int &divider, int &wait);
    };
    PanelClock extra[4] = {{132, 134}, {95, 97}, {32, 34}, {0, 2}};
    Head heads[9]{};
    Slider sliders[2]{};
    Change queue[64]{};
    int used = 0, count = 0, clock = 1, hold = 256, phase = 0, step = 1, divider = 1, wait = 1;
    int decay = 0, refresh = 4, display = 10, blink = 9, refreshCost = 0, displayCost = 0;
    int active = -1, position = 0;
    bool deferred = false, picked = false, up = false, first = true;
    int latch = 132, prior = 0, deltaGain[4]{};
    int secondaryLatch = 95, bass = 0, mid = 0;
    bool secondaryPicked = false;
    FaderBand live{};
    int pollPrimary(int raw);
    const GroupSpec *spec = nullptr;
    const FaderBand *band = nullptr;
    int64_t time = 0, slot = 0;
    uint32_t seed = 0, random = 0x19234ea5u;
    void post(int64_t when, int edge, int latch, int v);
    int direction(int i) const;
    void walk(int i);
    void advance();
    int led();
    int finish();
    void gains(int64_t origin, int adjust = 0);

  public:
    void absolute224(int *out, const int *values, const int *defaults);
    Fader224 f6;
    ToneClock224 toneClock;
    void start(const GroupSpec &, int n, const int *p);
    void reseed(uint32_t value);
    bool edit(int key, int value);
    void sample(int64_t n, int *p);
};
} // namespace rg
