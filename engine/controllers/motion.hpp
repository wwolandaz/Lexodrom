#pragma once
#include "presets.hpp"
#include "headroom.hpp"
#include "clock70.hpp"
namespace rg {
struct Head {
    int base, phase, speed;
    bool rising;
};
struct Wave {
    Head heads[2];
    int direction, depth, every, remaining, speedClock, turnClock;
    int firstHead, pendingHead, version, cursor;
    uint32_t seed = 0;
    int nextDirection();
    // A boundary can move a silent tap before changing its weight.
    struct Change {
        int lane, value;
    };
    int advance(Change out[6]);
};
struct Envelope {
    int divider, rate, decay, peak, count, period;
    int level = 0, last = 0, maximum = 0, oldest = 0;
    bool falling = false;
    int history[11] = {23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23};
    static int logLevel(int adc, bool fast);
    void service(int adc, bool fast);
};
// Three-bit multipliers share a nonzero remainder flag. The fifth
// edge carries the sign, including zero when the branch is silent.
struct ShortGain {
    int bit0, bit1, bit2, remainder4, sign;
    void write(int *p, int value, int polarity = 1) const {
        p[bit0] = value & 1;
        p[bit1] = (value >> 1) & 1;
        p[bit2] = value >> 2;
        p[remainder4] = (value & 3) != 0;
        p[sign] = value ? polarity : 0;
    }
};
struct Binding {
    int bit0, bit1, bit2, bit3, bit4;
    int remainder4, remainder8, remainder16;
    int signA, signB;
    void write(int *p, int value, int polarity, int offset = -1) const;
};
// Initial scan phase in frames, attenuation countdown and two mean
// scan intervals in thousandths of a frame. Minimum hold and running
// hold take different recall paths before audio starts.
struct GateTiming {
    int first, count, quiet, active, phase = 0;
};
struct Service {
    int onset, period, latch[12];
    GateTiming gate[10]{};
};
struct GateSpec {
    int high, low, initial, period, stride, count, route[6][10];
};
struct Gate {
    int position = 639, current = 0, low = 0;
    LevelMeter meter;
    int hold = 0, last = 0, scan = 0, wait = 0, publish = 0;
    int divider = 8, retriggerPeak = 0;
    int lane = 0, spacing = 0;
    int untilPoll = 0, remaining = 0;
    int recallBand = 0;
    bool clocked = false;
    bool open = true, falling = false, initialized = false;
    void start(const GateSpec &s);
    void detect(int adc, int period);
};
struct RoomDecay {
    int scale, shortPeriod, outer, inner;
    static int difference(bool plate, int low, int mid);
    int duration(int mid) const;
};
struct Profile {
    const char *id;
    Wave wave;
    Envelope envelope;
    int gains[12];
    int gainCount, firstSample, cycleLength;
    const Binding *bindings;
    const Service *service;
    const GateSpec *gate = nullptr;
    RoomDecay room{};
    PollPhase clock{};
    int durationCost = 0;
};
const Profile *profile(const char *id);
struct Motion {
    const Profile *spec = nullptr;
    Wave wave{};
    Gate gate{};
    Envelope envelope{};
    bool optimize = true;
    Headroom detector{};
    int conversion = 0, adcValue = 0;
    RoomClock clock;
    int pendingRate = 0;
    void elapse(int frames) {
        if (pendingRate > 0 && (pendingRate -= frames) <= 0 && !envelope.falling)
            envelope.period = envelope.rate;
    }
    int gainWriteFrames() const { return spec->service->latch[spec->gainCount - 1] + 7; }
    int countdown = 0, gainStep = 0, gainIndex = 0, gainWait = 0, target = 0;
    int fast = 0, slow = 0;
    int gains[12]{};
    void roomRT(int *p, int low, int mid, int previous, int definition = -1);
    Wave::Change queue[6]{};
    int first = 0, end = 0, wait = 0;
    explicit Motion(const char *id);
    Motion(const char *id, const Profile *source);
    void sample(Dsp &d, int x);
    void apply(Dsp &d, int lane, int value, int offset = -1) const;
};
} // namespace rg
