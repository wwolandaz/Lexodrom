#if defined(__x86_64__)
#include "resampling/sse.hpp"
#endif
#include "units.hpp"
#include "core.hpp"
#include "tempo_sync.hpp"
#include "relex_dsp.h"
#include "output70.h"
#include "transport.hpp"
#include "headroom_meter.hpp"
void lx_absolute224(rd_engine *, const int *, const int *, const int *);
bool lx_overload70(const rd70_unit *) noexcept;
#include "converter.hpp"
#include "audio_bridge.hpp"
#include "dry_wet.hpp"
#include "send_filter.hpp"
#include <cmath>
#include <algorithm>
#include <stdexcept>
#include <sstream>
#include <chrono>
#include <cstdlib>
extern "C" {
struct Pair;
Pair *pair_create(double);
void pair_reset(Pair *);
float pair_in(Pair *, float);
float pair_out(Pair *, int, float);
}
namespace lx {
using namespace std;
using namespace relex;

const Spec spec[Start] = {{"Program", 0, Count - 1, Default},
                          {"Input Trim", -240, 240, 0},
                          {"Dry/Wet", 0, 1000, 1000},
                          {"Send LF", 20, 1000, 20},
                          {"Send HF", 1000, 20000, 20000},
                          {"Output Trim", -600, 240, 0},
                          {"Duck / Comp", 0, 72, 36},
                          {"Duck Threshold", -60, 0, -24},
                          {"Duck Attack", 1, 250, 10},
                          {"Duck Release", 10, 3000, 350},
                          {"Comp Threshold", -60, 0, -24},
                          {"Comp Attack", 1, 250, 10},
                          {"Comp Release", 10, 3000, 350},
                          {"External Key", 0, 1, 0},
                          {"Duck Mid Only", 0, 1, 0},
                          {"Auto Gain", 0, 1, 1},
                          {"Tempo Sync", 0, 15, 0},
                          {"Sync Tap", 0, 6, 0},
                          {"Mute Wet", 0, 1, 0},
                          {"Bypass", 0, 1, 0}};
static bool legal(int p, int i, int v) {
    const auto &c = bank[p].c[i];
    return v == c.initial || (v >= c.lo && v <= c.hi);
}
Bank::Bank() {
    for (int i = 0; i < Strip; i++)
        strip[i] = spec[i + 1].initial;
    for (int p = 0; p < Count; p++)
        for (int i = 0; i < bank[p].n; i++)
            slots[p][i] = bank[p].c[i].initial;
}
State Bank::save() const {
    State s;
    s.program = selected();
    s.bypass = bypass;
    s.quality = mode();
    for (int i = 0; i < Strip; i++)
        s.strip[i] = strip[i];
    for (int p = 0; p < Count; p++)
        for (int i = 0; i < bank[p].n; i++)
            s.values[p][i] = slots[p][i];
    return s;
}
bool State::valid() const {
    const auto &s=*this;
    const int q = s.quality;
    if (unsigned(q) >= converter::Modes || unsigned(s.program) >= Count ||
        unsigned(s.bypass) > 1)
        return false;
    for (int i = 0; i < Strip; i++)
        if (s.strip[i] < spec[i + 1].lo || s.strip[i] > spec[i + 1].hi)
            return false;
    for (int p = 0; p < Count; p++)
        for (int i = 0; i < bank[p].n; i++)
            if (!legal(p, i, s.values[p][i]))
                return false;
    return true;
}
bool Bank::load(const State &s){
    if(!s.valid())return false;
    const int q=s.quality;
    for (int i = 0; i < Strip; i++)
        strip[i] = s.strip[i];
    for (int p = 0; p < Count; p++)
        for (int i = 0; i < bank[p].n; i++)
            slots[p][i] = s.values[p][i];
    program = s.program;
    bypass = s.bypass;
    quality = q;
    ++request;
    ++version;
    return true;
}
void Bank::resetPreset(int p) {
    if (unsigned(p) >= Count)
        return;
    for (int j = 0; j < bank[p].n; j++)
        slots[p][j] = bank[p].c[j].initial;
    program = p;
    ++request;
    ++version;
}
Snapshot Bank::snapshot(int p) const {
    Snapshot s;
    s.bpm = tempo;
    s.hostHz = hostHz;
    s.program = p;
    s.bypass = bypass;
    s.quality = mode();
    for (int i = 0; i < Strip; i++)
        s.mix[i] = strip[i];
    for (int i = 0; i < bank[p].n; i++)
        s.ctl[i] = slots[p][i];
    return s;
}
int Bank::get(int id) const {
    int p = selected();
    if (id == 0)
        return p;
    if (id == Bypass)
        return bypass;
    if (id > 0 && id < Bypass)
        return strip[id - 1];
    return id >= Start && id < Start + bank[p].n ? slots[p][id - Start].load() : 0;
}
void Bank::set(int id, int v) {
    if (unsigned(id) >= Params)
        return;
    const int p = selected();
    if (id < Start) {
        v = clamp(v, spec[id].lo, spec[id].hi);
        if (id == Program) {
            if (program.exchange(v) == v)
                return;
            ++request;
        } else if (id == Bypass) {
            if (bypass.exchange(v) == v)
                return;
        } else if (strip[id - 1].exchange(v) == v)
            return;
    } else {
        const int i = id - Start;
        if (i >= bank[p].n || !legal(p, i, v) || slots[p][i].exchange(v) == v)
            return;
    }
    ++version;
}
static pair<int, int> rangeFor(int id, int p) {
    if (id < Start)
        return {spec[id].lo, spec[id].hi};
    auto &c = bank[p].c[id - Start];
    return {c.lo, c.hi};
}
double Bank::norm(int id, int p, int v) {
    auto [lo, hi] = rangeFor(id, p);
    return hi > lo ? clamp(double(v - lo) / (hi - lo), 0., 1.) : 0;
}
double Bank::normalized(int id) const {
    return norm(id, selected(), get(id));
}
int Bank::raw(int id, int p, double v) {
    auto [lo, hi] = rangeFor(id, p);
    return lo + int(lround(clamp(isfinite(v) ? v : 0., 0., 1.) * (hi - lo)));
}
string Bank::label(int id, int p, int v) const {
    if (!id)
        return bank[clamp(v, 0, Count - 1)].name;
    if (id == Ring)
        return dynamics::ringLabel(v, true);
    if (id == LF || id == HF)
        return v == spec[id].initial ? "Off" : to_string(v) + " Hz";
    if (id == SyncNote)
        return tempo::Choice::names[v];
    if (id == Reference)
        return v ? "Tap " + to_string(v) : "Auto";
    if (id >= External && id <= Bypass)
        return v ? "On" : "Off";
    if (id >= Start)
        return units::hostLabel(snapshot(p), id - Start, v);
    char a[40];
    snprintf(a, sizeof a, "%.1f%s", id <= Output ? v * .1 : double(v),
             id == Wet                                                        ? "%"
             : id == Input || id == Output || id == Threshold || id == CompTh ? " dB"
                                                                              : " ms");
    return a;
}
using IO = L224XAudioBridge;
static double native(int m) {
    return m == 0 ? 33139. : m == 1 ? 13000000. / 384 : 48000.;
}
unsigned Core::latency(double sr, int quality) {
    unsigned n = 0;
    for (int m = 0; m < 3; m++)
        n = max(n, converter::frames(sr, native(m), quality));
    return n;
}
class Lane {
    unique_ptr<IO> io = make_unique<IO>();
    unique_ptr<rd_engine, decltype(&rd_destroy)> unit{nullptr, rd_destroy};
    unique_ptr<rd70_unit, decltype(&rd70_destroy)> pcm{nullptr, rd70_destroy};
    unique_ptr<Pair, decltype(&free)> pins{nullptr, free};
    array<array<float, 2>, 4096> pad{};
    unsigned offset = 0, idx = 0, prior = 0, blend = 0, span = 1;
    int quality = -1;
    const Preset &pr;
    int prev[Slots]{};
    SendFilter filter;
    tempo::SendDelay send;
    float a = 1, b = 1, ta = 1, tb = 1, da = 0, db = 0;
    unsigned smooth = 0;
    double rate;

  public:
    HeadroomMeter drive;
    const uint64_t serial;
    const int program;
    Lane(const Snapshot &s, double sr, uint64_t serial)
        : pr(bank[s.program]), rate(sr), drive(native(pr.model)), serial(serial), program(s.program) {
        const int m = pr.model;
        if (m == 1)
            pcm.reset(rd70_create_factory(pr.id));
        else
            unit.reset(rd_create(pr.id));
        if (!unit && !pcm)
            throw runtime_error(pr.id);
        if (m == 0) {
            pins.reset(pair_create(pr.hz));
            if (!pins)
                throw bad_alloc();
        }
        using D = IO::Dac;
        io->configure_rate(sr, m == 1 ? 13000000 : pr.hz, m == 1 ? 384 : 1,
                           m == 0   ? D::Digital
                           : m == 1 ? D::PCM70
                           : m == 2 ? D::Relex480
                                    : D::Relex300);
        span = std::max(1u, unsigned(std::lround(rate * .005)));
        initialize(s);
    }
    void reset(const Snapshot &s) {
        if (pcm)
            resetProgram(pcm.get());
        else
            resetProgram(unit.get());
        if (pins)
            pair_reset(pins.get());
        io->reset();
        pad.fill({});
        idx = offset = prior = blend = smooth = 0;
        quality = -1;
        send.reset();
        filter = {};
        std::destroy_at(&drive);
        std::construct_at(&drive, native(pr.model));
        initialize(s);
    }
    void initialize(const Snapshot &s) {
        for (int i = 0; i < pr.n; i++)
            prev[i] = pr.c[i].initial;
        update(s, true);
    }
    void update(Snapshot s, bool init = false) {
        if (quality != s.quality) {
            quality = s.quality;
            io->selectQuality(quality, !init);
            prior = offset;
            offset = Core::latency(rate, quality) - converter::frames(rate, native(pr.model), quality);
            blend = init || prior == offset ? 0 : span;
        }
        send.begin(resolve(s).send, rate);
        if (pr.model == 0) {
            if (!equal(prev, prev + 6, s.ctl)) {
                int defaults[6];
                for (int i = 0; i < 6; i++)
                    defaults[i] = pr.c[i].initial;
                lx_absolute224(unit.get(), s.ctl, defaults, prev);
                copy_n(s.ctl, 6, prev);
            }
        } else
            for (int i = 0; i < pr.n; i++)
                if (prev[i] != s.ctl[i]) {
                    auto &c = pr.c[i];
                    int v = s.ctl[i];
                    if (!legal(program, i, v))
                        continue;
                    int status = pcm ? rd70_set(pcm.get(), c.key, v) : rd_set(unit.get(), c.key, v);
                    if (status == RD_OK)
                        prev[i] = v;
                }
        auto x = s.mix;
        filter.begin({x[LF - 1], x[HF - 1]}, rate);
        float in = powf(10.f, x[Input - 1] / 200.f),
              out = powf(10.f, (x[Output - 1] - (pr.model == 0 ? 110 : 0)) / 200.f);
        if (init) {
            a = ta = in;
            b = tb = out;
        } else if (ta != in || tb != out) {
            smooth = unsigned(rate * .005);
            ta = in;
            tb = out;
            da = (ta - a) / smooth;
            db = (tb - b) / smooth;
        }
    }
    void before(float &l, float &r) {
        if (smooth) {
            a += da;
            b += db;
            if (!--smooth) {
                a = ta;
                b = tb;
            }
        }
        l *= a;
        r *= a;
        filter.process(l, r);
        if (send.active())
            send.process(l, r);
        if (pr.model < 2)
            l = r = .5f * (l + r);
    }
    void nativeFrame(float L, float R, float &u, float &v) {
        int32_t out[2];
        if (pins) {
            int32_t mono = clamp(int(lrintf(pair_in(pins.get(), L) * 32768)), -32768, 32767);
            drive.mono(mono, false);
            rd_render(unit.get(), &mono, out, 1);
            drive.wet(out[0], out[1], 32768);
            u = pair_out(pins.get(), 0, out[0] / 32768.f);
            v = pair_out(pins.get(), 1, out[1] / 32768.f);
        } else if (pcm) {
            int32_t mono = clamp(int(lrintf(L * 32768)), -32768, 32767);
            float z[2];
            rd70_render(pcm.get(), &mono, z, 1);
            u = z[0];
            v = z[1];
            drive.mono(mono, true, lx_overload70(pcm.get()));
        } else {
            bool lex = pr.model == 3;
            int32_t in[] = {lex ? m300::analog::adc(L, true) : io->adc480(L, 0),
                            lex ? m300::analog::adc(R, true) : io->adc480(R, 1)};
            drive.stereo(in[0], in[1], lex);
            rd_render(unit.get(), in, out, 1);
            drive.wet(out[0], out[1], lex ? 524288 : 131072, lex ? 16 : 1);
            u = lex ? m300::analog::dac(out[0] / 524288.f) : out[0] / 131072.f;
            v = lex ? m300::analog::dac(out[1] / 524288.f) : out[1] / 131072.f;
        }
    }
    void frame(float l, float r, float &x, float &y) {
        before(l, r);
        io->frame(l, r, x, y, [&](float L, float R, float &u, float &v) { nativeFrame(L, R, u, v); });
        after(x, y);
    }
    bool canBatch() const { return !smooth && io->canBatch(); }
    void batch(float (&buf)[8][2]) {
        for (auto &f : buf)
            before(f[0], f[1]);
        io->batch(buf, [&](float L, float R, float &u, float &v) { nativeFrame(L, R, u, v); });
        for (auto &f : buf)
            after(f[0], f[1]);
    }
    void after(float &x, float &y) {
        // Retain the alignment history even when the current offset is zero.
        pad[idx] = {x, y};
        auto tap = [&](unsigned n) { return pad[(idx + pad.size() - n) % pad.size()]; };
        auto aligned = tap(offset);
        if (blend) {
            const auto was = tap(prior);
            const float f = float(blend--) / span;
            for (int i = 0; i < 2; i++)
                aligned[i] += (was[i] - aligned[i]) * f;
        }
        x = aligned[0];
        y = aligned[1];
        idx = (idx + 1) % pad.size();
        x *= b;
        y *= b;
    }
};
struct Mixing {
    DryWetMixer bus;
    unsigned delay = 0;
};
Core::Core() : mix(make_unique<Mixing>()), state(make_shared<Bank>()) {}
Core::~Core() {
    stop();
}
void Core::stop() {
    quit = true;
    if (loader.joinable())
        loader.join();
    delete pending.exchange(nullptr);
    delete retired.exchange(nullptr);
    delete old;
    old = nullptr;
    delete current;
    current = nullptr;
}
void Core::prepare(double sr, bool offlineRender) {
    stop();
    if (!(sr >= 8000 && sr <= 384000))
        throw runtime_error("rate");
    state->hostHz = sr;
    ++state->version;
    rate = sr;
    mix->delay = latency(sr, state->mode());
    unsigned capacity = 0;
    for (int q = 0; q < converter::Modes; ++q)
        capacity = max(capacity, latency(sr, q));
    ramp = max(int(rate * .012), int(capacity) + 128);
    if (!mix->bus.prepare(capacity))
        throw bad_alloc();
    uint64_t token = state->request;
    current = new Lane(state->snapshot(state->selected()), rate, token);
    applied = 0;
    fade = 0;
    quit = false;
    offline = offlineRender;
    if (offline)
        return;
    // During playback only the loader and lifecycle methods own allocation.
    loader = thread([this, token]() mutable {
        while (!quit) {
            delete retired.exchange(nullptr);
            auto want = state->request.load();
            if (want != token)
                try {
                    auto next = make_unique<Lane>(state->snapshot(state->selected()), rate, want);
                    if (want == state->request && !quit) {
                        delete pending.exchange(next.release());
                        token = want;
                    }
                } catch (...) {
                    this_thread::sleep_for(chrono::milliseconds(50));
                }
            this_thread::sleep_for(chrono::milliseconds(4));
        }
    });
}
void Core::finishFade() {
    if (!old)
        return;
    if (offline)
        delete old;
    else
        retired.store(old);
    old = nullptr;
    fade = 0;
}
void Core::reset() {
    if (!current)
        return;
    finishFade();
    current->reset(state->snapshot(current->program));
    mix->bus.reset();
    applied = 0;
    state->headroom = 0;
    state->reduction = 1;
    state->detector = 0;
}
void Core::updateProgram() {
    Lane *next;
    if (offline) {
        // Offline renders can outrun a background loader. Build exactly at
        // the event boundary, including a second change during a fade.
        const auto token = state->request.load();
        if (token == current->serial)
            return;
        next = new Lane(state->snapshot(state->selected()), rate, token);
        finishFade();
    } else {
        // There is only one retirement slot. Keep it free throughout a fade.
        if (old || retired.load())
            return;
        next = pending.exchange(nullptr);
        if (!next)
            return;
        if (next->serial != state->request) {
            retired.store(next);
            return;
        }
    }
    old = current;
    current = next;
    fade = ramp;
    applied = 0;
}
void Core::process(const float *l, const float *r, const float *kl, const float *kr, float *outL,
                   float *outR, unsigned n, bool stereo) {
    if (!current) {
        fill_n(outL, n, 0);
        if (outR)
            fill_n(outR, n, 0);
        return;
    }
    updateProgram();
    auto v = state->version.load();
    if (applied != v) {
        auto s = state->snapshot(current->program);
        current->update(s);
        mix->delay = latency(rate, s.quality);
        ramp = max(int(rate * .012), int(mix->delay) + 128);
        dynamics::Settings d;
        for (unsigned j = 0; j < dynamics::Count; j++)
            d.value[j] = s.mix[Ring - 1 + j];
        mix->bus.begin(s.bypass ? 0.f : .1f * s.mix[Wet - 1], rate, mix->delay, s.mix[Mute - 1] != 0,
                       d);
        applied = v;
    }

    auto sample = [](float x) { return isfinite(x) ? clamp(x, -32.f, 32.f) : 0.f; };
    const bool vectorize = !old && current->canBatch();
    float buf[8][2];
    for (unsigned j = 0; j < n; j++) {
        const float L = l ? sample(l[j]) : 0, R = r ? sample(r[j]) : stereo ? 0.f : L;
        array<float, 4> z{};
        if (vectorize && j < n - n % 8) {
            if (!(j % 8)) {
                for (unsigned k = 0; k < 8; k++) {
                    buf[k][0] = l ? sample(l[j + k]) : 0;
                    buf[k][1] = r ? sample(r[j + k]) : stereo ? 0.f : buf[k][0];
                }
                current->batch(buf);
            }
            z[0] = buf[j % 8][0];
            z[1] = buf[j % 8][1];
        } else
            current->frame(L, R, z[0], z[1]);
        if (old) {
            float x, y;
            old->frame(L, R, x, y);
            float f = min(1.f, float(fade) / (ramp - mix->delay));
            z[0] += (x - z[0]) * f;
            z[1] += (y - z[1]) * f;
            if (!--fade)
                finishFade();
        }
        mix->bus.process(z, L, R, kl ? kl[j] : 0, kr ? kr[j] : kl ? kl[j] : 0);
        if (!isfinite(z[0]))
            z[0] = 0;
        if (!isfinite(z[1]))
            z[1] = 0;
        outL[j] = outR ? z[0] : monoReturn(z[0], z[1]);
        if (outR)
            outR[j] = z[1];
    }
    state->headroom = current->drive.mask() | (old ? old->drive.mask() : 0);
    auto meters = mix->bus.meters();
    state->reduction = meters.gain;
    state->detector = meters.key;
}
Response analysis(const Snapshot &s, const atomic<bool> &cancelled) {
    // Same DSP and analog path on an independent instance. No GUI, disk or
    // measurement activity in the audio callback.
    Lane lane(s, 48000, 0);
    double e[2400] = {};
    uint32_t seed = 9741;
    const int latency = Core::latency(48000, s.quality);
    for (int j = -24000; j < 288000 + latency; j++) {
        if (!(j & 1023) && cancelled)
            return {};
        seed = seed * 1664525u + 1013904223u;
        bool test = j >= 0 && j < 192;
        float x = test ? (seed >> 31 ? .24f : -.24f) : 0,
              y = test ? ((seed >> 25) & 1 ? .24f : -.24f) : 0;
        float u, v;
        lane.frame(x, y, u, v);
        const int bin = j - latency;
        if (bin < 0)
            continue;
        int slow = bin / 480, fast = bin / 48;
        double a = double(u) * u, b = double(v) * v;
        e[slow] += a;
        e[slow + 600] += b;
        if (fast < 600) {
            e[1200 + fast] += 10 * a;
            e[1800 + fast] += 10 * b;
        }
    }
    double top = *max_element(begin(e), end(e));
    Response result;
    for (int i = 0; i < 2400; i++)
        result.bins[i] =
            top > 0 ? clamp(int(lround(100 * log10(max(1e-10, e[i] / top)))), -960, 0) : -960;
    result.ready = true;
    return result;
}
} // namespace lx
