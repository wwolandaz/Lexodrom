#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include "envelope300.hpp"

namespace rg {
// 300L split delay. A shared source drives two separately clocked Q8
// heads. Depth is signed and measured in cells per 32768 source units.
struct Osc300Spec {
    bool sine;
    int rate, base[2], depth[2];
    int mixKey = -1, mixBase[2]{}, mixDepth[2]{};
    Envelope300::Source meter = Envelope300::Off;
    int rateDepth = 0;
    int inputEdge = 238;
    bool mixerOnly = false;
    bool cascade = false;
};
struct Osc300 {
    struct Head {
        int base = 0, target = 0, pending = 0, incoming = 0, offset = 0, step = 0;
        int q = 510, history[4] = {1, 1, 1, 1};
        int64_t crosses = 0, last = 0, prior = 0, poll = 7, change = -1;
        bool update = false, queued = false, immediate = false, followUp = false;
        int overlap = 0, early = 0;
        int linkedKey = -1, sameFrame = -1, previousBase = -1;
        int pause = 0, pauseTicks = 0, quick = 0, followKey = -1, hold = 0;
        int direction = 1, first = 1, second = 2;
        void send(int x) {
            incoming = std::clamp(x, 0, 958);
            update = true;
        }
        void pollSpeed(int64_t t, int cell) {
            // One extra frame per half-cell crossing. The first two polls
            // of a new target see crossings two frames sooner than the
            // ordinary five-frame poll. A target consumes four extra ticks.
            if (poll == change - 4)
                poll += 4;
            if (t >= 7 && t - ((poll == change || quick) ? crosses : prior) >= poll) {
                if (quick)
                    --quick;
                if (poll == change) {
                    target = pending;
                    quick = 1;
                    if (queued) {
                        change += 9;
                        pending = incoming;
                        queued = false;
                    }
                }
                const int distance = target - cell;
                const int speed = std::min(13, (std::abs(distance) + 7) / 8);
                step = distance < 0 ? -speed : speed;
                direction = distance < 0 ? -1 : 1;
                if (overlap) {
                    // One clock left, or two at long range, retains
                    // the ordinary speed calculated above.
                    // The two-frame pickup window is signed. The high
                    // boundary includes +100, the low excludes -100.
                    if (overlap == 2 && distance > -100 && distance <= 100) {
                        // When the low byte is latched on its own the
                        // preceding direction still controls rounding.
                        const int low = (5001 + early + (distance < 0 ? 0 : 7)) & 255;
                        step = low / 8 - (low >= 128 ? 32 : 0);
                    } else if (overlap == 3)
                        step = distance < 0 ? -13 : 13;
                    else if (overlap >= 4) {
                        const int delta = early - cell;
                        const int v = std::min(13, (std::abs(delta) + 7) / 8);
                        step = delta < 0 ? -v : v;
                        direction = delta < 0 ? -1 : 1;
                    }
                    if (immediate) {
                        target = early;
                        immediate = false;
                    }
                    overlap = 0;
                }
                poll += 5;
            }
        }
        struct Edges {
            int first, adjacent, second, other, a, b;
        };
        void move(const Edges &edges, int *p) {
            prior = last;
            last = crosses;
            const bool skip = hold > 0 && hold < 4;
            if (hold)
                --hold;
            if (pause > 0 && pause <= pauseTicks) {
                --pause;
                return;
            }
            if (pause)
                --pause;
            if (step && !skip) {
                const int old = q;
                q += step;
                // The fractional phase and the direction of the carry
                // are separate. They can disagree during a close edit.
                if ((old ^ q) & 128) {
                    ++crosses;
                    if (bool(q & 128) == (direction < 0)) {
                        first += direction;
                        p[edges.first] = 5002 + first;
                        p[edges.adjacent] = p[edges.first] - 1;
                    } else {
                        second += direction;
                        p[edges.second] = 5967 + second;
                        p[edges.other] = p[edges.second] - 1;
                    }
                }
                q = first * 256 + (q & 255);
                p[edges.a] = (q & 255) - 255;
                p[edges.b] = ((q + 128) & 255) - 255;
            }
        }
        // Observed range of low address codes that avoid the long pause.
        static bool shortPickup(int value) {
            const int low = (5001 + value) & 255;
            return low >= 38 && low <= 43;
        }
        // A second edit on a poll may replace, rather than queue behind,
        // the first target. Coordinates are in cells of the first tap.
        int interruptedCell(int key) const {
            if (key >= 52)
                return (key == 52 || key == 58 ? 33361 : 33359) - 5002;
            const int local = key % 24;
            if (local == 19 || local == 20)
                return (local == 19 ? 558 : 560) - 5002;
            // FBD only replaces the low part of the pending address.
            const int page = (pending + 5001) & ~255;
            return page + (local == 1 ? 14 : 6) - 5002;
        }
        void finishShort(int64_t now, int replacement) {
            const int low = (pending + 5001) & 255;
            if (low == 38)
                pending = replacement;
            change = poll = now + 9 + (low == 42);
            update = queued = false;
        }
        void dispatch(int64_t now) {
            // A following mixer write advances an outstanding target.
            // At the poll boundary there may be a three-frame hold.
            // One or two clocks later a different tap can be selected.
            const auto gap = change - 9 - now;
            if (update && followUp && (gap == 0 || gap == -2)) {
                pending = incoming;
                update = followUp = false;
                followKey = linkedKey;
            }
            if (followKey >= 0) {
                if (update)
                    followUp = true;
                else if (gap > 0 && gap <= 5) {
                    incoming = pending;
                    followUp = update = true;
                } else if (gap == 0 && shortPickup(pending)) {
                    finishShort(now, interruptedCell(followKey));
                } else if (gap == 0) {
                    hold = 4 + int((((q + step) ^ q) & 128) != 0);
                    ++change;
                    ++poll;
                } else if (gap == -1 || gap == -2) {
                    pending = gap == -1 ? 1 - 5002 : interruptedCell(followKey);
                }
                followKey = -1;
            }
            if (update) {
                if (sameFrame >= 0) {
                    const int gap = int(1 + ((poll - now - 1) % 5 + 5) % 5);
                    if (gap >= 2) {
                        quick = 1;
                        overlap = gap;
                        early = sameFrame;
                    }
                    sameFrame = -1;
                }
                immediate = followUp;
                followUp = false;
                if (immediate) {
                    if (poll == change)
                        target = pending;
                    else if (overlap)
                        target = early;
                    early = incoming;
                    overlap = 1 + int(((poll - now - 1) % 5 + 5) % 5);
                    if (overlap == 1 && poll - now > 1) {
                        target = early;
                        immediate = false;
                        overlap = 0;
                    }
                    // The next three polls use the latest half-cell count.
                    quick = 3;
                    change = -1;
                    queued = false;
                    update = false;
                    return;
                }
                // A target already in the final poll cannot be withdrawn.
                if (poll == change && change - now == 7)
                    pending = incoming;
                else if (poll == change && change - now <= 5)
                    queued = true;
                else {
                    if (gap >= 2 && gap <= 5) {
                        quick = 1;
                        overlap = int(gap);
                        early = pending;
                    }
                    if (!gap) {
                        // Two delay writes straddle the same poll. Movement
                        // resumes at the old speed before the next pickup.
                        if (shortPickup(pending)) {
                            finishShort(now, incoming);
                            return;
                        }
                        const int low = (pending + 5001) & 255;
                        pauseTicks = 136 + int(low >= 38 && low < 166);
                        const bool crossing = ((q + step) ^ q) & 128;
                        pause = pauseTicks + 1 + int(crossing);
                        change = poll = now + pauseTicks + 7;
                        pending = incoming;
                        update = queued = false;
                        return;
                    }
                    change = now + 10 + ((poll - now - 1) % 5 + 5) % 5;
                    pending = incoming;
                    queued = false;
                }
                update = false;
            }
        }
        void advance(int64_t t, const Edges &edges, int *p) {
            if (t == 2)
                p[edges.b] = -129;
            const int slot = int(t & 3);
            pollSpeed(t, history[slot]);
            move(edges, p);
            history[slot] = first;
            dispatch(t - crosses);
            previousBase = -1;
        }
    } head[2];
    // Q15 equal-power pan. Interpolate the signed slope with integer
    // truncation towards zero before multiplying by the input level.
    static int gain(int x, bool rising) {
        if (!x || x == 127)
            return ((x == 127) == rising) ? 32768 : 0;
        static constexpr int anchors[] = {0, 6392, 12540, 18205, 23170, 27245, 30273, 32138, 32767};
        const int i = rising ? x / 16 : 8 - x / 16;
        const int j = i + (rising ? 1 : -1);
        return anchors[i] + (anchors[j] - anchors[i]) * (x % 16) / 16;
    }
    static int amplitude(int x) {
        if (!x)
            return 0;
        const int db = x - 25 + std::min(0, x - 15) + std::min(0, x - 8);
        // The three lower rounding boundaries were measured on both inputs.
        const int value = int(std::round(256 * std::pow(10., db / 20.)));
        return value - int(x == 10 || x == 12 || x == 21);
    }
    static void pan(int key, int x, int *p, int level = 25, int inputEdge = 238) {
        if (key < 52) {
            const int edge = key == 19 ? 158 : key == 20 ? 166 : key == 43 ? 162 : 168;
            p[edge] = std::min(255, gain(x, true) / 128);
            p[edge + 20] = std::min(255, gain(x, false) / 128);
        } else {
            // In the input mixer, codes above 251 select unity.
            const int lane = key - 52;
            for (int j = 0; j < 2; ++j) {
                const int index = inputEdge + lane * 2 + 6 * j;
                const int value = gain(x, j != lane) * amplitude(level) / 32768;
                p[index] = value > 251 ? 0 : value;
                p[index + 1] = int(value > 251);
            }
        }
    }
    Envelope300 envelope;
    int baseRate = 0, pendingRate = -1;
    int phase = 0, rate = 0, previous = -1, divider = 0;
    int mix[2]{}, mod[2]{}, level[2]{25, 25};
    bool changed = false;
    int64_t busyAfter = 0, delayUntil = 0;
    void defer(int64_t edit, int release) {
        // sample() advances the head for the preceding frame. The
        // controller can already poll a released mailbox on that frame.
        busyAfter = edit;
        delayUntil = edit + release;
    }
    void init(const Osc300Spec &s) {
        baseRate = rate = s.rate;
        std::copy_n(s.mixBase, 2, mix);
        for (int l = 0; l < 2; ++l)
            head[l].base = head[l].target = s.base[l];
    }
    static int increment(int rate, bool sine) {
        return sine ? (rate * 2048 + 62) / 125 : (rate * 65536 + 1562) / 3125;
    }
    static int shape(int phase, bool sine) {
        if (sine)
            return int(63.75 + 63.5 * std::sin((phase / 64) * 3.14159265358979323846 / 400));
        const int u = phase / 256;
        return std::min(u, 255 - u);
    }
    static int offset(int depth, int level) {
        const int v = depth * level;
        return v / 32768 - (v < 0 && v % 32768);
    }
    // Relative frame of the next automatic controller write. A 125 Hz
    // update can leave the pan position unchanged at a slow LFO rate.
    int nextWrite(const Osc300Spec &s, int64_t tick) const {
        if ((!s.mixerOnly && !s.cascade) || !rate)
            return -1;
        int next = phase, velocity = rate;
        int at = int((96 - tick % 96) % 96) + 96 * (3 - divider);
        const auto &h = head[1];
        int old[2] = {mod[0], mod[1]};
        if (s.cascade)
            old[0] = h.offset;
        // A tick at the edit boundary belongs to the preceding audio
        // frame. Advance the source, but only count subsequent changes.
        if (!tick)
            at += 96;
        for (; at < 8192; at += 384) {
            next = (next + increment(velocity, s.sine)) % (s.sine ? 51200 : 65536);
            const int value = shape(next, s.sine);
            for (int i = 0; i < (s.cascade ? 1 : 2); ++i) {
                const int pos = s.cascade ? h.base : mix[i];
                const int maximum = s.cascade ? 959 : 127;
                const int delta = offset(s.cascade ? s.depth[1] : s.mixDepth[i], value);
                if (at && std::clamp(pos + delta, 0, maximum) != std::clamp(pos + old[i], 0, maximum))
                    return at - 1;
                old[i] = delta;
            }
            if (s.cascade)
                velocity = std::clamp(baseRate + offset(s.rateDepth, value), 0, 249);
        }
        return -1;
    }
    void apply(const Osc300Spec &s, int level) {
        if (s.cascade && s.rateDepth)
            rate = std::clamp(baseRate + offset(s.rateDepth, level), 0, 249);
        bool follow[2]{};
        if (s.mixKey >= 0) {
            for (int j = 0; j < 2; ++j) {
                const int old = std::clamp(mix[j] + mod[j], 0, 127);
                mod[j] = offset(s.mixDepth[j], level);
                if (old != std::clamp(mix[j] + mod[j], 0, 127))
                    follow[s.mixKey == 19 ? 0 : j] = true;
            }
            changed = true;
        }
        for (int l = 0; l < 2; ++l)
            if (s.depth[l]) {
                auto &h = head[l];
                const int source = s.meter == Envelope300::CrossDelay ? envelope.level[1 - l] : level;
                const int delta = offset(s.depth[l], source);
                const int base = h.previousBase < 0 ? h.base : h.previousBase;
                const int old = std::clamp(base + h.offset, 0, 959);
                h.offset = delta;
                const int value = std::clamp(h.base + delta, 0, 959);
                const int first = std::clamp(base + delta, 0, 959);
                // The source sees the original base immediately before a
                // simultaneous panel change. Keep both targets for dispatch.
                if (h.previousBase >= 0 && first != old)
                    h.sameFrame = std::min(first, 958);
                if (old != value || h.previousBase >= 0) {
                    h.send(value);
                    h.followUp = follow[l] && h.previousBase < 0;
                    h.linkedKey = s.mixKey == 19 ? 20 : s.mixKey + l;
                }
            }
    }
    int effectiveRate(const Osc300Spec &s) const {
        const int source = s.cascade ? std::max(0, previous) : envelope.level[0];
        return std::clamp(baseRate + offset(s.rateDepth, source), 0, 249);
    }
    void edit(const Osc300Spec &s, int key, int x) {
        if (s.mixKey >= 0 && (key == s.mixKey || key == s.mixKey + 1)) {
            mix[key - s.mixKey] = x;
            changed = true;
        } else if (key == 60) {
            pendingRate = x;
        } else {
            auto &h = head[key == 24];
            h.previousBase = h.base;
            h.base = x;
            h.send(x + h.offset);
        }
    }
    void sample(const Osc300Spec &s, int64_t tick, int *p) {
        if (!tick)
            return;
        const auto frame = tick - 1;
        if (tick % 96 == 0 && rate && ++divider == 4) {
            divider = 0;
            phase = (phase + increment(rate, s.sine)) % (s.sine ? 51200 : 65536);
            const int level = shape(phase, s.sine);
            if (level != previous)
                apply(s, level);
            previous = level;
        }
        // The 32nd timer poll reads the preceding 3072 stereo outputs
        // after advancing the oscillator at its old rate.
        if (s.meter != Envelope300::Off && tick % 3072 == 0) {
            envelope.read();
            if (s.meter == Envelope300::CrossDelay)
                apply(s, 0);
            else
                rate = effectiveRate(s);
        }
        // Panel writes at a timer boundary follow the preceding output.
        if (pendingRate >= 0) {
            baseRate = pendingRate;
            pendingRate = -1;
            rate = effectiveRate(s);
            if (!rate)
                apply(s, 0);
        }
        if (changed) {
            for (int i = 0; i < 2; ++i)
                pan(s.mixKey + i, std::clamp(mix[i] + mod[i], 0, 127), p, level[i], s.inputEdge);
            changed = false;
        }
        if (s.mixerOnly)
            return;
        if (s.cascade) {
            // Pending commands coalesce while RT/diffusion owns the
            // controller. The head keeps moving toward its old target.
            const bool waiting = tick > busyAfter && tick < delayUntil && head[1].update;
            if (waiting)
                head[1].update = false;
            head[1].advance(frame, {3, 11, 30, 39, 24, 58}, p);
            if (waiting)
                head[1].update = true;
        } else
            for (int l = 0; l < 2; ++l)
                head[l].advance(frame, {2 + l, 12 + l, 28 + l, 38 + l, 24 + 2 * l, 50 + 2 * l}, p);
    }
};
} // namespace rg
