#include "laws.hpp"
#include <algorithm>

namespace rg {
namespace {
constexpr int taps[2][2] = {{188, 192}, {199, 200}};
constexpr int gains[2] = {205, 212};
constexpr int clocksPerFrame = 80;

// Codes 1..10 shorten the interval. The three fastest settings instead
// increase the fractional step. Both lanes share the same law.
struct Speed {
    int periods, stride;
    int clocks() const { return 758 + 331 * (periods - 1); }
};
constexpr Speed speed(int code) {
    constexpr int periods[] = {0, 71, 41, 26, 16, 10, 6, 4, 3, 2, 1, 1, 1, 1};
    constexpr int stride[] = {8, 16, 24, 40};
    return {periods[code], stride[std::max(0, code - 10)]};
}

// Initial direction bits observed independently of audio. Subsequent
// words use a procedural substitute. This is a finite calibration.
int travel(uint32_t &bits, unsigned n) {
    if (n && !(n & 31)) {
        bits ^= bits << 13;
        bits ^= bits >> 17;
        bits ^= bits << 5;
    }
    return (bits >> (31 - (n & 31))) & 1 ? 1 : -1;
}
} // namespace

void ConcertHead::start(const ConcertSpec &spec, int lane, int code, int64_t frame, int *p) {
    *this = ConcertHead{};
    p[taps[lane][0]] = 1;
    p[taps[lane][1]] = 2;
    p[gains[lane]] = 0;
    if (!code)
        return;
    const auto &origin = spec.channel[lane];
    const auto rate = speed(code);
    const int lead = rate.periods == 1 ? origin.fastClocks : origin.slowClocks;

    // During recall the weight runs down before either tap is updated.
    // Skip that linear part analytically to the first lower turning point.
    const int skipped = 904 / rate.stride - 1;
    weight = 908 - (skipped + 1) * rate.stride;
    const int periods = 24 + skipped * rate.periods;
    time = skipped * (rate.clocks() - 7) + 182 * (periods / 33);
    poll = periods % 33;
    turn = 248 - periods / 33;
    delay[0] = 219;
    delay[1] = 220;
    slope = direction = -1;

    // Warm up only the modulation clocks. Commit events strictly before
    // the first audio frame, leaving any pending delay write in flight.
    const int offset = 2 * lane;
    while (time + 86 - offset < lead) {
        if (moveAt >= 0)
            p[taps[lane][which]] = moved;
        p[gains[lane]] = std::min(255, weight);
        step(code);
    }
    if (moveAt >= 0) {
        if (moveAt + 90 - offset - which < lead) {
            p[taps[lane][which]] = moved;
            moveAt = -1;
        } else
            moveAt += frame * clocksPerFrame - lead;
    }
    time += frame * clocksPerFrame - lead;
}

void ConcertHead::step(int code) {
    const auto rate = speed(code);
    int cost = rate.clocks();
    auto advance = [&](int periods) {
        poll += periods;
        while (poll >= 33) {
            poll -= 33;
            cost += 182;
            if (!--turn) {
                const int next = travel(directions, decisions++);
                slope *= direction * next;
                direction = next;
                turn = 32;
                cost += 97;
            }
        }
    };
    advance(rate.periods);
    int next = weight + slope * rate.stride;
    moveAt = -1;
    if (next < 4 && weight > 4 && direction > 0) {
        // After the lower address limit the first descending fade can
        // end in a short step. Reach the floor before moving the tap.
        next = 4;
        cost += 24;
    } else if (next > 260 || next < 4) {
        which = next < 4;
        const int tap = delay[which] + direction * 2;
        slope = -slope;
        if (tap < 0 || tap > 255) {
            direction = -direction;
            cost += which ? 893 : 910;
            advance(1);
        } else {
            moved = delay[which] = tap;
            cost += which ? (direction > 0 ? 336 : 339) : (direction > 0 ? 340 : 326);
            moveAt = time + cost - (which ? 221 : direction > 0 ? 228 : 214);
        }
        next = weight + slope * rate.stride;
    } else if (slope < 0)
        cost += direction * 7;
    time += cost;
    weight = next;
}

void ConcertHead::sample(int lane, int code, int64_t frame, int *p) {
    if (!code) {
        time += clocksPerFrame;
        if (moveAt >= 0)
            moveAt += clocksPerFrame;
        return;
    }
    const int offset = 2 * lane;
    const auto end = (frame + 1) * clocksPerFrame;
    if (moveAt >= 0 && moveAt + 90 - offset - which < end) {
        p[taps[lane][which]] = moved;
        moveAt = -1;
    }
    if (time + 86 - offset < end) {
        p[gains[lane]] = std::min(255, weight);
        step(code);
    }
}
} // namespace rg
