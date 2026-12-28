#include "units.hpp"
#include <cstdio>
#include <cstdlib>
using namespace lx;
using namespace std;
#define CHECK(x)                                                                                       \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "%s slot %d raw %d line %d %s\n", bank[s.program].id, i, v, __LINE__, #x); \
            exit(1);                                                                                   \
        }                                                                                              \
    } while (0)
int main() {
    const bool exhaustive = getenv("LEXODROM_TEST_ALL_INPUT") != nullptr;
    Bank defaults;
    Snapshot s;
    int i = 0, v = 0, controls = 0, positions = 0;
    for (i = 0; i < Start; ++i)
        for (v = spec[i].lo; v <= spec[i].hi; ++v)
            CHECK(units::parseGlobal(i, defaults.get(i), defaults.label(i, Default, v)) == v);
    CHECK(units::parseGlobal(HF, 20000, "4 kHz") == 4000);
    CHECK(units::parseGlobal(Release, 350, "1,5 s") == 1500);
    CHECK(!units::parseGlobal(Input, 0, "7 ms"));
    CHECK(!units::parseGlobal(Wet, 0, "NaN"));
    CHECK(!units::parseGlobal(SyncNote, 0, "1/3"));
    for (int p = 0; p < Count; p++) {
        s = defaults.snapshot(p);
        for (i = 0; i < bank[p].n; i++) {
            auto c = bank[p].c[i];
            controls++;
            CHECK(units::parse(s, i, units::format(s, i, c.initial)) == c.initial);
            for (v = c.lo; v <= c.hi; v++) {
                ++positions;
                s.ctl[i] = v;
                auto label = units::format(s, i, v);
                CHECK(!label.empty());
                CHECK(units::parse(s, i, label) == v);
                if (exhaustive || v == c.lo || v == c.hi || v == c.initial || v == (c.lo + c.hi) / 2) {
                    CHECK(units::parse(s, i, units::format(s, i, v, true)) == v);
                    s.ctl[i] = v == c.lo ? c.hi : c.lo;
                    auto other = units::parse(s, i, label);
                    CHECK(other && units::format(s, i, *other) == label);
                    CHECK(units::parse(s, i, "#" + to_string(v)) == v);
                }
            }
            s.ctl[i] = c.initial;
        }
    }
    auto select = [&](string_view id, string_view name) {
        for (int p = 0; p < Count; p++)
            if (id == bank[p].id) {
                s = defaults.snapshot(p);
                for (i = 0; i < bank[p].n; i++)
                    if (name == bank[p].c[i].name)
                        return;
            }
        abort();
    };
    select("480-2", "PREDELAY");
    CHECK(units::format(s, i, 255) == "510 ms");
    CHECK(units::parse(s, i, "0,51 s") == 255);
    CHECK(units::parse(s, i, "PREDELAY 24 ms") == 12);
    CHECK(!units::parse(s, i, "24 dB") && !units::parse(s, i, "#256"));
    select("480-2", "HF CUTOFF");
    CHECK(units::parse(s, i, "2.862 kHz") == 20);
    select("224-01", "CROSSOVER");
    CHECK(units::format(s, i, 32) == "720 Hz");
    select("70-2-30", "RT MID");
    CHECK(units::format(s, i, 512) == "2.7 s");
    for (int k = 0; k < bank[s.program].n; k++)
        if (bank[s.program].c[k].key == 3)
            s.ctl[k] = 488;
    CHECK(units::format(s, i, 512) == "0.24 s");
    CHECK(units::parse(s, i, "240 ms") == 512);
    select("70-2-61", "V1 PITCH");
    CHECK(units::parse(s, i, "C#4") == units::parse(s, i, "Db4"));
    select("300-101", "LFO RATE");
    CHECK(units::parse(s, i, "0.24 Hz") == 6);
    CHECK(units::parse(s, i, "off") == 0);
    select("300-32", "PREDELAY");
    CHECK(units::format(s, i, 12) == "1 ms");
    CHECK(units::parse(s, i, "1 ms") == 12);
    CHECK(controls == 7103);
    printf("%d controls, %d positions\n", controls, positions);
}
