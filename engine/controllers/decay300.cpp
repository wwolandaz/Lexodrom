#include "rt_scale.hpp"
#include "service300.hpp"
#include "decay300.hpp"
#include "rt_work300.hpp"
#include <algorithm>
#include <cmath>

namespace rg {
int Decay300::duration(int x) {
    return rtTime(x);
}
Decay300::Loop Decay300::loop(Network type, int scale, int rt, int bass, bool linked) {
    constexpr int ratios[] = {2, 4, 6, 8, 10, 12, 15, 20, 30, 40};
    const int mid = duration(rt) / (linked ? 1 : 10);
    const int low = mid * ratios[bass] / 10;
    const int length = linked ? 3400 * scale / 1024 : 53;
    const int passes = type == Network::Hall ? 3 : type == Network::Plate ? 5 : 6;
    const double loss = std::log(10.) * length;
    const double gain = std::exp(-loss / mid);
    // Use the same half-unit calibration as the dynamic Q15 branch,
    // then discard the low eleven bits and saturate at either rail.
    const double delta = std::expm1(passes * loss * (1. / mid - 1. / low));
    const int correction = int(std::clamp(32767.5 * gain * delta, -32767., 32767.)) / 2048;
    return {int((type == Network::Pair ? 16 : 256) * gain), correction};
}

Decay300::Gains Decay300::gains(int x) const {
    static constexpr int tenths[] = {2, 4, 6, 8, 10, 12, 15, 20, 25, 30};
    const int mid = duration(x) / (linked ? 1 : 10);
    const int low = mid * tenths[bass] / 10;
    const double loss = linked ? 168.089 : 122.037;
    const double gain = std::exp(-loss / mid);
    const double correction = std::expm1(loss * (plate ? 5 : 6) * (1. / mid - 1. / low));
    return {int(32768 * gain), int(std::min(32767., 32767.5 * gain * std::abs(correction)))};
}

namespace {
struct Ramp {
    int remaining, work, finish;
    int next() {
        if (!remaining)
            return 287;
        return work + (--remaining ? 0 : finish);
    }
};
struct Request {
    int published, notified;
    void at(int cost) {
        published = (cost + 2) / 500;
        notified = (cost + 1094) / 500;
    }
};
} // namespace

int Decay300::displacement(int64_t elapsed, int limit, int period, int stages, int lane, int from,
                           int to, int pan, int *release) const {
    if (from == to)
        return 0;
    const Gains start = gains(from), target = gains(to);
    // Separate the host's two computations from the service on this lane.
    // Only the recalled bass ratios and linked size have timing calibration.
    const int *extra = plate       ? (bass <= 2   ? rtwork::plate06
                                      : bass == 3 ? rtwork::plate08
                                      : bass == 4 ? rtwork::plate10
                                                  : rtwork::plate12)
                       : linked    ? rtwork::linked12
                       : bass <= 5 ? rtwork::split12
                       : bass == 6 ? rtwork::split15
                                   : rtwork::split20;
    const int first = (linked ? rtwork::linkedMid : rtwork::mid)[to];
    const int count = plate ? 4 : 7;
    Request request[7];
    if (plate) {
        for (int i = 0; i < 3; ++i)
            request[i].at(first + (lane ? 2 * 11982 + (i + 1) * 11850 : i * 11982));
        request[3].at(first + 2 * 11982 + 3 * 11850 + extra[to] + lane * (bass < 4 ? 12546 : 12414));
    } else {
        const int base = first - (lane ? 102 : 24), stride = lane ? 11880 : 11958;
        for (int i = 0; i < 6; ++i)
            request[i].at(base + i * stride);
        // The second lane finishes the mid group 468/500 frame sooner.
        // The host starts the bass group on a whole-frame boundary.
        // Measured pickup phase lies between 48 and 58 / 500 frame.
        const int left = first - 24 + 5 * 11958;
        const int wait = 500 * ((left + 50) / 500 - (left - 468 + 50) / 500);
        const int skew = linked                 ? 0
                         : (bass == 5 && lane)  ? 390 - wait
                         : (bass == 6 && !lane) ? wait - 390
                                                : 0;
        request[6].at(base + 5 * stride + extra[to] + skew);
    }
    // A slot is retained until the last concurrent ramp finishes. A later
    // bass request may therefore start either in slot zero or in the group.
    int used = 0, slots = 0;
    int panService = 11;
    Ramp ramps[7];
    bool rising = false;
    auto submit = [&]() {
        const bool low = used == count - 1, fine = plate && !low;
        const bool negative = low ? bass < 4 : used % 3 == 0 && (!plate || !lane);
        const int unit = fine ? 128 : 2048;
        const int a = (low ? start.low : start.mid) / unit * unit;
        const int b = low ? target.low : target.mid;
        const int d = std::abs(b - a), step = (d / 64) | 1;
        rising = b > a || (!b && !a);
        const int setup =
            1525 + 3 * negative + 109 * slots - 12 * (slots != 0) - 25 * rising + 109 * fine + 7 * low;
        // Short mid ramps can finish before the bass calculation returns.
        // An empty group needs no scan of occupied slots. The mailbox is
        // released at the end of the first setup interval.
        if (low && !slots)
            panService = (setup + 191) / 192;
        ramps[slots++] = {(d + step - 1) / step, (fine ? 807 : 791 + 3 * negative) - 34 * rising,
                          -7 + 2 * rising - 7 * (d % step == 0)};
        ++used;
        return setup;
    };
    const int span = (2 * limit + 1) * period + 6;
    const int phase = int(elapsed % span);
    int stage = int(elapsed / span % (2 * stages)), turn = std::min(phase / period, 2 * limit);
    int frame = 1 + period * turn - phase, divider = (period - 2) / 3, loss = 0;
    auto signal = [&]() { return used == count ? 1000000 : (request[used].notified - frame) * 192; };
    while (used < count || slots) {
        int sweep = 0;
        if (--divider == 0) {
            divider = (period - 2) / 3;
            ++turn;
            sweep = (turn <= limit) != (stage >= stages) ? 460 : 463;
            if (turn > 2 * limit) {
                stage = (stage + 1) % (2 * stages);
                sweep = stage % stages ? (stage >= stages ? 1557 : 1560) : 1605;
                turn = 0;
            }
        }
        // Account for requests seen by polling before notification and
        // requests arriving while a ramp group is being processed.
        if (pan >= 0 && used == count - 1 && slots == 6) {
            const auto &last = request[used];
            const bool poll = (last.published - frame) * 192 <= sweep + 188;
            const bool lowUp = target.low > start.low / 2048 * 2048;
            panService = Service300::release(last.notified - frame, sweep, poll, rising, lowUp);
        }
        int setup = sweep;
        while (signal() <= setup + 188)
            setup += submit();
        if (used < count && (request[used].published - frame) * 192 <= setup + 188) {
            const int at = signal(), delay = submit();
            if (at <= setup + 217) {
                setup += delay;
                const int next = signal(), resume = rising && plate ? 130 : 140;
                if (next < setup + 24500)
                    setup = next - resume + submit();
                else
                    setup += 24655;
            } else
                setup = at - (sweep == 463 ? 173 : sweep ? 176 : 156) + delay;
        }
        int ticks = setup + (slots ? 613 : 461);
        bool busy = false;
        for (int i = 0; i < slots; ++i) {
            ticks += ramps[i].next();
            busy |= ramps[i].remaining != 0;
        }
        if (slots && !busy && signal() > ticks - 151) {
            slots = 0;
            ticks += 6;
        }
        while (signal() < ticks - 5)
            ticks += submit();
        const int frames = 1 + ticks / 192;
        loss += frames - 1 - (461 + sweep) / 192;
        frame += frames;
    }
    if (pan >= 0) {
        // An immediate pan finishes the pending ramps synchronously.
        // A queued pan waits for the final bass notification and an
        // estimated service interval. If one scan remained
        // on the divider the pickup also consumes the next sweep step.
        const int notify = request[count - 1].notified;
        const bool queued = pan <= notify + 3;
        if (queued && release)
            *release = notify + panService;
        const int deadline = queued ? notify + panService - 2 : pan - 1;
        loss -= std::max(0, frame + (turn == 2 * limit ? 8 : 2) * (divider == 1) - deadline);
    }
    return loss;
}
} // namespace rg
