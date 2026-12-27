#include "ambience_wander.hpp"
#include "hall_wander.hpp"
#include "wander_source.hpp"
#include "spin300.hpp"
#include "osc300.hpp"
#include "room300.hpp"
#include <cassert>
namespace rg {
namespace {
using Tap = Spin300::Tap;
constexpr Tap tank[2][8] = {{{122, 125, 150, 136},
                             {142, 145, 170, 156},
                             {224, 228},
                             {234, 236},
                             {240, 243},
                             {247, 250},
                             {265, 267},
                             {271, 274}},
                            {{123, 128, 152, 140},
                             {143, 148, 172, 160},
                             {225, 232},
                             {235, 238},
                             {260, 263},
                             {266, 269},
                             {276, 279},
                             {283, 286}}};
constexpr Tap room[2][8] = {
    {{60, 64}, {70, 72}, {76, 78}, {82, 84}, {112, 114}, {118, 120}, {124, 126}, {130, 132}},
    {{61, 68}, {71, 74}, {77, 80}, {83, 86}, {113, 116}, {119, 122}, {125, 128}, {131, 134}}};
constexpr int initial[2][2][8] = {
    {{127, 239, 15, 127, 159, 159, 223, 175}, {159, 191, 223, 159, 127, 191, 223, 175}},
    {{63, 63, 119, 247, 199, 167, 199, 167}, {191, 191, 199, 167, 119, 247, 207, 159}}};
constexpr int limit[2][2][4] = {{{144, 112, 192, 112}, {160, 128, 192, 112}},
                                {{128, 144, 144, 144}, {128, 144, 144, 144}}};
constexpr int origin[2][4] = {{22000, 2000, 12000, 2000}, {22000, 2000, 2000, 12000}};
constexpr int hallLength[2][8] = {{215, 285, 336, 601, 65, 372, 154, 456},
                                  {338, 428, 412, 766, 205, 567, 255, 614}};
// Spatial envelope of the first stationary Hall resize. Measured at
// the graph outputs with the room fully open. Each coordinate is a
// distance from its delay bank origin, in samples. No motion history.
int openLimit(int lane, int pair, int side, int branch) {
    static constexpr int limit[4][2] = {{582, 551}, {714, 1087}, {115, 635}, {483, 966}};
    const int index = 2 * pair + side;
    const int delta = hallLength[lane][index] - hallLength[0][2 * branch + side];
    return origin[lane][pair] + limit[branch][side] + delta;
}
int reach(int lane, int pair, int side, int oldCenter, int center, unsigned visited) {
    // Matched branches in the two lanes have different base lengths.
    // The input and late branches in lane 1 exchange places when the
    // input pair reaches zero first.
    int branch = pair;
    if (!lane && pair >= 2) {
        const bool lastFirst = (visited & (64u << side)) || (pair == 3 && !(visited & (16u << side)));
        if (lastFirst)
            branch = 5 - pair;
    }
    if (lane) {
        if (pair == 2)
            branch = 0;
        if (pair == 0 || pair == 3) {
            const bool inputFirst = (visited & 1) || (pair == 0 && !(visited & 64));
            branch = (pair == 0) == inputFirst ? 2 : 3;
            if (side)
                branch = pair == 0 ? 3 : 2;
        }
    }
    // The leading tap of these pairs has already opened before its
    // new center is published. The trailing tap sees the new geometry.
    const bool early = !side && (pair == 1 || pair == 2 || (lane && pair == 3));
    const int focus = early ? oldCenter : center;
    const int edge = focus + (branch == 1 && side ? 1 : -1);
    return std::min(edge, openLimit(lane, pair, side, branch));
}
int rateCost(bool hall, int l, int rate) {
    // Rate conversion and reconstruction of the four gain curves.
    int cost = hall ? 130987 : (l ? 131152 : 131020);
    if (rate)
        cost += 63 + 35 * (rate / 8);
    if (rate == 36 || rate == 38 || rate == 48)
        cost += 4;
    if (rate == 37)
        cost += 32;
    if (rate == 45)
        cost += 36;
    if (rate == 46)
        cost += 12;
    return cost;
}
} // namespace
void Spin300::start(const Spin300Spec &s) {
    rate = s.rate;
    wander = s.wander;
    scanOffsets = s.scanOffsets;
    resize(s.hall, s.size);
    for (int l = 0; l < 2; ++l) {
        auto &c = channels[l];
        const int *q = initial[s.hall][l];
        for (int i = 0; i < 4; ++i)
            c.phase[i] = {{256 * q[i * 2], 256 * q[i * 2 + 1]}, -1};
        c.clock = s.hall ? 671 : 708;
        c.speed = Spin480::velocity(rate);
        c.hallPhase = s.hall ? 0 : -1;
        c.parkedLaunch = false;
        c.ambiencePhase = s.hall ? -1 : 0;
    }
}
void Spin300::resize(bool hall, int value, bool live) {
    // Each pair is measured from a common origin. Scale the distance
    // at SIZE zero on the same quarter-detent grid as the static taps.
    static constexpr int roomLength[2][8] = {{494, 500, 599, 771, 340, 350, 529, 993},
                                             {430, 460, 543, 719, 351, 375, 561, 636}};
    size = value;
    const int factor = Room300::scale(size);
    for (int l = 0; l < 2; ++l) {
        for (int i = 0; i < 8; ++i) {
            const int base = hall ? origin[l][i / 2] : 1560;
            const int span = hall ? hallLength[l][i] : roomLength[l][i];
            center[l][i] = base + factor * span / 16;
        }
        // Recall sets the radius from the final geometry. Only a live
        // Ambience SIZE command leaves the existing WANDER latch alone.
        if (hall || !live) {
            auto &c = channels[l];
            // The next proposal sees the new phase. Keep the scan clock,
            // existing delays, active crossfades and residence history.
            c.cycleOffset = hall && scanOffsets ? 8u * (*scanOffsets)[size] : 0;
            c.radius = range();
            if (c.service.duration)
                c.service.radius = c.radius;
        }
    }
}
void Spin300::editSize(bool hall, int value, int decay, int64_t frame) {
    const bool shrinking = value < size;
    if (!hall)
        return resize(false, value, true);
    for (int l = 0; l < 2; ++l) {
        auto &c = channels[l];
        c.mergePending();
        std::copy_n(center[l], 8, c.resize.previous);
    }
    resize(true, value, true);
    // First host service repeats every 96 frames. Requests through
    // phase 18 still share the deadline of phase 16.
    // Estimate the transfer in 96-frame host periods. The low decay
    // range appears to skip five periods of preparation on expansion. Bus contention
    // and gain ramp lengths still move the actual release on the reference.
    const int fast = (!shrinking && decay <= 10) ? 5 : 0;
    const int64_t base = frame + (96 - (frame + 78) % 96) % 96 - 2 - 96 * fast;
    for (int l = 0; l < 2; ++l) {
        auto &c = channels[l];
        // A simultaneous level ramp already owns the service slot.
        // Keep both targets, omitting the temporary boost in this case.
        if (c.level.step)
            continue;
        auto &r = c.resize;
        r.stage = Channel::Resize::Narrow;
        r.stationary = c.atRecall && !rate;
        r.visited = 0;
        // Estimate the total transfer work independently of the number
        // of scans. A fixed charge per scan biases longer transfers.
        int bits = 0;
        for (int n = Room300::scale(size); n; n >>= 1)
            bits += n & 1;
        const bool limited = center[l][1] <= openLimit(l, 0, 1, l ? 3 : 0);
        // Empirical effective duty in frames. Small scales clip the
        // input pair. Population count affects host publication time.
        int work = 1855 + 9 * l + 2 * shrinking;
        if (limited)
            work += l ? 5 : 8;
        if (l && !shrinking && bits < 4)
            work += 7;
        r.remaining = work * 192 - 435; // radius service is charged separately
        r.speed = rate;
        r.radius = range();
        r.begin = frame + 32 + 24 * l;
        r.finish = base + 96 * (69 + 3 * shrinking) + 73 - 12 * l;
        // The first pair belongs to the common input branch. Move it
        // before the tank contracts, or after the tank has expanded.
        const int front = l ? 2 : 3, back = 5 - front;
        const int64_t tank = base + 24 + 96 * (32 + 2 * shrinking + 2 * l);
        r.change[front] = tank;
        r.change[1] = tank + 168;
        r.change[back] = tank + (l ? 596 : 744);
        r.change[0] = base + (shrinking ? 954 : 4246) + 21 * l;
    }
}
void Spin300::Channel::serviceSize(int lane) {
    auto &r = resize;
    if (service.duration)
        return;
    switch (r.stage) {
    case Resize::Narrow:
        request(192 * r.begin, 435, speed, 1, 2);
        r.stage = Resize::Accelerate;
        break;
    case Resize::Accelerate:
        request(192 * (r.begin + 13 - lane), rateCost(true, lane, 48), Spin480::velocity(48), 1, 2);
        r.stage = Resize::Sweep;
        break;
    case Resize::Sweep:
        request(192 * (r.finish - (lane ? 17 : 46)), 435, speed, r.radius, 2);
        r.stage = Resize::Restore;
        break;
    case Resize::Restore:
        request(192 * r.finish, rateCost(true, lane, r.speed), Spin480::velocity(r.speed), r.radius, 2);
        r.stage = Resize::Idle;
        break;
    case Resize::Idle:
        break;
    }
}
int Spin300::range() const {
    return std::min(Spin480::range(wander), 125 * (size + 4) / 4);
}
// Within one pending service interval the precise command order is
// uncalibrated. Preserve every requested endpoint when edits overlap.
void Spin300::Channel::mergePending() {
    if (resize.stage != Resize::Idle) {
        speed = Spin480::velocity(resize.speed);
        radius = resize.radius;
        resize.stage = Resize::Idle;
        service.duration = 0;
    }
    if (!service.duration)
        return;
    speed = service.speed;
    radius = service.radius;
    level.waiting = false;
    service.duration = 0;
}
void Spin300::volume(bool hall, int value, int64_t frame, const int *p) {
    const int target = 128 * std::min(255, Osc300::amplitude(value));
    for (int lane = 0; lane < 2; ++lane) {
        auto &c = channels[lane];
        c.mergePending();
        const int initial = p[hall ? 328 + 2 * lane : 245 + 4 * lane] * (hall ? 256 : 128);
        // An odd increment and a strict crossing test allow a final extra step.
        const int stride = (std::abs(target - initial) / 64) | 1;
        const bool rising = target > initial;
        c.level = {initial, target, rising ? stride : -stride, true, false};
        const int cost = (hall ? 1584 : 1578) - 25 * rising;
        c.request(192 * (frame + (lane ? 37 : 20)), cost, c.speed, c.radius, 2);
    }
}

// One level update per four-pair scan, before the next gain pair.
void Spin300::Channel::fade(bool hall, int lane) {
    if (!level.step || wrap < 0)
        return;
    if (level.waiting) {
        if (service.duration) {
            if (service.at - wrap >= 90 + 192 * service.notice)
                return;
            wrap += service.duration;
            clock += service.duration;
            service.duration = 0;
        }
        level.waiting = false;
    }
    if (level.release) {
        clock += 445;
        level = {};
        return;
    }
    const int edge = hall ? 328 + 2 * lane : 245 + 4 * lane;
    const bool up = level.step > 0;
    const int work = (hall ? 858 : 855) - 34 * up;
    level.value += level.step;
    const bool end = up ? level.value > level.target : level.value < level.target;
    if (end)
        level.value = level.target;
    const bool mute = end && !level.target;
    const int64_t write = wrap + 123 + work + (mute ? 60 : end ? (up ? -5 : -7) : 0);
    post(write, edge, level.value / (hall ? 256 : 128));
    clock += work + (mute ? 112 : end ? (up ? 1 : -1) : 0);
    if (mute)
        level.release = true;
    else if (end)
        level = {};
}

void Spin300::request(const Spin300Spec &s, bool isRate, int value, int64_t frame) {
    // Starting both motors from rest without excursion gives a distinct
    // first pass. A stored rate already has a running source.
    if (s.hall && frame && isRate && !rate && !wander && value)
        for (auto &c : channels)
            if (c.hallPhase == 0)
                c.parkedLaunch = true;
    (isRate ? rate : wander) = value;
    // Coalesce overlapping writes before the first sample. Otherwise
    // mergePending commits only the first control and leaves the second
    // one pending during the initial scan, even if the final speed is zero.
    // A single command and all edits during audio retain their service time.
    const bool batch = !frame && motionRequested;
    motionRequested = true;
    if (batch) {
        for (auto &c : channels) {
            c.mergePending();
            c.speed = Spin480::velocity(rate);
            c.radius = range();
        }
        return;
    }
    for (int l = 0; l < 2; ++l) {
        channels[l].mergePending();
        int delay = l ? 14 : 26;
        int cost = 435, notice = 2;
        if (isRate) {
            cost = rateCost(s.hall, l, rate);
        } else {
            delay = l ? 43 + (value > 50) : 26 + (value > 30);
            // Multiplying the size coordinate delays publication when
            // more partial sums are needed or the limit is reached.
            int bits = 0;
            for (int n = size + 4; n; n >>= 1)
                bits += n & 1;
            const bool limited = Spin480::range(value) >= 125 * (size + 4) / 4;
            if (l && value > 50 && bits < 4 && !limited)
                notice = 3;
            if (!l && value > 30 && value <= 50 && bits <= 2)
                notice = 3;
        }
        channels[l].request((frame + delay) * 192, cost, Spin480::velocity(rate),
                            isRate ? channels[l].radius : range(), notice);
    }
}
void Spin300::Channel::request(int64_t at, int duration, int nextSpeed, int nextRadius, int notice) {
    service = {at, duration, nextSpeed, nextRadius, notice};
}
int64_t Spin300::Channel::publication(int64_t at) const {
    return service.duration && at >= service.at + 6 ? at + service.duration : at;
}
void Spin300::Channel::post(int64_t at, int index, int value) {
    at = publication(at);
    assert(count < 16 && (!count || queue[count - 1].at <= at / 192));
    queue[count++] = {at / 192, index, value};
}
void Spin300::Channel::gain(const Tap &tap, int64_t at, int v) {
    if (tap.feedback < 0)
        post(at, tap.gain, v);
    else {
        post(at, tap.gain, v / 2);
        post(at + 31, tap.feedback, -v);
    }
}
void Spin300::Channel::delay(const int *p, int64_t at, int index, int value, int interval) {
    if (publication(at) / 192 != publication(at + interval) / 192)
        post(at, index, (p[index] & ~255) | (value & 255));
    post(at + interval, index, value);
}
int Spin300::Channel::move(const Tap &tap, int lane, int side, int center, int radius, int64_t at,
                           const int *p) {
    WanderLaw::Draw draw;
    const int proposal = hallPhase;
    if (hallPhase >= 0)
        draw = HallWander::next(hallPhase, cycleOffset, parkedLaunch);
    else if (ambiencePhase >= 0 && !uniform)
        draw = AmbienceWander::next(ambiencePhase, seed);
    else {
        seed = nextWander(seed);
        draw = uniform ? WanderLaw::Draw{int(seed >> 24) | int((seed >> 9) & 256), !(seed & 65536)}
                       : room300.draw(seed);
    }
    const int before = p[tap.delay], low = center - radius, high = center + radius;
    const int tapIndex = pair * 2 + side;
    const int base = origin[lane][pair];
    if (proposal >= 0)
        residence[tapIndex].balanceDraw(draw, before - base, low - base, radius, proposal);
    const auto step = draw.step;
    const bool positive = draw.positive;
    // Only the boundary in the proposed direction is tested. At startup
    // a delay may lie well outside the eventual range.
    int cost = positive ? 742 : 748;
    int value = before + (positive ? step : -step);
    if (positive ? value >= high : value < low) {
        value = before + (positive ? -step : step);
        cost += 200;
        if (positive ? value < low : value >= high) {
            value = positive ? low : high;
            cost = positive ? 1029 : 1013;
        }
    }
    atRecall = false;
    if (resize.stationary && resize.stage == Resize::Restore && !(resize.visited & (1u << tapIndex))) {
        value = reach(lane, pair, side, resize.previous[tapIndex], center, resize.visited);
        resize.visited |= 1u << tapIndex;
        cost = 900;
    }
    if (proposal >= 0)
        residence[tapIndex].record(before - base, value - base);
    const int64_t end = at + cost;
    if (tap.duplicate < 0)
        delay(p, end - 198, tap.delay, value, 11);
    else {
        post(end - 132, tap.duplicate + 1, 0);
        delay(p, end - 115, tap.delay, value, 11);
        delay(p, end - 59, tap.duplicate, value, 7);
        post(end + 136, tap.duplicate + 1, 1);
        cost += 341;
    }
    return cost + 20 * side;
}
void Spin300::Channel::advance(bool hall, int lane, const int *center, const int *p) {
    if (resize.stage != Resize::Idle)
        serviceSize(lane);
    auto &a = phase[pair];
    const int ceiling = limit[hall][lane][pair];
    const int first = a.first(), last = 1 - first;
    const auto *taps = (hall ? tank : room)[lane] + 2 * pair;
    const bool wide = taps[0].duplicate >= 0;
    const bool up = a.sense > 0;
    // A mailbox poll during the wrap can precede the notification.
    if (service.duration && !pair && wrap >= 0) {
        const int64_t offset = service.at - wrap;
        if (offset >= 90 && offset < 119)
            service.duration += 24655;
        if (offset >= 119 && offset < 90 + 192 * service.notice)
            service.duration += 84 + 48 * ((offset - 126) / 48);
    }
    if (!pair)
        fade(hall, lane);
    auto velocity = [&](int64_t at) {
        return service.duration && at >= service.at ? service.speed : speed;
    };
    // Each of the two Q8 calculations can straddle a command, even
    // between low and high byte. The two reads use distinct intervals.
    auto word = [&](int64_t low, int gap, auto law) {
        const int lo = law(velocity(low));
        const int hi = law(velocity(low + gap));
        return (lo & 255) | (hi & ~255);
    };
    const int64_t read = clock - 224 - 8 * wide - 57 * (up != first) + 8 * first;
    const int curve = word(read - 6, 13, [&](int v) {
        // The top startup bins continue on the next lower range.
        const int bin = a.q[last] >> 11;
        const int scale = (v * ((ceiling | 31) - 32 * (bin / 24))) >> 8;
        return Spin480::Phase::increment(bin % 24, scale);
    });
    if (a.applyCurve(first, ceiling, curve))
        clock += 11;
    gain(taps[first], clock, a.q[first] >> 8);
    const int slope =
        word(clock + 53 + 19 * first + 47 * wide - 18, 19, [&](int v) { return (v * ceiling) >> 8; });
    const bool turn = a.applyLinear(first, ceiling, slope);
    clock += 216 + 10 * up + first * (29 - 20 * up) + 55 * wide;
    if (turn)
        clock += first ? 144 : 180;
    gain(taps[last], clock, a.q[last] >> 8);
    if (turn) {
        const bool updated = service.duration && clock + 230 >= service.at;
        const bool old = !resize.stationary && resize.stage != Resize::Idle &&
                         clock + 230 < 192 * resize.change[pair];
        const int target = (old ? resize.previous : center)[2 * pair + last];
        clock += move(taps[last], lane, last, target, updated ? service.radius : radius, clock, p);
        gain(taps[last], clock, 0);
    }
    pair = (pair + 1) % 4;
    const auto &next = phase[pair];
    const int side = next.first();
    if (!pair)
        wrap = clock + 10 * first;
    clock += 546 + 47 * wide + 57 * ((next.sense > 0) != side) - 2 * side + 10 * (first - side);
    if (!pair)
        clock += hall ? 342 : 334;
    // During transfer a sweep shares the controller with the tap
    // and level updates. Average work, not a command-by-command trace.
    if (!pair && resize.stage == Resize::Restore) {
        int work = 1980;
        if (resize.stationary) {
            work = std::min(work, resize.remaining);
            resize.remaining -= work;
        }
        clock += work;
    }
    if (service.duration && (pair ? clock - 320 : wrap) >= service.at) {
        if (!pair && level.waiting)
            wrap += service.duration;
        speed = service.speed;
        radius = service.radius;
        clock += service.duration;
        service.duration = 0;
    }
}
void Spin300::Channel::sample(bool hall, int lane, const int *center, int64_t tick, int *p) {
    if (clock < (tick + 1) * 192) {
        assert(count == cursor);
        count = cursor = 0;
        advance(hall, lane, center, p);
    }
    while (cursor < count && queue[cursor].at <= tick) {
        const auto &w = queue[cursor++];
        p[w.index] = w.value;
    }
}
void Spin300::sample(const Spin300Spec &s, int64_t tick, int *p) {
    if (!tick)
        return;
    --tick;

    for (int l = 0; l < 2; ++l)
        channels[l].sample(s.hall, l, center[l], tick, p);
}
} // namespace rg
