#include "motion.hpp"
#include <cstdio>

static bool gateResponse() {
    rg::Gate shortBurst, plateau;
    shortBurst.position = plateau.position = 388;
    for (int i = 0; i < 60; ++i) {
        shortBurst.detect(i < 42 ? 0 : 255, 1);
        plateau.detect(255, 1);
    }
    for (int adc : {170, 150, 130, 110}) {
        shortBurst.detect(adc, 1);
        plateau.detect(adc, 1);
    }
    if (!shortBurst.open || plateau.open)
        return false;
    shortBurst.detect(80, 1);
    if (shortBurst.open)
        return false;
    shortBurst.retriggerPeak = 255;
    shortBurst.detect(20, 1);
    if (!shortBurst.open || shortBurst.hold != 4)
        return false;
    for (int i = 0; i < 4; ++i) {
        shortBurst.detect(0, 1);
        if (!shortBurst.open)
            return false;
    }
    shortBurst.detect(0, 1);
    return !shortBurst.open;
}

// With silent gain lanes, an overload can only change the tap schedule.
static bool hallResponse(const char *id) {
    rg::Motion normal(id), overloaded(id);
    if (!normal.spec || !normal.wave.every || normal.spec->gainCount != 8)
        return false;
    for (int gain : normal.gains)
        if (gain)
            return false;
    rg::Dsp a, b;
    bool changed = false;
    for (int frame = 0; frame < 24000; ++frame) {
        b.overload = frame == 4096;
        const int input = frame < 8192 ? 22000 : 0;
        normal.sample(a, input);
        overloaded.sample(b, input);
        if (!std::equal(std::begin(a.p), std::end(a.p), b.p)) {
            if (frame <= 4096)
                return false;
            changed = true;
        }
    }
    return changed;
}

int main() {
    if (!gateResponse()) {
        std::fprintf(stderr, "PCM70 gate tracking or retrigger failed\n");
        return 1;
    }
    for (auto id : {"70-3-31", "70-3-33"}) {
        if (!hallResponse(id)) {
            std::fprintf(stderr, "%s overload timing failed\n", id);
            return 1;
        }
    }
    return 0;
}
