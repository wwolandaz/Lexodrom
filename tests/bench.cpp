// Offline timing probe. Run without competing builds. Initialization is excluded.
#include "core.hpp"
#include "relex_dsp.h"
#include <algorithm>
#include <array>
#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <set>
#include <string>
#include <vector>

using Clock = std::chrono::steady_clock;
constexpr unsigned block = 128;
constexpr unsigned warmup = 32;

static void require(bool ok) {
    if (!ok)
        std::abort();
}

template <class Run> static double measure(Run run, int rounds, unsigned frames) {
    std::vector<double> timings;
    run(warmup * block);
    for (int i = 0; i < rounds; ++i) {
        auto start = Clock::now();
        run(frames);
        auto elapsed = std::chrono::duration<double, std::nano>(Clock::now() - start);
        timings.push_back(elapsed.count() / frames);
    }
    std::sort(timings.begin(), timings.end());
    return timings[rounds / 2];
}

int main(int argc, char **argv) {
    if (argc < 2 || argc > 6) {
        std::fprintf(stderr,
                     "Usage: bench RATE [QUALITY=0] [ROUNDS=5] [FRAMES=32768] [all|preset-id]\n");
        return 2;
    }
    const int rate = std::atoi(argv[1]);
    const int quality = argc > 2 ? std::atoi(argv[2]) : 0;
    const int rounds = argc > 3 ? std::atoi(argv[3]) : 5;
    const int frames = argc > 4 ? std::atoi(argv[4]) : 32768;
    const std::string mode = argc > 5 ? argv[5] : "";
    if (rate < 8000 || rate > 384000 || unsigned(quality) >= lx::converter::Modes || rounds < 1 ||
        frames <= 0 || frames % block)
        return 2;
    std::array<float, block> left{}, right{}, outL{}, outR{};
    std::array<int32_t, 2 * block> input{}, output{};
    uint32_t seed = 17;
    for (auto &v : input) {
        seed = seed * 1664525u + 1013904223u;
        v = int(seed >> 17) - 16384;
    }
    for (unsigned j = 0; j < block; ++j) {
        left[j] = float(input[2 * j]) / 32768;
        right[j] = float(input[2 * j + 1]) / 32768;
    }
    std::set<std::string> seen;
    std::puts("preset\tmodel\tgraph\trate\tquality\tlatency\tnative_ns\thost_ns\tpercent\tcheck");
    for (int i = 0; i < lx::Count; ++i) {
        const auto &preset = lx::bank[i];
        auto graph = rd_algorithm(preset.id);
        require(graph);
        if (!mode.empty() && mode != "all" && mode != preset.id)
            continue;
        if (!seen.insert(graph).second && mode.empty())
            continue;
        auto engine =
            std::unique_ptr<rd_engine, decltype(&rd_destroy)>(rd_create(preset.id), rd_destroy);
        require(bool(engine));
        auto native = measure(
            [&](unsigned count) {
                for (unsigned j = 0; j < count; j += block)
                    require(rd_render(engine.get(), input.data(), output.data(), block) == RD_OK);
            },
            rounds, frames);
        lx::Core core;
        core.state->set(lx::Program, i);
        core.state->setQuality(quality);
        require(core.state->selected() == i);
        core.prepare(rate);
        auto full = measure(
            [&](unsigned count) {
                for (unsigned j = 0; j < count; j += block)
                    core.process(left.data(), right.data(), nullptr, nullptr, outL.data(), outR.data(),
                                 block, true);
            },
            rounds, frames);
        uint32_t sum = 0;
        for (auto data : {outL, outR})
            for (float x : data)
                sum = sum * 31 + std::bit_cast<uint32_t>(x);
        std::printf("%s\t%d\t%s\t%d\t%d\t%u\t%.2f\t%.2f\t%.3f\t%08x\n", preset.id, rd_at(i)->model,
                    graph, rate, quality, lx::Core::latency(rate, quality), native, full,
                    full * rate / 1e7, sum);
    }
    return seen.empty() ? 2 : 0;
}
