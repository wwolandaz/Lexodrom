#include "units.hpp"
#include "state_codec.hpp"
#include "public.sdk/source/vst/vstsinglecomponenteffect.h"
#include "public.sdk/source/common/pluginview.h"
#include "public.sdk/source/main/pluginfactory.h"
#include "pluginterfaces/base/ibstream.h"
#include "pluginterfaces/base/ustring.h"
#include "automation.hpp"
#include "pluginterfaces/vst/ivstprocesscontext.h"
#ifdef _WIN32
#include "winview.hpp"
#else
#import "view.hpp"
#endif
#include <cmath>
using namespace Steinberg;
using namespace Steinberg::Vst;
namespace {
const FUID uid(0x63AB854F, 0xFB0942E7, 0xA4DEAE89, 0x487C6101);
#ifdef _WIN32
#include "winpanel.hpp"
#else
class Panel final : public CPluginView {
    NSView *child = nil;
    std::shared_ptr<lx::Bank> bank;
    lx::Edit edit;
    std::shared_ptr<int> zoom;

  public:
    Panel(std::shared_ptr<lx::Bank> b, std::shared_ptr<int> z, lx::Edit e) : bank(b), edit(e), zoom(z) {
        setRect(ViewRect(0, 0, lx::Width, lx::Height));
    }
    ~Panel() override { [child removeFromSuperview]; }
    tresult PLUGIN_API isPlatformTypeSupported(FIDString t) override {
        return t && !strcmp(t, kPlatformTypeNSView) ? kResultTrue : kResultFalse;
    }
    tresult PLUGIN_API attached(void *p, FIDString t) override {
        if (!p || child || isPlatformTypeSupported(t) != kResultTrue)
            return kResultFalse;
        child = lx::makeView(
            [b = bank](lx::Display &d) {
                d.read(*b);
                return true;
            },
            edit, *zoom);
        if (!child)
            return kResultFalse;
        [(__bridge NSView *)p addSubview:child];
        return CPluginView::attached(p, t);
    }
    tresult PLUGIN_API removed() override {
        [child removeFromSuperview];
        child = nil;
        return CPluginView::removed();
    }
};
#endif
class Plugin final : public SingleComponentEffect {
    lx::Core core;
    std::shared_ptr<int> zoom = std::make_shared<int>(lx::DefaultZoomMs);
    double rate = 44100;
    bool offline = false;

  public:
    static FUnknown *create(void *) { return static_cast<IAudioProcessor *>(new Plugin); }
    tresult PLUGIN_API initialize(FUnknown *context) override {
        auto res = SingleComponentEffect::initialize(context);
        if (res != kResultOk)
            return res;
        addAudioInput(STR16("Main"), SpeakerArr::kStereo);
        addAudioInput(STR16("Sidechain"), SpeakerArr::kStereo, kAux, 0);
        addAudioOutput(STR16("Main"), SpeakerArr::kStereo);
        processContextRequirements.needTempo();
        auto *list = new ProgramList(STR16("Presets"), 0, kRootUnitId);
        String128 title{};
        for (auto &p : lx::bank) {
            UString(title, 128).fromAscii(p.name);
            list->addProgram(title);
        }
        addUnit(new Unit(STR16("Lexodrom"), kRootUnitId, kNoParentUnitId, 0));
        addProgramList(list);
        for (int k = 0; k < lx::Params; k++) {
            int flags = ParameterInfo::kCanAutomate, steps = 0;
            if (k == lx::Program)
                flags |= ParameterInfo::kIsProgramChange | ParameterInfo::kIsList;
            if (k == lx::Bypass)
                flags |= ParameterInfo::kIsBypass;
            if (k < lx::Start) {
                UString(title, 128).fromAscii(lx::spec[k].name);
                steps = lx::spec[k].hi - lx::spec[k].lo;
            } else {
                char tmp[32];
                snprintf(tmp, sizeof tmp, "Fader %02d", k - lx::Start + 1);
                UString(title, 128).fromAscii(tmp);
            }
            parameters.addParameter(title, nullptr, steps, core.state->normalized(k), flags, k);
        }
        return kResultOk;
    }
    tresult PLUGIN_API setBusArrangements(SpeakerArrangement *in, int32 ni, SpeakerArrangement *out,
                                          int32 no) override {
        auto legal = [](SpeakerArrangement a) {
            return a == SpeakerArr::kMono || a == SpeakerArr::kStereo;
        };
        if (!in || !out || ni < 1 || ni > 2 || no != 1 || !legal(in[0]) || !legal(out[0]) ||
            (ni == 2 && !legal(in[1]) && in[1] != SpeakerArr::kEmpty))
            return kResultFalse;
        for (int i = 0; i < ni; i++)
            static_cast<AudioBus *>(audioInputs.at(i).get())->setArrangement(in[i]);
        static_cast<AudioBus *>(audioOutputs.at(0).get())->setArrangement(out[0]);
        return kResultOk;
    }
    tresult PLUGIN_API setupProcessing(ProcessSetup &s) override {
        if (s.symbolicSampleSize != kSample32 || !(s.sampleRate >= 8000 && s.sampleRate <= 384000))
            return kResultFalse;
        rate = s.sampleRate;
        offline = s.processMode == kOffline;
        core.state->hostHz = rate;
        ++core.state->version;
        return SingleComponentEffect::setupProcessing(s);
    }
    tresult PLUGIN_API setActive(TBool on) override {
        if (!on) {
            core.stop();
            return kResultOk;
        }
        try {
            core.prepare(rate, offline);
        } catch (...) {
            return kResultFalse;
        }
        return kResultOk;
    }
    tresult PLUGIN_API setProcessing(TBool) override { return kResultOk; }
    uint32 PLUGIN_API getLatencySamples() override {
        return lx::Core::latency(rate, core.state->mode());
    }
    uint32 PLUGIN_API getTailSamples() override { return uint32(66 * rate); }
    ParamValue PLUGIN_API getParamNormalized(ParamID k) override {
        return k < lx::Params ? core.state->normalized(k) : 0;
    }
    tresult PLUGIN_API setParamNormalized(ParamID k, ParamValue x) override {
        if (k >= lx::Params || !std::isfinite(x))
            return kInvalidArgument;
        auto &b = *core.state;
        b.set(k, b.raw(k, b.selected(), x));
        return kResultOk;
    }
    tresult PLUGIN_API getParamStringByValue(ParamID k, ParamValue x, String128 s) override {
        if (k >= lx::Params || !s)
            return kInvalidArgument;
        auto &b = *core.state;
        int p = b.selected();
        UString(s, 128).fromAscii(b.label(k, p, b.raw(k, p, x)).c_str());
        return kResultOk;
    }
    tresult PLUGIN_API getParamValueByString(ParamID k, Vst::TChar *text, ParamValue &value) override {
        if (!text || k >= lx::Params)
            return kInvalidArgument;
        std::string str;
        for (int j = 0; j < 128 && text[j]; ++j) {
            if (text[j] > 127)
                return kResultFalse;
            str += char(text[j]);
        }
        auto &b = *core.state;
        int p = b.selected();
        auto raw = k < lx::Start ? lx::units::parseGlobal(k, b.get(k), str)
                                 : lx::units::parse(b.snapshot(p), k - lx::Start, str);
        if (!raw)
            return kResultFalse;
        value = b.norm(k, p, *raw);
        return kResultOk;
    }
    tresult PLUGIN_API getState(IBStream *st) override {
        if (!st)
            return kResultFalse;
        auto data = lx::codec::encode(core.state->save());
        size_t pos = 0;
        while (pos < data.size()) {
            int32 n = 0, remaining = int32(data.size() - pos);
            if (st->write(data.data() + pos, remaining, &n) != kResultOk || n <= 0 || n > remaining)
                return kResultFalse;
            pos += n;
        }
        return kResultOk;
    }
    tresult PLUGIN_API setState(IBStream *st) override {
        if (!st)
            return kResultFalse;
        lx::State s;
        lx::codec::Bytes data(lx::codec::HeaderSize);
        size_t pos = 0;
        auto read = [&]() {
            while (pos < data.size()) {
                int32 n = 0, remaining = int32(data.size() - pos);
                if (st->read(data.data() + pos, remaining, &n) != kResultOk || n <= 0 || n > remaining)
                    return false;
                pos += n;
            }
            return true;
        };
        if (!read())
            return kResultFalse;
        size_t size = lx::codec::sizeFor(data);
        if (!size)
            return kResultFalse;
        data.resize(size);
        if (!read() || !lx::codec::decode(data, s))
            return kResultFalse;
        int before = core.state->mode();
        if (!core.state->load(s))
            return kResultFalse;
        if (before != core.state->mode() && componentHandler)
            componentHandler->restartComponent(kLatencyChanged);
        return kResultOk;
    }
    tresult PLUGIN_API setComponentState(IBStream *st) override { return setState(st); }
    IPlugView *PLUGIN_API createView(FIDString name) override {
        if (!name || strcmp(name, ViewType::kEditor))
            return nullptr;
        return new Panel(core.state, zoom, [self = IPtr<Plugin>(this)](int k, int value) {
            if (k == lx::ZoomEdit) {
                if (lx::validZoom(value))
                    *self->zoom = value;
                return;
            }
            if (k == lx::QualityEdit) {
                if (self->core.state->setQuality(value)) {
                    self->setDirty(true);
                    if (self->componentHandler)
                        self->componentHandler->restartComponent(kLatencyChanged);
                }
                return;
            }
            self->beginEdit(k);
            self->core.state->set(k, value);
            self->performEdit(k, self->getParamNormalized(k));
            self->endEdit(k);
        });
    }
    tresult PLUGIN_API process(ProcessData &d) override {
        if (auto *c = d.processContext; c && (c->state & ProcessContext::kTempoValid))
            core.state->clock(c->tempo);
        auto &bank = *core.state;
        lx::Automation events(d.inputParameterChanges, bank, d.numSamples);
        // Hosts can flush parameters with no audio buses or zero samples.
        if (d.numSamples <= 0 || !d.numOutputs || !d.outputs) {
            events.apply(bank, std::max(1, int(d.numSamples)) - 1);
            return kResultOk;
        }
        if (d.symbolicSampleSize != kSample32)
            return kResultFalse;
        auto input = [&](int i, int ch) -> float * {
            if (!d.inputs || i >= d.numInputs || (i && !audioInputs.at(i)->isActive()))
                return nullptr;
            auto &b = d.inputs[i];
            return ch < b.numChannels && b.channelBuffers32 && !(b.silenceFlags & (1ull << ch))
                       ? b.channelBuffers32[ch]
                       : nullptr;
        };
        auto &o = d.outputs[0];
        if (o.numChannels < 1 || !o.channelBuffers32 || !o.channelBuffers32[0]) {
            events.apply(bank, d.numSamples - 1);
            return kResultOk;
        }
        const auto *left = input(0, 0), *right = input(0, 1);
        const auto *keyL = input(1, 0), *keyR = input(1, 1);
        auto *outR = o.numChannels > 1 ? o.channelBuffers32[1] : nullptr;
        const bool stereo = d.inputs && d.numInputs && d.inputs[0].numChannels > 1;
        try {
            for (int pos = 0; pos < d.numSamples;) {
                int end = events.apply(bank, pos);
                core.process(left ? left + pos : nullptr, right ? right + pos : nullptr,
                             keyL ? keyL + pos : nullptr, keyR ? keyR + pos : nullptr,
                             o.channelBuffers32[0] + pos, outR ? outR + pos : nullptr, end - pos, stereo);
                pos = end;
            }
        } catch (...) {
            // Offline program creation may fail. Never unwind through the host ABI.
            return kResultFalse;
        }
        o.silenceFlags = 0;
        return kResultOk;
    }
};
} // namespace
BEGIN_FACTORY_DEF("Relex", "", "")
DEF_CLASS2(INLINE_UID_FROM_FUID(uid), PClassInfo::kManyInstances, kVstAudioEffectClass, "Lexodrom", 0,
           "Fx|Reverb", LEXODROM_VERSION, kVstVersionString, Plugin::create)
END_FACTORY
