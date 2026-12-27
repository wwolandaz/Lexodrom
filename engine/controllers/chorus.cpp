#include "laws.hpp"
#include "late_chorus70.hpp"
#include "swing70.hpp"
#include "bend70.hpp"
#include "return70.hpp"
#include "lock70.hpp"
#include "turns70.hpp"
#include "rail70.hpp"
#include "sweep70.hpp"
#include <cmath>
#include <algorithm>
namespace rg {
// The S controller samples the odd tap at each 64-scan boundary.
// Discard the low bit of its rail distance before multiplying by stride.
int ChorusHead::edgeSpeed(int stride, int oddAddress) {
    const int x = oddAddress & 255;
    return 1 + stride * (64 + std::min(x, 255 - x) / 2) / 128;
}
void Modulators::selectFactory(int *p) {
    if (!spec.factoryChorus)
        return;
    factoryPhase = true;
    const auto &start = *spec.factoryChorus;
    for (int i = 0; i < spec.chorusCount; i++) {
        const auto &h = spec.chorus[i];
        const int x = std::abs(start.position[i]);
        const int even = std::min(254, 2 * ((x + 32) / 64));
        const int fraction = x - 32 * even;
        p[h.a] = (h.startA & ~255) + even;
        p[h.b] = p[h.a] + (fraction < 0 ? -1 : 1);
        // Adjacent voices are serviced about 6.8 samples apart. A
        // wrap places that voice one scan earlier in the same round.
        const int time = 1000 * start.firstScan + 6800 * i;
        const int extra = time / spec.scanPeriod;
        chorus[i] = {std::abs(fraction), start.position[i] > 0 ? 1 : -1, time % spec.scanPeriod,
                     start.untilDirection + extra * spec.scanDivider, start.epoch};
        // At first selection an S voice is already part-way through
        // its speed interval. Its recall speed belongs to a later scan.
        if (!triangle)
            chorus[i].speed = ChorusHead::edgeSpeed(std::abs(h.step), p[h.b]);
        h.write(p, chorus[i].phase);
    }
}
void Modulators::panGesture() {
    if (!spec.factoryChorus)
        return;
    // A bank gesture stretches six consecutive services. Preserve all
    // phase accumulators, pending turns and feedback while this runs.
    if (!panWork)
        panWait = 700;
    panWork = std::min(panWork + 6, 6000);
}

// Both taps share one phase. At the rails one tap is inaudible.
// Move only that tap, then reflect the fractional part of the phase.
void ChorusHead::write(int *p, int g) const {
    int *m = p + gain;
    m[0] = (g >> 1) & 1;
    m[1] = g & 1;
    m[2] = (g >> 2) & 1;
    m[3] = (g % 4) != 0;
    m[4] = (g >> 3) & 1;
    m[5] = (g % 8) != 0;
    m[6] = g < 32;
    m[8] = (g >> 4) & 1;
    m[9] = (g % 16) != 0;
    m[11] = g > 0 && g < 32;
}
// Empirical six-voice release. Count direction requests (256 scans),
// independent of sample rate, signal, tap bounces and feedback gain.
// The first and fourth voices have different pulse trains. Middle voices
// share a slowing cycle, with the second voice making an extra excursion.
static int releaseHeading(int voice, int age) {
    if (age < 0)
        return 1;
    if (voice == 0) {
        constexpr int attack = 9;
        if (age < attack)
            return age < 3 ? -1 : 1;
        // Quantized triangular recovery. Pulse spacing varies from 2 to 4.
        int phase = age - attack;
        for (int n = 0;; ++n) {
            int span = 4 - (2 * std::abs(n % 7 - 3) + 1) / 3;
            if (phase < span)
                return phase == 0 ? -1 : 1;
            phase -= span;
        }
    }
    if (voice == 1 || voice == 2) {
        // Increase the period by one at each shared turn. The lighter
        // third voice releases first. Split alternate reverse legs.
        int span = 5;
        while (age >= span)
            age -= span++;
        if (voice == 2)
            return age == 0 && span < 8 ? -1 : 1;
        if (span & 1)
            return age < 2 ? -1 : 1;
        const int drift = span - 4;
        return age == 0 || age == drift || age == drift + drift / 2 ? -1 : 1;
    }
    if (voice == 3) {
        constexpr int rest = 7, beat = 3, cycle = 2 * rest + 3 * beat;
        int phase = age % cycle;
        if (phase < rest)
            return phase < 1 + (age >= cycle) ? -1 : 1;
        phase -= rest;
        return (phase <= 3 * beat && phase % beat == 0) || phase == beat + 1 ? -1 : 1;
    }
    return age % 8 < (voice == 4 ? 3 : 2) ? -1 : 1;
}

// Empirical split of the first three voices after the original sweep.
// Four swings start five, ten and fifteen direction clocks apart.
// Each clock covers 256 scans. The last swing overlaps the slow drift.
static constexpr int splitStart = 57, driftStart = 95, driftEnd = late70::first;
static int splitHeading(int voice, int age) {
    int swing = 0;
    int period = 5;
    while (age >= period) {
        age -= period;
        ++swing;
        period += 5;
    }
    const bool paired = swing % 2;
    if (voice == 2) {
        if (!paired) {
            const int delay = 3 * swing / 2;
            return age >= delay && age < delay + swing + 1 ? -1 : 1;
        }
        // Short isolated reversals. During the first return the
        // intervals widen from two clocks to three.
        if (swing == 1 && age >= period / 2)
            return (age - period / 2) % 3 ? 1 : -1;
        const int phase = age - (swing - 1);
        return phase >= 0 && phase <= swing + 1 && phase % 2 == 0 ? -1 : 1;
    }
    if (!paired) {
        if (!swing)
            return age < 2 - voice ? -1 : 1;
        if (!age)
            return 1;
        if (age <= swing)
            return voice == 0 ? -1 : 1;
        // V2 stops alternating one clock before V1.
        return age <= 3 * swing - voice && age % 2 == 0 ? -1 : 1;
    }
    const int reverse = 3 + (swing + 1) / 2;
    if (swing == 1) {
        // V1 briefly turns back at mid-stroke, then both heads
        // alternate together for the remainder of the swing.
        if (age > reverse)
            return (age - reverse) % 2 ? 1 : -1;
        if (voice == 1)
            return age < reverse ? -1 : 1;
        return age == reverse / 2 ? 1 : -1;
    }
    // In the final separation V2 leads and has a short rebound.
    if (voice == 1)
        return age < reverse || age == reverse + 1 ? -1 : 1;
    return age > 0 && age <= swing ? -1 : 1;
}

int ChorusState::heading(int voice, uint32_t &seed) {
    if (const int d = sweep70::steer(voice, epoch, sweepPosition))
        return d;
    if (const int d = rail70::steer(voice, epoch, sweepPosition))
        return d;
    if ((voice == 0 && epoch >= 392 && epoch < 396) || (voice == 1 && epoch >= 388 && epoch < 396))
        return turns70::opposite(voice, epoch, sweepPosition);
    if (voice == 0 && epoch >= 396 && epoch < 418)
        return turns70::lowerEdge(epoch, sweepPosition);
    if (voice < 3 && epoch >= 338 && epoch < 362)
        return turns70::approach(voice, epoch, sweepPosition);
    if ((voice == 0 && epoch >= 366 && epoch < 390) || (voice == 2 && epoch >= 378 && epoch < 392))
        return turns70::separate(voice, epoch, sweepPosition);
    if (voice < 3 && epoch >= 1062 && epoch < 1072)
        return turns70::crossing(voice, epoch, sweepPosition);
    if (epoch >= lock70::begin && epoch < lock70::end)
        return lock70::direction(voice, epoch);
    if (voice == 2 && epoch >= bend70::start && epoch < bend70::limit)
        return bend70::steer(epoch, lastHeading, sweepPosition, variation);
    if (voice < 4 && epoch >= return70::first && epoch < return70::end)
        return return70::draw(voice, epoch, sweepPosition, variation);
    if (voice < 3 && epoch >= driftEnd && epoch < swing70::end)
        return swing70::draw(voice, epoch, lastHeading, sweepPosition, variation);
    if (epoch >= driftEnd)
        return late70::draw(voice, epoch, lastHeading, variation);
    if (epoch >= 21) {
        static constexpr int onset[] = {21, 31, 31, 22, 32, 21};
        const int age = epoch - onset[voice];
        if (voice < 4 ? epoch < splitStart : age < 16)
            return releaseHeading(voice, age);
        // Keep one draw per released head so that the pulse phase does
        // not change the other voices' random streams.
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        const int draw = int(uint64_t(seed) * 100 >> 32);
        if (voice < 3 && epoch < driftStart)
            return splitHeading(voice, epoch - splitStart);
        // Empirical forward probabilities in percent. V1 drifts away
        // from the upper rail first. V2 tends to reverse a negative
        // command more often than a positive one.
        if (voice == 0)
            return draw < (epoch < 140 ? 38 : 52) ? 1 : -1;
        static constexpr int positive[5][2] = {{84, 52}, {65, 65}, {72, 61}, {64, 67}, {46, 51}};
        return draw < positive[voice - 1][lastHeading > 0] ? 1 : -1;
    }
    if (epoch >= 0)
        return 1;
    const int lead = -epoch;
    // Earlier clocks encountered on first program selection. The two
    // leading voices reverse one clock apart for three clocks each.
    if (lead >= 10) {
        if (voice < 2)
            return lead >= 12 - voice && lead <= 14 - voice ? -1 : 1;
        if (voice == 2)
            return lead == 14 || lead == 10 ? 1 : -1;
        if (voice == 3)
            return lead == 16 ? -1 : 1;
        return (lead >= 12) == (voice == 4) ? 1 : -1;
    }
    if (voice == 0)
        return lead >= 6 && lead <= 8 ? -1 : 1;
    if (voice == 1 || voice == 2) {
        if (lead >= 6)
            return lead == 9 ? (voice == 2 ? -1 : 1) : (lead % 2 ? 1 : -1);
        return lead >= voice && lead < 2 * voice ? -1 : 1;
    }
    if (voice == 5)
        return lead >= 7 ? -1 : 1;
    return lead <= 2 * (voice - 1) ? -1 : 1;
}
void ChorusState::advance(const ChorusHead &h, int *p, double depth, int period, int divider, int voice,
                          bool triangle, uint32_t &seed) {
    remaining -= 1000;
    if (remaining >= 0)
        return;
    remaining += period;
    if (!depth)
        return;
    int &a = p[h.a], &b = p[h.b];
    if (untilDirection <= 0) {
        // Regenerate early steering from its original launch on each
        // lap. The actual audio heads continue across the lap boundary.
        if ((voice == 0 || voice == 2) && epoch == driftStart) {
            if (origin.a == origin.b)
                origin = {a, b, phase, speed, direction};
            guide = origin;
        }
        direction = heading(voice, seed);
        if (voice == 0 && epoch >= driftStart && epoch < driftEnd) {
            direction = departure70::lead(epoch, sweepPosition);
        }
        if (voice == 2 && epoch >= driftStart && epoch < driftEnd) {
            // Allow a second nominal 16-tap leg. A deep departure
            // requires two return clocks before a new reversal.
            const int position = guide.a & 255;
            if (recovery || position < 224)
                direction = 1;
            if (direction < 0 && position < 240)
                recovery = 2;
            else if (recovery)
                --recovery;
        }
        guide.direction = lastHeading = direction;
        untilDirection += 256;
        // The direction clock wraps, but the readers and interpolation
        // phases continue from their actual positions across the seam.
        if (++epoch == late70::cycle) {
            epoch = 0;
            recovery = 0;
            if (voice == 0)
                seed = late70::factory ^ variation;
        }
    }
    // S voices slow down near either end of a page. Refresh the
    // speed on every fourth subdivision of the direction clock.
    const int stride = std::clamp(int(std::round(std::abs(h.step) * depth)), 1, 16);
    auto integrate = [&](int &a, int &b, int &phase, int &speed, int &direction) {
        if (!speed)
            speed = h.launchSpeed && depth == 1 ? h.launchSpeed : stride;
        if (triangle || stride == 1)
            speed = stride;
        else if ((untilDirection % 64) < divider) {
            speed = ChorusHead::edgeSpeed(stride, b);
        }
        const int delta = b - a;
        if (std::abs(delta) != 1)
            return false;
        int next = phase + direction * speed * delta;
        // Descending addresses latch zero for one scan on an undershoot.
        // In the opposite direction the alternate tap is armed immediately.
        if (direction < 0 && next < 0 && phase > 0)
            next = 0;
        if (next < 0 || next > 32) {
            int &muted = next < 0 ? b : a;
            const int moved = muted + 2 * direction;
            if (moved < 0 || moved > 65535 || moved / 256 != muted / 256) {
                // A rejected address update consumes this scan.
                direction = -direction;
                return false;
            }
            muted = moved;
            next = phase + (next < 0 ? speed : -speed);
        }
        phase = next;
        return true;
    };
    if ((voice == 0 || voice == 2) && epoch > driftStart && epoch <= driftEnd)
        integrate(guide.a, guide.b, guide.phase, guide.speed, guide.direction);
    if (pendingAddress) {
        // Dormant voices start with an internal pair 252/253. The DSP
        // still reads 254/253. The odd tap may move first, temporarily
        // leaving three samples between the visible addresses.
        int internal = (a & ~255) + 252;
        if (integrate(internal, b, phase, speed, direction)) {
            if ((internal & 255) != 252) {
                a = internal;
                pendingAddress = false;
            }
            h.write(p, phase);
        }
    } else if (integrate(a, b, phase, speed, direction))
        h.write(p, phase);
    untilDirection -= divider;
}
} // namespace rg
