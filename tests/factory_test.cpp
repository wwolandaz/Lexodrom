#include "presets.hpp"
#include <cstdio>
#include <string_view>

// Validate the entire stereo catalog after dynamic
// initialization, before any per-instance controller modifies the graph.
int main() {
    struct Signature {
        std::string_view id;
        size_t count;
        uint64_t hash;
    };
    constexpr Signature expected[] = {
#include "golden/factory.inc"
    };
    if (rg::presetCount != std::size(expected))
        return 1;
    size_t words = 0;
    int errors = 0;
    for (auto &ref : expected) {
        const auto end = rg::presets + rg::presetCount;
        auto p = std::find_if(rg::presets, end, [&](const rg::Preset &entry) {
            return entry.info.id == ref.id;
        });
        if (p == end || !p->initial || p->info.edge_count != ref.count) {
            std::fprintf(stderr, "%s missing or wrong size\n", ref.id.data());
            ++errors;
            continue;
        }
        uint64_t hash = 14695981039346656037ULL;
        for (size_t i = 0; i < ref.count; ++i)
            hash = (hash ^ uint32_t(p->initial[i])) * 1099511628211ULL;
        if (hash != ref.hash) {
            std::fprintf(stderr, "%s factory state changed\n", p->info.id);
            ++errors;
        }
        words += ref.count;
    }
    std::printf("%zu programs, %zu initial values, %d failures\n", rg::presetCount, words, errors);
    return errors != 0;
}
