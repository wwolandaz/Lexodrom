#include "rt_scale.hpp"
#include "laws.hpp"
#include <algorithm>
namespace rg {
// Room scale in calibrated control units. The two half steps alternate.
static int roomScale(int size) {
    return 16 + 4 * size + size / 2;
}
int Decay::interval(int size, int amount) {
    const int metres = roomScale(size) / 10;
    const int slope = (8 * metres + 2) / 3;
    return amount ? (30 * metres - slope * amount) / 10 : 0;
}
int Decay::duration(int size, int mid, int dco) {
    // 480L/300L RT table. Host lookup is duration[rt] * size / 160.
    // Detector length uses the same 64 times, scaled by room size / 16000.
    return (dco >= 10 ? 160 : roomScale(size)) * rtTime(mid) / 16000;
}
struct Latency {
    int left, right, transfer, busy, residue;
};
#include "generated/latency.inc"
// The host has a 1000-interrupt maintenance cycle. Each class has five
// possible idle phases. Two peak comparisons select the exit latency.
static int activity(int job, int offset, bool earlyDisplay) {
    int j = job % 500, k = (j + offset) % 500;
    // A 25-slot control scan overlaps the two display refreshes.
    // Defer the secondary scan while the display transaction is active.
    int late = offset >= 16 ? 25 : 0;
    const bool overlap = offset >= 13 && offset <= 17;
    if (k % 25 == 2) {
        // The main scan takes priority over the display transaction.
        if (overlap && k == 402)
            return 3;
        if (overlap && k == 427)
            return 1;
        if (offset >= 24 && (k % 250 >= 27 && k % 250 < 100))
            k = (k + 475) % 500;
        if (k == 427 + late)
            return 1;
        if (k == 52 || k == 202 + late || k == 302 || k == 452 + late)
            return 2;
        if (k == 177 + late)
            return 3;
        return k == 27 || k == 277 || k == 402 + late ? 4 : 5;
    }
    if (offset >= 24 && j % 250 == 46)
        return 6;
    if (!offset && (k == 46 || k == 296))
        return 6;
    if (k == 418 && offset >= 12)
        return 6;
    if (k == 443 && offset == 12)
        return 6;
    // The second poll is deferred while the display service is busy.
    if (j == 430 && offset >= 14 && offset <= 21)
        return 6;
    if (j == 453 && offset >= 16 && offset <= 22)
        return 6;
    if (offset == 13 && j == 431)
        return 6;
    if (late && j == 203)
        return 6;
    if (k % 25 == 18 && (k != 443 || !overlap) && (k != 43 || offset > 14) &&
        (k % 250 != 68 || offset < 24) && (k != 193 + late || (offset && !late)) &&
        (k != 293 || offset > 14) && k != 418 + late && k != 443 + late)
        return 6;
    if (j == 29 || j == 279)
        return 7 + (j == 279);
    if (j == 30 || j == 280)
        return 9 + (j == 280);
    if (j == 187 - int(earlyDisplay))
        return 11;
    if (j == 437 - int(earlyDisplay))
        return 12;
    if (j == 410 && offset == 18)
        return 13 + (job >= 500);
    if (j == 415 && offset == 13)
        return 15 + (job >= 500);
    if (j == 409 || j == 414)
        return 13 + 2 * (j == 414) + (job >= 500);
    return 0;
}
void Decay::reset(const ClockPhase &c) {
    skew = c.skew;
    earlyDisplay = c.earlyDisplay;
    origin = c.origin;
    deadline = c.deadline;
    fraction = c.fraction;
    phase = c.idlePhase;
    maintenance = c.maintenance;
    t = c.firstPoll;
    idle = c.idle;
    remaining = c.remaining - (idle == 0);
    divider = c.divider;
}
int64_t Decay::slaveTime(int64_t cycles) const {
    if (!refresh && maintenance == 14 && phase == 1 && (group == 7 || group == 8))
        cycles -= 2;
    return origin + (cycles * 12 + fraction) / 25;
}
// Coincident service returns. An uninterrupted idle cycle always
// takes 74 clocks and a complete idle quantum contains seven cycles.
// Store the displacement modulo 518 and the phase on re-entering idle.
struct Return480 {
    int carry, phase;
};
static bool overlapExit(int shift, int group, int phase, int load, int job, Return480 &end) {
    if (load > 1)
        return false;
    if (shift == 14 && group == 8 && phase == 1) {
        end = load ? Return480{-22, 0} : Return480{14, 2};
        return true;
    }
    if (shift >= 13 && shift <= 14) {
        if (group == 1) {
            if (!load && phase == 1)
                end = {-30, 0};
            else if (load && phase == 4)
                end = {-4, 0};
            else if (load && phase == 1)
                end = {10, 3};
            else
                return false;
            return true;
        }
        if (group == 12) {
            if (!load && (phase == 3 || phase == 4 || phase == 0))
                end = {phase == 0 ? 24 : 34 + 20 * (phase == 3), 0};
            else if (load && (phase == 4 || phase == 1))
                end = {0, phase == 4 ? 3 : 0};
            else
                return false;
            return true;
        }
    }
    if (shift >= 13 && shift <= 17 && group >= 15) {
        const int late = group - 15;
        if (!load && (phase == 0 || phase == 4))
            end = {38 + 10 * (phase == 4) - 34 * late, 2 + 2 * late};
        else if (!load && phase == 1)
            end = {-44 + 8 * late, 3};
        else if (load && (phase == 0 || phase == 4))
            end = {-28 + 10 * (phase == 4) + 8 * late, 3};
        else if (load && phase == 3)
            end = {-10 - 24 * late, 2 - 2 * late};
        else
            return false;
        return true;
    }
    if (shift == 22 && group == 1 && job == 430) {
        end = load ? Return480{8, 2} : phase == 1 ? Return480{14, 4} : Return480{-30, 0};
        return true;
    }
    if (shift == 22 && group == 2 && (job == 30 || job == 280)) {
        end = {26 + 2 * (job == 280) + 70 * load, job == 280 ? 1 : 4};
        return true;
    }
    if (shift == 24 && group == 2 && (job == 203 || job == 453)) {
        end = load ? (phase == 1 ? Return480{-22, 1} : Return480{20, 2})
                   : Return480{phase == 3 ? -18 : 6, 3};
        return true;
    }
    return false;
}
// Some display scans consume one more host quantum before the
// peak reads. The read and the subsequent publication are distinct.
static int peakClock(int offset, int job, int phase, int stage, int ordinary) {
    const int slot = (job + 499) % 500;
    // At scan offset 9 the display shares the meter transaction.
    if (offset == 9 && slot == 409 && phase == 1)
        return 1552;
    if (offset == 22) {
        if (slot == 30)
            return stage < 2 ? 1552 : 2066;
        if (slot == 280)
            return stage < 2 ? 1546 : 2074;
        if (slot == 430)
            return phase == 1 ? 1556 : stage ? 1550 : 1032;
    }
    if (offset == 24 && (slot == 203 || slot == 453)) {
        if (phase == 4)
            return stage ? 1550 : 1032;
        if (phase == 3)
            return stage ? 1554 : 1028;
        if (phase == 1)
            return 1556;
    }
    return ordinary;
}
void Decay::diffusion(const Diffuser480 &r) {
    if (!(depth % 10) || (r.count != 8 && r.count != 12))
        return;
    // Replace a pending target from the gain currently visible to the
    // graph. Time already spent by this controller stays charged.
    waitingPairs = r.count / 4;
    dif.prepare(r, secondary, frame);
    if (secondary)
        return;
    const int late = int(timer - deadline + 15968);
    const auto panel = RefreshCost::estimate(maintenance, late, waitingPairs);
    panelPhase = int((timer + panel.carry) % 518);
    nextRefresh = panel.displayStart;
    nextSkew = panel.shift;
    // Publish after the refresh transaction. Allow at least one scan.
    int wait = (31 + 250 - (job + 999) % 250) % 250;
    if (wait < 12)
        wait += 250;
    scanReturn = (job + 999 + wait) % 1000;
}
// A late secondary poll can run into the next scan.
static bool overlapsScan(int offset, int refresh, int job) {
    const int slot = (job + 249) % 250;
    return (offset == 21 && refresh == 240 && slot == 6) || (offset == 24 && refresh && slot == 3);
}
void Decay::begin() {
    static constexpr int idleCost[] = {20, 12, 12, 20, 10};
    int budget = 0;
    if (stage == 2) {
        Return480 end;
        const int offset = refresh ? scanSkew : maintenance;
        bool calibrated = true;
        if (refresh && offset == 9 && (group == 13 || group == 14) && phase == 1 && load <= 1) {
            end = {load ? 98 : 20 + 8 * (group == 14), 1};
        } else if (midScanPending && group == 2 && !load) {
            midScanPending = false;
            end = {phase == 3 ? 90 : phase == 4 ? 70 : 60, phase == 1 ? 4 : 3};
        } else if (overlapsScan(offset, refresh, job) && load <= 1) {
            if (offset == 21)
                end = load ? Return480{8, 2} : Return480{-30, 0};
            else
                end = load ? Return480{20, 2} : Return480{-28, 4};
        } else if (refresh && (group == 9 || group == 10) && load <= 1) {
            static constexpr int closeCost[] = {18, 72, 60, 48, 28};
            const bool second = group == 10;
            end = {closeCost[phase] - 6 * second, second ? 0 : 4};
            // A nonempty meter report overlaps the end of either display
            // cycle. The first half returns through the same idle stage.
            if (load && second)
                end = phase == 1 ? Return480{8, 1} : Return480{92, 0};
            if (load && !second && (phase == 1 || phase == 4))
                end = {phase == 1 ? -6 : 98, 4};
        } else {
            calibrated = !(refresh && group == 8) &&
                         overlapExit(offset, group, phase, load, (job + 499) % 500, end);
        }
        if (calibrated) {
            timer += end.carry;
            timer += 518 * ((deadline - timer + 517) / 518);
            phase = end.phase;
        } else {
            auto &slot = schedule[group][phase][load];
            timer += slot.busy;
            budget = slot.residue;
            // The panel scan can coincide with the display service.
            // The overlap saves 32 host clocks. In idle phase 1 only
            // two precede the transfer. The other 30 are in the remainder.
            if (!refresh && maintenance == 14 && (group == 7 || group == 8)) {
                const int carry = phase == 1 ? 30 : 0;
                timer -= 32 - carry;
                budget -= carry;
            }
            phase = group ? 0 : phase ? 4 : 0;
        }
    }
    while (timer < deadline) {
        budget += idleCost[phase];
        phase = (phase + 1) % 5;
        if (budget >= 512) {
            timer += budget;
            budget = 0;
        }
    }
    if (job == scanReturn) {
        timer = deadline + (panelPhase + 518 - deadline % 518) % 518;
        phase = returnPhase;
        returnPhase = 0;
        refresh = nextRefresh;
        midScanPending = refresh > 0 && refresh < 100;
        scanSkew = nextSkew;
        scanReturn = -1;
    }
    deadline += 15968;
    group = refresh ? editedActivity(job, scanSkew, refresh, earlyDisplay, maintenance)
                    : activity(job, maintenance, earlyDisplay);
    job = (job + 1) % 1000;
    stage = load = 0;
    const int offset = refresh ? scanSkew : maintenance;
    const int left = overlapsScan(offset, refresh, job)
                         ? 1032
                         : peakClock(offset, job, phase, 0, schedule[group][phase][0].left);
    nextRead = slaveTime(timer + left);
}
void Decay::configure(int mid, int dco, int room) {
    bool initial = rt < 0;
    rt = mid;
    depth = dco;
    size = room;
    recovery = interval(size, dco % 10);

    // A zero duration saturates the 16-bit decrement. Its 16 set
    // bits also account for 350 extra clocks on each eighth poll.
    const int length = duration(size, mid, dco);
    drop = length ? 49152 / length : 65535;
    // At minimum RT the nominal gain is zero. A downward
    // correction reaches the lower rail, recovery returns to zero.
    ceiling = 8 * std::clamp(mid, 0, 16);
    if (edit.queued && edit.recovery.limit == ceiling)
        return;
    gain = ceiling;
    if (initial) {
        begin();
        return;
    }
    // Reset the detector's branch gains together with the RT-dependent
    // feedback. The other six, fixed gains are handled by Panel.
    for (int j = 0; j < 6; ++j) {
        pending[j] = (j & 1) ? -gain : gain / 2;
        due[j] = frame;
    }
    mode = previous = maximum = peak = 0;
    active = false;
    period = counter = 1;
}
// Mantissa thresholds and shift count jointly determine the logarithmic
// reading and the time until the next detector poll.
int Decay::level(int x) {
    int mantissa = (x == 1 ? 0 : x) * 256 + 2;
    int exponent = 0;
    do {
        mantissa *= 2;
        ++exponent;
    } while (mantissa < 65536);
    int residual = mantissa - 65536 - 49;
    int a = 3 - 16 * exponent;
    t += 67 + 4 * (x == 1) + 28 * exponent;
    if (residual >= 0) {
        a += 4;
        residual -= 57;
        t += 42;
        if (residual >= 0) {
            residual -= 68;
            t += 35;
            if (residual >= 0) {
                a += 4;
                t += 7;
            }
        }
    }
    bool upper = residual < 0 || residual >= 29;
    t += upper ? 47 : 36;
    return (a + 2 * upper) & 255;
}
void Decay::set(int state, int interval, int delta) {
    mode = state;
    period = counter = interval;
    step = delta;
    active = true;
}
void Decay::detect() {
    previous = maximum;
    maximum = 0;
    int v = level(previous), top = peak / 256;
    bool recover = v >= top && mode;
    if (v >= top) {
        peak = v * 256;
        top = v;
        if (recover) {
            set(v >= 128 ? 0 : 2, 1, v >= 128 ? 16 : 1);
            t += v >= 128 ? 227 : 247;
        } else
            t += 120;
    } else
        t += 56;
    if (!recover) {
        // At the smallest sizes even nonzero depth can quantize to a
        // zero recovery interval. In that case the branch stays parked.
        if (!recovery || top - v < 22)
            t += 83;
        else if (mode == 1)
            t += 107;
        else {
            int jump = top - history[cursor];
            set(1, jump >= 24 ? 6 : recovery, -1);
            t += jump < 0 ? 224 : jump < 24 ? 241 : 274;
        }
        history[cursor] = top;
        cursor = (cursor + 1) % 11;
        t += 267;
    }
    if (!--divider) {
        divider = 8;
        int ones = 0;
        for (int x = drop; x; x &= x - 1)
            ++ones;
        t += 2154 + 25 * ones + 10 * (peak < drop);
        peak = std::max(0, peak - drop);
    } else
        t += 32;
    t += 297;
}
void Decay::service() {
    bool update = !--counter;
    if (update)
        counter = period;
    if (!update || !active) {
        t += update ? 113 : 66;
        idle = 18;
        return;
    }
    int before = gain;
    gain += step;
    active = gain >= 24 && gain < ceiling;
    gain = step < 0 ? std::max(24, gain) : std::min(gain, ceiling);
    int stride = step < 0 ? (active ? 397 : 371) : (active ? 379 : 363);
    t += 108 + (step < 0 ? (active ? 412 : 406) : (active ? 394 : 398));
    // Latch positions in the 80-cycle audio period. The two layouts
    // use the same six gain values and different read positions.
    static constexpr int hall[] = {65, 67, 77, 79, 3, 5};
    static constexpr int room[] = {69, 71, 15, 17, 75, 77};
    static constexpr int secondHall[] = {63, 65, 75, 77, 1, 3};
    static constexpr int secondRoom[] = {67, 69, 13, 15, 73, 75};
    const auto *latch = secondary ? (skew ? secondHall : secondRoom) : (skew ? hall : room);
    for (int j = 0; j < 6; ++j) {
        if (j)
            t += stride + 8 * !(j & 1);
        // Only a departure from the zero rail shortens the gain path.
        // A clamped recovery from zero to zero takes its full duration.
        if (!before && gain)
            t -= 14;
        int scale = (j & 1) ? -1 : 2;
        if (gain / scale == before / scale)
            continue;
        due[j] = (t + 4 + 161 - latch[j]) / 80;
        pending[j] = gain / scale;
    }
    t += active ? 148 : 128;
}
void Decay::advance(int64_t end) {
    while (t < end) {
        while (waitingPairs && dif.interrupt < waitingPairs &&
               t + 10 >= dif.origin + dif.pairs[dif.interrupt].accepted) {
            const int work = dif.pairs[dif.interrupt++].work;
            dif.paid += work;
            t += work;
        }

        // A request interrupts the current poll. Count it once even when
        // the two peak reads straddle an audio boundary.
        while (edit.queued && edit.interrupt < 3 &&
               t + 10 >= edit.origin + edit.messages.accepted[edit.interrupt]) {
            int ticks = edit.plan.work[edit.interrupt++];
            t += ticks;
            edit.paid += ticks;
        }
        if (t >= end)
            break;
        if (partial < 0)
            partial = ports[0];
        // An interrupt accepted between the two peak reads delays
        // the right channel. The left channel is already latched.
        if (waitingPairs && dif.interrupt < waitingPairs &&
            t + 17 >= dif.origin + dif.pairs[dif.interrupt].accepted) {
            int work = dif.pairs[dif.interrupt++].work;
            dif.paid += work;
            t += work;
        }
        if (t + 17 >= end)
            break;
        int64_t before = t;
        int x = std::max(partial, ports[1]);
        t += 76 + 4 * (partial > ports[1]);
        partial = -1;
        if (x > maximum) {
            maximum = x;
            if (!mode)
                t += 87;
            else if (x <= previous)
                t += 109;
            else if (int v = level(x); v < peak / 256)
                t += 171;
            else {
                t += 290;
                peak = v * 256;
                set(0, 1, 16);
            }
        }
        if (slow) {
            slow = false;
            detect();
            if (waitingPairs && dif.schedule(int(t + 10 - dif.origin - dif.paid))) {
                t = dif.origin + dif.release - 10;
                waitingPairs = 0;
                dif.running = dif.advance();
            }
            if (edit.queued && edit.plan.schedule(int(before + 10 - edit.origin - edit.paid),
                                                  int(t - before), edit.messages)) {
                edit.queued = false;
                edit.running = edit.cursor.advance(edit.plan, edit.messages);
                edit.restarting = true;
                t = edit.origin + edit.plan.release - 10;
                mode = previous = maximum = peak = 0;
                active = false;
                period = counter = 1;
            }
            continue;
        }
        if (edit.restarting) {
            int offsets[6];
            const int duration = edit.recovery.step(offsets);
            const int extra = int(t - before) - 76;
            for (int j = 0; j < 6; ++j) {
                int latch = (skew ? (j < 2   ? 65
                                     : j < 4 ? 77
                                             : 3)
                                  : (j < 2   ? 69
                                     : j < 4 ? 15
                                             : 75)) +
                            2 * (j & 1) - 2 * secondary;
                due[j] = (before + 10 + extra + offsets[j] + 161 - latch) / 80;
                pending[j] = (j & 1) ? -edit.recovery.full : edit.recovery.half;
            }
            gain = edit.recovery.full;
            edit.restarting = !edit.recovery.done;
            t = before + extra + duration;
            --remaining;
            continue;
        }
        if (idle) {
            if (--idle) {
                t += 52;
                continue;
            }
            t += 24;
        } else {
            service();
            if (idle)
                continue;
        }
        slow = !--remaining;
        if (slow)
            remaining = 15;
        t += slow ? 75 : 48;
    }
}
int64_t Decay::sample(const Model &m, int *p, int left, int right) {
    // A new scan can end on the previous scan's last latch frame.
    // Publish that gain before reusing the slot for a later update.
    for (int j = 0; j < m.detectorCount; ++j)
        if (due[j] == frame)
            p[m.detector[j]] = pending[j];
    if (edit.running)
        edit.publish(frame, p);
    if (dif.running)
        dif.publish(frame, p);
    int64_t delivered = -1;
    while ((nextRead - 1) / 80 <= frame) {
        auto row = schedule[group][phase];
        if (stage < 2) {
            int ch = stage++;
            block[ch] = peaks[ch];
            peaks[ch] = 0;
            if (block[ch] > high[ch]) {
                high[ch] = block[ch];
                load |= 1 << ch;
            }
            const int offset = refresh ? scanSkew : maintenance;
            const bool overlap = overlapsScan(offset, refresh, job);
            if (!ch)
                nextRead = slaveTime(
                    timer + (overlap ? 1550 : peakClock(offset, job, phase, 1, row[load + 1].right)));
            else {
                load += block[0] || block[1];
                const int transfer =
                    overlap ? 1550 : peakClock(offset, job, phase, 2, row[load].transfer);
                nextRead = slaveTime(timer + transfer);
                secondDelivery = load ? publishSecond(transfer) : -1;
            }
        } else {
            delivered = nextRead;
            advance(nextRead + skew);
            std::copy_n(block, 2, ports);
            begin();
        }
    }
    advance(frame * 80 + 12);
    peaks[0] = std::max(peaks[0], left >> 9);
    peaks[1] = std::max(peaks[1], right >> 9);
    ++frame;
    return delivered;
}
} // namespace rg
