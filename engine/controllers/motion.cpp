#include "modulation.hpp"
#include "gainburst.hpp"
#include "motion.hpp"
#include <cmath>
#include <cstring>
#include "bindings.hpp"
namespace rg {

const Profile *profile(const char *id) {
    auto p = lookupPreset(id);
    return p ? p->envelope : nullptr;
}

int Wave::nextDirection() {
    if (!seed)
        seed = 0x291fe235u;
    {
        seed ^= seed << 13;
        seed ^= seed >> 17;
        seed ^= seed << 5;
        return int(seed >> 30);
    }
}

int Wave::advance(Change out[6]) {
    int size = 0;
    // A factory start may already be partway through a pair of updates.
    if (pendingHead >= 0) {
        out[size++] = {pendingHead, heads[pendingHead].phase};
        pendingHead = -1;
    }
    if (firstHead < 0) {
        if (--speedClock == 0) {
            speedClock = 64;
            for (auto &head : heads) {
                head.speed = motion70::hallSpeed(depth, head.base);
            }
            if (--turnClock == 0) {
                turnClock = motion70::directionTicks;
                direction = nextDirection();
            }
        }
        if (--remaining)
            return size;
        remaining = every;
        firstHead = 0;
    }
    for (int i = firstHead; i < 2; ++i) {
        auto &h = heads[i];
        const bool forward = direction & (1 << i);
        // The two taps exchange roles at the ends of the 0..32 mix ramp.
        for (;;) {
            const bool up = h.rising == forward;
            const int next = up ? h.phase + h.speed : h.phase - h.speed;
            const bool cross = up ? next > 32 : (forward ? h.phase == 0 : next < 0);
            if (!cross) {
                h.phase = std::max(0, next);
                out[size++] = {i, h.phase};
                break;
            }
            const int tap = up ? 0 : 1;
            const int pos = h.base + (forward ? 1 : -1) * (tap + 1);
            if (pos < 0 || pos > 255 || pos / 128 != h.base / 128) {
                direction ^= 1 << i;
                break;
            }
            out[size++] = {2 + 2 * i + tap, pos + 1};
            if (tap)
                h.base = pos;
            h.rising = !h.rising;
        }
    }
    firstHead = -1;
    return size;
}

int Envelope::logLevel(int x, bool fast) {
    if (!x)
        return 23;
    if (fast && x == 1)
        return 143;
    int octave = 0;
    while (x >= 4) {
        x >>= 1;
        ++octave;
    }
    return 135 + 16 * octave + (x == 1 ? 0 : x == 2 ? 16 : 24);
}

void Envelope::service(int adc, bool fastRead) {
    auto attack = [&](int energy) {
        peak = energy * 256;
        falling = false;
        if (level)
            period = rate;
        level = 0;
    };
    maximum = std::max(maximum, adc);
    if (fastRead) {
        const int delta = logLevel(adc, true) - peak / 256;
        if (adc > last && level && delta >= 0)
            attack(delta);
        last = adc;
        return;
    }
    const int energy = logLevel(maximum, false);
    maximum = 0;
    if (energy >= peak / 256)
        attack(energy);
    const int held = peak / 256;
    if (!falling && held - energy >= 22) {
        falling = true;
        if (held - history[oldest] >= 24)
            period = 15;
    }
    history[oldest] = held;
    oldest = (oldest + 1) % 11;
    if (--count == 0) {
        count = period;
        level = std::clamp(level + (falling ? 1 : -1), 0, 12);
    }
    if (--divider == 0) {
        divider = 8;
        peak = std::max(0, peak - decay);
    }
}

Motion::Motion(const char *id) : Motion(id, profile(id)) {}
Motion::Motion(const char *id, const Profile *source) : spec(source) {
    if (!spec)
        return;
    wave = spec->wave;
    std::copy_n(spec->gains, spec->gainCount, gains);
    envelope = spec->envelope;
    if (spec->clock.start) {
        clock.reset(spec->clock, id[3] == '3');
        // A factory envelope already below the silence floor has just
        // completed a release, which also reduces the meter by three.
        if (envelope.peak < 23 * 256)
            clock.meter.release();
    }
    slow = spec->service->onset * 1000;
    if (spec->gate)
        gate.start(*spec->gate);
    countdown = spec->firstSample * 1000;
}

void Motion::apply(Dsp &d, int lane, int value, int offset) const {
    // A tap displacement changes only the low eight bits of a ring offset.
    if (lane >= 2 && lane < 6) {
        constexpr int taps[] = {439, 458, 1204, 1223};
        int &delay = d.p[taps[lane - 2]];
        delay = (delay & 0xff00) | ((256 - value) & 255);
        return;
    }
    // A 5-bit gain is a sum of powers of two. The graph also needs
    // the nonzero remainder flags for the rounded partial sums.
    const bool mix = lane < 2;
    const auto &b = mix ? hallMix[lane] : spec->bindings[lane - 6];
    b.write(d.p, value, (!mix && (lane & 1)) ? -1 : 1, offset);
    if (offset != 0 && mix)
        for (int index : hallTapEnabled[lane])
            d.p[index] = value < 32;
}

void Binding::write(int *p, int value, int polarity, int offset) const {
    if (offset != 1) {
        p[bit0] = value & 1;
        p[bit1] = (value >> 1) & 1;
        p[bit2] = (value >> 2) & 1;
        p[bit3] = (value >> 3) & 1;
        p[remainder4] = (value % 4) != 0;
        p[remainder8] = (value % 8) != 0;
    }
    if (offset != 0) {
        p[bit4] = (value >> 4) & 1;
        p[remainder16] = (value % 16) != 0;
        const int signedUnit = (value > 0 && value < 32) ? polarity : 0;
        if (signA >= 0)
            p[signA] = p[signB] = signedUnit;
    }
}

// Free-running service rates in audio frames. Timing is approximate.
void Motion::sample(Dsp &d, int x) {
    detector.step(x, d.overload);
    if (spec->clock.start || spec->gate) {
        const bool v3 = spec->id[3] == '3';
        if (clock.now % 32 == (v3 ? 15 : 7))
            adcValue = conversion;
        if (clock.now % 32 == (v3 ? 19 : 11))
            conversion = detector.read(106);
    }
    if (spec->gate && !spec->clock.start)
        ++clock.now;
    if (spec->clock.start) {
        elapse(1);
        if (clock.poll / 96 <= clock.now)
            clock.step(*this, adcValue);
        while (clock.first < clock.end && clock.queue[clock.first].frame <= clock.now) {
            auto &u = clock.queue[clock.first++];
            apply(d, 6 + u.lane, u.gain);
            if (u.lane == spec->gainCount - 1)
                gainStep = u.attenuation;
        }
        clock.applyFilter(d.p, spec->gainCount == 10);
        ++clock.now;
        return;
    }
    const auto &service = *spec->service;
    const bool slowTick = slow <= 0;
    if (fast <= 0 || slowTick) {
        const int adc = detector.read();

        if (fast <= 0) {
            fast = 69;
            if (wave.every) {
                // Hall readers and the detector share controller time.
                // Approximate the calibrated period as a release scan.
                // Peak holds still take time even with all gains at zero.
                const int peak = clock.observePeak(adc) ? RoomClock::peakCycles : 0;
                const int saved = envelope.level ? 0 : RoomClock::releaseCycles - RoomClock::trackingCycles;
                countdown += (peak - saved) * 1000 / 96;
            }
            if (spec->gate && !gate.open && !gate.wait)
                gate.retriggerPeak = std::max(gate.retriggerPeak, adcValue);
            if (envelope.level)
                envelope.service(adc, true);
        }
        if (slow <= 0) {
            slow += service.period;
            envelope.service(adc, false);
        }
    }
    --fast;
    // The serial stop-band writes occupy the slow envelope service.
    // A falling LOW can keep it busy after MID has already reached STOP.
    if (!gate.wait)
        slow -= 1000;
    const int attenuation = optimize ? envelope.level : 0;
    if (!gainIndex && gainStep != attenuation) {
        target = std::max(attenuation, gainStep - 2);
        gainIndex = spec->gainCount;
        gainWait = service.latch[0];
        // Updating all multipliers occupies the same service loop that
        // polls the detector. Account for the serial work on both clocks.
        const int busy = gainWriteFrames();
        slow += busy * 1000;
        fast += busy;
        if (wave.every)
            countdown += busy * 1000;
    }
    if (gainIndex && --gainWait <= 0) {
        int i = spec->gainCount - gainIndex;
        apply(d, 6 + i, std::max(0, gains[i] - target));
        if (!--gainIndex)
            gainStep = target;
        else
            gainWait = service.latch[i + 1] - service.latch[i];
    }
    if (!wave.every)
        return;
    if (countdown <= 0 && first == end) {
        countdown += motion70::hallPeriod(wave, *spec);
        first = 0;
        end = wave.advance(queue);
    }
    countdown -= 1000;
    if (first < end && --wait <= 0) {
        auto change = queue[first++];
        apply(d, change.lane, change.value);
        wait = 6;
    }
}
} // namespace rg
