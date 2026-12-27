#include "units.hpp"
#include "state_codec.hpp"
#import "view.hpp"
#import <AudioUnit/AUCocoaUIView.h>
#import <AudioToolbox/AudioUnitUtilities.h>
#include <AudioUnitSDK/AUBase.h>
#include <cmath>
using namespace lx;
using namespace ausdk;
@interface LXDRCocoaViewFactory : NSObject <AUCocoaUIBase>
@end
namespace {
constexpr UInt32 kDisplay = 'LxDs', kDetent = 'LxEd', kZoom = 'LxZm';
struct Detent {
    int32_t key, value;
};
float scale(unsigned id) {
    return id == lx::Input || id == lx::Output || id == Wet ? 10.f : 1.f;
}
float display(Bank &b, int id) {
    return id >= lx::Start ? float(b.normalized(id)) : b.get(id) / scale(id);
}
struct FactoryBank {
    AUPreset entries[Count]{};
    FactoryBank() {
        for (int i = 0; i < Count; i++)
            entries[i] = {i, CFStringCreateWithCString(nullptr, bank[i].name, kCFStringEncodingUTF8)};
    }
    ~FactoryBank() {
        for (auto &e : entries)
            CFRelease(e.presetName);
    }
};
FactoryBank &factory() {
    static FactoryBank f;
    return f;
}
} // namespace
class Lexodrom final : public AUBase {
    Core core;
    std::atomic<int> zoomMs{DefaultZoomMs};
    // Hosts automate continuous positions. Keep that position while it
    // still resolves to the same physical detent on the selected preset.
    std::atomic<float> automation[Slots]{};
    std::atomic<int> owner[Slots]{};
    int named = Default;
    void updateName() {
        int p = core.state->selected();
        if (p != named) {
            SetAFactoryPresetAsCurrent(factory().entries[p]);
            named = p;
        }
    }
    double sampleRate() { return Output(0).GetStreamFormat().mSampleRate; }

  public:
    explicit Lexodrom(AudioComponentInstance unit) : AUBase(unit, 2, 1) {
        CreateElements();
        SetAFactoryPresetAsCurrent(factory().entries[Default]);
    }
    OSStatus Initialize() override {
        if (Input(0).GetStreamFormat().mSampleRate != sampleRate())
            return kAudioUnitErr_FormatNotSupported;
        try {
            core.prepare(sampleRate());
        } catch (...) {
            return kAudioUnitErr_FailedInitialization;
        }
        return AUBase::Initialize();
    }
    OSStatus Reset(UInt32 s, UInt32 e) override {
        if (IsInitialized())
            try {
                core.reset();
            } catch (...) {
                return kAudioUnitErr_FailedInitialization;
            }
        return AUBase::Reset(s, e);
    }
    void Cleanup() override {
        core.stop();
        AUBase::Cleanup();
    }
    bool StreamFormatWritable(UInt32, UInt32) override { return !IsInitialized(); }
    bool ValidFormat(UInt32 s, UInt32 e, const AudioStreamBasicDescription &f) override {
        return (f.mChannelsPerFrame == 1 || f.mChannelsPerFrame == 2) && f.mSampleRate >= 8000 &&
               f.mSampleRate <= 384000 &&
               (f.mChannelsPerFrame == 1 || (f.mFormatFlags & kAudioFormatFlagIsNonInterleaved)) &&
               AUBase::ValidFormat(s, e, f);
    }
    UInt32 SupportedNumChannels(const AUChannelInfo **info) override {
        static const AUChannelInfo ch[] = {{1, 1}, {1, 2}, {2, 2}};
        if (info)
            *info = ch;
        return 3;
    }
    bool CanScheduleParameters() const override { return false; }
    bool SupportsTail() override { return true; }
    double GetTailTime() override { return 66.; }
    double GetLatency() override {
        return Core::latency(sampleRate(), core.state->mode()) / sampleRate();
    }
    OSStatus GetParameterList(UInt32 s, UInt32 *ids, UInt32 &n) override {
        n = s == kAudioUnitScope_Global ? Params : 0;
        if (ids)
            for (UInt32 i = 0; i < n; ++i)
                ids[i] = i;
        return noErr;
    }
    OSStatus GetParameterInfo(UInt32 s, UInt32 id, AudioUnitParameterInfo &info) override {
        if (s || id >= Params)
            return kAudioUnitErr_InvalidParameter;
        info = {};
        info.flags = kAudioUnitParameterFlag_IsReadable | kAudioUnitParameterFlag_IsWritable;
        info.unit = kAudioUnitParameterUnit_Generic;
        if (id < lx::Start) {
            auto a = spec[id];
            strlcpy(info.name, a.name, sizeof info.name);
            info.minValue = a.lo / scale(id);
            info.maxValue = a.hi / scale(id);
            info.defaultValue = a.initial / scale(id);
            if (id == Program || id == SyncNote || id == Reference)
                info.unit = kAudioUnitParameterUnit_Indexed;
            else if (id >= External)
                info.unit = kAudioUnitParameterUnit_Boolean;
            else if (id == Wet)
                info.unit = kAudioUnitParameterUnit_Percent;
            else if (id == LF || id == HF)
                info.unit = kAudioUnitParameterUnit_Hertz;
            else if (id == lx::Input || id == lx::Output || id == Threshold || id == CompTh)
                info.unit = kAudioUnitParameterUnit_Decibels;
            else if (id != Ring)
                info.unit = kAudioUnitParameterUnit_Milliseconds;
        } else {
            snprintf(info.name, sizeof info.name, "Fader %02u", id - lx::Start + 1);
            info.flags |= kAudioUnitParameterFlag_ValuesHaveStrings;
            info.maxValue = 1;
            info.defaultValue = Bank::norm(id, Default, bank[Default].c[id - lx::Start].initial);
        }
        FillInParameterName(info, CFStringCreateWithCString(nullptr, info.name, kCFStringEncodingUTF8),
                            true);
        return noErr;
    }
    OSStatus GetParameter(UInt32 id, UInt32 s, UInt32, Float32 &v) override {
        if (s || id >= Params)
            return kAudioUnitErr_InvalidParameter;
        if (id >= lx::Start) {
            int p = core.state->selected(), i = id - lx::Start;
            float position = automation[i];
            if (i >= bank[p].n ||
                (owner[i] == p + 1 && Bank::raw(id, p, position) == core.state->get(id))) {
                v = position;
                return noErr;
            }
        }
        v = display(*core.state, id);
        return noErr;
    }
    OSStatus SetParameter(UInt32 id, UInt32 s, UInt32, Float32 v, UInt32) override {
        if (s || id >= Params || !std::isfinite(v))
            return kAudioUnitErr_InvalidParameter;
        if (id >= lx::Start) {
            int p = core.state->selected(), i = id - lx::Start;
            automation[i] = std::clamp(v, 0.f, 1.f);
            owner[i] = p + 1;
            if (i >= bank[p].n)
                return noErr;
        }
        int value = id >= lx::Start ? Bank::raw(id, core.state->selected(), v)
                                    : int(lroundf(std::clamp(v, -100000.f, 100000.f) * scale(id)));
        core.state->set(id, value);
        return noErr;
    }
    OSStatus GetPresets(CFArrayRef *out) const override {
        if (out) {
            auto a = CFArrayCreateMutable(nullptr, Count, nullptr);
            for (auto &p : factory().entries)
                CFArrayAppendValue(a, &p);
            *out = a;
        }
        return noErr;
    }
    OSStatus NewFactoryPresetSet(const AUPreset &q) override {
        if (unsigned(q.presetNumber) >= Count)
            return kAudioUnitErr_InvalidPropertyValue;
        named = q.presetNumber;
        core.state->resetPreset(named);
        SetAFactoryPresetAsCurrent(factory().entries[q.presetNumber]);
        return noErr;
    }
    OSStatus SaveState(CFPropertyListRef *out) override {
        updateName();
        auto err = AUBase::SaveState(out);
        if (err)
            return err;
        auto d = CFDictionaryCreateMutableCopy(nullptr, 0, (CFDictionaryRef)*out);
        CFRelease(*out);
        auto data = codec::encode(core.state->save());
        auto bytes = CFDataCreate(nullptr, data.data(), data.size());
        CFDictionarySetValue(d, CFSTR("LexodromState"), bytes);

        CFRelease(bytes);
        *out = d;
        return noErr;
    }
    OSStatus RestoreState(CFPropertyListRef value) override {
        if (!value || CFGetTypeID(value) != CFDictionaryGetTypeID())
            return kAudioUnitErr_InvalidPropertyValue;
        auto d = (CFDataRef)CFDictionaryGetValue((CFDictionaryRef)value, CFSTR("LexodromState"));
        if (!d)
            return AUBase::RestoreState(value);
        if (CFGetTypeID(d) != CFDataGetTypeID() || CFDataGetLength(d) < 4)
            return kAudioUnitErr_InvalidPropertyValue;
        State s;
        if (!codec::decode({CFDataGetBytePtr(d), size_t(CFDataGetLength(d))}, s))
            return kAudioUnitErr_InvalidPropertyValue;
        const int before = core.state->mode();
        if (!core.state->load(s))
            return kAudioUnitErr_InvalidPropertyValue;
        if (before != core.state->mode())
            PropertyChanged(kAudioUnitProperty_Latency, 0, 0);
        named = s.program;
        auto name = (CFStringRef)CFDictionaryGetValue((CFDictionaryRef)value, CFSTR(kAUPresetNameKey));
        if (name && CFGetTypeID(name) == CFStringGetTypeID() &&
            !CFEqual(name, factory().entries[named].presetName))
            return NewCustomPresetSet({-1, name});
        SetAFactoryPresetAsCurrent(factory().entries[named]);
        return noErr;
    }
    OSStatus GetPropertyInfo(UInt32 id, UInt32 s, UInt32 e, UInt32 &n, bool &w) override {
        if (!s && !e) {
            if (id == kAudioUnitProperty_ParameterStringFromValue ||
                id == kAudioUnitProperty_ParameterValueFromString) {
                n = id == kAudioUnitProperty_ParameterStringFromValue
                        ? sizeof(AudioUnitParameterStringFromValue)
                        : sizeof(AudioUnitParameterValueFromString);
                w = false;
                return noErr;
            }
            if (id == kAudioUnitProperty_CocoaUI) {
                n = sizeof(AudioUnitCocoaViewInfo);
                w = false;
                return noErr;
            }
            if (id == kZoom) {
                n = sizeof(int);
                w = true;
                return noErr;
            }
            if (id == kDisplay) {
                n = sizeof(lx::Display);
                w = false;
                return noErr;
            }
            if (id == kDetent) {
                n = sizeof(Detent);
                w = true;
                return noErr;
            }
            if (id == kAudioUnitProperty_BypassEffect) {
                n = sizeof(UInt32);
                w = true;
                return noErr;
            }
        }
        return AUBase::GetPropertyInfo(id, s, e, n, w);
    }
    OSStatus GetProperty(UInt32 id, UInt32 s, UInt32 e, void *data) override {
        if (id == kAudioUnitProperty_PresentPreset)
            updateName();
        if (!s && !e) {
            if (id == kAudioUnitProperty_ParameterStringFromValue) {
                auto &a = *static_cast<AudioUnitParameterStringFromValue *>(data);
                auto &b = *core.state;
                int p = b.selected();
                if (a.inParamID < lx::Start || a.inParamID >= Params)
                    return kAudioUnitErr_InvalidParameter;
                const int v = a.inValue ? Bank::raw(a.inParamID, p, *a.inValue) : b.get(a.inParamID);
                auto label = b.label(a.inParamID, p, v);
                a.outString = CFStringCreateWithCString(nullptr, label.c_str(), kCFStringEncodingUTF8);
                return a.outString ? noErr : kAudioUnitErr_InvalidPropertyValue;
            }
            if (id == kAudioUnitProperty_ParameterValueFromString) {
                auto &a = *static_cast<AudioUnitParameterValueFromString *>(data);
                char text[193];
                if (a.inParamID < lx::Start || a.inParamID >= Params || !a.inString ||
                    !CFStringGetCString(a.inString, text, sizeof text, kCFStringEncodingUTF8))
                    return kAudioUnitErr_InvalidParameter;
                auto &b = *core.state;
                int p = b.selected();
                auto raw = units::parse(b.snapshot(p), a.inParamID - lx::Start, text);
                if (!raw)
                    return kAudioUnitErr_InvalidPropertyValue;
                a.outValue = Bank::norm(a.inParamID, p, *raw);
                return noErr;
            }
            if (id == kZoom) {
                int ms = zoomMs.load();
                memcpy(data, &ms, sizeof ms);
                return noErr;
            }
            if (id == kDisplay) {
                lx::Display frame{};
                frame.read(*core.state);
                frame.s.hostHz = sampleRate();
                memcpy(data, &frame, sizeof frame);
                return noErr;
            }
            if (id == kAudioUnitProperty_CocoaUI) {
                auto &info = *static_cast<AudioUnitCocoaViewInfo *>(data);
                NSURL *url = [NSBundle bundleForClass:LXDRCocoaViewFactory.class].bundleURL;
                info.mCocoaAUViewBundleLocation = (CFURLRef)CFBridgingRetain(url);
                info.mCocoaAUViewClass[0] = (CFStringRef)CFBridgingRetain(@"LXDRCocoaViewFactory");
                return noErr;
            }
            if (id == kAudioUnitProperty_BypassEffect) {
                *static_cast<UInt32 *>(data) = core.state->get(Bypass);
                return noErr;
            }
        }
        return AUBase::GetProperty(id, s, e, data);
    }
    OSStatus SetProperty(UInt32 id, UInt32 s, UInt32 e, const void *data, UInt32 n) override {
        if (!s && !e && id == kZoom && n == sizeof(int)) {
            int ms;
            memcpy(&ms, data, n);
            if (!validZoom(ms))
                return kAudioUnitErr_InvalidPropertyValue;
            zoomMs = ms;
            return noErr;
        }
        if (!s && !e && id == kDetent && n == sizeof(Detent)) {
            Detent d;
            memcpy(&d, data, sizeof d);
            if (d.key == QualityEdit) {
                if (unsigned(d.value) >= converter::Modes)
                    return kAudioUnitErr_InvalidPropertyValue;
                if (core.state->setQuality(d.value)) {
                    PropertyChanged(kAudioUnitProperty_Latency, 0, 0);
                    PropertyChanged(kAudioUnitProperty_ClassInfo, 0, 0);
                }
                return noErr;
            }
            if (unsigned(d.key) >= Params)
                return kAudioUnitErr_InvalidParameter;
            if (d.key >= lx::Start)
                owner[d.key - lx::Start] = 0;
            core.state->set(d.key, d.value);
            return noErr;
        }
        if (!s && !e && id == kAudioUnitProperty_BypassEffect && n == 4) {
            core.state->set(Bypass, *static_cast<const UInt32 *>(data) != 0);
            return noErr;
        }
        return AUBase::SetProperty(id, s, e, data, n);
    }
    OSStatus Render(AudioUnitRenderActionFlags &flags, const AudioTimeStamp &time, UInt32 n) override {
        auto err = PullInput(0, flags, time, n);
        if (err)
            return err;
        auto &in = Input(0).GetBufferList();
        auto &out = Output(0).GetBufferList();
        auto ch = [](AudioBufferList &b, unsigned i) -> float * {
            return i < b.mNumberBuffers ? (float *)b.mBuffers[i].mData : nullptr;
        };
        float *kl = nullptr, *kr = nullptr;
        if (Input(1).IsActive() && core.state->get(External)) {
            auto f = flags & ~kAudioUnitRenderAction_OutputIsSilence;
            if (!PullInput(1, f, time, n) && !(f & kAudioUnitRenderAction_OutputIsSilence)) {
                auto &key = Input(1).GetBufferList();
                kl = ch(key, 0);
                kr = ch(key, 1);
            }
        }
        double beat = 0, bpm = 0;
        if (!CallHostBeatAndTempo(&beat, &bpm))
            core.state->clock(bpm);
        bool mute = flags & kAudioUnitRenderAction_OutputIsSilence;
        if (!ch(out, 0))
            return kAudioUnitErr_NoConnection;
        core.process(mute ? nullptr : ch(in, 0), mute ? nullptr : ch(in, 1), kl, kr, ch(out, 0),
                     ch(out, 1), n);
        flags &= ~kAudioUnitRenderAction_OutputIsSilence;
        return noErr;
    }
};
AUSDK_COMPONENT_ENTRY(ausdk::AUBaseFactory, Lexodrom)
@implementation LXDRCocoaViewFactory
- (unsigned)interfaceVersion {
    return 0;
}
- (NSString *)description {
    return @"Lexodrom";
}
- (NSView *)uiViewForAudioUnit:(AudioUnit)au withSize:(NSSize)size {
    int zoom = DefaultZoomMs;
    UInt32 bytes = sizeof zoom;
    AudioUnitGetProperty(au, kZoom, 0, 0, &zoom, &bytes);
    return makeView(
        [au](lx::Display &d) {
            UInt32 n = sizeof d;
            return !AudioUnitGetProperty(au, kDisplay, 0, 0, &d, &n) && n == sizeof d;
        },
        [au](int id, int v) {
            if (id == ZoomEdit) {
                AudioUnitSetProperty(au, kZoom, 0, 0, &v, sizeof v);
                return;
            }
            if (id == QualityEdit) {
                Detent d{id, v};
                AudioUnitSetProperty(au, kDetent, 0, 0, &d, sizeof d);
                return;
            }
            AudioUnitParameter p{au, AudioUnitParameterID(id), 0, 0};
            AudioUnitEvent ev{};
            ev.mArgument.mParameter = p;
            ev.mEventType = kAudioUnitEvent_BeginParameterChangeGesture;
            AUEventListenerNotify(nullptr, nullptr, &ev);
            Detent d{id, v};
            AudioUnitSetProperty(au, kDetent, 0, 0, &d, sizeof d);
            AUParameterListenerNotify(nullptr, nullptr, &p);
            ev.mEventType = kAudioUnitEvent_EndParameterChangeGesture;
            AUEventListenerNotify(nullptr, nullptr, &ev);
        },
        zoom);
}
@end
