#pragma once
#include "ambience480.hpp"
#include "multitap480.hpp"
#include "glide_clock480.hpp"
#include "panel.hpp"
#include <cmath>
#include <cstring>
#include <cstdlib>
namespace rg::newer480 {
// Positive SPIN moves the gain pairs even at zero WANDER. A zero
// radius fixes the delay positions, while the gain envelopes keep cycling.
inline void ambience(const Spin480Spec &inactive, const Panel &panel, Modulators &m, int *p,
                     const int *factory) {
    const int rate = panel.get(panel.index(5)), depth = panel.get(panel.index(6));
    if (!rate) {
        if (m.ambience) {
            for (const auto &lane : m.rotation.lanes)
                for (int i = 0; i < lane.count; ++i)
                    for (const auto &tap : lane.pairs[i].tap) {
                        int edge = std::abs(tap.gain) - 1;
                        p[edge] = factory[edge];
                        p[tap.delay] = tap.center;
                    }
            m.ambience = false;
        }
        return;
    }
    if (m.ambience && m.frameIndex()) {
        if (m.spin.rate != rate)
            m.spin.request(m.rotation, true, rate);
        if (m.spin.depth != depth)
            m.spin.request(m.rotation, false, depth);
        return;
    }
    // A live start has no silent recall interval. Begin at the parked
    // phase and let the regular rate service release the two lanes.
    m.ambience = true;
    m.spin.size = panel.get(panel.index(0));
    m.spin.depth = depth;
    m.rotation = inactive;
    ambience480::centers(m.rotation, m.spin.size);
    if (m.frameIndex()) {
        ambience480::recallRate(m, 0, p, panel.get(panel.index(1)));
        m.spin.request(m.rotation, true, rate);
    } else
        ambience480::recallRate(m, rate, p, panel.get(panel.index(1)));
    for (auto &c : m.spin.channel) {
        c.time += 80 * m.frameIndex();
        for (int i = 0; i < c.count; ++i)
            c.pending[i].due += m.frameIndex();
    }
}
inline void recallGlide(const Panel &panel, Modulators &m, int *p, const int *initial) {
    auto dial = [&](int k) { return panel.get(panel.index(k)); };
    // Both controllers run before audio starts. A collapsed window or
    // negative feedback can shorten the pre-roll by one frame.
    const bool stopped = !dial(7) || !dial(11);
    const bool limited = GlideHead::travel(dial(8), dial(7)) > dial(9) ||
                         GlideHead::travel(dial(12), dial(11)) > dial(13);
    const bool negative = dial(2) < 99 || dial(3) < 99;
    const bool crossed = panel.spec.fields[panel.index(16)].info.initial == 112;
    for (int l = 0; l < 2; ++l) {
        const int skew = stopped ? 1 : (limited || negative) ? m.spec.glide[l].serviceSkew : 0;
        int offset = glide480::offset(dial, crossed, l) - skew;
        const int k = 7 + 4 * l;
        const int maximum = dial(k), rate = dial(k + 1), width = dial(k + 2);
        offset += glide480::approach(dial(l), width, GlideHead::travel(rate, maximum), crossed, l);
        auto &g = m.travel[l];
        auto &h = m.glide[l];
        g = m.spec.glide[l];
        if (!offset && dial(l) == panel.spec.fields[panel.index(l)].info.initial &&
            maximum == g.maxShift && rate == g.panelSpeed &&
            width == panel.spec.fields[panel.index(k + 2)].info.initial) {
            h = {};
            h.start(g, l, initial);
            for (int i : {2, 4, 10})
                p[i + l] = initial[i + l];
            continue;
        }
        g.panelSpeed = rate;
        g.maxShift = maximum;
        h.recall(dial(l), width, rate, maximum, (l ? 42064 : 42104) + offset, l, p);
    }
}
// MIX and treble act on both motors. Cross feedback and the input
// delay are local to the edited channel. Both pans share a service.
inline void glideService(const Panel &panel, Modulators &m, int key) {
    auto dial = [&](int k) { return panel.get(panel.index(k)); };
    for (int l = 0; l < 2; ++l) {
        if ((key == 4 || key == 10) && l)
            continue;
        if ((key == 5 || key == 14) && !l)
            continue;
        const int k = 7 + 4 * l;
        const int hold = key == 6 || key == 15 ? 1374 : key == 10 || key == 14 ? 30 : 748;
        const int delay = 450 + (key == 6 ? (l ? 202 : 14) : 0);
        m.glide[l].edit(dial(l), dial(k + 2), dial(k + 1), dial(k), delay, hold);
    }
}
// Approximate the post-recall trajectory. The second and subsequent
// turns use the panel period. Never restart the delay line on an edit.
inline void glide(bool plateau, const Panel &panel, Modulators &m, int key, int previous) {
    int lane = key <= 1 ? key : key >= 11;
    auto dial = [&](int k) { return panel.get(panel.index(k)); };
    int k = 7 + 4 * lane, limit = dial(k), speed = dial(k + 1), window = dial(k + 2);
    auto &g = m.travel[lane];
    auto &h = m.glide[lane];
    if (key <= 1) {
        // The factory shortcut only stores poll counts. Recover the
        // old target in case this move is deferred to the next turn.
        if (!h.tracking && !h.pending.wait)
            h.configure(previous, window, speed, limit);
        h.edit(dial(lane), window, speed, limit, 451, 0);
        return;
    }
    if (h.pending.wait) {
        h.pending.width = window;
        h.pending.rate = speed;
        h.pending.maximum = limit;
    }
    if (key == k + 1 && !h.tracking && !h.pending.wait) {
        // On a speed change the old factory poll counts no longer describe
        // the path. Carry the current tap positions into the window tracker.
        h.tracking = true;
        if (h.first) {
            // An initial long move is still at transfer speed. Keep the
            // outstanding poll and brake a thousand cells before centre.
            h.configure(dial(lane), window, speed, limit);
            h.brake = !h.coast;
            h.goal = (h.lower + h.upper) / 2 - h.direction * 1000;
            g.panelSpeed = speed;
            g.maxShift = limit;
            return;
        }
        h.speed = std::min(h.speed, std::max(1, limit - 1));
    }
    if (h.tracking) {
        g.panelSpeed = speed;
        g.maxShift = limit;
        h.configure(dial(lane), window, speed, limit);
        if (key == k + 1)
            h.remaining = h.pollPeriod;
        return;
    }
    // At the factory speed on 142 L, WIN 0..36 is one observed
    // plateau containing the default code 31. Keep its calibrated timing.
    if (key == k + 2 && !lane && plateau && window <= 36) {
        g = m.spec.glide[lane];
        return;
    }
    g.panelSpeed = speed;
    g.maxShift = limit + 1;
    int span = std::max(1, window) * 256 / (257 - speed);
    int peak = std::max(1, limit);
    g.swingPolls = std::max(1, span / peak + peak / 2);
    int center = 2001 + 4 * dial(lane);
    g.destination = center - window;
    g.returnPolls = std::max(1, std::abs(center - h.a) * 128 / ((257 - speed) * peak) + g.swingPolls);
    if (key == k) {
        h.speed = std::min(h.speed, peak);
    } else if (key == k + 1) {
        h.remaining = std::max(1, 256 - speed);
    } else {
        h.coast = g.swingPolls;
    }
}
inline void multi(const Panel &panel, Modulators &m, int *p, int key) {
    auto dial = [&](int k) { return panel.get(panel.index(k)); };
    const int count = dial(1) + 1, slope = dial(2), rate = dial(5);
    const bool positive = dial(14) != 0;
    auto &s = m.rotation;
    auto &spin = m.spin;
    for (int l = 0; l < 2; l++) {
        auto &lane = s.lanes[l];
        auto &c = spin.channel[l];
        const int old = lane.count;
        multitap480::extend(lane, l, m.spec.spin->lanes[l].count);
        lane.count = count;
        for (int i = 0; i < 10; i++) {
            auto &pair = lane.pairs[i];
            if (i < count)
                pair.level = multitap480::level(count, slope, i);
            if (i >= old && i < count)
                c.phases[i] = multitap480::initial(l, i);
            auto &b = pair.tap[1];
            b.gain = (positive ? 1 : -1) * std::abs(b.gain);
            if (key == 14) {
                // A gain can already be in the publication queue.
                const int edge = std::abs(b.gain) - 1;
                auto sign = [&](int &v) { v = (positive ? 1 : -1) * std::abs(v); };
                sign(p[edge]);
                for (int k = 0; k < c.count; ++k)
                    if (c.pending[k].edge == edge)
                        sign(c.pending[k].value);
            }
            if (i >= count && rate)
                for (auto &tap : pair.tap) {
                    p[std::abs(tap.gain) - 1] = 0;
                    p[tap.delay] = tap.delay < 100 ? 101 : 100;
                }
        }
        if (old != count) {
            c.count = 0;
            c.index %= count;
            c.part = 0;
            c.side = c.phases[c.index].first();
        }
        if (!rate) {
            c.speed = c.count = c.rateWait = 0;
            multitap480::park(lane, l, p, true);
        }
    }
    spin.rate = rate;
    if (key == 14 || !rate)
        return;
    if (!m.frameIndex()) {
        spin.depth = dial(4);
        multitap480::start(spin, s, p, key == 4 || key == 5);
    } else if (key == 5)
        spin.request(s, true, rate);
}
} // namespace rg::newer480
