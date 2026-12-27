#include "turn224.hpp"
#include "vintage.hpp"
#include "decay224.hpp"
#include "presets.hpp"
#include <algorithm>
#include <cstring>
#include <cassert>
namespace rg {

Vintage::Vintage(const char *id, int *p) {
    if (auto p0 = lookupPreset(id))
        spec = p0->vintage;
    if (!spec)
        return;
    reseed(0);
    decay = spec->decay;
    code = prior = spec->bass;
    mid = spec->mid;
    refreshCost = spec->refresh;
    const auto &setup = lookupPreset(id)->options;
    fast = setup.fast;
    mirror = setup.mirror;
    rising = setup.rising;
    if (!spec->heads)
        time = 2192;
    for (int i = 0; i < spec->heads; ++i) {
        int x = p[spec->motion[4 * i].parameter];
        head[i] = {x, (rising || !i) ? 0 : 16, x & ~127, true};
    }
}
void Vintage::reseed(uint32_t value) {
    if (!value)
        value = Turn224::initial;
    seed = value;
}
void Vintage::post(int64_t t, Edge e, int value) {
    const int span = 9 * spec->words;
    assert(waiting < 64);
    pending[waiting++] = {(15 * t - e.latch + span - 1) / span, e.parameter, value};
}
// The physical fader must pick up the recalled bass code. A two-count
// dead band and the display workload both affect the next service time.
int Vintage::poll(int64_t) {
    const int delta = raw - latch;
    if (delta >= 0 && delta <= 2)
        return delta == 0 ? 462 : delta == 1 ? 494 : 516;
    const bool up = delta > 0, pickup = !picked;
    latch = raw - 2 * up;
    if (pickup && latch > spec->bass) {
        missed = true;
        return spec->miss[0] + 61 * up;
    }
    picked = dirty = true;
    prior = code;
    code = latch;
    selection = spec->steps;
    for (int i = 1; i < spec->size && spec->steps[i].from <= code; ++i)
        ++selection;
    int extra = 61 * up + 112 * pickup;
    return selection->scan + extra - 81 * (code == prior);
}
int Vintage::led() {
    if (blink == 129) {
        blink = 10;
        return 133;
    }
    if (!--blink) {
        blink = 129;
        return 165;
    }
    return 0;
}
int Vintage::sectionGain(int index) const {
    const int limit = spec->diffusionLimit[index];
    // In a mono return the rear pair has fixed diffusion.
    if (spec->count == 13 && index >= 2)
        return limit;
    return decay224::diffusion(code, mid, limit);
}
int Vintage::finish(int64_t origin) {
    const bool levelChanged = !spec->heads && dirty;
    if (levelChanged) {
        dirty = false;
        display = 12;
    }
    if (missed) {
        missed = false;
        bool due = decay == 1;
        display = 12;
        deferred = !due;
        int cost = spec->miss[due ? 2 : 1];
        if (due)
            decay = spec->period;
        if (!--refresh) {
            refresh = 8;
            --display;
            cost += refreshCost + led();
        }
        return cost;
    }
    if (deferred && !dirty) {
        deferred = false;
        decay = spec->period;
        refresh = 8;
        --display;
        return spec->miss[3] + led();
    }
    deferred = false;
    if (midCost && !dirty) {
        const int work = midCost;
        midCost = 0;
        const int adjust = led();
        applyMid(origin, work + adjust);
        int bits = 0;
        for (int z = 16384 / std::max(1, (code + mid) / 16); z; z &= z - 1)
            ++bits;
        refreshCost = 2384 + 28 * (bits - 1);
        refresh = 8;
        display = 11;
        decay = spec->period;
        return work + adjust;
    }
    if (!dirty) {
        int cost = spec->heads ? 2003 : 1520 + 525 * levelChanged;
        if (!--decay) {
            decay = spec->period;
            cost += 59;
        }
        if (!--refresh) {
            refresh = 8;
            cost += refreshCost + led();
            if (!--display) {
                display = 12;
                // Periodic display work changes with the combined bass
                // and mid code. The preset stores its startup cost.
                auto bands = [](int bass, int mid) {
                    int x = (bass + mid) / 16;
                    return (x >= 11) + (x >= 16) + (x >= 19) + (x >= 21);
                };
                cost += spec->display + midDisplay + 35 * (bands(code, mid) - bands(spec->bass, mid));
            }
        }
        return cost;
    }
    dirty = false;
    int adjust = led(), k = spec->count - 12, skip = code == prior ? 375 + 391 * k : 0;
    const auto diff = [&](int v) { return decay224::difference(v, mid); };
    for (int j = 0; !skip && j < k; ++j) {
        int64_t at = origin + selection->sign + 391 * j;
        post(at, spec->gain[j], (diff(code) < 0 ? -1 : 1) * std::abs(diff(prior)));
        post(at + 174, spec->gain[j], diff(code));
    }
    for (int j = 0; j < 4; ++j) {
        int g = sectionGain(j);
        int64_t at = origin + selection->onsets[j] + adjust - skip;
        const auto *e = spec->gain + k + 3 * j;
        post(at, e[0], g);
        post(at + 207, e[1], 32 - g * g / 32);
        post(at + 414, e[2], -g);
    }
    int bits = 0;
    for (int z = 16384 / std::max(1, (code + mid) / 16); z; z &= z - 1)
        ++bits;
    refreshCost = 2384 + 28 * (bits - 1);
    refresh = 8;
    display = 11;
    decay = spec->period;
    return selection->work + adjust - skip;
}
int64_t Vintage::walk(int i, int64_t t) {
    auto &h = head[i];
    auto edges = spec->motion + 4 * i;
    int direction;
    {
        direction = Turn224::signBit(seed, rising ? 7 : mirror ? 0 : i, phase == 0);
    }
    int sign = (direction ^ (i && mirror)) ? 1 : -1;
    int delta = (h.up ? sign : -sign) * (fast ? 2 : 1);
    if (h.phase + delta < 0 || h.phase + delta > 32) {
        bool first = h.phase == 0;
        int pos = h.base + sign * (first ? 2 : 1);
        if (pos < h.bottom || pos >= h.bottom + 128) {
            clock = hold = 1;
            return t + 238 - 4 * first + ((h.bottom & 128 ? sign > 0 : sign < 0) ? 0 : 26);
        }
        post(t + (first ? 289 : 352), edges[first ? 0 : 2], pos);
        if (first)
            h.base = pos;
        h.up = !h.up;
        delta = -delta;
        t += first ? 340 : 433;
    }
    h.phase += delta;
    t += delta > 0 ? 250 : 246;
    post(t, edges[3], 32 - h.phase);
    post(t + 7, edges[1], h.phase);
    return t + 17;
}
void Vintage::cycle() {
    int extra = 0;
    if (!--clock) {
        clock = 8;
        extra = 35;
        if (!--hold) {
            hold = 32;
            phase = phase % 4096 + 1;
            extra = 110;
            if (seed)
                Turn224::advance(seed);
        }
    }
    if (scanIndex < 3)
        time += 837;
    else {
        time = walk(0, time + (mirror ? 405 : rising ? 387 : 391) + extra);
        if (spec->heads == 2)
            time = walk(1, time + (mirror ? 226 : rising ? 228 : 232));
        time += 57;
    }
    const int slot = ++scanIndex % 18;
    if (slot == 6 || slot == 8 || slot == 10)
        time += toneClock.poll(slot / 2 - 3);
    if (slot == 12)
        time += f6.poll();
    if (slot == 2) {
        reading = true;
        time += 107;
    } else if (slot == 4) {
        readingMid = true;
        time += 107;
    } else
        time += slot & 1 ? 420 : slot == 14 ? 482 : slot == 16 ? 452 : slot ? 516 : finish(time);
    if (slot == 0)
        time += toneClock.finish(decay, spec->period, refresh, display);
    if (slot == 0)
        time += f6.extra(decay, spec->period, refresh, display);
}
void Vintage::sample(int64_t n, int *p) {
    while (time * 15 < (n + 1) * spec->words * 9) {
        if (!spec->heads) {
            int key = int(scanIndex++ % 6);
            time += levelScan(key) + 1849;
            if (key == 5) {
                time += 6481; // two idle slots and the display
                time += finish(time);
            }
        } else if (reading) {
            reading = false;
            time += poll(time - 107) - 107;
        } else if (readingMid) {
            readingMid = false;
            time += midScan() - 107;
        } else
            cycle();
    }
    int keep = 0;
    for (int i = 0; i < waiting; ++i) {
        auto change = pending[i];
        if (change.frame <= n)
            p[change.parameter] = change.value;
        else
            pending[keep++] = change;
    }
    waiting = keep;
}
} // namespace rg
