#include "scan_cost70.hpp"
#include "modulation.hpp"
#include "plate300.hpp"
#include "diffusion300.hpp"
#include "panel.hpp"
#include <cmath>
#include <algorithm>
#include <cassert>
namespace rg {
void Oscillator::tune(double angle) {
    cosine = std::cos(angle);
    sine = std::sin(angle);
}
double Oscillator::advance() {
    double old = x;
    x = old * cosine - y * sine;
    y = old * sine + y * cosine;
    return old;
}
Modulators::Modulators(const Model &m, int *p, std::vector<Oscillator> storage)
    : tones(std::move(storage)), spec(m), pcm(m.id), vintage(m.id, p) {
    tones.clear();
    if (m.spin300)
        spin300.start(*m.spin300);
    if (m.spin) {
        rotation = *m.spin;
        spin.start(rotation, m.id);
        // Random Hall starts at the same source origin as Ambience.
        // A factory graph alone contains neither the draw index nor pending writes.
        if (rotation.clock)
            spin.recall(rotation, p);
    }
    if (m.osc300)
        osc300.init(*m.osc300);
    if (m.glide)
        for (int i = 0; i < 2; ++i)
            glide[i].start(travel[i] = m.glide[i], i, p);
    if (m.echo)
        echo.start(*m.echo, m.echo->code, 0, p);
    if (m.concert) {
        chorusCode = m.concert->chorus;
        for (int i = 0; i < 2; ++i)
            concert[i].start(*m.concert, i, chorusCode, 0, p);
    }
    assert(m.capacity() <= 6);
    for (int i = 0; i < m.capacity(); ++i) {
        auto &h = m.chorus[i];
        chorus[i] = {h.phase, h.step > 0 ? 1 : -1, 1000 * h.onset, m.nextDirection, m.firstEpoch};
        chorus[i].pendingAddress = i >= m.chorusCount;
    }
    assert(m.sweepCount <= 2 && m.pairCount <= 9);
    for (int i = 0; i < m.toneCount; ++i)
        tones.push_back({m.tones[i].a, -m.tones[i].b, 1, 0});
    tune(1, 1);
    for (int i = 0; i < m.sweepCount; ++i)
        sweep[i].remaining = sweep[i].period = m.sweeps[i].period;
    if (m.group)
        group.start(*m.group, m.pairCount, p);
}
void Modulators::tune(double rate, double depth) {
    speed = std::clamp(rate, 0., 8.);
    amount = std::clamp(depth, 0., 4.);
    for (int i = 0; i < spec.toneCount; ++i)
        tones[i].tune(8 * speed * spec.tones[i].omega);
}
void Modulators::sweepRate(int slot, int lane, int code) {
    // Preserve the current stage and heading during a live edit.
    auto &s = sweep[slot];
    const int delay = (!s.period && code) ? plate300::launchDelay(tick, lane) : 0;
    s.period = plate300::period(code);
    s.remaining = s.period + delay;
}
void Modulators::plateRandomness(int code) {
    for (int i = 0; i < spec.sweepCount; ++i)
        sweepRate(i, i, code);
}
// The half gain is truncated toward zero. At a rail the next stage waits
// one additional period and six frames. No accumulated time stamps.
void Modulators::reverbTime(int key, int from, int to, Decay300 profile) {
    for (int i = 0; i < spec.sweepCount; ++i) {
        const auto &q = spec.sweeps[i];
        if (!sweep[i].period)
            continue;
        const int lane = profile.plate ? i : int(key >= 24);
        if (!profile.plate && spec.sweepCount == 2 && i != lane)
            continue;
        int release = -1;
        const int hold = profile.displacement(
            std::max<int64_t>(0, tick - paused[i]), q.limit, sweep[i].period, q.count, lane, from, to,
            spec.osc300 ? osc300.nextWrite(*spec.osc300, tick) : -1, &release);
        if (release >= 0 && spec.osc300->cascade)
            osc300.defer(tick, release);
        sweep[i].remaining += hold;
        paused[i] += hold;
    }
}
void Modulators::diffuse(int key, int previous, int value) {
    for (int i = 0; i < spec.sweepCount; ++i) {
        const auto &q = spec.sweeps[i];
        if (!sweep[i].period)
            continue;
        int lane = key == 7 ? i : int(key >= 24);
        if (key != 7 && spec.sweepCount == 2 && lane != i)
            continue;
        int release = -1;
        int hold = Diffusion300::displacement(
            std::max<int64_t>(0, tick - paused[i]), q.limit, sweep[i].period, q.count, lane, previous,
            value, spec.osc300 ? osc300.nextWrite(*spec.osc300, tick) : -1, &release);
        if (release >= 0 && spec.osc300->cascade)
            osc300.defer(tick, release);
        sweep[i].remaining += hold;
        paused[i] += hold;
    }
}
void Modulators::studio(int *p) {
    for (int i = 0; i < spec.sweepCount; ++i) {
        const auto &q = spec.sweeps[i];
        if (!sweep[i].period)
            continue;
        auto &s = sweep[i];
        // A synchronous mixer change can advance multiple swept gains.
        --s.remaining;
        while (s.remaining <= 0) {
            auto edge = q.edges[s.stage];
            int v = p[edge[1]] += s.sign;
            p[edge[0]] = -v / 2;
            const int period = std::max(1, int(std::round(s.period / std::max(.01, speed))));
            s.remaining += period;
            if (std::abs(v) >= q.limit) {
                s.remaining += period + 6;
                if (++s.stage == q.count) {
                    s.stage = 0;
                    s.sign = -s.sign;
                }
            }
        }
    }
    for (auto &head : flangeDelay)
        head.sample(tick, p);
    if (tick > 269)
        return;
    for (int j = 0; j < spec.startCount; ++j) {
        const auto &e = spec.starts[j];
        if (!e.kind) {
            if (tick == 4)
                p[e.index] = e.value;
            continue;
        }
        if (tick < 3)
            continue;
        int phase = std::max(1, int(tick) - 6);
        if (e.kind == 1)
            p[e.index] = -((phase + e.value) & 255);
        else if (phase == (e.kind == 2 ? 128 : 256))
            p[e.index] = e.value;
    }
}
// The second interpolator follows the same fractional delay, 965.5
// samples later. Reconstruct both complementary tap pairs from one phase.
void Modulators::DelayHead::write(int *p, double value) const {
    int q = int(std::round(256 * std::clamp(value, 5003., 5962.)));
    auto place = [&](int i, int j, int w, int fixed) {
        int tap = (fixed + 255) / 256;
        p[i] = tap;
        p[j] = tap - 1;
        p[w] = fixed - 256 * tap;
    };
    place(index, adjacent, fraction, q);
    place(other, neighbor, weight, q + 965 * 256 + 128);
}
void Modulators::flange(int lane, int initial, int value, bool stereo) {
    auto &h = heads[lane];
    if (!h.active) {
        int first = stereo ? 2 + lane : 3;
        for (int i = 0; i < spec.toneCount; ++i)
            if (spec.tones[i].index == first) {
                if (stereo)
                    h = {first, 12 + lane, 24 + 2 * lane, 28 + lane, 38 + lane, 50 + 2 * lane, i};
                else
                    h = {3, 11, 24, 30, 39, 58, i};
                h.base = spec.tones[i].center;
                h.active = true;
            }
    }
    h.shift = value - initial;
}
void Modulators::latchBank(int count, bool nextTriangle, bool edited) {
    bankWait = 0;
    if (tick && count > chorusVoices) {
        const auto &clock = chorus[0];
        for (int i = std::max(1, chorusVoices); i < count && i < spec.capacity(); ++i) {
            auto &v = chorus[i];
            v.epoch = clock.epoch;
            v.untilDirection = clock.untilDirection;
            v.remaining = clock.remaining + 6800 * i;
        }
    }
    editedBank = edited;
    chorusVoices = count;
    triangle = nextTriangle;
}
void Modulators::depthGesture() {
    if (!factoryPhase || !spec.factoryChorus || editedBank)
        return;
    if (tick) {
        // On the first running edit finish the old grants while the MIDI
        // command is in flight. The new divider precedes the new stride.
        if (depthCommand || !chorusCode || chorusVoices != spec.chorusCount)
            return;
        depthCommand = true;
        for (int i = 0; i < chorusVoices; ++i) {
            auto &v = chorus[i];
            const int n = std::max(1, 1 + (460000 - v.remaining) / spec.scanPeriod);
            launch[i] = {n, (v.untilDirection - n * spec.scanDivider + 256) % 64};
        }
        return;
    }
    const auto &start = *spec.factoryChorus;
    if (!start.lastGrant)
        return;
    depthCommand = true;
    const int period = spec.scanPeriod;
    const int scans = 1 + ((start.lastGrant - start.firstScan) * 1000 + period / 2) / period;
    // A launch countdown is rounded up to a whole service interval.
    // Its idle scans have already elapsed when the active pass starts.
    const int initialTicks = start.untilDirection - (spec.scanDivider - 1);
    const int ticksLeft = initialTicks - scans * spec.scanDivider;
    for (int i = 0; i < spec.chorusCount; ++i) {
        // If selection finished mid-scan, the higher-numbered voices
        // still owe one write from the previous pass.
        const bool partial = start.nextReader != 0 && i >= start.nextReader;
        auto &v = chorus[i];
        v.untilDirection = initialTicks + partial * spec.scanDivider;
        v.remaining = std::max(0, 1000 * start.firstScan + 6800 * i - partial * period);
        launch[i] = {scans + partial, (ticksLeft + 64) % 64};
    }
}
bool Modulators::finishScan(int *p, int i) {
    auto &l = launch[i];
    if (!l.pending && !l.held)
        return false;
    if (!l.pending && chorusCode && !motion70::Band(chorusCode).code) {
        l.held = 0;
        return false;
    }
    auto &v = chorus[i];
    if (v.remaining >= 1000) {
        v.remaining -= 1000;
        return true;
    }
    const auto &h = spec.chorus[i];
    const int divider = chorusCode ? motion70::Band(chorusCode).every() : spec.scanDivider;
    const int idle = triangle ? 18190 : 18210 + 100 * chorusVoices;
    const int active = spec.scanPeriod - (spec.scanDivider - 1) * idle;
    if (l.pending) {
        const bool last = !--l.pending;
        v.advance(h, p, 1, spec.scanPeriod, spec.scanDivider, i, triangle, chorusSeed);
        if (last) {
            // Zero holds the actual reader, including its fractional weight.
            if (!divider) {
                l.held = 0;
                v.remaining = 0;
            }
            // Command handling takes about 220 native frames. The new
            // divider starts counting after the first post-command grant.
            else
                v.remaining += 220000 - idle * (spec.scanDivider - 1);
        }
    } else {
        v.advance(h, p, 1, active + (divider - 1) * idle, divider, i, triangle, chorusSeed);
        l.held = std::max(0, l.held - divider);
    }
    return true;
}
static void positionAtReload(const RecallChorus &start, int *p, ChorusState &state, const ChorusHead &h,
                             int voice) {
    const int x = std::abs(start.position[voice]);
    const int even = 2 * ((x + 31) / 64);
    const int fraction = x - 32 * even;
    p[h.a] = (h.startA & ~255) + even;
    p[h.b] = p[h.a] + (fraction < 0 ? -1 : 1);
    state.phase = std::abs(fraction);
    h.write(p, state.phase);
    state.epoch = start.epoch;
    state.direction = state.lastHeading = start.position[voice] > 0 ? 1 : -1;
}
// When restoring the same program with an edited depth, movement resumes
// at the last position before the controller reload. Only the motion
// state advances during settling. A live gesture never enters this path.
static void recallDepth(const RecallChorus &start, int *p, ChorusState &state, const ChorusHead &h,
                        int voice, double depth, int period, int divider, bool triangle, uint32_t &seed,
                        int initialStep, int initialDivider, int voices) {
    positionAtReload(start, p, state, h, voice);
    const int skip = initialDivider - 1;
    state.untilDirection = start.untilDirection - skip;
    state.remaining = 6800 * voice + skip * period / divider;
    if (!depth)
        return;
    // A new stride latches at the next 64-scan subdivision. The first
    // partial interval still runs at the previously selected stride.
    int held = start.untilDirection % 64 - skip;
    // Include the extra controller work while reloading the voices.
    state.remaining -= 1000 * (start.settlingFrames - 90 * voices);
    while (state.remaining < 0) {
        auto head = h;
        if (held > 0)
            head.step = initialStep;
        if (!state.speed || (held <= 0 && held > -divider)) {
            state.speed = ChorusHead::edgeSpeed(std::abs(head.step), p[h.b]);
        }
        state.remaining += 1000;
        state.advance(head, p, depth, period, divider, voice, triangle, seed);
        held -= divider;
    }
}
// Model the active S scan as fixed work plus address writes.
// Times are in thousandths of a sample. Writes delay the whole bank.
static void runScan(Modulators &m, int *p, ChorusHead head, int i, bool settling) {
    auto &v = m.chorus[i];
    if (settling)
        v.remaining += 1000;
    if (v.remaining >= 1000) {
        v.remaining -= 1000;
        return;
    }
    const int a = p[head.a], b = p[head.b];
    const int stride = motion70::DelayBand(m.chorusCode).step();
    head.step = head.step < 0 ? -stride : stride;
    v.advance(head, p, 1, 11253 + 7247 * m.chorusVoices, 1, i, false, m.chorusSeed);
    if (p[head.a] != a || p[head.b] != b)
        for (int j = 0; j < m.chorusVoices; ++j)
            m.chorus[j].remaining += 6360;
}
static bool eventClock(const Modulators &m) {
    return !m.triangle && m.chorusCode && m.spec.recall &&
           motion70::DelayBand(m.chorusCode).step() >= 3;
}
// The voice mask, like the stride, is latched on a 64-scan boundary.
// Dropped voices remain audible at the final interpolation position.
// Newly selected readers start there with their own internal phase.
static void recallBank(Modulators &m, int *p) {
    const auto &model = m.spec;
    const auto &start = *model.recall;
    const int skip = model.scanDivider - 1;
    const int held = start.untilDirection % 64;
    // The divider changes on the first service. The mask and stride
    // change later, at the next subdivision of the direction clock.
    const motion70::DelayBand band(m.chorusCode);
    const int divider = m.chorusCode ? band.interval() : model.scanDivider;
    const int rounds = m.chorusCode && !band.code ? 0 : (held - skip + divider - 1) / divider;
    const int idle = start.triangle ? 18190 : 18210 + 100 * model.chorusCount;
    const int oldPeriod = model.scanPeriod + (divider - model.scanDivider) * idle;
    for (int i = 0; i < std::max(m.chorusVoices, model.chorusCount); ++i) {
        auto &v = m.chorus[i];
        auto head = model.chorus[i];
        if (i < model.chorusCount) {
            positionAtReload(start, p, v, head, i);
            v.untilDirection = start.untilDirection - skip;
            // On the original S bank the cached rate may differ from
            // the maximum stride. Use the speed at the current edge.
            if (!start.triangle)
                v.speed = ChorusHead::edgeSpeed(std::abs(head.step), p[head.b]);
            for (int j = 0; j < rounds; ++j) {
                v.remaining = 0;
                v.advance(head, p, 1, 1000, divider, i, start.triangle, m.chorusSeed);
            }
            v.remaining = 0;
        } else {
            v.epoch = start.epoch;
            v.untilDirection = start.untilDirection - skip - rounds * divider;
            p[head.a] = head.startA;
            p[head.b] = head.startB;
        }
        if (i >= m.chorusVoices)
            continue;
        int period = model.scanPeriod, activeDivider = model.scanDivider;
        double depth = motion70::delay(head, period, activeDivider, m.chorusVoices, m.chorusCode, 1,
                                       model.chorusCount, m.triangle, true);
        v.speed = 0;
        v.remaining = 6800 * i + rounds * oldPeriod + skip * idle -
                      1000 * (start.settlingFrames - 90 * model.chorusCount);
        // At stride two, the larger bank starts later even after
        // accounting for its period. Charge this once at recall only.
        const bool bankLaunch = activeDivider == 1 && std::abs(head.step) == 2 && m.chorusVoices >= 3;
        if (bankLaunch)
            v.remaining += 50000 * m.chorusVoices;
        if (eventClock(m))
            continue;
        if (!depth) {
            v.remaining = 0;
            continue;
        }
        while (v.remaining < 0) {
            v.remaining += 1000;
            v.advance(head, p, depth, period, activeDivider, i, m.triangle, m.chorusSeed);
        }
    }
    if (eventClock(m)) {
        // Replay only due updates before frame zero, in controller order.
        while (m.chorusVoices) {
            int next = 0;
            for (int i = 1; i < m.chorusVoices; ++i)
                if (m.chorus[i].remaining < m.chorus[next].remaining)
                    next = i;
            if (m.chorus[next].remaining >= 0)
                break;
            runScan(m, p, model.chorus[next], next, true);
        }
    }
}
void Modulators::sample(Dsp &d, int left, int right) {
    if (spec.spin300)
        spin300.sample(*spec.spin300, tick, d.p);
    if (spec.spin || ambience)
        spin.sample(rotation, tick, d.p);
    if (pcm.spec)
        pcm.sample(d, left);
    if (stop.enabled)
        stop.panel->stopped(*this, d.p);
    if (vintage.spec)
        vintage.sample(tick, d.p);
    if (panWork) {
        if (panWait)
            --panWait;
        else {
            // The measured bank lag is about 1320 native samples.
            constexpr int cost = 220;
            for (int i = 0; i < spec.chorusCount; ++i)
                chorus[i].remaining += 1000 * cost;
            --panWork;
            panWait = cost - 1 + spec.scanPeriod / 1000;
        }
    }
    if (bankWait && --bankWait == 0) {
        const auto &lead = chorus[0];
        const int divider = chorusCode ? motion70::Band(chorusCode).every() : spec.scanDivider;
        if (!divider || (lead.remaining < 1000 && ((64 - lead.untilDirection) & 63) < divider))
            latchBank(bankCount, bankTriangle, bankEdited);
        else
            bankWait = 1;
    }
    const bool dynamic = eventClock(*this);
    if (!tick && !factoryPhase && (editedBank || dynamic) && spec.recall)
        recallBank(*this, d.p);
    for (int i = 0; i < std::min(chorusVoices, spec.capacity()); ++i) {
        auto h = spec.chorus[i];
        if (factoryPhase && finishScan(d.p, i))
            continue;
        if (dynamic) {
            runScan(*this, d.p, h, i, false);
            continue;
        }
        if (!tick && !factoryPhase && !editedBank) {
            d.p[h.a] = h.startA;
            d.p[h.b] = h.startB;
            h.write(d.p, chorus[i].phase);
        }
        int period = spec.scanPeriod, divider = spec.scanDivider;
        const double depth = motion70::delay(h, period, divider, chorusVoices, chorusCode, amount,
                                             spec.chorusCount, triangle, editedBank);
        if (depthCommand && !editedBank && chorusCode)
            period += motion70::scanOverhead(chorusVoices, divider, std::abs(h.step), triangle);
        // During the first triangular sweep the reference takes about
        // 90 extra frames per thousand scans. Recall starts later.
        if (factoryPhase && triangle && chorus[i].epoch < -4 && !chorusCode)
            period += 90;
        if (!tick && !factoryPhase && !editedBank && chorusCode && spec.recall)
            recallDepth(*spec.recall, d.p, chorus[i], h, i, depth, period, divider, triangle,
                        chorusSeed, spec.chorus[i].step, spec.scanDivider, spec.chorusCount);
        // Preserve launch timing until the first sweep separates.
        // Readers are staggered. Each actual update changes the time
        // remaining for all readers, including those already serviced.
        const auto &first = chorus[0];
        const bool separated = first.epoch >= 21 || first.origin.a != first.origin.b;
        const bool tracked = triangle && separated && chorusVoices == 4 && spec.chorusCount == 4 &&
                             !editedBank && !chorusCode && divider == 1 && depth == 1 &&
                             std::abs(h.step) == 2;
        const bool updating = tracked && chorus[i].remaining < 1000;
        int before = 0;
        if (updating) {
            before = scanCost70::position(h, chorus[i], d.p);
            period = scanCost70::period(chorus[i].untilDirection);
        }
        chorus[i].advance(h, d.p, depth, period, divider, i, triangle, chorusSeed);
        if (updating) {
            const int after = scanCost70::position(h, chorus[i], d.p);
            const int delta = scanCost70::movement(before, after);
            for (int j = 0; j < 4; ++j)
                chorus[j].remaining += delta;
        }
    }
    if (spec.glide)
        for (int i = 0; i < 2; ++i)
            glide[i].sample(travel[i], i, d.p, i ? right : left);
    if (spec.echo)
        echo.sample(tick, d.p);
    if (spec.concert)
        for (int i = 0; i < 2; ++i)
            concert[i].sample(i, chorusCode, tick, d.p);
    if (spec.detectorCount) {
        const auto delivered = decay.sample(spec, d.p, left, right);
        if (secondDecay.secondary)
            secondDecay.follow(decay, d.p, delivered >= 0);
    }
    if (spec.sweepCount || spec.startCount)
        studio(d.p);
    if (spec.osc300)
        osc300.sample(*spec.osc300, tick, d.p);
    if (spec.group)
        group.sample(tick, d.p);
    if (!(tick & 7)) {
        for (int i = 0; i < spec.toneCount; ++i) {
            const auto &q = spec.tones[i];
            double v = q.center + amount * tones[i].advance();
            d.p[q.index] = std::clamp(int(std::round(v)), q.low, q.high);
            for (int j = 0; j < 2; ++j)
                if (heads[j].active && heads[j].osc == i)
                    delay[j] = v;
        }
        for (int j = 0; j < 2; ++j)
            if (heads[j].active)
                heads[j].write(d.p, delay[j] + heads[j].shift);
    }
    ++tick;
}
} // namespace rg
