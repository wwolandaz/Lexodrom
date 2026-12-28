#pragma once
#include "decay300.hpp"
#include "refresh480.hpp"
#include "rt480.hpp"
#include "difclock480.hpp"
#include "motion.hpp"
#include "glide.hpp"
#include "echo_chorus.hpp"
#include "flange300.hpp"
#include "osc300.hpp"
#include "vintage.hpp"
#include "group224.hpp"
#include <vector>
#include <utility>
#include "spin300.hpp"
namespace rg {
// Coefficients of c + a*cos(w*t) + b*sin(w*t), calibrated in graph units.
struct Tone {
    int index, low, high;
    double center, a, b, omega;
};
struct Sweep {
    int limit, period, count, edges[6][2];
};
struct Start {
    int index, kind, value;
};
struct ChorusHead {
    int a, b, gain, startA, startB, phase, step, onset;
    int launchSpeed = 0; // retained until the next 64-scan rate update
    static int edgeSpeed(int stride, int oddAddress);
    void write(int *p, int g) const;
};
struct ChorusState {
    int phase, direction, remaining, untilDirection, epoch;
    int speed = 0, lastHeading = 1, recovery = 0;
    uint32_t variation = 0;
    int sweepPosition = 0; // steering page in units of 1/32 sample
    // Launch state for the short, position-dependent steering interval.
    struct Guide {
        int a, b, phase, speed, direction;
    };
    Guide origin{}, guide{};
    bool pendingAddress = false; // dormant even tap has not been written yet
    int heading(int voice, uint32_t &seed);
    void advance(const ChorusHead &h, int *p, double depth, int period, int divider, int voice,
                 bool triangle, uint32_t &seed);
};
struct ConcertStart {
    int slowClocks, fastClocks; // Measured lead to the first audio frame
};
struct ConcertSpec {
    int chorus;
    ConcertStart channel[2];
};
struct ConcertHead {
    int64_t time = 0, moveAt = -1;
    int weight = 0, slope = 1, direction = 0, poll = 0, turn = 0, which = 0, moved = 0;
    int delay[2]{};
    unsigned decisions = 0;
    uint32_t directions = 0xaf37e86du;
    void start(const ConcertSpec &, int lane, int code, int64_t frame, int *p);
    void step(int code);
    void sample(int lane, int code, int64_t frame, int *p);
};
// Phase at first factory selection. Each signed position is in
// 1/32-sample units within the voice's page. Sign gives travel direction.
struct FactoryChorus {
    int epoch, untilDirection, firstScan, position[6];
    int nextReader = 0, lastGrant = 0;
};
struct RecallChorus {
    int epoch, untilDirection, settlingFrames, position[6];
    bool triangle = false;
};
struct Model {
    const char *id;
    const Tone *tones;
    int toneCount;
    const Sweep *sweeps;
    int sweepCount;
    const Start *starts;
    int startCount;
    const GroupSpec *group;
    int pairCount;
    int detectorCount, detector[12];
    const ChorusHead *chorus = nullptr;
    int chorusCount = 0;
    const ConcertSpec *concert = nullptr;
    const GlideStart *glide = nullptr;
    const Osc300Spec *osc300 = nullptr;
    const Spin480Spec *spin = nullptr;
    const Spin300Spec *spin300 = nullptr;
    // One shared scan clock, in thousandths of a frame. Direction
    // epochs are counted relative to the common positive sweep.
    int scanPeriod = 0, scanDivider = 1, nextDirection = 0, firstEpoch = 0;
    const FactoryChorus *factoryChorus = nullptr;
    const EchoSpec *echo = nullptr;
    const RecallChorus *recall = nullptr;
    int dormant = 0;
    int capacity() const { return chorusCount + dormant; }
};

struct Oscillator {
    double x, y, cosine, sine;
    void tune(double angle);
    double advance();
};
struct ClockPhase {
    int origin, deadline, fraction, idlePhase, maintenance, firstPoll, idle, remaining, divider;
    int skew;
    bool earlyDisplay;
    // The second detector has an independent poll and divider phase.
    int secondPoll = 0, secondIdle = 0, secondRemaining = 0, secondDivider = 0;
};
struct Decay {
    int returnPhase = 0;
    bool midScanPending = false;
    bool earlyDisplay = false, secondary = false;
    int64_t secondDelivery = -1;
    void startSecond(const ClockPhase &c);
    void follow(const Decay &master, int *p, bool delivered);
    int64_t publishSecond(int transfer) const;
    int size = -1, skew = 11, recovery = 0, origin = 41, fraction = 19, maintenance = 0;
    void reset(const ClockPhase &c);
    int64_t slaveTime(int64_t cycles) const;
    // Peak acquisition and gain control run at 8 MHz and 3.84 MHz respectively.
    int64_t frame = 0, timer = 0, deadline = 2026, nextRead = 0, t = 145;
    int phase = 0, job = 0, stage = 0, high[2]{}, peaks[2]{}, ports[2]{}, block[2]{}, group = 0,
        load = 0;
    int previous = 0, maximum = 0, peak = 21 * 256,
        history[11]{21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21};
    int cursor = 0, mode = 0, divider = 2, gain = 128, counter = 1, period = 1, step = 16;
    int idle = 18, remaining = 10, partial = -1, rt = -1, depth = -1, ceiling = 128, drop = 0;
    bool slow = false, active = false;
    int64_t due[6]{-1, -1, -1, -1, -1, -1};
    int pending[6]{};
    // Refresh period and the next transition to the updated panel scan.
    int refresh = 0, scanReturn = -1, panelPhase = 0;
    int scanSkew = 0, nextSkew = 0, nextRefresh = 0;
    RtEdit480 edit;
    int waitingPairs = 0;
    DiffClock480 dif;
    void diffusion(const Diffuser480 &ramp);
    void begin();
    int level(int v);
    void set(int state, int interval, int delta);
    void detect();
    void advance(int64_t end);
    void service();
    static int interval(int size, int amount);
    static int duration(int size, int mid, int dco);
    void configure(int mid, int dco, int room);
    int64_t sample(const Model &model, int *p, int left, int right);
};
class Modulators {
    struct SweepState {
        int remaining = 0, stage = 0, sign = 1, period = 0;
    };
    std::vector<Oscillator> tones;
    SweepState sweep[2]{};
    int64_t paused[2]{};
    double speed = 1, amount = 1;
    struct DelayHead {
        int index = 0, adjacent = 0, fraction = 0, other = 0, neighbor = 0, weight = 0, osc = 0;
        double base = 0, shift = 0;
        bool active = false;
        void write(int *p, double value) const;
    } heads[2];
    double delay[2]{};
    int64_t tick = 0;
    void studio(int *p);

  public:
    const Model &spec;
    ChorusState chorus[6]{};
    bool factoryPhase = false, depthCommand = false;
    // A live bank request latches on the shared 64-tick subdivision.
    int bankWait = 0, bankCount = 0;
    bool bankTriangle = false, bankEdited = false;
    void latchBank(int count, bool nextTriangle, bool edited);
    int panWork = 0, panWait = 0;
    void selectFactory(int *p);
    void panGesture();
    // First-selection command. Finish the current scan before changing
    // the divider, and retain the old speed until a 64-scan boundary.
    struct DepthLaunch {
        int pending = 0, held = 0;
    } launch[6];
    void depthGesture();
    bool finishScan(int *p, int voice);
    uint32_t chorusSeed = 0x291fe235u;
    Spin480 spin;
    Spin300 spin300;
    Motion pcm;
    Vintage vintage;
    Group224 group;
    Decay decay, secondDecay;
    ConcertHead concert[2];
    EchoChorus echo;
    Osc300 osc300;
    Flange300 flangeDelay[2];
    void reverbTime(int key, int from, int to, Decay300 decay);
    void sweepRate(int slot, int lane, int code);
    void plateRandomness(int code);
    bool sweeping() const { return sweep[0].period || sweep[1].period; }
    void diffuse(int key, int previous, int value);
    int64_t frameIndex() const { return tick; }
    void size300(int value, int decay) { spin300.editSize(spec.spin300->hall, value, decay, tick); }
    void level300(int value, const int *p) { spin300.volume(spec.spin300->hall, value, tick, p); }
    void editSpin300(bool rate, int value) { spin300.request(*spec.spin300, rate, value, tick); }
    void setDelay(int lane, int x) { flangeDelay[lane].set(x, tick); }
    GlideHead glide[2]{};
    GlideStart travel[2]{};
    Spin480Spec rotation{};
    int chorusVoices = 6;
    bool editedBank = false;
    bool triangle = false;
    bool ambience = false;
    Profile editedProfile{};
    struct Stopped {
        bool enabled = false;
        const class Panel *panel = nullptr;
    } stop;
    int chorusCode = 0;
    Modulators(const Model &m, int *p, std::vector<Oscillator> storage = {});
    std::vector<Oscillator> releaseStorage() { return std::move(tones); }
    void tune(double rate, double depth);
    void flange(int lane, int initial, int value, bool stereo);
    void sample(Dsp &d, int left, int right);
};
} // namespace rg
