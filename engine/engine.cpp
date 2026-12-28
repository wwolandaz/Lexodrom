#include "core.hpp"
#include "predelay.hpp"
#include "recall480.h"
#include "recall.hpp"
#include "panel.hpp"
#include "late_chorus70.hpp"
#include "motion70_api.hpp"
#include "transport.hpp"
#include "ambience480.hpp"
#include <cstring>
#include <array>
#include <cstdlib>
#include <optional>
#include <memory>
#include <utility>
using namespace rg;
namespace rg {
Stereo kernel_PCM70_hall(Dsp &, uint32_t, int, int);
Stereo commonHall(Dsp &, uint32_t, int, int);
bool commonRoutes(const int *);
Stereo kernel_PCM70_chamber(Dsp &, uint32_t, int, int);
Stereo kernel_PCM70_plate(Dsp &, uint32_t, int, int);
Stereo commonChamber(Dsp &, uint32_t, int, int);
Stereo commonPlate(Dsp &, uint32_t, int, int);
bool chamberRoutes(const int *);
bool plateRoutes(const int *);
Stereo kernel_PCM70_delay(Dsp &, uint32_t, int, int);
Stereo commonDelay(Dsp &, uint32_t, int, int);
bool delayRoutes(const int *);
Stereo kernel_PCM70_mod_delay(Dsp &, uint32_t, int, int);
Stereo commonModDelay(Dsp &, uint32_t, int, int);
bool mod_delayRoutes(const int *);
Stereo kernel_PCM70_six_voice(Dsp &, uint32_t, int, int);
Stereo commonSixVoice(Dsp &, uint32_t, int, int);
bool six_voiceRoutes(const int *);
Stereo kernel_PCM70_cascade(Dsp &, uint32_t, int, int);
Stereo commonCascade(Dsp &, uint32_t, int, int);
Stereo kernel_224X_vintage01(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage01(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage02(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage02(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage03(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage03(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage04(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage04(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage05(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage05(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage08(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage08(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage0C(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage0C(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage10(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage10(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage14(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage14(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage20(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage20(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage21(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage21(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage24(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage24(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_224X_vintage40(Dsp &d, uint32_t n, int L, int R);
Stereo fast_224X_vintage40(Dsp &d, uint32_t n, int L, int R);
bool cascadeRoutes(const int *);
Stereo kernel_300L_studio0_0_0(Dsp &d, uint32_t n, int L, int R);
Stereo fast_300L_studio0_0_0(Dsp &d, uint32_t n, int L, int R);
bool check_300L_studio0_0_0(const int *);
Stereo kernel_300L_studio0_1_1(Dsp &d, uint32_t n, int L, int R);
Stereo fast_300L_studio0_1_1(Dsp &d, uint32_t n, int L, int R);
bool check_300L_studio0_1_1(const int *);
Stereo kernel_300L_studio0_2_2(Dsp &d, uint32_t n, int L, int R);
Stereo fast_300L_studio0_2_2(Dsp &d, uint32_t n, int L, int R);
bool check_300L_studio0_2_2(const int *);
Stereo kernel_300L_studio1_5_5(Dsp &d, uint32_t n, int L, int R);
Stereo fast_300L_studio1_5_5(Dsp &d, uint32_t n, int L, int R);
bool check_300L_studio1_5_5(const int *);
Stereo kernel_300L_studio1_6_5(Dsp &d, uint32_t n, int L, int R);
Stereo fast_300L_studio1_6_5(Dsp &d, uint32_t n, int L, int R);
bool check_300L_studio1_6_5(const int *);
Stereo kernel_300L_studio1_6_6(Dsp &d, uint32_t n, int L, int R);
Stereo fast_300L_studio1_6_6(Dsp &d, uint32_t n, int L, int R);
bool check_300L_studio1_6_6(const int *);
Stereo kernel_300L_studio2_5_5(Dsp &d, uint32_t n, int L, int R);
Stereo fast_300L_studio2_5_5(Dsp &d, uint32_t n, int L, int R);
bool check_300L_studio2_5_5(const int *);
Stereo kernel_300L_studio2_5_6(Dsp &d, uint32_t n, int L, int R);
Stereo fast_300L_studio2_5_6(Dsp &d, uint32_t n, int L, int R);
bool check_300L_studio2_5_6(const int *);
Stereo kernel_300L_studio2_6_5(Dsp &d, uint32_t n, int L, int R);
Stereo fast_300L_studio2_6_5(Dsp &d, uint32_t n, int L, int R);
bool check_300L_studio2_6_5(const int *);
Stereo kernel_480L_ambience(Dsp &d, uint32_t n, int L, int R);
Stereo fast_480L_ambience(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_480L_concert(Dsp &d, uint32_t n, int L, int R);
Stereo fast_480L_concert(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_480L_echo(Dsp &d, uint32_t n, int L, int R);
Stereo fast_480L_echo(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_480L_four_voice(Dsp &d, uint32_t n, int L, int R);
Stereo fast_480L_four_voice(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_480L_glide(Dsp &d, uint32_t n, int L, int R);
Stereo fast_480L_glide(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_480L_hall(Dsp &d, uint32_t n, int L, int R);
Stereo fast_480L_hall(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_480L_multitap(Dsp &d, uint32_t n, int L, int R);
Stereo fast_480L_multitap(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_480L_plate(Dsp &d, uint32_t n, int L, int R);
Stereo fast_480L_plate(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_480L_random_hall(Dsp &d, uint32_t n, int L, int R);
Stereo fast_480L_random_hall(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_480L_room_plate(Dsp &d, uint32_t n, int L, int R);
Stereo fast_480L_room_plate(Dsp &d, uint32_t n, int L, int R);
Stereo kernel_480L_six_band(Dsp &d, uint32_t n, int L, int R);
Stereo fast_480L_six_band(Dsp &d, uint32_t n, int L, int R);
} // namespace rg
struct rd_engine {
    const Preset &preset;
    Dsp dsp;
    Panel panel;
    std::optional<Modulators> motion;
    uint32_t frame = 0;
    int input[32]{};
    bool frozen = false;
    const lx::pdl::Route *predelay = nullptr;
    // Only PCM70 Duration redistributes the entire delay memory. Retain
    // the old network during a crossfade. Allocate once, outside render.
    std::unique_ptr<Dsp> previous;
    static constexpr int transition = 4096;
    // Across six four-detent trials the reference first changed the
    // delay network after 7281..8593 frames. Approximate this interval.
    static constexpr int setup = 8192;
    int fading = 0;
    int durationKey = -1;
    // The original function pointer remains the panel's algorithm identity.
    Kernel process = nullptr, previousProcess = nullptr;
    Kernel select(const Dsp &state) const {
        const Kernel graph = preset.graph.process;
        const auto n = preset.info.edge_count;
        if (graph == kernel_PCM70_hall && n == 2079 && commonRoutes(state.p))
            return commonHall;
        if (graph == kernel_PCM70_chamber && n == 1945 && chamberRoutes(state.p))
            return commonChamber;
        if (graph == kernel_PCM70_plate && n == 1947 && plateRoutes(state.p))
            return commonPlate;
        if (graph == kernel_PCM70_delay && n == 1057 && delayRoutes(state.p))
            return commonDelay;
        if (graph == kernel_PCM70_mod_delay && n == 1062 && mod_delayRoutes(state.p))
            return commonModDelay;
        if (graph == kernel_PCM70_six_voice && n == 1065 && six_voiceRoutes(state.p))
            return commonSixVoice;
        if (graph == kernel_PCM70_cascade && n == 1024 && cascadeRoutes(state.p))
            return commonCascade;
        if (graph == kernel_300L_studio0_0_0 && n == 360 && check_300L_studio0_0_0(state.p))
            return fast_300L_studio0_0_0;
        if (graph == kernel_300L_studio0_1_1 && n == 333 && check_300L_studio0_1_1(state.p))
            return fast_300L_studio0_1_1;
        if (graph == kernel_300L_studio0_2_2 && n == 343 && check_300L_studio0_2_2(state.p))
            return fast_300L_studio0_2_2;
        if (graph == kernel_300L_studio1_5_5 && n == 278 && check_300L_studio1_5_5(state.p))
            return fast_300L_studio1_5_5;
        if (graph == kernel_300L_studio1_6_5 && n == 318 && check_300L_studio1_6_5(state.p))
            return fast_300L_studio1_6_5;
        if (graph == kernel_300L_studio1_6_6 && n == 358 && check_300L_studio1_6_6(state.p))
            return fast_300L_studio1_6_6;
        if (graph == kernel_300L_studio2_5_5 && n == 278 && check_300L_studio2_5_5(state.p))
            return fast_300L_studio2_5_5;
        if (graph == kernel_300L_studio2_5_6 && n == 318 && check_300L_studio2_5_6(state.p))
            return fast_300L_studio2_5_6;
        if (graph == kernel_300L_studio2_6_5 && n == 318 && check_300L_studio2_6_5(state.p))
            return fast_300L_studio2_6_5;
        if (graph == kernel_480L_ambience && n == 239)
            return fast_480L_ambience;
        if (graph == kernel_480L_concert && n == 214)
            return fast_480L_concert;
        if (graph == kernel_480L_echo && n == 208)
            return fast_480L_echo;
        if (graph == kernel_480L_four_voice && n == 60)
            return fast_480L_four_voice;
        if (graph == kernel_480L_glide && n == 66)
            return fast_480L_glide;
        if (graph == kernel_480L_hall && n == 237)
            return fast_480L_hall;
        if (graph == kernel_480L_multitap && n == 171)
            return fast_480L_multitap;
        if (graph == kernel_480L_plate && n == 227)
            return fast_480L_plate;
        if (graph == kernel_480L_random_hall && n == 255)
            return fast_480L_random_hall;
        if (graph == kernel_480L_room_plate && n == 233)
            return fast_480L_room_plate;
        if (graph == kernel_480L_six_band && n == 222)
            return fast_480L_six_band;
        if (graph == kernel_224X_vintage01)
            return fast_224X_vintage01;
        if (graph == kernel_224X_vintage02)
            return fast_224X_vintage02;
        if (graph == kernel_224X_vintage03)
            return fast_224X_vintage03;
        if (graph == kernel_224X_vintage04)
            return fast_224X_vintage04;
        if (graph == kernel_224X_vintage05)
            return fast_224X_vintage05;
        if (graph == kernel_224X_vintage08)
            return fast_224X_vintage08;
        if (graph == kernel_224X_vintage0C)
            return fast_224X_vintage0C;
        if (graph == kernel_224X_vintage10)
            return fast_224X_vintage10;
        if (graph == kernel_224X_vintage14)
            return fast_224X_vintage14;
        if (graph == kernel_224X_vintage20)
            return fast_224X_vintage20;
        if (graph == kernel_224X_vintage21)
            return fast_224X_vintage21;
        if (graph == kernel_224X_vintage24)
            return fast_224X_vintage24;
        if (graph == kernel_224X_vintage40)
            return fast_224X_vintage40;
        return graph;
    }
    void chooseGraph() { process = select(dsp); }
    struct Refresh {
        rd_engine *owner;
        ~Refresh() {
            if (owner->preset.info.model == 70 || owner->preset.info.model == 300)
                owner->chooseGraph();
        }
    };
    explicit rd_engine(size_t i) : preset(presets[i]), dsp(preset.info.model), panel(preset) {
        initialize({});
        if (preset.info.model == 70)
            for (int j = 0; j < panel.spec.count; ++j) {
                const Field &field = panel.spec.fields[j];
                if (field.role != RoomSize && field.curves.size() &&
                    field.curves.begin()->kind == Duration) {
                    durationKey = field.info.key;
                    previous = std::make_unique<Dsp>();
                }
            }
    }
    void initialize(std::vector<Oscillator> storage) {
        std::copy_n(preset.initial, preset.info.edge_count, dsp.p);
        motion.emplace(*preset.movement, dsp.p, std::move(storage));
        if (preset.clock)
            motion->decay.reset(*preset.clock);
        panel.init(*motion);
        if (preset.info.model == 224) {
            predelay = lx::pdl::forId(preset.info.id);
            if (predelay) {
                panel.set(5, 0, dsp, *motion);
                auto &timer = motion->spec.group ? motion->group.f6 : motion->vintage.f6;
                timer.raw = 2; // factory physical rest, logical delay zero
            }
        }
        chooseGraph();
    }
};
void lx::resetProgram(rd_engine *e) {
    auto clear = [](Dsp &d) {
        std::fill(d.a.begin(), d.a.end(), 0);
        std::fill(d.b.begin(), d.b.end(), 0);
        std::fill_n(d.s, std::size(d.s), 0);
        std::fill_n(d.p, std::size(d.p), 0);
        std::fill_n(d.invalid, std::size(d.invalid), false);
        for (auto &bank : d.missing)
            std::fill_n(bank, std::size(bank), false);
        d.invalidate = d.overload = false;
    };
    clear(e->dsp);
    if (e->previous)
        clear(*e->previous);
    e->frame = e->fading = 0;
    e->frozen = false;
    e->previousProcess = nullptr;
    std::fill_n(e->input, std::size(e->input), 0);
    auto storage = e->motion->releaseStorage();
    e->motion.reset();
    // The panel holds pointers to its own field array. Rebuild it at its final address.
    std::destroy_at(&e->panel);
    std::construct_at(&e->panel, e->preset);
    e->initialize(std::move(storage));
}
namespace {
// Bind the public host slots to the graph bank by stable identifier.
const auto &publicBank() {
    static const auto bank = [] {
        std::array<const Preset *, lx::Count> list{};
        for (size_t n = 0; n < list.size(); n++) {
            for (size_t i = 0; i < presetCount; i++)
                if (!std::strcmp(lx::bank[n].id, presets[i].info.id)) {
                    list[n] = presets + i;
                    break;
                }
        }
        return list;
    }();
    return bank;
}
} // namespace
const Preset *rg::lookupPreset(const char *id) {
    if (id)
        for (auto p : publicBank())
            if (p && !std::strcmp(id, p->info.id))
                return p;
    return nullptr;
}
size_t rd_count() {
    return lx::Count;
}
const rd_program *rd_at(size_t i) {
    return i < rd_count() && publicBank()[i] ? &publicBank()[i]->info : nullptr;
}
rd_engine *rd_create(const char *id) {
    try {
        const auto *p = rg::lookupPreset(id);
        if (p && !std::strcmp(id, p->movement->id) && p->info.edge_count <= paramCount)
            return new rd_engine(p - presets);
    } catch (...) {
        return nullptr;
    }
    return nullptr;
}
rd_engine *rd_create_size300(const char *id, int key, int value) {
    try {
        std::unique_ptr<rd_engine> e(rd_create(id));
        if (!e || !e->panel.recallSize300(key, value, e->dsp, *e->motion))
            return nullptr;
        e->chooseGraph();
        return e.release();
    } catch (...) {
        return nullptr;
    }
}
void rd_destroy(rd_engine *e) {
    delete e;
}
int rd_motion(const rd_engine *e) {
    if (!e)
        return RD_STATIC;
    auto &m = *e->motion;
    int flags = m.pcm.spec ? RD_ENVELOPE | (m.pcm.spec->wave.every ? RD_WAVE : 0) : 0;
    if (m.ambience || m.spec.spin300 || m.spec.spin || m.spec.osc300 || m.spec.glide || m.spec.echo ||
        m.spec.concert || m.spec.toneCount || m.spec.chorusCount)
        flags |= RD_OSCILLATOR;
    if (m.spec.osc300 && m.spec.osc300->meter != Envelope300::Off) {
        flags |= RD_ENVELOPE;
        if (m.spec.osc300->meter == Envelope300::CrossDelay)
            flags &= ~RD_OSCILLATOR;
    }
    if (m.spec.osc300 && !m.spec.osc300->mixerOnly && !m.spec.osc300->depth[0] &&
        !m.spec.osc300->depth[1])
        flags = (flags & ~RD_OSCILLATOR) | RD_START;
    if (m.sweeping())
        flags |= RD_SWEEP;
    if (m.spec.pairCount || (m.vintage.spec && m.vintage.spec->heads))
        flags |= RD_WALK;
    if (m.spec.detectorCount)
        flags |= RD_DECAY;
    if (m.spec.startCount)
        flags |= RD_START;
    return flags;
}
size_t rd_control_count(const rd_engine *e) {
    return e ? e->panel.spec.count : 0;
}
const rd_control *rd_control_at(const rd_engine *e, size_t i) {
    static constexpr rd_control pdl{5, 0, 255, 0, "PREDELAY", 1};
    if (e && e->predelay && i == 5)
        return &pdl;
    return i < rd_control_count(e) ? &e->panel.spec.fields[i].info : nullptr;
}
int rd_position(const rd_engine *e, int key, int *out) {
    if (!e || !out)
        return RD_INVALID;
    int i = e->panel.index(key);
    if (i < 0)
        return RD_INVALID;
    *out = e->panel.get(i);
    return RD_OK;
}
int rd_set(rd_engine *e, int key, int value) {
    if (!e)
        return RD_INVALID;
    if (key == 5 && e->predelay) {
        if (unsigned(value) > 255)
            return RD_INVALID;
        const int result = e->panel.set(key, value, e->dsp, *e->motion);
        if (result == RD_OK)
            e->predelay->apply(e->dsp.p, e->preset.initial, value);
        return result;
    }
    rd_engine::Refresh refresh{e};
    if (!e->previous || key != e->durationKey || e->panel.get(e->panel.index(key)) == value)
        return e->panel.set(key, value, e->dsp, *e->motion);
    if (!e->fading) {
        std::copy_n(e->dsp.p, e->preset.info.edge_count, e->previous->p);
        e->previousProcess = e->select(*e->previous);
        std::copy_n(e->dsp.s, std::size(e->dsp.s), e->previous->s);
    }
    const int status = e->panel.set(key, value, e->dsp, *e->motion);
    if (status != RD_OK)
        return status;
    if (!e->fading) {
        e->previous->a.swap(e->dsp.a);
        e->fading = e->setup + e->transition;
    }
    // Repeated edits within a fade retarget the incoming branch only.
    std::fill(e->dsp.a.begin(), e->dsp.a.end(), 0);
    std::fill_n(e->dsp.s, std::size(e->dsp.s), 0);
    return RD_OK;
}
void rd_freeze(rd_engine *e, int value) {
    if (e)
        e->frozen = value != 0;
}
void rd_seed(rd_engine *e, uint32_t seed) {
    if (!e)
        return;
    e->motion->chorusSeed = seed ? seed : late70::factory;
    for (auto &head : e->motion->chorus)
        head.variation = e->motion->chorusSeed ^ late70::factory;
    e->motion->pcm.wave.seed = seed;
    e->motion->vintage.reseed(seed);
    e->motion->group.reseed(seed);
}
int rd_wave(rd_engine *e, int depth, int interval) {
    if (!(rd_motion(e) & RD_WAVE) || depth < 0 || depth > 16 || interval < 1 || interval > 255)
        return -1;
    auto &w = e->motion->pcm.wave;
    w.depth = depth;
    w.every = interval;
    w.remaining = std::min(w.remaining, interval);
    return 0;
}
static int render(rd_engine *e, const int32_t *x, int32_t *y, size_t frames, bool full) {
    if (!e || (!x && frames) || (!y && frames))
        return RD_INVALID;
    const auto &p = e->preset.info;
    while (frames--) {
        int l = *x++, r = p.inputs == 2 ? *x++ : 0;
        if (p.model == 480) {
            int j = (e->frame & 15) * 2;
            l = std::exchange(e->input[j], l);
            r = std::exchange(e->input[j + 1], r);
        }
        if (p.model == 300)
            e->panel.input(l, r);
        e->panel.advance(e->dsp.p);
        if (!e->frozen)
            e->motion->sample(e->dsp, l, r);
        e->dsp.overload = false;
#ifdef CHECK_EVERY_FRAME
        if (e->process != e->preset.graph.process && e->process != e->select(e->dsp))
            std::abort();
        if (e->fading && e->previousProcess != e->preset.graph.process &&
            e->previousProcess != e->select(*e->previous))
            std::abort();
#endif
        if (e->fading > e->transition) {
            const auto old = e->previousProcess(*e->previous, e->frame++, l, r);
            *y++ = e->panel.mix(l, old.left);
            *y++ = e->panel.mix(l, old.right);
            --e->fading;
            continue;
        }
        if (((unsigned(l) + (1u << 20)) | (unsigned(r) + (1u << 20))) >= (1u << 21)) [[unlikely]] {
            if (p.model == 480)
                e->process = e->preset.graph.process;
        }
        auto out = e->process(e->dsp, e->frame++, l, r);
        if (!e->frozen && e->motion->spec.osc300 && e->motion->spec.osc300->meter != Envelope300::Off)
            e->motion->osc300.envelope.capture(out.left, out.right);
        if (p.model == 224) {
            *y++ = int16_t(out.left);
            *y++ = int16_t(out.right);
            if (full && p.outputs == 4) {
                *y++ = int16_t(out.auxL);
                *y++ = int16_t(out.auxR);
            }
        } else if (p.model == 70) {
            if (e->fading) {
                const auto old = e->previousProcess(*e->previous, e->frame - 1, l, r);
                auto blend = [&](int a, int b) {
                    return int((int64_t(a) * e->fading + int64_t(b) * (e->transition - e->fading)) /
                               e->transition);
                };
                out.left = blend(old.left, out.left);
                out.right = blend(old.right, out.right);
                --e->fading;
            }
            *y++ = e->panel.mix(l, out.left);
            *y++ = e->panel.mix(l, out.right);
        } else {
            *y++ = out.left;
            *y++ = out.right;
        }
    }
    return RD_OK;
}
int rd_render(rd_engine *e, const int32_t *x, int32_t *y, size_t n) {
    return render(e, x, y, n, false);
}
int rd_render_full(rd_engine *e, const int32_t *x, int32_t *y, size_t n) {
    return render(e, x, y, n, true);
}

// Extend the existing factory in the same translation unit as its opaque type.
#include "configured.h"

extern "C" rd_engine *rd_create_delay70(const char *id, int key, int value) {
    if (!id)
        return nullptr;
    std::unique_ptr<rd_engine> e(rd_create(id));
    if (!e || e->preset.info.model != 70 || !e->panel.recallDelay70(key, value, e->dsp))
        return nullptr;
    e->chooseGraph();
    return e.release();
}
extern "C" rd_engine *rd_create_spin300(const char *id, int key, int value) {
    std::unique_ptr<rd_engine> e(rd_create(id));
    if (!e || e->preset.info.model != 300 || !e->motion->spec.spin300)
        return nullptr;
    int i = e->panel.index(key);
    if (i < 0)
        return nullptr;
    auto role = e->panel.spec.fields[i].role;
    if ((role != Rate && role != Depth) || rd_set(e.get(), key, value) != RD_OK)
        return nullptr;
    // A stored setting is in force before the first oscillator clock.
    auto s = *e->motion->spec.spin300;
    (role == Rate ? s.rate : s.wander) = value;
    e->motion->spin300 = {};
    e->motion->spin300.start(s);
    return e.release();
}
extern "C" rd_engine *rd_create_room300(const char *id, int size, int spin, int wander) {
    std::unique_ptr<rd_engine> e(rd_create_size300(id, 0, size));
    if (!e || !e->motion || !e->motion->spec.spin300)
        return nullptr;
    auto &motion = *e->motion;
    const bool hall = motion.spec.spin300->hall;
    const int rateKey = hall ? 20 : 5;
    if (rd_set(e.get(), rateKey, spin) != RD_OK || rd_set(e.get(), rateKey + 1, wander) != RD_OK)
        return nullptr;
    // Stored values take effect together. Discard any pending live notices.
    motion.spin300 = {};
    motion.spin300.start({hall, size, spin, wander, motion.spec.spin300->scanOffsets});
    return e.release();
}
extern "C" rd_engine *rd_create_master70(const char *id, int key, int value) {
    if (!id)
        return nullptr;
    std::unique_ptr<rd_engine> e(rd_create(id));
    if (!e || !e->panel.recallMaster(key, value))
        return nullptr;
    e->chooseGraph();
    return e.release();
}
extern "C" int rd_binding_kind(const rd_engine *e, int key) {
    if (!e)
        return RD_INVALID;
    int i = e->panel.index(key);
    if (i < 0)
        return RD_INVALID;
    if (e->preset.panel->fields[i].route == Graph)
        return RD_PRIOR;
    if (!e->panel.spec.fields[i].info.mapped)
        return RD_UNMAPPED;
    switch (e->preset.info.model) {
    case 70:
        if (key == 2)
            return RD_UNASSIGNED;
        if (key == 14 || key == 15)
            return RD_GATE_STOP;
        if (std::strstr(e->panel.spec.fields[i].info.name, " MST"))
            return RD_MASTER;
        break;
    case 480:
        if (key == 6)
            return RD_WANDER;
        break;
    case 224:
        return RD_SCAN;
    }
    return RD_AUDIO;
}

namespace {
rd_engine *wander(const char *id, int key, int position, bool cold) {
    if (!id)
        return nullptr;
    std::unique_ptr<rd_engine> engine(rd_create(id));
    if (!engine || engine->preset.info.model != 480)
        return nullptr;
    auto &panel = engine->panel;
    int i = panel.index(key);
    if (i < 0 || !std::strstr(panel.spec.fields[i].info.name, "WANDER"))
        return nullptr;
    auto &motion = *engine->motion;
    auto &spin = motion.spin;
    const auto original = spin;
    if (rd_set(engine.get(), key, position) != RD_OK)
        return nullptr;
    // At recall the value is already present before frame zero. The
    // panel path normally stalls both scan clocks after several ms.
    if (cold && motion.spec.spin && original.radius() != spin.radius()) {
        for (auto &lane : spin.channel) {
            lane.depth = position;
            lane.depthWait = 0;
        }
    }
    return engine.release();
}
} // namespace

#include "wander.h"
#include "wander_source.hpp"
int rd_wander_source(rd_engine *e, int profile, uint32_t seed) {
    if (!e || e->frame || (profile != RD_WANDER_SHAPED && profile != RD_WANDER_UNIFORM))
        return RD_INVALID;
    auto &m = *e->motion;
    if (m.spec.spin300) {
        for (auto &lane : m.spin300.channels) {
            lane.uniform = profile == RD_WANDER_UNIFORM;
            lane.seed = seed ? seed : defaultWander;
            lane.hallPhase = m.spec.spin300->hall && !lane.uniform && !seed ? 0 : -1;
        }
    } else if (m.spec.spin || m.ambience) {
        m.spin.selectSource(profile == RD_WANDER_UNIFORM, seed);
        if (m.spec.spin && !m.rotation.multitap && m.rotation.lanes[0].count == 7 &&
            (m.spin.rate != m.rotation.rate || m.spin.depth != m.rotation.wander))
            ambience480::recallRate(m, m.spin.rate, e->dsp.p, e->panel.get(e->panel.index(1)));
        else if (m.spin.recalled)
            m.spin.recall(m.rotation, e->dsp.p);
    } else
        return RD_INVALID;
    return RD_OK;
}

rd_engine *rd_create_spin480(const char *id, int key, int position) {
    std::unique_ptr<rd_engine> e(rd_create(id));
    if (!e || e->preset.info.model != 480 || (key != 0 && key != 20 && key != 21))
        return nullptr;
    auto &m = *e->motion;
    if (!m.rotation.clock || rd_set(e.get(), key, position) != RD_OK)
        return nullptr;
    if (!m.spin.recalled)
        m.spin.recall(m.rotation, e->dsp.p);
    return e.release();
}
rd_engine *rd_create_wander480(const char *id, int key, int position) {
    if (key == 21)
        return rd_create_spin480(id, key, position);
    // set() already prerolls Multi Tap at the requested radius. A second
    // projection from the factory radius displaces every active reader.
    return wander(id, key, position, true);
}

const char *rd_tree(const char *id) {
    auto p = rg::lookupPreset(id);
    return p ? p->graph.tree : nullptr;
}
const char *rd_algorithm(const char *id) {
    auto p = rg::lookupPreset(id);
    return p ? p->graph.algorithm : nullptr;
}

void rg::selectFactory70(rd_engine *e) {
    e->motion->selectFactory(e->dsp.p);
    e->chooseGraph();
}
void rg::chargeGesture70(rd_engine *e, int key) {
    const int i = e->panel.index(key);
    if (i >= 0 && key == 3 && e->panel.spec.fields[i].role == Depth)
        e->motion->depthGesture();
    if (i >= 0 && key % 10 == 0 && e->panel.spec.fields[i].role == SixPan70)
        e->motion->panGesture();
}

#include "absolute224.inc"
bool lx_overload(const rd_engine *engine) noexcept {
    return engine->dsp.overload || (engine->fading && engine->previous->overload);
}
