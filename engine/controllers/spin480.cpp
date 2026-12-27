#include "ambience480.hpp"
#include "ambience_pulse480.hpp"
#include "cluster480.hpp"
#include "wander_source.hpp"
#include "spin480.hpp"
#include "presets.hpp"
#include <cstdlib>
#include <cassert>

namespace rg {
// Relative position of two readers of the same synthetic stream, in
// requests, at recall. One measured offset per active 480L preset.
// A positive offset means A[j] and B[j+offset] read the same draw.
void Spin480::selectSource(bool legacy, uint32_t initial) {
    initialSeed = initial;
    for (int l = 0; l < 2; ++l) {
        auto &v = channel[l];
        v.uniform = legacy;
        v.useCluster = !legacy && !initial;
        if (legacy)
            v.seed = (initial ? initial : 0x545209d3u) + l * 0x492a0b19u;
        else {
            v.seed = initial ? initial : 0x545209d3u;
            for (int i = 0; i < (l ? -lead : lead); ++i)
                v.seed = nextWander(v.seed);
        }
    }
}
void Spin480::start(const Spin480Spec &spec, const char *id) {
    if (id)
        lead = lookupPreset(id)->options.laneLead;
    selectSource(false, 0);
    rate = spec.rate;
    depth = spec.wander;
    size = spec.size;
    if (spec.ambienceClock) {
        // The DSP already contains the initial graph. Reconstruct the
        // in-flight writes and phases from exactly the same silent scan
        // as a panel edit, including at the stored rate.
        int scratch[paramCount]{};
        const int offset = lead;
        ambience480::preroll(*this, spec, rate, scratch, spec.size);
        lead = offset;
        selectSource(false, 0);
        return;
    }
    for (unsigned i = 0; i < 2; ++i) {
        auto &c = channel[i];
        c.turn = 0;
        c.wrapPending = false;
        c.clusterSeed = 0x545209d3u;
        c.start(spec.lanes[i], i, spec.multitap);
        c.speed = velocity(rate);
        c.depth = depth;
        c.rateWait = c.depthWait = 0;
    }
}
void Spin480::request(const Spin480Spec &spec, bool isRate, int value) {
    // Two lanes see edits at different phases. Approximate onset in
    // audio frames from paired probes. Coalesce rapid edits per control.
    const bool ambience = spec.lanes[0].count == 7 && !spec.multitap;
    if (isRate) {
        rate = value;
        channel[0].rateWait = spec.multitap ? 539 : ambience ? 478 : 502;
        channel[1].rateWait = spec.multitap ? 509 : ambience ? 519 : 465;
    } else {
        depth = value;
        channel[0].depthWait = spec.multitap ? 485 : 538;
        channel[1].depthWait = 448;
    }
}
int Spin480::Channel::gap(int side, bool up, bool wide, bool multi, bool zero) {
    return 216 + 10 * up + side * (29 - 20 * up) + (wide ? 88 : 0) - (multi ? 27 : 0) +
           (wide && zero ? 38 : 0);
}
int Spin480::Channel::interval(const SpinLane &lane, int index, int prior, int side, bool up,
                               bool reset, bool multi) {
    int prev = (index + lane.count - 1) % lane.count;
    bool wide = lane.pairs[prev].tap[0].extraGain;
    const int wrap = multi ? 287 + 114 * (10 - lane.count) : 265;
    return 546 + (index ? 0 : wrap) + (lane.pairs[index].tap[0].extraGain ? 57 : 0) + (wide ? 31 : 0) +
           57 * (up != side) - 2 * side + 11 * reset + 10 * (prior - side) - (multi ? 27 : 0);
}
void Spin480::Channel::start(const SpinLane &lane, unsigned, bool multi) {
    count = 0;
    for (int i = 0; i < lane.count; ++i) {
        const auto &s = lane.pairs[i];
        phases[i] = {{s.x, s.y}, s.sense};
    }

    index = lane.first;
    side = lane.side;
    time = lane.time;
    part = lane.partial;
    // The initial graph can precede a gain already calculated in the
    // previous half-pair. Reconstruct that pending publication from Q8.
    int prev = part ? index : (index + lane.count - 1) % lane.count;
    const auto &v = phases[prev];
    int h = part ? 1 - side : 1 - v.first();
    const auto &tap = lane.pairs[prev].tap[h];
    time -= part ? gap(h, v.sense > 0, tap.extraGain != 0, multi, v.q[side] < 256)
                 : interval(lane, index, 1 - h, side, phases[index].sense > 0, false, multi);
    if (time + tap.lag + (tap.extraGain ? 21 : 0) >= 0)
        gain(tap, v.q[h] >> 8);
    time = lane.time;
}
void Spin480::Channel::queue(int64_t at, int edge, int value) {
    if (edge < 0)
        return;
    assert(count < 8);
    pending[count++] = {at / 80, edge, value};
}
void Spin480::Channel::publish(int *p, int64_t frame) {
    for (int i = 0; i < count;) {
        auto &v = pending[i];
        if (v.due <= frame) {
            p[v.edge] = v.value;
            pending[i] = pending[--count];
        } else
            ++i;
    }
}
void Spin480::Channel::publishMulti(int *p, int64_t frame) {
    // During preroll a single call can drain both the partial address
    // and the full address. Keep insertion order for writes to one edge.
    int keep = 0;
    for (int i = 0; i < count; ++i) {
        const auto &v = pending[i];
        if (v.due <= frame)
            p[v.edge] = v.value;
        else
            pending[keep++] = v;
    }
    count = keep;
}
void Spin480::Channel::gain(const SpinTap &tap, int value) {
    auto post = [&](int edge, int v, int offset) {
        queue(time + tap.lag + offset, std::abs(edge) - 1, edge < 0 ? -v : v);
    };
    if (tap.extraGain) {
        post(tap.gain, value / 2, 0);
        post(tap.extraGain, value, 21);
    } else
        post(tap.gain, value, 0);
}
int Spin480::Channel::center(const SpinLane &lane, bool multi) const {
    const auto &tap = lane.pairs[index].tap[side];
    if (!multi)
        return tap.center;
    // Multi Tap spaces both members of each pair across the entire span.
    // tap.center is the ring offset (0 or -1) at this graph position.
    return 100 + 96 * predelay + (96 * length * (2 * index + side)) / (2 * lane.count - 1) + tap.center;
}
Spin480::Channel::Move Spin480::Channel::choose(int before, int center, int radius, bool multi,
                                                int step, bool positive) {
    const int proposal = before + (positive ? step : -step);
    const int upper = center + radius;
    const int lower = std::max(0, center - radius);
    if (multi) {
        // Test only the boundary in the direction of travel. A tap can
        // remain outside the new interval while it moves towards it.
        if (positive) {
            if (proposal < radius)
                return {upper, 675};
            // Equality takes the long path only on the upper side.
            if (proposal >= upper)
                return {upper, 763};
        } else {
            if (proposal < 0)
                return {lower, 656};
            if (proposal < lower)
                return {lower, 785};
        }
        return {proposal, 677};
    }
    if (proposal < 0)
        return {upper, 914};
    // Positive travel turns at equality. A descending tap can land
    // on the lower bound. Even a zero step can change scan duration.
    if (proposal >= lower && (positive ? proposal < upper : proposal <= upper))
        return {proposal, positive ? 789 : 795};
    int reflected = before + (positive ? -step : step);
    if (reflected < 0)
        return {lower, 1116};
    if (reflected >= lower && (positive ? reflected <= upper : reflected < upper))
        return {reflected, positive ? 1009 : 995};
    return {positive ? lower : upper, positive ? 1096 : 1060};
}
void Spin480::Channel::delay(int64_t at, int edge, int value, int *p) {
    // The lower byte becomes visible 15 ticks before the upper byte.
    // At a frame boundary the graph sees a mixed address for one sample.
    if (at / 80 != (at + 15) / 80)
        queue(at, edge, (p[edge] & ~255) | (value & 255));
    queue(at + 15, edge, value);
}
int Spin480::Channel::commit(const SpinTap &tap, bool multi, int low, Move move, int *p) {
    const bool wide = tap.extraDelay >= 0;
    const int total = move.cost + 20 * low + (wide ? 344 : 0);
    const int64_t base = time + total + tap.lag - 20 * low;
    if (wide) {
        // Each duplicated read has its own enable adjacent to its delay.
        queue(base - 489, tap.extraDelay + 1, 0);
        delay(base - 458, tap.delay, move.value, p);
        delay(base - 370, tap.extraDelay, move.value, p);
        queue(base - 298, tap.extraDelay + 1, 1);
    } else
        delay(base - (multi ? 195 : 202), tap.delay, move.value, p);
    return total;
}
int Spin480::Channel::wander(const SpinLane &lane, int radius, bool multi, int *p) {
    seed = nextWander(seed);
    const auto &tap = lane.pairs[index].tap[side];
    WanderLaw::Draw draw;
    int wrapTicks = 0;
    if (!multi && (lane.count == 4 || lane.count == 7) && useCluster) {
        // Only the cyclic restart adds seven ticks to the next scan.
        // Crossing the 127-request introduction has no such cost.
        if (wrapPending)
            wrapTicks = 7;
        wrapPending = turn + 1 == ambiencePulse480::intro + ambiencePulse480::period;
        draw = ambiencePulse480::next(turn, clusterSeed);
    } else if (multi && useCluster) {
        clusterSeed = nextWander(clusterSeed);
        draw = multiPulse480::draw(turn++, clusterSeed);
    } else if (uniform) {
        draw = {multi ? int(seed >> 26) : int(seed >> 24) + int((seed >> 15) & 256),
                bool(seed & 0x4000)};
    } else {
        draw = (multi ? multi480 : space480).draw(seed);
    }
    auto move = choose(p[tap.delay], center(lane, multi), radius, multi, draw.step, draw.positive);
    return commit(tap, multi, side, move, p) + wrapTicks;
}
void Spin480::Channel::advance(const SpinLane &lane, bool multi, int speed, int radius, int *p) {
    const auto &s = lane.pairs[index];
    auto &state = phases[index];
    const bool wide = s.tap[0].extraGain != 0;
    if (part == 0) {
        gain(s.tap[side], state.q[side] >> 8);
        const bool up = state.sense > 0;
        // Separate publication phases on the two interleaved lanes.
        time += gap(side, up, wide, multi, state.q[1 - side] < 256);
        side = 1 - side;
        if (state.linear(1 - side, s.level, speed)) {
            time += side ? 180 : 144;
            part = 2;
        } else
            part = 1;
        return;
    }
    gain(s.tap[side], state.q[side] >> 8);
    if (part == 2) {
        time += wander(lane, radius, multi, p);
        part = 1;
        return;
    }
    const int prior = 1 - side;
    index = (index + 1) % lane.count;
    auto &next = phases[index];
    const auto &route = lane.pairs[index];
    side = next.first();
    bool reset = next.curve(side, route.level, speed);
    time += interval(lane, index, prior, side, next.sense > 0, reset, multi);
    part = 0;
}
// Random Hall at SPIN 0 has a fixed mix. All delay reads move to their
// nominal positions, including the second read on each wide feedback tap.
// Signed gain indices carry polarity. The coarse read gets half the gain.
static void parkHall(const SpinLane &lane, int l, int *p) {
    constexpr int mix[2][4][2] = {{{63, 63}, {119, 144}, {199, 167}, {199, 167}},
                                  {{191, 191}, {199, 167}, {119, 144}, {207, 159}}};
    auto write = [&](int edge, int value) { p[std::abs(edge) - 1] = edge < 0 ? -value : value; };
    for (int i = 0; i < 4; ++i)
        for (int h = 0; h < 2; ++h) {
            const auto &t = lane.pairs[i].tap[h];
            const int value = mix[l][i][h];
            p[t.delay] = t.center;
            write(t.gain, t.extraGain ? value / 2 : value);
            if (t.extraGain)
                write(t.extraGain, value);
            if (t.extraDelay >= 0) {
                p[t.extraDelay] = t.center;
                p[t.extraDelay + 1] = 1;
            }
        }
}
HallClock::Budget HallClock::duration(int rate, int depth, int factoryRate, int factoryDepth,
                                      int size) const {
    if (rate == factoryRate && depth != factoryDepth) {
        int range = (depth > 10) + (depth > 30) + (depth > 50);
        if (range == 3 && Spin480::range(depth) > 125 * (size + 1) / 4)
            ++range;
        return wander[range];
    }
    return spin[spinClockBand(rate)];
}

void Spin480::recall(const Spin480Spec &spec, int *p) {
    assert(spec.clock && !spec.multitap);
    // Starting at power-up already accounts for how many draws each lane
    // consumes. The factory snapshot's lead applies only at the audio epoch.
    if (!recalled)
        lead = 0;
    recalled = true;
    selectSource(channel[0].uniform, initialSeed);
    const auto budget = spec.clock->duration(rate, depth, spec.rate, spec.wander, size);
    // The first gain scan starts above the normal limit on the 119/247
    // pairs. The curve clamps that leg to 144 on its first visit.
    constexpr int start[2][4][2] = {{{63, 63}, {119, 247}, {199, 167}, {199, 167}},
                                    {{191, 191}, {199, 167}, {119, 247}, {207, 159}}};
    for (int l = 0; l < 2; ++l) {
        auto &c = channel[l];
        const auto &lane = spec.lanes[l];
        // Each lane consumes its own prefix, including the silent scan.
        c.turn = 0;
        c.wrapPending = false;
        c.clusterSeed = 0x545209d3u;
        parkHall(lane, l, p);
        c.speed = velocity(rate);
        c.depth = depth;
        c.index = c.side = c.part = c.count = c.rateWait = c.depthWait = 0;
        c.time = 0;
        for (int i = 0; i < 4; ++i)
            c.phases[i] = {{start[l][i][0] * 256, start[l][i][1] * 256}, -1};
        if (!c.speed)
            continue;
        c.phases[0].curve(0, lane.pairs[0].level, c.speed);
        // Advance the controller only. Publish even partial writes in
        // chronological order and carry future writes into frame zero.
        const int ticks = l ? budget.b : budget.a;
        const int frames = (ticks + 79) / 80;
        c.time = 80 * frames - ticks;
        while (c.time < 80 * frames) {
            const auto now = c.time / 80;
            c.publish(p, now);
            c.advance(lane, false, c.speed, radius(), p);
            c.publish(p, now);
            while (c.count) {
                auto due = c.pending[0].due;
                for (int i = 1; i < c.count; ++i)
                    due = std::min(due, c.pending[i].due);
                if (due >= frames || due > c.time / 80)
                    break;
                c.publish(p, due);
            }
        }
        c.time -= 80 * frames;
        for (int i = 0; i < c.count; ++i)
            c.pending[i].due -= frames;
    }
}

void Spin480::sample(const Spin480Spec &spec, int64_t frame, int *p) {
    const bool ambience = spec.lanes[0].count == 7 && !spec.multitap;
    for (int l = 0; l < 2; ++l) {
        auto &c = channel[l];
        if (spec.multitap)
            c.publishMulti(p, frame);
        else
            c.publish(p, frame);
        // Service holds the gain scan. Keep the audio graph running
        // and finish publications that were already in flight.
        if (c.rateWait && !--c.rateWait) {
            c.speed = velocity(rate);
            if (!rate && !spec.multitap && spec.lanes[l].count == 4) {
                c.count = 0;
                parkHall(spec.lanes[l], l, p);
            }
            c.time += spec.multitap ? 135777 : ambience ? (l ? 133809 : 133630) : 131168;
        }
        if (c.depthWait && !--c.depthWait) {
            c.depth = depth;
            c.time += spec.multitap ? 2818 : 448;
        }
        if (!c.speed) {
            c.time += 80;
            continue;
        }
        if (c.time < (frame + 1) * 80) {
            int travel = range(c.depth);
            if (size >= 0)
                travel = std::min(travel, 125 * (size + 1) / 4);
            c.advance(spec.lanes[l], spec.multitap, c.speed, travel, p);
            if (spec.multitap)
                c.publishMulti(p, frame);
            else
                c.publish(p, frame);
        }
    }
}
} // namespace rg
