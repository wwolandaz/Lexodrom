// Compare the complete stereo signal path against single-frame callbacks.
#include "core.hpp"
#include <array>
#include <cstdio>
#include <cstring>

int main() {
    constexpr unsigned lengths[]{1, 7, 8, 9, 16, 31, 32, 63, 64, 127, 128, 257};
    unsigned frames = 0;
    uint32_t rng = 71;
    auto input = [&] {
        rng = rng * 1664525u + 1013904223u;
        return float(int(rng >> 16) - 32768) / 32768.f;
    };
    for (double rate : {32000., 44100., 48000., 88200., 96000., 192000.}) {
        std::array<bool, 4> seen{};
        for (int p = 0; p < lx::Count; ++p) {
            const auto &pr = lx::bank[p];
            if (seen[pr.model])
                continue;
            seen[pr.model] = true;
            lx::Core single, grouped;
            for (auto *core : {&single, &grouped}) {
                core->state->set(lx::Program, p);
                core->prepare(rate);
            }
            for (int q : {lx::converter::Live, lx::converter::High, lx::converter::Studio,
                          lx::converter::Live}) {
                single.state->setQuality(q);
                grouped.state->setQuality(q);
                for (int pass = 0; pass < 10; ++pass) {
                    for (unsigned n : lengths) {
                        float l[257], r[257], a[257], b[257], x[257], y[257];
                        for (unsigned i = 0; i < n; ++i) {
                            l[i] = input();
                            r[i] = input();
                            single.process(l + i, r + i, nullptr, nullptr, a + i, b + i, 1, true);
                        }
                        grouped.process(l, r, nullptr, nullptr, x, y, n, true);
                        if (std::memcmp(a, x, n * sizeof(float)) ||
                            std::memcmp(b, y, n * sizeof(float))) {
                            std::fprintf(stderr, "%s %.0f Hz quality %d pass %d block %u\n", pr.id,
                                         rate, q, pass, n);
                            return 1;
                        }
                        frames += n;
                    }
                }
            }
        }
    }
    std::printf("%u stereo frames matched across block sizes and quality changes\n", frames);
}
