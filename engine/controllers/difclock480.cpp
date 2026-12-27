#include "difclock480.hpp"

namespace rg {
void DiffClock480::prepare(const Diffuser480 &r, bool second, int64_t frame) {
    *this = {};
    count = r.count / 2;
    origin = frame * 80;
    // Signed all-pass coefficients in the field, in service order.
    constexpr int order[2][6] = {{2, 3, 5, 7, 9, 11}, {4, 6, 0, 1, 8, 10}};
    const bool room = count == 6;
    for (int j = 0; j < count; ++j) {
        auto &s = slots[j];
        s.ramp = r.slots[order[second][j]];
        const auto &g = s.ramp;
        const int d = std::abs(g.target - g.value);
        s.latch = second ? (j == 2 ? 38 + room : j == 3 ? 42 : 46 + 2 * j - 4 * (j >= 4)) : 44 + 2 * j;
        s.cost = 708 + 8 * (g.scale == 256) - 38 * (g.target > g.value);
        s.passes = (d + g.step - 1) / g.step;
        if (!g.target)
            s.finish = 42;
        else if (g.target > g.value)
            s.finish = -2;
        else
            s.finish = -12 - 10 * (d % g.step == 0) + 18 * (g.value < s.passes * g.step);
    }
    const bool up = slots[0].ramp.target > slots[0].ramp.value;
    // Nominal host times. The scan and interrupt phase cause variation.
    // The low pair on the second side takes a shorter setup.
    for (int i = 0; i < count / 2; ++i) {
        auto &p = pairs[i];
        p.work = (i == 0 ? 2783 : i == 1 ? 3229 - second : 3685);
        for (int j = 2 * i; j < 2 * i + 2; ++j) {
            const auto &g = slots[j].ramp;
            if (g.target >= g.value)
                p.work -= 30;
        }
        if (!second)
            p.posted = i == 0 ? 36050 : i == 1 ? 45035 - 235 * up : 54720 - 720 * up;
        else if (room)
            p.posted = i == 0 ? 58760 - 1740 * up : i == 1 ? 71022 - 1855 * up : 79230 - 755 * up;
        else
            p.posted = i == 0 ? 48015 - 35 * up : 59850 - 450 * up;
        // A display transaction can postpone the interrupt after the
        // host has already posted the first pair.
        int extra = second && !i ? (room && !up ? 3751 : !room && up ? 736 : 0) : 0;
        p.accepted = p.posted + 508 + extra;
    }
}
// Empirical early display return. When the next panel service is four
// polls away and the return is on offset 12, the first interrupt can be
// accepted earlier and the remaining two submissions move with it.
void DiffClock480::alignDisplay(int scanPhase, int newOffset) {
    if (count != 6 || scanPhase != 23 || newOffset != 12 || slots[0].ramp.target > slots[0].ramp.value)
        return;
    pairs[0].posted -= 1430;
    pairs[0].accepted -= 3410;
    pairs[1].posted -= 1900;
    pairs[1].accepted -= 1900;
    pairs[2].posted -= 890;
    pairs[2].accepted -= 890;
}
bool DiffClock480::schedule(int closing) {
    if (!count || pairs[0].posted > closing - 134)
        return false;
    int ready[3]{}, spent = 0;
    auto waiting = [](int d) { return 36 + 46 * ((d + 136) / 46); };
    for (int i = 0; i < count / 2; ++i) {
        const auto &p = pairs[i];
        ready[i] = p.accepted - closing - spent;
        if (p.posted - spent <= closing - 134 && ready[i] > -127) {
            wait = waiting(ready[i]);
            if (wait == 36) {
                int limit = 82 + 512 * 46;
                wait = i + 1 < count / 2
                           ? std::min(limit, waiting(pairs[i + 1].accepted - closing - spent - p.work))
                           : limit;
            }
        }
        spent += p.work;
    }
    int stride = 185, stagger = 0, effort = 0;
    for (int i = 0; i < count / 2; ++i) {
        auto &p = pairs[i];
        // A pair arriving in the middle of a pass joins the next pass.
        if (i)
            p.entry = std::max(0, (ready[i] - 14 - wait + stagger + stride - 1) / stride);
        for (int j = 2 * i; j < 2 * i + 2; ++j) {
            const auto &s = slots[j];
            stride += s.cost;
            stagger += p.entry * s.cost;
            passes = std::max(passes, p.entry + s.passes);
            effort += s.passes * s.cost - 280 * (p.entry + s.passes);
            if (s.passes)
                effort += s.finish + (!s.ramp.target ? (j % 2 ? 50 : 60) : 0);
        }
    }
    // Empty slots take 280 ticks. A zero request clears the switches
    // and adds one final idle pass.
    int clear = !slots[0].ramp.target;
    clock = closing + wait - 31;
    release = clock + spent + effort + (185 + 280 * count) * (passes + clear) + 10;
    return true;
}
bool DiffClock480::advance() {
    while (pass < passes) {
        int j = index;
        const int visit = pass - pairs[j / 2].entry;
        if (!j && pass)
            clock += 185;
        if (++index == count) {
            index = 0;
            ++pass;
        }
        if (visit < 0)
            continue;
        auto &s = slots[j];
        if (visit >= s.passes) {
            clock += 280;
            continue;
        }
        const bool last = visit + 1 == s.passes;
        clock += s.cost + (last ? s.finish : 0);
        while (request < count / 2 && pairs[request].accepted <= clock - 4)
            clock += pairs[request++].work;
        next = clock;
        if (last && !s.ramp.target)
            clock += j % 2 ? 50 : 60;
        slot = j;
        return true;
    }
    return false;
}
void DiffClock480::publish(int64_t frame, int *p) {
    while (running) {
        auto &s = slots[slot];
        if ((origin + next + 161 - s.latch) / 80 > frame)
            break;
        p[s.ramp.edge] = s.ramp.next();
        running = advance();
    }
}
} // namespace rg
