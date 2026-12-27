#include "turn224.hpp"
#include "chorus224.hpp"
#include "group224.hpp"
#include "decay224.hpp"
#include <algorithm>
#include <cassert>
#include <cstdlib>
namespace rg {
namespace {
constexpr int warmupSlots = 112;
// Approximate the initial boundary retries observed in 0C. Count panel
// slots, so changing F3 changes travel per tick without restarting the sweep.
constexpr int firstSweep = warmupSlots + 29;
constexpr int sweepSlots = 8 * 16;
} // namespace
void Group224::start(const GroupSpec &s, int n, const int *p) {
    spec = &s;
    count = n;
    if (count == 5)
        extra[2] = extra[3] = {0, 0, false};
    decay = s.decay;
    refreshCost = s.refresh;
    displayCost = s.display;
    time = n == 6 ? 1382 : 1487;
    latch = n == 6 ? 85 : 132;
    secondaryLatch = n == 6 ? 182 : 95;
    bass = s.primary;
    mid = s.secondary;
    prior = n == 4 && s.words == 103 ? 5 : 0;
    step = n == 4 ? 2 : n >= 8 ? 1 : 7;
    divider = n >= 8 ? 3 : 1;
    for (int j = 0; j < n; ++j) {
        const auto &q = s.heads[j];
        heads[j] = {p[q.edge], q.phase, true};
    }
}
void Group224::reseed(uint32_t value) {
    seed = value;
    random = value ? value : Turn224::initial;
}
int Group224::direction(int i) const {
    if (count == 6) {
        const auto elapsed = slot - firstSweep;
        // The leader starts at phase zero on the lower page edge. Its
        // rejected outward steps also refresh the other heads' directions.
        if (elapsed < 0 && i == 0)
            return -1;
        if (elapsed >= 0 && elapsed < 2 * sweepSlots)
            return (elapsed < sweepSlots || i < count / 2) ? 1 : -1;
    }
    if (count == 5 && phase)
        return chorus224::direction(random, i);
    const int lane = count == 4 ? 7 : i % 8;
    int bit = Turn224::signBit(random, lane, phase == 0);
    if (count == 4 && (i == 1 || i == 2))
        bit ^= 1;
    return bit ? 1 : -1;
}
void Group224::post(int64_t when, int edge, int latch, int value) {
    assert(used < 64);
    const int period = spec->words * 9;
    queue[used++] = {(15 * when - 9 * latch + period - 1) / period, edge, value};
}
// One head consists of two complementary signed gains. Move the quiet tap
// when a fade crosses its limit. A rejected move requests a new group sign.
void Group224::walk(int i) {
    const auto &q = spec->heads[i];
    auto &h = heads[i];
    const int s = direction(i), polarity = q.sum < 0 ? -1 : 1, limit = std::abs(q.sum);
    const int high = limit - (count >= 8 && s < 0 && !(count == 9 && !i));
    int delta = (h.forward ? s : -s) * step;
    if (count == 4)
        time += !i ? 401 : i == 2 ? 242 : 226;
    else
        time += !i ? 391 : 232;
    const int candidate = h.phase + delta;
    if (candidate < 0 || candidate > high) {
        const bool first = candidate < 0;
        const int next = h.base + s * (first ? 2 : 1);
        const int width = count >= 8 ? 64 : 256;
        if ((next / width) != (h.base / width)) {
            clock = hold = 1;
            time += 238 - 4 * first + 26 * (next / 256 == h.base / 256);
            return;
        }
        post(time + (first ? 289 : 352), q.edge + (first ? 0 : 2), q.latch + !first, next);
        if (first)
            h.base = next;
        delta = -delta;
        h.forward = !h.forward;
        time += first ? 340 : 433;
    }
    h.phase += delta;
    time += delta > 0 ? 250 : 246;
    post(time, q.edge + 3, q.latch + 1, polarity * (limit - h.phase));
    post(time + 7, q.edge + 1, q.latch, polarity * h.phase);
    time += 17;
}
void Group224::advance() {
    const int silent = count == 6 ? 1146 : 1251;
    if (slot < warmupSlots) {
        time += silent;
        return;
    }
    if (count == 6 && slot == firstSweep)
        clock = hold = 1;
    if (!--clock) {
        clock = 8;
        time += 35;
        if (!--hold) {
            hold = (count == 5 || count == 6) ? 16 : 32;
            phase = phase % 4096 + 1;
            time += 75;
            Turn224::advance(random);
        }
    }
    if (--wait) {
        time += silent;
        return;
    }
    wait = divider;
    for (int i = 0; i < count; ++i)
        walk(i);
    time += count == 6 ? 366 : 471;
}
// Six-head program. F1, F2 and F6 cost panel time even when no
// coefficient is written. F3 crosses its stored value before taking over.
int Group224::PanelClock::poll(int key, int &step, int &divider, int &wait) {
    const int delta = raw - latch;
    if (delta >= 0 && delta <= 2)
        return delta == 0 ? 1925 : delta == 1 ? 1957 : 1979;
    const bool up = delta > 0, first = !changed;
    latch = raw - 2 * up;
    if (key != 2) {
        changed = true;
        return (key == 5 ? 24182 : 26500 + 19 * key) + 61 * up + 31 * first + 5 * (latch == 0);
    }
    if (first && latch < 176)
        return 8901 + 61 * up;
    changed = true;
    const int v = latch / 8;
    step = std::max(1, v - 15);
    divider = std::max(1, 17 - v);
    wait = divider;
    const int q = v % 16;
    int cost = 24181 + 179 * (v >= 16) + 61 * up + 97 * first - 66 * (first && latch == 176);
    for (int bits = q; bits; bits &= bits - 1)
        cost += 10;
    return cost + 35 * std::max(0, (q - 1) / 3);
}
int Group224::led() {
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
bool Group224::edit(int key, int value) {
    if (count == 6 && ((key >= 0 && key < 3) || key == 5)) {
        extra[key == 5 ? 3 : key].raw = value;
        return true;
    }
    for (int i = 0; i < 2; ++i)
        if (spec->sliders[i].key == key) {
            sliders[i].raw = value;
            sliders[i].pending = true;
            return true;
        }
    return false;
}
// Once the physical fader has crossed the recall position, the same
// panel code can be reached from either side of a two-count dead band.
int Group224::pollPrimary(int raw) {
    auto &slider = sliders[0];
    const int delta = raw - latch;
    if (delta >= 0 && delta <= 2) {
        slider.idle = delta == 0 ? 1925 : delta == 1 ? 1957 : 1979;
        return slider.idle;
    }
    up = delta > 0;
    latch = raw - 2 * up;
    slider.idle = up ? 1979 : 1925;
    first = !picked;
    const auto *entry = spec->travel;
    for (size_t i = 1; i < spec->bands && spec->travel[i].from <= latch; ++i)
        ++entry;
    live = {latch,          entry->scan + 61 * up + 112 * first,
            entry->work,    slider.idle,
            entry->refresh, entry->display};
    picked = true;
    return live.scan;
}
int Group224::finish() {
    const int base = count == 6 ? 2983 : 3466;
    if (band) {
        const int work = band->work;
        if (count == 6) {
            display = 12;
            band = nullptr;
            return work - base + finish();
        }
        if (band->scan < 12000) {
            band = nullptr;
            const bool due = decay == 1;
            deferred = !due;
            if (due) {
                decay = spec->period;
                display = 12;
            }
            int cost = due ? (count == 4 ? (spec->words == 103 ? 10731 : 11804) : 10382) : work;
            if (!--refresh) {
                refresh = 8;
                cost += refreshCost + led();
            }
            return cost;
        }
        const int adjust = led();
        if (active >= 0)
            gains(time, adjust);
        decay = spec->period;
        refresh = 8;
        display = 11;
        deferred = false;
        refreshCost = band->refresh;
        displayCost = band->display;
        band = nullptr;
        return work + adjust;
    }
    if (deferred) {
        deferred = false;
        decay = spec->period;
        refresh = 8;
        display = 11;
        return (count == 4 ? (spec->words == 103 ? 10148 : 11277) : count == 5 ? 9855 : 6180) + led();
    }
    int cost = base;
    if (!--decay) {
        cost += 59;
        decay = spec->period;
    }
    if (!--refresh) {
        refresh = 8;
        cost += refreshCost + led();
        if (!--display) {
            display = 12;
            cost += displayCost;
        }
    }
    return cost;
}
void Group224::sample(int64_t n, int *p) {
    // The fader is read 1570 panel ticks into its service interval.
    while ((time + 1570) * 15 < (n + 1) * spec->words * 9) {
        const int f = slot % 9;
        // Five-head and six-head panels are mutually exclusive. Reuse
        // the two spare panel clock records for F6 pickup and travel.
        chorus224::Scan pdl{f6,          extra[3].latch, extra[3].raw, extra[3].changed, extra[2].latch,
                            extra[2].raw};
        int cost;
        if (count == 5 && f == 8 && f6.work == 3) {
            f6.work = 0;
            decay = spec->period;
            refresh = 8;
            display = 11;
            cost = 3466 + 9526 + led();
        } else
            cost = f == 8 ? finish() : f == 7 ? 1915 : f == 6 ? 1945 : 1979;
        if (f >= 2 && f <= 4 && count != 6)
            cost += toneClock.poll(f - 2);
        if (f == 8 && count != 6)
            cost += toneClock.finish(decay, spec->period, refresh, display);
        if (f == 5 && count != 6)
            cost += count == 5 ? pdl.poll() : f6.poll();
        if (f == 8 && count == 5 && f6.work == 1)
            cost += led();
        if (f == 8 && count != 6)
            cost += f6.extra(decay, spec->period, refresh, display);
        if (count == 6 && (f < 3 || f == 5)) {
            cost = extra[f == 5 ? 3 : f].poll(f, step, divider, wait);
            if (cost > 1979) {
                live = {0, cost, 3508, 0, 0, 0};
                band = &live;
            }
        }
        for (int i = 0; i < 2; ++i) {
            const auto &scale = spec->sliders[i];
            if (scale.key != f)
                continue;
            auto &slider = sliders[i];
            cost = slider.idle;
            if (slider.pending) {
                slider.pending = false;
                const FaderBand *s = scale.bands;
                for (size_t j = 1; j < scale.count && scale.bands[j].from <= slider.raw; ++j)
                    ++s;
                // The first pass can miss the saved value. After pickup
                // use the new latch even on a return through the old stop.
                if (i) {
                    FaderBand timing = *s;
                    const int delta = slider.raw - secondaryLatch;
                    if (delta >= 0 && delta <= 2) {
                        cost = slider.idle = delta == 0 ? 1925 : delta == 1 ? 1957 : 1979;
                        continue;
                    }
                    secondaryLatch = slider.raw - 2 * (delta > 0);
                    const bool below = spec->secondary >= (count == 6 ? 182 : 95);
                    const bool accepted =
                        secondaryPicked ||
                        (below ? secondaryLatch >= spec->secondary : secondaryLatch <= spec->secondary);
                    slider.idle = delta > 0 ? 1979 : 1925;
                    if (accepted) {
                        if (timing.scan < 12000)
                            timing = scale.bands[below ? scale.count - 1 : 0];
                        secondaryPicked = true;
                        if (secondaryLatch != mid) {
                            mid = secondaryLatch;
                            active = 1;
                            position = mid;
                            first = false;
                            live = timing;
                            band = &live;
                            if (count == 6)
                                gains(time);
                        } else if (!band) {
                            // Pickup exactly at recall still refreshes the display.
                            // Do not discard work already queued by the first slider.
                            active = -1;
                            live = timing;
                            band = &live;
                        }
                    } else if (!band)
                        band = s;
                    cost = timing.scan;
                    continue;
                }
                if (picked) {
                    cost = pollPrimary(slider.raw);
                    s = &live;
                } else {
                    const int delta = slider.raw - latch;
                    if (delta >= 0 && delta <= 2) {
                        cost = slider.idle = delta == 0 ? 1925 : delta == 1 ? 1957 : 1979;
                        continue;
                    }
                    up = delta > 0;
                    latch = slider.raw - 2 * up;
                    cost = s->scan;
                    slider.idle = up ? 1979 : 1925;
                    first = true;
                    picked = latch <= spec->primary;
                    if (picked && cost < 12000) {
                        s = scale.bands;
                        cost = s->scan;
                    }
                }
                if (picked && cost > 1979) {
                    bass = latch;
                    position = latch;
                    active = 0;
                    band = s;
                    if (count == 6)
                        gains(time);
                } else if (!picked && !band)
                    band = s;
            }
        }
        time += cost;
        if (count == 5)
            time += pdl.tick();
        advance();
        ++slot;
    }
    int keep = 0;
    for (int i = 0; i < used; ++i) {
        auto e = queue[i];
        if (e.frame <= n)
            p[e.edge] = e.value;
        else
            queue[keep++] = e;
    }
    used = keep;
}
void Group224::gains(int64_t origin, int adjust) {
    if (band->scan < 12000)
        return;
    auto write = [&](int t, int index, int latch, int v) { post(origin + t, index, latch, v); };
    auto section = [&](int t, int index, int latch, int gain) {
        write(t, index, latch, gain);
        write(t + 207, index + 1, latch + 1, 32 - gain * gain / 32);
        write(t + 414, index + 2, latch + 2, -gain);
    };
    const int x = position;
    const int end = band->work - 745 + adjust;
    auto bitCost = [](unsigned v) {
        int cost = 0;
        for (; v; v &= v - 1)
            cost += 10;
        return cost;
    };
    if (count == 4) {
        const bool room = spec->words == 104;
        const int difference = decay224::difference(bass, mid);
        if (!first || !(room && (active ? mid : bass) == 96)) {
            int t = active ? 4844 + 16 * (difference < 0) : 4827 + 9 * (x < 8) - 16 * (difference >= 0);
            for (int i = 0; i < 2; ++i) {
                const int edge = (room ? 21 : 19) + 26 * i;
                write(t + 391 * i, edge, 41 + 52 * i, (difference < 0 ? -1 : 1) * std::abs(prior));
                write(t + 391 * i + 174, edge, 41 + 52 * i, difference);
                if (active)
                    write(t + 1307 + 255 * i, edge - 1, 40 + 52 * i, decay224::step(mid));
            }
        }
        prior = difference;
        const int combined = std::max(1, (bass + mid) / 16);
        const int left = room ? std::min(14, 3 * combined / 4) : std::min(16, 5 * combined / 4);
        const int right = room ? std::min(10, combined / 2) : left;
        for (int i = 0; i < 2; ++i) {
            section(end - (room ? 3236 + 10 * (right == 7) - 10 * (right == 4 || right == 8) : 2178) +
                        726 * i,
                    4 + 3 * i, 10 + 4 * i, left);
            section(end - 726 + 726 * i, (room ? 30 : 34) + 3 * i, (room ? 61 : 65) + 4 * i, right);
        }
    } else if (count == 6) {
        if (active) {
            const int v = decay224::step(mid);
            for (int i = 0; i < 2; ++i) {
                write(4500 + 391 * i, 35 * i, 6 + 59 * i, 32 - v);
                write(4674 + 391 * i, 35 * i + 1, 7 + 59 * i, v);
            }
            return;
        }
        if (first && x == 24)
            return;
        const int g = x / 4;
        const int gains[] = {g * 3 / 4, g * 5 / 8, g * 3 / 8};
        int t = 8342 + 112 * first + 61 * up;
        for (int i = 0; i < 6; ++i) {
            int v = std::min(26, gains[i % 3]);
            t += bitCost(v) - 5 * (gains[i % 3] > 26);
            section(t, (i < 3 ? 26 : 37) + 3 * (i % 3), 50 + 18 * (i / 3) + 4 * (i % 3), v);
            t += 1788;
        }
    } else {
        const int step = decay224::step(mid);
        if (count == 5) {
            const int u = std::max(1, (bass + mid) / 16);
            const int right = std::min(19, 3 * u / 2);
            section(end - 1774 - bitCost(right) + 5 * (3 * u / 2 > 19), 2, 19, std::min(16, 5 * u / 4));
            section(end, 5, 23, right);
            if (first && x == 85)
                return;
            const int sign = active ? 4844 + 9 * (x < 8) : 4827 + 9 * (x < 8) - 16 * (x >= 80);
            const int v = decay224::difference(bass, mid);
            write(sign, 13, 31, (v < 0 ? -1 : 1) * std::abs(prior));
            write(sign + 174, 13, 31, v);
            prior = v;
            if (active) {
                int t = 6601 + 18 * (x < 8);
                write(t, 12, 30, decay224::level(0, step));
                write(t + 1086, 14, 33, decay224::level(1, step));
                write(t + 2172, 15, 35, decay224::level(2, step));
            }
        } else {
            if (first && x == 85)
                return;
            if (!active) {
                const int detent = x / 8;
                const bool shortBank = count == 9;
                int t = 6174 + 9 * (x < 8) + 16 * (x < 80);
                for (int i = 0; i < (shortBank ? 3 : 4); ++i) {
                    int index = shortBank ? 5 + 6 * i : (i == 3 ? 34 : 7 + 6 * i);
                    int latch = i == 3 ? 59 : 22 + 7 * i;
                    const auto &curve = spec->levels[std::min(2, i)];
                    int v = curve[detent] - curve[step];
                    int cost = 1345 + 9 * (x < 8) + 16 * (v < 0);
                    if (shortBank)
                        cost +=
                            (i == 1 ? (x < 64 ? 10 : -10) : 0) - 10 * (i == 0 && x >= 128 && x < 192);
                    else if (i == 0)
                        cost += 10 * (x < 64) - 10 * (x >= 192);
                    else if (i == 1)
                        cost += 10 * (x >= 128 && x < 192);
                    else
                        cost += 10 * (x < 128) - 10 * (x >= 128 && x < 192);
                    t += cost;
                    write(t - 179, index, latch, (v < 0 ? -1 : 1) * std::abs(deltaGain[i]));
                    write(t, index, latch, v);
                    deltaGain[i] = v;
                    t += shortBank ? (i == 1 ? 1086 : 1076) : (i == 0 ? 1086 : 1096);
                }
                return;
            }
            // The mid fader raises each channel's level by the amount
            // removed from feedback when moving the bass fader down.
            const bool shortBank = count == 9;
            int t = 6207 + 18 * (x < 8) + 10 * (!shortBank && x < 64);
            for (int i = 0; i < 4; ++i) {
                const int index = shortBank ? 4 + i * 6 : (i == 3 ? 33 : 6 + i * 6);
                const int latch = i == 3 ? 58 : 21 + 7 * i;
                if (shortBank && i == 3) {
                    int gain = decay224::auxiliary(step);
                    for (int j = 0; j < 3; ++j)
                        write(t + j * (x < 64 ? 1096 : 1076), 64 + j, 87 + 2 * j, gain);
                    break;
                }
                const auto &curve = spec->levels[std::min(i, 2)];
                const int v = curve[bass / 8] - curve[step];
                write(t, index, latch,
                      (shortBank ? (i == 2 ? 23 : 25) : std::max(20, 22 - i)) + curve[step]);
                t += 1345 + (shortBank ? -10 * (i == 1) : 10 * (i >= 2));
                write(t, index + 1, latch + 1, v);
                deltaGain[i] = v;
                if (shortBank)
                    t += 1086 + (i == 1 ? 0 : (x < 64 ? 10 : -10));
                else
                    t += 1086 + 10 * (i != 0);
            }
        }
    }
}
} // namespace rg
