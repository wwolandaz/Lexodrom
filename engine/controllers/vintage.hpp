#pragma once
#include "fader224.hpp"
#include <cstdint>
namespace rg {
struct BassStep {
    int from, scan, work, sign, onsets[4];
};
struct MidBand {
    int from, scan, update, display;
};
struct Edge {
    int parameter, latch;
};
struct MidRoute {
    enum Law { Direct, Short, Extended, Level } law;
    struct Output {
        int parameter, latch, sign;
    };
    Output output[6];
};
struct VintageProfile {
    const char *name;
    int words, decay, period, refresh, display, bass, mid, miss[4];
    int count;
    Edge gain[14];
    int heads;
    Edge motion[8];
    int tracks[2];
    const BassStep *steps;
    int size;
    const MidBand *midBands = nullptr;
    int midCount = 0;
    MidRoute route{};
    int diffusionLimit[4]{};
};
class Vintage {
    struct Head {
        int base, phase, bottom;
        bool up = true;
    };
    struct Update {
        int64_t frame;
        int parameter, value;
    };
    Head head[2]{};
    Update pending[64]{};
    int waiting = 0, clock = 4, hold = 256, phase = 0;
    int mid = 0, midRaw = 97, midLatch = 95, midCost = 0, midDisplay = 0;
    int previousMid = 0;
    struct LevelSlider {
        int raw, latch, code = 128;
        bool picked = false;
    };
    LevelSlider levels[6] = {{134, 132}, {97, 95}, {34, 32}, {184, 182}, {87, 85}, {2, 0}};
    int levelScan(int key);
    int midScan();
    int sectionGain(int index) const;
    void applyMid(int64_t at, int work);
    int raw = 134, latch = 132, code = 0, prior = 0, refreshCost = 0;
    int64_t time = 236;
    int64_t scanIndex = 0;
    int decay = 0, refresh = 4, display = 10, blink = 9;
    uint32_t seed = 0;
    bool midPicked = false, picked = false, dirty = false, missed = false, deferred = false,
         reading = false, readingMid = false;
    bool rising = false, mirror = false, fast = false;
    const BassStep *selection = nullptr;
    void post(int64_t t, Edge e, int value);
    int poll(int64_t t);
    int led();
    int finish(int64_t t);
    int64_t walk(int i, int64_t t);
    void cycle();

  public:
    void absolute224(int *out, const int *values, const int *defaults);
    Fader224 f6;
    ToneClock224 toneClock;
    const VintageProfile *spec = nullptr;
    Vintage(const char *id, int *p);
    void reseed(uint32_t value);
    void editLevel(int key, int value) { levels[key].raw = value; }
    void editMid(int value) { midRaw = value; }
    void edit(int value) { raw = value; }
    void sample(int64_t n, int *p);
};
} // namespace rg
