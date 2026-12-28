#include "core.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <string_view>

using namespace lx;
using Block = std::array<float, 128>;
static void check(bool ok, int p, const char *what) {
    if (!ok) {
        std::fprintf(stderr, "%s failed %s\n", bank[p].id, what);
        std::exit(1);
    }
}

// The delayed impulse must never reappear when sync is enabled again.
static float replay(int p, bool pulse) {
    Core c;
    c.state->set(Program, p);
    c.state->clock(120);
    c.state->set(SyncNote, 5);
    auto s = c.state->snapshot(p);
    check(resolve(s).send > 100, p, "send setup");
    c.prepare(48000);
    Block input{}, l, r;
    auto play = [&](int n) {
        float peak = 0;
        while (n--) {
            c.process(input.data(), input.data(), nullptr, nullptr, l.data(), r.data(), input.size(),
                      true);
            for (unsigned j = 0; j < l.size(); ++j)
                peak = std::max({peak, std::abs(l[j]), std::abs(r[j])});
        }
        return peak;
    };
    play(20);
    input[0] = pulse ? .9f : 0.f;
    play(1);
    input[0] = 0;
    c.state->set(SyncNote, 0);
    play(750);
    c.state->set(SyncNote, 5);
    return play(620);
}

static void resetTest(int p) {
    Core c;
    c.state->set(Program, p);
    c.state->set(Wet, 600);
    c.state->set(HF, 7000);
    c.state->set(Input, -25);
    c.state->setQuality(p % 3);
    c.state->clock(120);
    const auto &ctl = bank[p].c[0];
    c.state->set(Start, ctl.initial == ctl.lo ? ctl.hi : ctl.lo);
    c.prepare(48000);
    Block x{};
    // Compare both channels to a fresh render after contaminating the wet and dry paths.
    std::array<Block, 128> reference;
    for (int pass = 0; pass < 2; ++pass) {
        if (pass)
            c.reset();
        for (int i = 0; i < 64; ++i) {
            Block l, r;
            x[0] = i % 11 == 0 ? .8f : 0.f;
            c.process(x.data(), x.data(), nullptr, nullptr, l.data(), r.data(), x.size(), true);
            if (!pass) {
                reference[2 * i] = l;
                reference[2 * i + 1] = r;
            } else
                check(l == reference[2 * i] && r == reference[2 * i + 1], p, "reset equivalence");
        }
    }
}
int main(int argc, char **) {
    int found = 0;
    for (int p = 0; p < Count; ++p) {
        std::string_view id = bank[p].id;
        bool sample = id == "224-01" || id == "70-2-40" || id == "480-2" || id == "300-68";
        if (sample) {
            ++found;
            check(replay(p, true) <= replay(p, false) + .0001f, p, "stale send");
        }
        if (sample || argc > 1)
            resetTest(p);
    }
    return found != 4;
}
