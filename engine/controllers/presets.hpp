#pragma once
#include "relex_dsp.h"
#include "graph.hpp"
#include "fader224.hpp"
#include <iterator>
namespace rg {
struct PanelSpec;
struct Model;
struct Profile;
struct VintageProfile;
struct SlewProfile;
struct ClockPhase;
struct Spin480Spec;
// Increment in 1/256 of a panel step per SOFT KNOB step.
struct SoftRoute70 {
    int key, slope;
};
// Settings which differ inside one algorithm family.
struct Options {
    Fader224::Timing fader{};
    bool fast = false, mirror = false, rising = false;
    int laneLead = 0;
    const Spin480Spec *inactiveSpin = nullptr;
    const int *approach = nullptr;
    size_t approachCount = 0;
    bool windowPlateau = false;
    const SoftRoute70 *soft = nullptr;
    size_t softCount = 0;
};
struct Patch {
    Kernel process;
    const char *algorithm;
    const char *tree;
};
struct Preset {
    rd_program info;
    Patch graph;
    const int32_t *initial;
    const PanelSpec *panel;
    const Model *movement;
    const Profile *envelope;
    const VintageProfile *vintage;
    const SlewProfile *ramps;
    size_t rampCount;
    const ClockPhase *clock = nullptr;
    Options options{};
    bool approaching(int edge) const {
        for (size_t i = 0; i < options.approachCount; ++i)
            if (options.approach[i] == edge)
                return true;
        return false;
    }
};
const Preset *lookupPreset(const char *id);
extern const Preset presets[];
extern const size_t presetCount;
} // namespace rg
