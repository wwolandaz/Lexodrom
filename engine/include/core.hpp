#pragma once
#include <array>
#include <atomic>
#include <memory>
#include <string>
#include <thread>
#include <functional>
#include <cstdint>
#include <cstddef>
#include "converter.hpp"
namespace lx {
constexpr int Count = 299, Slots = 49, Strip = 18, Start = 20, Params = Start + Slots, Default = 73;
// Stable automation and LX01 strip IDs. Never renumber.
enum Id {
    Program = 0,
    Input = 1,
    Wet = 2,
    LF = 3,
    HF = 4,
    Output = 5,
    Ring = 6,
    Threshold = 7,
    Attack = 8,
    Release = 9,
    CompTh = 10,
    CompAtk = 11,
    CompRel = 12,
    External = 13,
    MidOnly = 14,
    AutoGain = 15,
    SyncNote = 16,
    Reference = 17,
    Mute = 18,
    Bypass = 19
};
enum class ControlRole { Plain, Mix, PcmDelay, TwelfthMs, TwoMs };
enum class SyncRoute { Send, Bpm, Pcm, Split, Four, Band, Echo };
struct Control {
    int key, lo, hi, initial;
    const char *name;
    ControlRole role = ControlRole::Plain;
};
struct Tap {
    int level, delay;
    bool right;
};
struct Preset {
    const char *id, *name;
    int model, hz, n;
    Control c[Slots];
    const char *title, *number;
    int count;
    Tap taps[6];
    SyncRoute primary = SyncRoute::Send, secondary = SyncRoute::Send;
};
extern const Preset bank[Count];
struct Spec {
    const char *name;
    int lo, hi, initial;
};
extern const Spec spec[Start];
// Editor-only setting. Keep the 69 existing automation IDs unchanged.
constexpr int QualityEdit = Params;
struct State {
    bool valid() const;
    bool operator==(const State &) const = default;
    int program = Default, bypass = 0;
    int strip[Strip]{}, values[Count][Slots]{};
    int quality = converter::Live;
};
struct Timing {
    const char *kind = "OFF";
    double ms = 0, send = 0;
    int tap = 0;
    bool limit = false;
    // Slots whose manual positions are replaced by tempo sync, even if the codes coincide.
    uint64_t predelayMask = 0;
    bool syncedPredelay(int slot) const {
        static_assert(Slots <= 64);
        return unsigned(slot) < Slots && (predelayMask & (uint64_t{1} << slot));
    }
};
struct Snapshot {
    double bpm = 0, hostHz = 48000;
    int program = 0, ctl[Slots]{}, mix[Strip]{}, bypass = 0, quality = converter::Live;
};
Timing resolve(Snapshot &);
class Bank {
    std::atomic<int> slots[Count][Slots]{}, strip[Strip]{};
    std::atomic<int> program{Default}, bypass{0}, quality{converter::Live};

  public:
    std::atomic<uint64_t> version{1}, request{1};
    std::atomic<unsigned> headroom{};
    std::atomic<float> reduction{1}, detector{};
    std::atomic<double> tempo{0}, hostHz{48000};
    void clock(double bpm) {
        if (bpm >= 1 && bpm <= 10000) {
            bpm = double(int(bpm * 100 + .5)) / 100;
            if (tempo.exchange(bpm) != bpm)
                ++version;
        }
    }
    Bank();
    State save() const;
    bool load(const State &);
    int selected() const { return program.load(); }
    int get(int id) const;
    void set(int id, int v);
    int mode() const { return quality.load(); }
    bool setQuality(int q) {
        if (unsigned(q) >= converter::Modes || quality.exchange(q) == q)
            return false;
        ++version;
        return true;
    }
    void resetPreset(int p);
    Snapshot snapshot(int p) const;
    double normalized(int id) const;
    static double norm(int id, int p, int v);
    static int raw(int id, int p, double v);
    std::string label(int id, int p, int v) const;
};
class Lane;
struct Mixing;
class Core {
    std::unique_ptr<Mixing> mix;
    Lane *current = nullptr, *old = nullptr;
    std::atomic<Lane *> pending{}, retired{};
    std::atomic<bool> quit{false};
    std::thread loader;
    bool offline = false;
    double rate = 48000;
    int fade = 0, ramp = 0;
    uint64_t applied = 0;
    void finishFade();
    void updateProgram();

  public:
    std::shared_ptr<Bank> state;
    Core();
    ~Core();
    void prepare(double sr, bool offlineRender = false);
    void stop();
    void reset();
    static unsigned latency(double sr, int quality = converter::Live);
    void process(const float *l, const float *r, const float *kl, const float *kr, float *outL,
                 float *outR, unsigned n, bool stereo = false);
};
struct Response {
    std::array<int, 2400> bins{};
    bool ready = false;
};
Response analysis(const Snapshot &s, const std::atomic<bool> &cancelled);
using Edit = std::function<void(int, int)>;
} // namespace lx
