#include "clock70.hpp"
#include "motion.hpp"
#include "gainburst.hpp"
#include <cassert>

namespace rg {
void RoomClock::reset(PollPhase init, bool v3) {
    poll = init.start;
    while (interrupt <= poll - 10)
        interrupt += 768;
    phase = init.phase;
    job = init.pending ? 1 : 0;
    publication = v3 ? 1528 : 760;
    if (init.ready && publication >= poll)
        publication -= 3072;
}

bool RoomClock::message() {
    if (publication >= poll)
        return false;
    // The mailbox is a single latch. A publication between status and
    // read replaces the pending value rather than lining up behind it.
    while (publication < poll + 36)
        publication += 3072;
    return true;
}

void RoomClock::advance(int limit) {
    while (interrupt <= poll + limit) {
        phase = (phase + 1) % 64;
        const bool fast = phase % 8 == 0;
        if (fast)
            job |= phase == 0 ? 2 : 1;
        poll += 60 + (fast ? 78 : 0) + (phase == 0 ? 24 : 0);
        interrupt += 768;
    }
}

void RoomClock::finish(int duration) {
    // A service masks the timer for a further 35 cycles. Missed pulses
    // don't increment the divider. There is one poll per background pass.
    poll += duration;
    while (interrupt <= poll + 143)
        interrupt += 768;
    poll += 1408;
    advance(-10);
}

int RoomClock::run(Motion &motion, bool mail, int sample) {
    // One factory phase begins partway through a slow service.
    if (motion.spec->clock.completing && poll == motion.spec->clock.start)
        motion.envelope.service(0, false);
    if (mail) {
        poll += 58;
        adc = sample;
    }
    advance(108);
    const bool both = job == 3;
    if (both)
        job = 1;
    int duration = job ? service(motion) : 0;
    job = both ? 2 : 0;
    finish(duration);
    return duration;
}

// Normalization visits one fewer octave per doubling. The upper half
// of each octave uses the additional 8-unit log step.
static int levelCost(int v) {
    if (!v)
        return 676;
    int cycles = 480;
    while (v >= 4) {
        cycles -= 28;
        v >>= 1;
    }
    if (v > 1)
        cycles -= 28;
    return cycles + (v == 3 ? 11 : 0);
}

static int weight(int v) {
    int n = 0;
    for (; v; v &= v - 1)
        ++n;
    return n;
}

int RoomClock::burst(const Motion &m, int offset, int level) {
    const int count = m.spec->gainCount;
    const int initial = m.gains[0], gain = initial - level;
    // Time to the first grant depends on the first multiplier's sign
    // and magnitude. Subsequent grants use the common per-lane law.
    const int lead = 1275 + 58 * (m.spec->id[3] == '3') - 4 * (initial == 16) - 16 * (gain == 16) -
                     8 * (gain <= 0) + 7 * (gain < 0);
    int times[12];
    const int64_t frame = poll / 96;
    int start = int(poll % 96) + offset + lead;
    const int last = GainBurst::schedule(times, 4 * start, m.spec->id[3] == '3', count, m.gains, level);
    assert(end + count <= 72);
    for (int i = 0; i < count; ++i)
        queue[end++] = {frame + times[i], i, std::max(0, m.gains[i] - level), level};
    return last / 4 - int(poll % 96);
}

int RoomClock::service(Motion &m) {
    auto &e = m.envelope;
    if (m.gate.wait && job != 1)
        return 0;
    const int previous = e.level;
    if (first == end)
        first = end = 0;
    // On attack the attenuation falls by up to two steps per burst.
    auto restore = [&](int elapsed) {
        for (int level = previous; level > 0; level -= 2) {
            elapsed = burst(m, elapsed + (level > 1 ? 21 : 10), std::max(0, level - 2));
            if (level > 2)
                elapsed += 267;
        }
        return elapsed;
    };
    if (job == 1) {
        const bool hit = adc >= highest;
        if (hit)
            highest = adc;
        if (!previous)
            return hit ? 159 : 146;
        const bool rising = adc > e.last;
        const bool record = adc >= e.maximum;
        e.service(adc, true);
        if (previous == e.level) {
            if (!rising)
                return (record ? 277 : 270) + 13 * hit;
            return levelCost(adc) + 200 + 11 * (adc == 1);
        }
        return m.optimize ? restore(levelCost(adc) + (hit ? 424 : 411) - 7 * (!record)) + 172
                          : levelCost(adc) + 424;
    }
    const int input = std::max(e.maximum, adc);
    const int energy = Envelope::logLevel(input, false);
    const int held = e.peak / 256;
    const bool attack = energy >= held;
    const bool fall = !attack && held - energy >= 22;
    const int delta = held - e.history[e.oldest];
    const bool update = e.count == 1, release = e.divider == 1;
    const bool clipped = (attack ? energy * 256 : e.peak) < e.decay;
    // Meter ballistics consume time even though they do not enter
    // the audio graph. Thresholds are inferred from integer observations.
    average = (7 * average + energy) / 8;
    int smooth = 341 - 42 * (energy < average);
    if (energy == meter && energy >= average)
        smooth = 311;
    if (energy - average >= 40)
        smooth = 294;
    if (energy >= 207 && energy >= average)
        smooth = 273;
    if (fall)
        smooth += e.falling ? 21 : delta < 0 ? 66 : delta >= 24 ? 99 : 83;
    if (energy > meter || (energy >= 207 && energy >= average) || energy - average >= 40)
        meter = energy;
    if (release)
        meter = std::max(0, meter - 3);
    e.service(adc, false);
    int elapsed = 257 - 4 * (input > adc) + levelCost(input) + 80 * attack;
    const bool restored = previous > e.level;
    if (restored && m.optimize)
        elapsed = restore(315 + levelCost(input) - 4 * (input > adc)) + 367;
    elapsed += smooth;
    elapsed += 367 - 20 * (e.decay <= 65536 / 120) + 17 * update;
    if (e.level > previous && m.optimize) {
        elapsed = burst(m, elapsed + 119, e.level) + 236;
    } else
        elapsed += 31 + 48 * update + 33 * (update && previous == 12 && e.falling);
    // The measured release cost is affine in the number of set bits.
    if (release)
        elapsed += 2171 + 25 * weight(e.decay) + 10 * clipped;
    return elapsed - 153;
}
} // namespace rg
