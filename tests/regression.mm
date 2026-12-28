#include "units.hpp"
#include "state_codec.hpp"
#include "pluginterfaces/vst/ivstaudioprocessor.h"
#include "pluginterfaces/vst/ivsteditcontroller.h"
#include "pluginterfaces/vst/ivstprocesscontext.h"
#include "public.sdk/source/common/memorystream.h"
#import <AudioToolbox/AudioToolbox.h>
#import "view.hpp"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>
using namespace Steinberg;
using namespace Steinberg::Vst;
using namespace std;
using lx::Count;
using lx::State;
const auto &programs = lx::bank;
static int preset = -1, mode = -1;
#define REQUIRE(x)                                                                                     \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "p=%d q=%d line=%d failed %s\n", preset, mode, __LINE__, #x);              \
            exit(1);                                                                                   \
        }                                                                                              \
    } while (0)
#define OK(x)                                                                                          \
    do {                                                                                               \
        auto status = (x);                                                                             \
        if (status) {                                                                                  \
            fprintf(stderr, "status %d\n", int(status));                                               \
            REQUIRE(status == 0);                                                                      \
        }                                                                                              \
    } while (0)
constexpr int sr = 48000, B = 256;
struct Audio {
    float data[2][B]{};
    float *ptr[2] = {data[0], data[1]};
};
static OSStatus feed(void *ctx, AudioUnitRenderActionFlags *, const AudioTimeStamp *, UInt32, UInt32 n,
                     AudioBufferList *b) {
    if (n > B || b->mNumberBuffers != 2)
        return -1;
    auto &x = *static_cast<Audio *>(ctx);
    for (int ch = 0; ch < 2; ch++)
        memcpy(b->mBuffers[ch].mData, x.ptr[ch], 4 * n);
    return 0;
}
struct Hosts {
    AudioUnit au = nullptr;
    CFBundleRef bundle, localAU = nullptr;
    IPluginFactory *factory;
    IComponent *fx{};
    IAudioProcessor *proc{};
    IEditController *ctl{};
    bool (*leave)();
    Audio x, a, v;
    AudioTimeStamp ts{};
    AudioBusBuffers in, out;
    ProcessData data;
    ProcessContext ctx{};
    Hosts() {
        AudioComponentDescription desc = {'aufx', 'Lxdr', 'Rlex', 0, 0};
        NSString *plugins = [NSProcessInfo processInfo].environment[@"LEXODROM_TEST_PLUGINS"];
        AudioComponent unit;
        if (plugins) {
            // Isolate the build-tree AU from the installed version and the system cache.
            auto path = [plugins stringByAppendingPathComponent:@"Lexodrom.component"];
            auto url = [NSURL fileURLWithPath:path isDirectory:YES];
            localAU = CFBundleCreate(nullptr, (__bridge CFURLRef)url);
            REQUIRE(localAU && CFBundleLoadExecutable(localAU));
            auto createAU = (AudioComponentFactoryFunction)CFBundleGetFunctionPointerForName(
                localAU, CFSTR("LexodromFactory"));
            REQUIRE(createAU);
            desc.componentSubType = 'LxTs';
            unit = AudioComponentRegister(&desc, CFSTR("Lexodrom: Test"), EXPECTED_AU_VERSION, createAU);
        } else {
            unit = AudioComponentFindNext(nullptr, &desc);
        }
        REQUIRE(unit);
        UInt32 ver = 0;
        OK(AudioComponentGetVersion(unit, &ver));
        REQUIRE(ver == EXPECTED_AU_VERSION);
        OK(AudioComponentInstanceNew(unit, &au));
        AudioStreamBasicDescription fmt{};
        UInt32 len = sizeof fmt;
        OK(AudioUnitGetProperty(au, kAudioUnitProperty_StreamFormat, 2, 0, &fmt, &len));
        fmt.mSampleRate = sr;
        REQUIRE(fmt.mChannelsPerFrame == 2 && fmt.mBytesPerFrame == 4);
        for (int scope : {1, 2})
            OK(AudioUnitSetProperty(au, kAudioUnitProperty_StreamFormat, scope, 0, &fmt, len));
        AURenderCallbackStruct cb{feed, &x};
        OK(AudioUnitSetProperty(au, kAudioUnitProperty_SetRenderCallback, 1, 0, &cb, sizeof cb));
        auto folder = plugins ?: [NSHomeDirectory() stringByAppendingPathComponent:
                                                     @"Library/Audio/Plug-Ins/VST3"];
        NSURL *url = [NSURL fileURLWithPath:[folder stringByAppendingPathComponent:@"Lexodrom.vst3"]
                                isDirectory:YES];
        bundle = CFBundleCreate(nullptr, (__bridge CFURLRef)url);
        REQUIRE(bundle && CFBundleLoadExecutable(bundle));
        auto entry =
            (bool (*)(CFBundleRef))CFBundleGetFunctionPointerForName(bundle, CFSTR("bundleEntry"));
        leave = (bool (*)())CFBundleGetFunctionPointerForName(bundle, CFSTR("bundleExit"));
        auto create = (IPluginFactory * (*)())
            CFBundleGetFunctionPointerForName(bundle, CFSTR("GetPluginFactory"));
        REQUIRE(entry && leave && create && entry(bundle));
        factory = create();
        PClassInfo cl;
        OK(factory->getClassInfo(0, &cl));
        OK(factory->createInstance(cl.cid, IComponent::iid, (void **)&fx));
        OK(fx->initialize(nullptr));
        OK(fx->queryInterface(IAudioProcessor::iid, (void **)&proc));
        OK(fx->queryInterface(IEditController::iid, (void **)&ctl));
        ProcessSetup setup{kRealtime, kSample32, B, sr};
        OK(proc->setupProcessing(setup));
        in.numChannels = out.numChannels = 2;
        in.channelBuffers32 = x.ptr;
        out.channelBuffers32 = v.ptr;
        data.symbolicSampleSize = kSample32;
        data.inputs = &in;
        data.outputs = &out;
        data.numInputs = data.numOutputs = 1;
        ctx.sampleRate = sr;
        data.processContext = &ctx;
    }
    ~Hosts() {
        AudioComponentInstanceDispose(au);
        if (localAU)
            CFRelease(localAU);
        proc->release();
        ctl->release();
        fx->terminate();
        fx->release();
        factory->release();
        leave();
        CFRelease(bundle);
    }
    State read() {
        CFPropertyListRef dict = nullptr;
        UInt32 n = sizeof dict;
        OK(AudioUnitGetProperty(au, kAudioUnitProperty_ClassInfo, 0, 0, &dict, &n));
        auto bytes = (CFDataRef)CFDictionaryGetValue((CFDictionaryRef)dict, CFSTR("LexodromState"));
        State s;
        REQUIRE(bytes &&
                lx::codec::decode({CFDataGetBytePtr(bytes), size_t(CFDataGetLength(bytes))}, s));
        MemoryStream stream;
        OK(fx->getState(&stream));
        REQUIRE(stream.getSize() == CFDataGetLength(bytes));
        REQUIRE(!memcmp(CFDataGetBytePtr(bytes), stream.getData(), stream.getSize()));
        CFRelease(dict);
        return s;
    }
    void write(State s) { restore(lx::codec::encode(s), s); }
    void restore(lx::codec::Bytes data, const State &s) {
        auto b = CFDataCreate(nullptr, data.data(), data.size());
        NSDictionary *dict = @{@"LexodromState" : (__bridge NSData *)b};
        auto ref = (__bridge CFPropertyListRef)dict;
        OK(AudioUnitSetProperty(au, kAudioUnitProperty_ClassInfo, 0, 0, &ref, sizeof ref));
        CFRelease(b);
        MemoryStream stream(data.data(), data.size());
        OK(fx->setState(&stream));
        REQUIRE(read() == s);
    }
    void program(int p) {
        AUPreset name{p, nullptr};
        OK(AudioUnitSetProperty(au, kAudioUnitProperty_PresentPreset, 0, 0, &name, sizeof name));
        OK(ctl->setParamNormalized(0, double(p) / (Count - 1)));
    }
    void start() {
        OK(AudioUnitInitialize(au));
        OK(fx->setActive(true));
        OK(proc->setProcessing(true));
        ts = {};
        ts.mFlags = kAudioTimeStampSampleTimeValid;
        double delay = 0;
        UInt32 len = sizeof delay;
        OK(AudioUnitGetProperty(au, kAudioUnitProperty_Latency, 0, 0, &delay, &len));
        REQUIRE(lround(delay * sr) == proc->getLatencySamples());
        REQUIRE(proc->getLatencySamples() == (mode == 0 ? 128 : mode == 1 ? 192 : 441));
    }
    void stop() {
        OK(AudioUnitUninitialize(au));
        OK(proc->setProcessing(false));
        OK(fx->setActive(false));
    }
    void control(int j, float x) {
        OK(AudioUnitSetParameter(au, lx::Start + j, 0, 0, x, 0));
        OK(ctl->setParamNormalized(lx::Start + j, x));
    }
    unsigned block(int n) {
        struct {
            UInt32 count;
            AudioBuffer buffers[2];
        } buffers{2, {{1, UInt32(4 * n), a.ptr[0]}, {1, UInt32(4 * n), a.ptr[1]}}};
        AudioUnitRenderActionFlags flags = 0;
        OK(AudioUnitRender(au, &flags, &ts, 0, n, (AudioBufferList *)&buffers));
        ts.mSampleTime += n;
        data.numSamples = n;
        out.silenceFlags = 0;
        OK(proc->process(data));
        lx::Display d;
        UInt32 len = sizeof d;
        OK(AudioUnitGetProperty(au, 'LxDs', 0, 0, &d, &len));
        REQUIRE(d.s.program == preset && d.s.quality == mode);
        return d.headroom;
    }
};
struct Stats {
    double energy[2]{}, tail = 0, peak = 0, maxError = 0;
    int first = -1, diff = 0, clips = 0, changed = 0;
    unsigned mask = 0;
};
int selectControl(int p) {
    auto &pr = programs[p];
    if (!pr.model)
        return 1;
    for (auto key : {"RT MID", "RT", "MIX", "LEFT DELAY", "DELAY BAND 1", "L DLY1 LVL", "PREDELAY",
                     "MASTER DLY", "L SPEED"})
        for (int j = 0; j < pr.n; j++)
            if (string_view(pr.c[j].name).starts_with(key) && pr.c[j].hi > pr.c[j].lo)
                return j;
    return 0;
}
void trial(Hosts &h, State s, int j, vector<array<float, 2>> &ref, bool live = false, float pos = -1) {

    auto &pr = programs[preset];
    int frames = string_view(pr.id) == "70-2-61" ? 5 * sr : sr * 3 / 2;
    int start = 4096;
    if (!live) {
        h.write(s);
        h.start();
    }
    Stats st;
    uint32_t seed = 89283;
    for (int i = 0; i < frames; i += B) {
        if (!i && j >= 0) {
            auto &c = pr.c[j];
            float target = c.initial > (c.lo + c.hi) / 2 ? .25f : .75f;
            h.control(j, pos < 0 ? target : pos);
        }
        int n = min(B, frames - i);
        for (int k = 0; k < n; k++)
            for (int ch = 0; ch < 2; ch++) {
                seed = seed * 1664525 + 1013904223;
                h.x.ptr[ch][k] =
                    i + k >= start && i + k < start + 9600 ? (int(seed >> 16) - 32768) / 400000.f : 0;
            }
        st.mask |= h.block(n);
        for (int k = 0; k < n; k++)
            for (int ch = 0; ch < 2; ch++) {
                float a = h.a.ptr[ch][k], v = h.v.ptr[ch][k];
                REQUIRE(isfinite(a) && isfinite(v));
                st.diff += memcmp(&a, &v, 4) != 0;
                st.maxError = max(st.maxError, abs(double(a) - v));
                if (i + k >= start) {
                    st.energy[ch] += double(a) * a;
                    if (i + k > start + sr / 2)
                        st.tail += double(a) * a;
                    if (st.first < 0 && abs(a) > 1e-5)
                        st.first = i + k - start;
                    st.peak = max(st.peak, abs(double(a)));
                    st.clips += abs(a) >= 1;
                }
                if (j < 0)
                    ref[i + k][ch] = a;
                else
                    st.changed += ref[i + k][ch] != a;
            }
    }
    auto got = h.read();
    REQUIRE(got.program == preset && got.quality == mode);
    if (!live)
        h.stop();
    printf("%d\t%s\t%d\t%d\t%d\t%d\t%.9g\t%.9g\t%.9g\t%.9g\t%d\t%u\t%d\t%.9g\t%d\t%d\n", preset, pr.id,
           mode, j, j < 0 ? -1 : got.values[preset][j], st.first, st.energy[0], st.energy[1], st.tail,
           st.peak, st.clips, st.mask, st.diff, st.maxError, st.changed, pr.n);
    fflush(stdout);
}
void more(Hosts &h, State s, vector<array<float, 2>> &ref) {
    mode = 0;
    for (int p : {0, 280, 282, 288, 289, 290, 297, 298}) {
        preset = p;
        s.program = p;
        int j = selectControl(p);
        trial(h, s, -1, ref);
        for (float x : {0.f, .125f, .5f, 1.f})
            trial(h, s, j, ref, false, x);
        if (p == 0) {
            trial(h, s, 0, ref, false, .125f);
            trial(h, s, 1, ref, false, .9f);
        } else {
            REQUIRE(programs[p].c[6].initial == 99);
            s.values[p][6] = 139;
            trial(h, s, -1, ref);
            trial(h, s, 5, ref, false, .75f);
            s.values[p][6] = 99;
        }
    }
}
#include "pluginterfaces/vst/ivstunits.h"
#include "names.inc"
#include "pickup.inc"
#include "joint.inc"
#include "automation.inc"
int main(int argc, char **argv) {
    @autoreleasepool {
        REQUIRE(argc >= 4);
        Hosts h;
        if (string_view(argv[1]) == "automation") {
            automation(h);
            return 0;
        }
        if (string_view(argv[1]) == "legacy") {
            NSData *file = [NSData dataWithContentsOfFile:[NSString stringWithUTF8String:argv[2]]];
            REQUIRE(file.length == 58692);
            auto ptr = static_cast<const uint8_t *>(file.bytes);
            auto expected = lx::Bank{}.save();
            expected.strip[lx::Wet - 1] = 435;
            h.restore({ptr, ptr + file.length}, expected);
            puts("AU 0.1.18 project at 43.5% wet restored by AU and VST3");
            return 0;
        }
        if (string_view(argv[1]) == "names") {
            names(h);
            return 0;
        }
        State initial = h.read();
        vector<array<float, 2>> ref(sr * 5);
        if (string_view(argv[1]) == "pdl") {
            for (int p = 0; p < 13; p++)
                if (auto law = lx::pdl::forId(programs[p].id)) {
                    preset = p;
                    State s = initial;
                    s.program = p;
                    for (mode = 0; mode < 3; mode++) {
                        s.quality = mode;
                        trial(h, s, -1, ref);
                        for (int raw : {1, 2, law->stop / 2, law->stop, 255})
                            trial(h, s, 5, ref, false, float(raw) / 255);
                    }
                }
            return 0;
        }
        if (string_view(argv[1]) == "joint") {
            joint(h, initial);
            return 0;
        }
        if (string_view(argv[1]) == "recall") {
            recall(h, initial, atoi(argv[2]), atoi(argv[3]));
            return 0;
        }
        if (string_view(argv[1]) == "pickup") {
            pickup(h, initial, atoi(argv[2]), atoi(argv[3]));
            return 0;
        }
        if (string_view(argv[1]) == "probe") {
            more(h, initial, ref);
            return 0;
        }
        if (string_view(argv[1]) == "switch") {
            mode = 0;
            h.start();
            for (int p = atoi(argv[2]); p < Count; p += atoi(argv[3]))
                @autoreleasepool {
                    preset = p;
                    h.program(p);
                    this_thread::sleep_for(chrono::milliseconds(155));
                    trial(h, initial, -1, ref, true);
                }
            h.stop();
            return 0;
        }
        for (int p = atoi(argv[1]); p < atoi(argv[2]); p += atoi(argv[3]))
            @autoreleasepool {
                preset = p;
                auto &pr = programs[p];
                h.program(p);
                State s = h.read();
                REQUIRE(s.program == p);
                for (int j = 0; j < pr.n; j++)
                    REQUIRE(s.values[p][j] == pr.c[j].initial);
                for (int q = 0; q < 3; q++) {
                    mode = q;
                    s.quality = q;
                    trial(h, s, -1, ref);
                    if (q == 0)
                        trial(h, s, argc > 4 ? atoi(argv[4]) : selectControl(p), ref);
                }
                h.write(s);
                for (int j = 0; j < pr.n; j++) {
                    auto &c = pr.c[j];
                    h.control(j, c.initial == c.lo ? 1 : 0);
                }
                State modified = h.read();
                for (int j = 0; j < pr.n; j++) {
                    auto &c = pr.c[j];
                    REQUIRE(modified.values[p][j] == (c.initial == c.lo ? c.hi : c.lo));
                }
                h.write(initial);
                h.write(modified);
                h.write(initial);
            }
    }
}
