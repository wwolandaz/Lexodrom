#pragma once
#include <cstdint>
#include <cstdlib>
#include <algorithm>
namespace rg {

// 300L diffuser gain pairs. The negative path has half the resolution.
// Scheduler times below are aggregate measurements of control work, in
// 192 ticks per audio frame. No reference DSP writes enter the model.
struct Diffusion300 {
    static int gain(int x) { return 6144 * x / 25; } // Q8, 0.96 per detent

    // Offset of each gain request relative to the panel edit, then its
    // notification. Stereo plates interleave pairs from the two channels.
    struct Request {
        int ready, notify;
    };
    static Request request(bool plate, int lane, int i) {
        if (!plate) {
            if (lane)
                return {28 + (3 + 101 * i) / 4, 31 + 25 * i};
            int t = 29 + 51 * i / 2;
            return {t, t + 2};
        }
        int pair = i / 2, odd = i % 2;
        if (!lane) {
            int t = 29 + (203 * pair + 51 * odd) / 2;
            return {t, t + 2};
        }
        return {79 + (2 + 304 * pair + 76 * odd) / 3, 82 + 203 * pair / 2 + 25 * odd};
    }
    struct Ramp {
        int remaining, setup, work, finish;
        Ramp(int from, int target, int i) {
            const bool full = i % 2;
            int start = from / (full ? 128 : 256) * (full ? 128 : 256);
            int distance = std::abs(target - start);
            int step = (distance / 64) | 1;
            remaining = (distance + step - 1) / step;
            const bool rising = target > start;
            setup = 1587 + 109 * i - 9 * full - 12 * (i != 0) - 25 * rising;
            work = 706 - 3 * full - 34 * rising;
            finish = target ? 2 * rising - 7 : 105 + 7 * full;
        }
        int next() {
            if (!remaining)
                return 287; // finished slots until the last ramp
            return work + (--remaining ? 0 : finish);
        }
    };

    // Accumulate only the excess over a free-running diffuser. The old
    // reverb tail remains in the graph. An isolated edit costs a bounded
    // number of control scans, independent of the elapsed audio time.
    static int displacement(int64_t elapsed, int limit, int period, int stages, int lane, int previous,
                            int value, int pan = -1, int *release = nullptr) {
        const bool plate = limit == 128;
        const int count = plate ? 6 : 4;
        const int from = gain(previous), target = gain(value);
        Ramp ramps[] = {{from, target, 0}, {from, target, 1}, {from, target, 2},
                        {from, target, 3}, {from, target, 4}, {from, target, 5}};
        const int span = (2 * limit + 1) * period + 6;
        int phase = int(elapsed % span);
        int stage = int(elapsed / span % (2 * stages));
        int pass = phase / period;
        if (pass > 2 * limit)
            pass = 2 * limit;
        int frame = 1 + period * pass - phase, divider = (period - 2) / 3;
        int used = 0, loss = 0;
        bool running = false;
        while (used < count || running) {
            int sweep = 0;
            if (--divider == 0) {
                divider = (period - 2) / 3;
                ++pass;
                const bool reverse = stage >= stages;
                sweep = (pass <= limit) != reverse ? 460 : 463;
                if (pass > 2 * limit) {
                    stage = (stage + 1) % (2 * stages);
                    sweep = stage % stages ? 1560 : 1605;
                    pass = 0;
                }
            }
            auto signal = [&]() {
                return used == count ? 1000000 : (request(plate, lane, used).notify - frame) * 192;
            };
            // A request can be visible to a poll just before its interrupt.
            // In that case the poll and the interrupt share one wait.
            int setup = sweep;
            while (signal() <= setup + 188)
                setup += ramps[used++].setup;
            if (used < count && (request(plate, lane, used).ready - frame) * 192 <= setup + 188) {
                const int at = signal();
                if (at <= setup + 217) {
                    setup += ramps[used++].setup;
                    const int next = signal();
                    if (next < setup + 24500) {
                        const int resume = (target > from) ? 130 : (used == 3 ? 139 : 153);
                        setup = next - resume + ramps[used++].setup;
                    } else
                        setup += 24655;
                } else
                    setup = at - (sweep ? 176 : 156) + ramps[used++].setup;
            }
            // An arrival during a scan starts on the following scan.
            int ticks = setup + (used ? 613 : 461);
            running = false;
            for (int i = 0; i < used; ++i) {
                const bool lastZero = !target && ramps[i].remaining == 1;
                ticks += ramps[i].next();
                running |= lastZero || ramps[i].remaining != 0;
            }
            if (used && !running)
                ticks += 6;
            while (signal() < ticks - 5) {
                ticks += ramps[used++].setup;
                running = true;
            }
            const int frames = 1 + ticks / 192;
            loss += frames - 1 - (461 + sweep) / 192;
            frame += frames;
        }
        // The mixer can finish this work before the next audio frame.
        if (pan >= 0) {
            const int notify = request(plate, lane, count - 1).notify;
            // Both lanes stop accepting queued mixer updates on
            // the same frame, despite different notification times.
            const bool queued = pan <= 108;
            if (queued && release)
                *release = notify + 10;
            const int deadline = queued ? notify + 8 : pan - 1;
            const int next = pass == 2 * limit ? 8 : 2;
            // A new, unqueued mixer request needs three frames to
            // interrupt the scan. Otherwise it sees a finished ramp.
            if (queued || pan < frame - 2)
                loss -= std::max(0, frame + next * (divider == 1) - deadline);
        }
        return loss;
    }
};
} // namespace rg
