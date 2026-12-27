#pragma once
#include "multitap480.hpp"
#include "wander_source.hpp"

namespace rg::multitap480 {
// A span edit at recall changes both the centers of the active readers
// and how much controller time is left for their gain oscillators.
inline int spanBudget(const SpanClock &clock, int channel, int origin, int span, int intervals) {
    int bits = 0;
    for (unsigned u = span; u; u &= u - 1)
        ++bits;
    // The allocator also traverses the unused slots of short networks.
    // The extra clock band is inferred from the last 16-bit address carry.
    if (clock.wrapped && bits >= 5 && origin + 19 * span / intervals >= 65536)
        return clock.wrapped[channel][bits - 5];
    return clock.ticks[channel][bits ? bits - 1 : 0];
}

inline int contactPosition(const SpanContact &v, int lo, int hi, int radius, int &ticks) {
    // Relative to the ordinary 677-tick path. An inward proposal that
    // clips costs 785. Two contacts can expose two different knees.
    if (v.earlier >= 0 && lo > v.earlier)
        ticks -= 108;
    if (v.earlier >= 0 && v.floor == 0) {
        // A negative second proposal saturates before the low limit
        // comparison. As the limit rises the proposal becomes nonnegative.
        if (lo > 0)
            ticks += 10;
        if (lo >= 52)
            ticks -= 129;
    } else if (lo > v.floor)
        ticks -= 108;
    if (!v.rise)
        return std::max(lo, v.floor);
    // Test at the excursion peak, before a possible recovery.
    const int peak = lo + v.rise;
    if (peak >= radius)
        ticks -= 2;
    return (peak < radius ? hi : peak) - v.recovery;
}

inline void recallSpan(Spin480 &spin, const Spin480Spec &spec, int original, int length,
                       const int *factory, int *p) {
    const auto &clock = *spec.span;
    const int radius = spin.radius();
    spin.selectSource(false, 0);
    for (int l = 0; l < 2; ++l) {
        auto &c = spin.channel[l];
        const auto &lane = spec.lanes[l];
        const int last = 2 * lane.count - 1, origin = 100 + 96 * c.predelay;
        int ticks = spanBudget(clock, l, origin, 96 * length, last);
        c.length = length;
        for (int j = 0; j <= last; ++j) {
            const auto &tap = lane.pairs[j / 2].tap[j % 2];
            const int before = origin + tap.center + 96 * original * j / last;
            const int after = origin + tap.center + 96 * length * j / last;
            const int v = factory[tap.delay];
            const int parked = tap.delay < 100 ? 101 : 100;
            // Preserve free readers. Those already riding a limit follow
            // its displacement, including the clamp at the ring origin.
            int value = v;
            if (v != parked && v >= std::max(0, before - radius) && v <= before + radius)
                value = v < before ? std::max(0, after - radius) + v - std::max(0, before - radius)
                                   : after + v - before;
            for (int k = 0; k < clock.count; ++k) {
                const auto &contact = clock.contacts[k];
                if (contact.lane == l && contact.reader == j) {
                    value = contactPosition(contact, std::max(0, after - radius), after + radius,
                                            radius, ticks);
                    break;
                }
            }
            p[tap.delay] = value;
        }
        // Advance Q8 in controller time. Delay positions were solved above,
        // so each turnover here only consumes its normalized time slot.
        bool visited[20]{};
        c.index = c.side = c.part = c.count = 0;
        c.turn = 0;
        c.clusterSeed = 0x545209d3u;
        for (int i = 0; i < lane.count; ++i)
            c.phases[i] = initial(l, i);
        c.phases[0].curve(0, lane.pairs[0].level, c.speed);
        const int frames = (ticks + 79) / 80;
        c.time = frames * 80 - ticks;
        while (c.time < frames * 80) {
            c.publishMulti(p, c.time / 80);
            if (c.part == 2) {
                c.gain(lane.pairs[c.index].tap[c.side], c.phases[c.index].q[c.side] >> 8);
                visited[2 * c.index + c.side] = true;
                c.time += 785 + 20 * c.side;
                c.part = 1;
                c.clusterSeed = nextWander(c.clusterSeed);
                ++c.turn;
            } else
                c.advance(lane, true, c.speed, radius, p);
        }
        // A first visit can fall on the audio side of the reset.
        // Leave that tap parked until its regular publication.
        for (int j = 0; j <= last; ++j)
            if (!visited[j]) {
                const auto &tap = lane.pairs[j / 2].tap[j % 2];
                p[tap.delay] = tap.delay < 100 ? 101 : 100;
            }
        c.publishMulti(p, frames - 1);
        c.time -= 80 * frames;
        for (int j = 0; j < c.count; ++j)
            c.pending[j].due -= frames;
    }
}
} // namespace rg::multitap480
