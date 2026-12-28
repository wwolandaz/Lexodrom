#include "pluginterfaces/vst/ivstparameterchanges.h"

namespace {
struct TestQueue final : IParamValueQueue {
    ParamID key;
    vector<pair<int32, double>> points;
    TestQueue(ParamID k, initializer_list<pair<int32, double>> p) : key(k), points(p) {}
    tresult queryInterface(const TUID, void **) override { return kNoInterface; }
    uint32 addRef() override { return 1; }
    uint32 release() override { return 1; }
    ParamID getParameterId() override { return key; }
    int32 getPointCount() override { return int32(points.size()); }
    tresult getPoint(int32 i, int32 &offset, ParamValue &value) override {
        if (unsigned(i) >= points.size())
            return kInvalidArgument;
        offset = points[i].first;
        value = points[i].second;
        return kResultOk;
    }
    tresult addPoint(int32, ParamValue, int32 &) override { return kNotImplemented; }
};
struct TestChanges final : IParameterChanges {
    vector<TestQueue *> queues;
    tresult queryInterface(const TUID, void **) override { return kNoInterface; }
    uint32 addRef() override { return 1; }
    uint32 release() override { return 1; }
    int32 getParameterCount() override { return int32(queues.size()); }
    IParamValueQueue *getParameterData(int32 i) override { return queues.at(i); }
    IParamValueQueue *addParameterData(const ParamID &, int32 &) override { return nullptr; }
};

void automation(Hosts &h) {
    // Exercise the actual host conversion, including every program and menu entry.
    for (int id = 0; id < lx::Start; ++id) {
        const auto &range = lx::spec[id];
        for (int raw = range.lo; raw <= range.hi; ++raw) {
            const auto expected = lx::Bank::norm(id, lx::Default, raw);
            String128 text{};
            ParamValue value = -1;
            OK(h.ctl->getParamStringByValue(id, expected, text));
            OK(h.ctl->getParamValueByString(id, text, value));
            REQUIRE(value == expected);
        }
    }
    // Reset a running AU without deactivation. Both dry and wet memories
    // must reproduce the first render after the transport returns to zero.
    OK(AudioUnitSetParameter(h.au, lx::Wet, 0, 0, 55.f, 0));
    preset = lx::Default;
    mode = 0;
    h.start();
    vector<array<float, 2>> first;
    for (int pass = 0; pass < 2; ++pass) {
        if (pass) {
            OK(AudioUnitReset(h.au, kAudioUnitScope_Global, 0));
            h.ts.mSampleTime = 0;
        }
        for (int n = 0; n < 64; ++n) {
            for (auto &channel : h.x.data)
                fill_n(channel, B, n % 3 == 0 ? .1f : 0.f);
            h.block(B);
            for (int j = 0; j < B; ++j) {
                array<float, 2> output{h.a.data[0][j], h.a.data[1][j]};
                if (!pass)
                    first.push_back(output);
                else
                    REQUIRE(output == first[n * B + j]);
            }
        }
    }
    h.stop();
    ProcessSetup setup{kOffline, kSample32, B, sr};
    OK(h.proc->setupProcessing(setup));
    h.data.processMode = kOffline;
    TestChanges changes;
    h.data.inputParameterChanges = &changes;
    auto beginRun = [&] {
        OK(h.ctl->setParamNormalized(lx::Program, 0));
        OK(h.ctl->setParamNormalized(lx::Wet, 1));
        OK(h.fx->setActive(true));
        OK(h.proc->setProcessing(true));
        changes.queues.clear();
    };
    auto endRun = [&] {
        OK(h.proc->setProcessing(false));
        OK(h.fx->setActive(false));
    };
    // A change at sample 255 cannot affect the first 255 frames. The middle
    // jump must survive even if the last point restores the original value.
    auto wet = [&](TestQueue *q) {
        beginRun();
        h.data.numSamples = B;
        for (auto &channel : h.x.data)
            for (float &v : channel)
                v = .25f;
        for (int j = 0; j < 2; ++j)
            OK(h.proc->process(h.data));
        if (q)
            changes.queues = {q};
        OK(h.proc->process(h.data));
        vector<array<float, 2>> audio;
        for (int j = 0; j < B; ++j)
            audio.push_back({h.v.data[0][j], h.v.data[1][j]});
        endRun();
        return audio;
    };
    TestQueue early(lx::Wet, {{0, 0}}), late(lx::Wet, {{254, 1}, {255, 0}}),
        middle(lx::Wet, {{63, 1}, {64, 0}, {191, 0}, {192, 1}});
    const auto control = wet(nullptr), a = wet(&early), b = wet(&late), c = wet(&middle);
    REQUIRE(a[128] != control[128]);
    REQUIRE(equal(b.begin(), b.begin() + 255, control.begin()) && b.back() != control.back());
    REQUIRE(equal(c.begin(), c.begin() + 64, control.begin()) && c[128] != control[128]);

    TestQueue program(lx::Program, {{0, double(lx::Default) / (Count - 1)}});
    auto bounce = [&](bool change, bool pause) {
        beginRun();
        vector<array<float, 2>> samples;
        uint32_t seed = 11;
        for (int n = 0; n < 128; ++n) {
            for (auto &ch : h.x.data)
                for (float &v : ch) {
                    seed = 1664525u * seed + 1013904223u;
                    v = float(int(seed >> 16) - 32768) / 131072;
                }
            changes.queues.clear();
            if (n == 8 && change)
                changes.queues = {&program};
            OK(h.proc->process(h.data));
            if (n == 8 && pause)
                this_thread::sleep_for(chrono::milliseconds(100));
            for (int j = 0; j < B; ++j)
                samples.push_back({h.v.data[0][j], h.v.data[1][j]});
        }
        endRun();
        return samples;
    };
    const auto fast = bounce(true, false);
    REQUIRE(fast == bounce(true, false));
    REQUIRE(fast == bounce(true, true));
    REQUIRE(fast != bounce(false, false));

    // Parameter-only flushes may list faders before Program.
    beginRun();
    TestQueue fader(lx::Start, {{0, 1}});
    changes.queues = {&fader, &program};
    h.data.numSamples = 0;
    OK(h.proc->process(h.data));
    REQUIRE(h.ctl->getParamNormalized(lx::Program) == program.points[0].second);
    REQUIRE(h.ctl->getParamNormalized(lx::Start) == 1);
    endRun();
    h.data.inputParameterChanges = nullptr;
    puts("VST3 host text, automation jumps, offline bounce and flush passed");
}
} // namespace
