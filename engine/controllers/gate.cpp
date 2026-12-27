#include "laws.hpp"
#include "controls70.hpp"
#include <algorithm>

namespace rg {
void Gate::start(const GateSpec &s) {
    position = s.initial;
    current = s.high;
}

// The counter starts empty on recall. A transition back to the open state
// loads the selected hold. A sustained source does not spend that budget.
// ADC peak and the slower envelope scan run on separate clocks.
void Gate::detect(int adc, int period) {
    if (position == 639) {
        hold = peak = last = 0;
        open = true;
        falling = false;
        return;
    }
    peak = std::max(peak, adc);
    if (--scan > 0)
        return;
    scan = period;
    const bool hit = adc > 0 && (adc > last || adc * 2 >= peak);
    if (!open && adc > last) {
        open = true;
        hold = position - 384;
        falling = false;
        peak = adc;
    } else if (open && peak) {
        if (falling && hit) {
            falling = false;
            peak = adc;
            hold = position - 384;
        }
        if (adc * 2 < peak)
            falling = true;
        if (falling) {
            if (hold > 0)
                --hold;
            else {
                open = false;
                falling = false;
            }
        }
    }
    last = adc;
}

void Panel::stopped(Modulators &m, int *p) const {
    auto &pcm = m.pcm;
    auto &g = pcm.gate;
    const auto kernel = preset.graph.process;
    const bool hall = kernel == kernel_PCM70_hall;
    const bool plate = kernel == kernel_PCM70_plate;
    const bool v3 = preset.info.id[3] == '3';
    auto value = [&](int k) {
        int i = index(k);
        return positions[i] - spec.fields[i].info.minimum;
    };
    const int high = value(11), low = value(10);
    // At recall the edge detents and the interior of each STOP scale
    // take different controller time. Pre-delay advances by 68 = 4*17
    // samples. The product of the low byte by 17 can carry between
    // nibbles and changes the starting phase of the two dividers.
    if (!g.initialized) {
        g.recallBand = g.position != 384;
        if (pcm.spec->gate) {
            for (int key : {14, 15, 5}) {
                const int i = index(key);
                const auto &f = spec.fields[i].info;
                const int x = positions[i];
                if (x == f.initial)
                    continue;
                if (key == 5) {
                    const int delta = x - f.minimum;
                    g.recallBand = 8 + int((delta & 15) + (delta >> 4) >= 16);
                } else {
                    g.recallBand = 2 + 3 * (key - 14) + (x > f.minimum) + (x == f.maximum);
                }
            }
        }
    }
    const auto &time = pcm.spec->service->gate[g.recallBand];
    if (!g.initialized) {
        g.initialized = true;
        g.current = high;
        g.low = low;
        g.clocked = time.active != 0 && g.position != 639;
        g.remaining = time.count;
        g.untilPoll = (time.first - 80 + time.phase) * 1000;
        g.scan = pcm.spec->service->onset / 1000 + 1;
    }
    const bool before = g.open;
    const int period = hall ? 568 : plate ? 572 : 596;
    const int input = pcm.detector.read();
    if (!g.clocked || g.position == 639) {
        g.detect(input, g.falling ? period : pcm.spec->service->period / 1000);
    } else if (!g.wait) {
        // During a serial band ramp the attenuation counter cannot run.
        // Keep the fractional scan time so successive frames do not
        // accumulate rounding error.
        g.peak = std::max(g.peak, input);
        g.untilPoll -= 1000;
        if (g.untilPoll <= 0) {
            g.scan = 1;
            g.detect(input, 1);
            g.untilPoll += g.falling || !g.open ? 1000 * period : g.peak ? time.active : time.quiet;
            if (g.open && --g.remaining <= 0)
                g.remaining = std::max(1, pcm.envelope.rate);
        }
    }
    if (before != g.open) {
        g.wait = g.clocked ? std::max(1, (hall ? 65 : 154) - time.phase) : (hall ? 20 : 86);
        g.publish = 0;
    }
    const int dstMid = g.open ? high : value(15), dstLow = g.open ? low : value(14);
    const auto *native = pcm.spec->gate;
    const int count = native ? native->count : (plate ? 5 : 6);
    if (g.open && !g.wait && !g.lane && !g.publish && before) {
        g.current = high;
        g.low = low;
        return;
    }
    if (g.wait > 0)
        --g.wait;
    if (!g.wait && !g.lane && (g.current != dstMid || g.low != dstLow)) {
        // Each band jumps up, but descends only one detent per service.
        int mid = std::max(dstMid, g.current - 1);
        g.low = std::max(dstLow, g.low - 1);
        bool changed = mid != g.current;
        g.current = mid;
        if (hall)
            newer70::hallBands(p, g.low, mid);
        else {
            newer70::writeCross(p, plate ? 558 : 484, RoomDecay::difference(plate, g.low, mid));
            if (changed) {
                g.lane = count;
                g.spacing = 12;
            }
        }
        const int serial = native ? native->period : (plate ? 167 : 178) + 3 * v3;
        g.wait = hall ? (changed ? 99 : 77) : (changed ? serial : 128);
        if (mid == dstMid && g.low == dstLow) {
            // Finish the last serial band write, then consume the
            // remaining slow scans before publishing the gain bank.
            const int left =
                g.open ? 0 : (g.clocked ? std::max(0, g.remaining - 1) : pcm.envelope.rate / 2);
            g.publish = (g.clocked ? (hall ? 75 : 94) : g.wait) + left * period;
        }
    }
    if (g.lane && --g.spacing <= 0) {
        int n = count - g.lane--;
        if (native) {
            constexpr int masks[] = {2, 1, 4, 3, 8, 7, 16, 15, 31, 31};
            for (int i = 0; i < 10; ++i)
                p[native->route[n][i]] = bool(g.current & masks[i]);
        } else {
            const Binding &b = plate ? plateMid[n] : chamberMid[n];
            b.write(p, g.current, 1);
        }
        g.spacing = native ? native->stride : 7 + v3;
    }
    if (g.publish && !--g.publish) {
        newer70::applyDecayGains(p, kernel, g.current, value(22), pcm);
        for (int i = pcm.clock.first; i < pcm.clock.end; i++) {
            auto &q = pcm.clock.queue[i];
            q.gain = std::max(0, pcm.gains[q.lane] - q.attenuation);
        }
    }
}
} // namespace rg
