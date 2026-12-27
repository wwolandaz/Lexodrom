#include "predelay.hpp"
#include "core.hpp"
#include "tempo_sync.hpp"
#include "relex_dsp.h"
#include "controllers/time70.hpp"
#include <string_view>
#include <cmath>
#include <algorithm>
using namespace std;
// The shared send line is the Relex transition, independent of its emulator.
namespace relex::tempo {
double SendDelay::begin(double ms, double hz) {
    if (rate != hz) {
        rate = hz;
        reset();
        length = std::max(1L, std::lround(hz * .010));
    }
    next = unsigned(std::min<double>(capacity - 1, std::round(ms * hz * .001)));
    if (!fade && next != to) {
        if (!started)
            from = to = next;
        else {
            from = to;
            to = next;
            fade = length;
        }
    }
    started = true;
    if (!active())
        valid = 0;
    return next * 1000. / hz;
}
} // namespace relex::tempo
namespace lx {
using namespace relex::tempo;
Timing resolve(Snapshot &s) {
    const auto &p = bank[s.program];
    Choice note{uint8_t(s.mix[SyncNote - 1] + 16 * s.mix[Reference - 1])};
    const double ms = note.ms(s.bpm);
    if (!ms)
        return {};
    auto slot = [&](int k) {
        for (int i = 0; i < p.n; i++)
            if (p.c[i].key == k)
                return i;
        return -1;
    };
    auto value = [&](int k) {
        int i = slot(k);
        return i < 0 ? 0 : s.ctl[i];
    };
    // Quantise native predelay down and put the fraction (and any excess)
    // on the send. Parallel paths share one extension.
    double common = ms;
    uint64_t predelayMask = 0;
    for (int i = 0; i < p.n; i++) {
        auto c = p.c[i];
        double step;
        switch (c.role) {
        case ControlRole::PcmDelay:
            step = 68. * 384 / 13000;
            break;
        case ControlRole::TwelfthMs:
            step = 1. / 12;
            break;
        case ControlRole::TwoMs:
            step = 2.;
            break;
        default:
            continue;
        }
        auto code = min(c.hi - c.lo, int(floor(ms / step)));
        s.ctl[i] = c.lo + code;
        predelayMask |= uint64_t{1} << i;
        common = min(common, max(0., ms - code * step));
    }
    auto extend = [&](const char *kind, double gap) {
        // Same 384000-frame maximum as the Relex line, including at high rates.
        double delay = min(gap, 384000000. / s.hostHz);
        return Timing{kind, ms - gap + delay, delay, 0, delay < gap, predelayMask};
    };
    // Use the graph for whole native steps. A split has an independent
    // second branch, so sync stays on the shared send with manual PDL bypassed.
    if (!p.model)
        if (auto r = pdl::forId(p.id)) {
            const bool split = r->split;
            const double step = r->stride * 1000. / p.hz;
            int code = split ? 0 : min(r->stop, int(floor(ms / step)));
            s.ctl[5] = code;
            predelayMask |= uint64_t{1} << 5;
            return extend(split ? "SEND" : "PDL", max(0., ms - step * code));
        }
    if (predelayMask)
        return extend("PDL", common);
    if (p.primary == SyncRoute::Bpm) {
        int bpm = clamp(int(lround(60000 / ms)), 64, 191);
        s.ctl[slot(20)] = 384 + bpm;
        return {"RATE", 60000. / bpm, 0, 0, abs(60000 / ms - bpm) > .501};
    }
    // Scale every enabled tap from the manual pattern, never from the last
    // quantised result. Tap selection and headroom are shared with Relex.
    auto pattern = [&](SyncRoute route, int base) -> Timing {
        if (route == SyncRoute::Send)
            return {};
        const bool pcm = route == SyncRoute::Pcm, four = route == SyncRoute::Four;
        const bool band = route == SyncRoute::Band, echo = route == SyncRoute::Echo;
        const bool split = route == SyncRoute::Split;
        int key[8]{}, n = 0;
        if (split) {
            for (int k : {17, 18, 9, 11, 13, 15})
                key[n++] = base + k;
        } else if (four) {
            for (int k = 6; k < 10; k++)
                key[n++] = k;
        } else if (band) {
            for (int k : {0, 1, 2, 3, 4, 5, 26, 27})
                key[n++] = k;
        } else if (echo) {
            for (int k : {1, 2, 3, 4, 5, 6, 0})
                key[n++] = k;
        } else {
            for (int k = 21; k <= 26; k++)
                key[n++] = k;
        }
        Pattern a;
        int offset = pcm ? value(20) - 512 : 0;
        auto time = [&](int i, int code) -> double {
            if (!pcm)
                return code;
            auto c = p.c[i];
            int d = clamp(code - c.lo + offset, 0, c.hi - c.lo);
            return rg::time70::samples(d) * 48. / 1625;
        };
        for (int j = 0; j < n; j++) {
            int i = slot(key[j]);
            if (i < 0 || (pcm && value(11 + j) <= 495) || (four && !value(2 + j)) ||
                (band && j < 6 && !value(18 + j)) || (echo && j < 6 && !value(8 + j)))
                continue;
            a.value[j] = time(i, s.ctl[i]);
            a.limit[j] = time(i, p.c[i].hi);
        }
        double units = pcm ? 1 : four ? 1200. / (50 + value(20)) : 12.;
        double target = ms * units;
        if (!a.scale(note.tap(), four ? 4 : 6, target))
            return {};
        if (echo)
            a.factor = min(a.factor, target / (a.value[a.reference] + a.value[6]));
        double actual = 0;
        for (int j = 0; j < n; j++)
            if (a.value[j]) {
                int i = slot(key[j]);
                auto c = p.c[i];
                double v = a.value[j] * a.factor;
                int x = clamp(int(lround(v)), 1, c.hi);
                if (pcm) {
                    x = c.lo;
                    for (int k = c.lo + 1; k <= c.hi; k++)
                        if (abs(time(i, k) - v) < abs(time(i, x) - v))
                            x = k;
                }
                s.ctl[i] = x;
                if (unsigned(j) == a.reference || (echo && j == 6))
                    actual += time(i, x) / units;
            }
        return {"TAP", actual, 0, int(a.reference) + 1, abs(actual - ms) > (pcm ? 4.1 : .12)};
    };
    auto t = pattern(p.primary, 0);
    pattern(p.secondary, 24);
    if (t.tap)
        return t;
    return extend("SEND", ms);
}
} // namespace lx
