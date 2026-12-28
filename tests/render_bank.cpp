// Offline regression stream. Compare the files produced by two builds with cmp.
#include "relex_dsp.h"
#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <memory>

static void check(bool ok, const char *id) {
    if (!ok) {
        std::fprintf(stderr, "Render failed at %s\n", id);
        std::exit(1);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        std::fprintf(stderr, "Usage: render_bank OUTPUT.raw\n");
        return 2;
    }
    FILE *file = std::fopen(argv[1], "wb");
    check(file, argv[1]);
    std::fprintf(stderr, "preset\tmodel\tmotion\tchannels\tframes\tedits\tactive\n");
    for (size_t index = 0; index < rd_count(); ++index) {
        auto *p = rd_at(index);
        check(p && p->inputs >= 1 && p->inputs <= 2 && (p->outputs == 2 || p->outputs == 4), "bank");
        int total = 0, edits = 0, motion = 0, active = 0;
        for (bool automate : {false, true}) {
            std::unique_ptr<rd_engine, decltype(&rd_destroy)> engine(rd_create(p->id), rd_destroy);
            auto *e = engine.get();
            check(e, p->id);
            motion = rd_motion(e);
            uint32_t rng = 0x192ad4u + uint32_t(index);
            if (automate)
                rd_seed(e, rng);
            auto render = [&](int count, bool silence = false) {
                std::array<int32_t, 2 * 257> input;
                std::array<int32_t, 4 * 257> output;
                while (count) {
                    int frames = std::min(count, 257);
                    for (int i = 0; i < frames * p->inputs; ++i) {
                        rng = rng * 1664525u + 1013904223u;
                        input[i] = silence ? 0 : int(rng >> 16) - 32768;
                    }
                    check(rd_render_full(e, input.data(), output.data(), frames) == RD_OK, p->id);
                    const size_t words = frames * p->outputs;
                    check(std::fwrite(output.data(), sizeof(int32_t), words, file) == words, p->id);
                    active += std::count_if(output.begin(), output.begin() + words,
                                            [](int x) { return x != 0; });
                    total += frames;
                    count -= frames;
                }
            };
            render(automate ? 8192 : 65536);
            if (automate) {
                for (int pass = 0; pass < 2; ++pass) {
                    for (size_t j = 0; j < rd_control_count(e); ++j) {
                        const auto *c = rd_control_at(e, j);
                        check(c, p->id);
                        if (!c->mapped || c->minimum == c->maximum)
                            continue;
                        int old = 0;
                        check(rd_position(e, c->key, &old) == RD_OK, p->id);
                        int v = (pass == 0) ? c->minimum : c->maximum;
                        if (old == v)
                            v = pass == 0 ? c->maximum : c->minimum;
                        check(rd_set(e, c->key, v) == RD_OK, p->id);
                        ++edits;
                        render(1021);
                    }
                    render(16384);
                }
            }
            render(32768, true);
        }
        std::fprintf(stderr, "%s\t%d\t%d\t%d\t%d\t%d\t%d\n", p->id, p->model, motion, p->outputs, total,
                     edits, active);
    }
    check(std::fclose(file) == 0, argv[1]);
}
