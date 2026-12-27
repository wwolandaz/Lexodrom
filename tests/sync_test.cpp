#include "core.hpp"
#include <cmath>
#include <cstdio>
#include <string_view>
using namespace lx;
int main() {
    Bank b;
    uint64_t hash = 14695981039346656037ull;
    auto add = [&](int64_t v) { hash = (hash ^ uint64_t(v)) * 1099511628211ull; };
    int cases = 0;
    for (int p = 0; p < Count; ++p)
        for (int bpm : {65, 120, 173})
            for (int note = 0; note <= 15; ++note)
                for (int ref = 0; ref <= 6; ++ref) {
                    Snapshot s = b.snapshot(p);
                    s.bpm = bpm;
                    s.mix[SyncNote - 1] = note;
                    s.mix[Reference - 1] = ref;
                    auto t = resolve(s);
                    for (int i = 0; i < bank[p].n; i++) {
                        std::string_view name = bank[p].c[i].name;
                        bool predelay = name.starts_with("PREDELAY") || name == "PDELAY" ||
                                        name.ends_with("PREDLY");
                        if (t.syncedPredelay(i) != (note && predelay)) {
                            fprintf(stderr, "%s slot %d note %d predelay routing mismatch\n", bank[p].id, i, note);
                            return 1;
                        }
                    }
                    for (auto c = t.kind; *c; ++c)
                        add(*c);
                    add(std::llround(t.ms * 1e6));
                    add(std::llround(t.send * 1e6));
                    add(t.tap);
                    add(t.limit);
                    for (auto v : s.ctl)
                        add(v);
                    ++cases;
                }
    printf("sync %d cases %016llx\n", cases, (unsigned long long)hash);
    return hash != 0x7208edf64c96f5baull;
}
