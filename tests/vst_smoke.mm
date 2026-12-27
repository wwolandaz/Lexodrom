#include "pluginterfaces/vst/ivstaudioprocessor.h"
#include "pluginterfaces/vst/ivsteditcontroller.h"
#include "pluginterfaces/vst/ivstprocesscontext.h"
#include "pluginterfaces/gui/iplugview.h"
#include "public.sdk/source/common/memorystream.h"
#define VST_SMOKE
#include "smoke.mm"
using namespace Steinberg;
using namespace Steinberg::Vst;
class ProbeHandler final : public IComponentHandler {
  public:
    int changes = 0;
    tresult PLUGIN_API queryInterface(const TUID, void **out) override {
        *out = nullptr;
        return kNoInterface;
    }
    uint32 PLUGIN_API addRef() override { return 1; }
    uint32 PLUGIN_API release() override { return 1; }
    tresult PLUGIN_API beginEdit(ParamID) override { return kResultOk; }
    tresult PLUGIN_API performEdit(ParamID, ParamValue) override { return kResultOk; }
    tresult PLUGIN_API endEdit(ParamID) override { return kResultOk; }
    tresult PLUGIN_API restartComponent(int32 flags) override {
        if (flags & kLatencyChanged)
            ++changes;
        return kResultOk;
    }
};
int main(int argc, char **argv) {
    @autoreleasepool {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyProhibited];
        CHECK(argc == 2);
        auto b = CFBundleCreate(
            nullptr, (__bridge CFURLRef)[NSURL fileURLWithPath:[NSString stringWithUTF8String:argv[1]]
                                                   isDirectory:YES]);
        CHECK(b && CFBundleLoadExecutable(b));
        auto entry = (bool (*)(CFBundleRef))CFBundleGetFunctionPointerForName(b, CFSTR("bundleEntry"));
        auto leave = (bool (*)())CFBundleGetFunctionPointerForName(b, CFSTR("bundleExit"));
        auto create =
            (IPluginFactory * (*)()) CFBundleGetFunctionPointerForName(b, CFSTR("GetPluginFactory"));
        CHECK(entry && leave && create && entry(b));
        auto f = create();
        PClassInfo cl;
        CHECK(f && f->getClassInfo(0, &cl) == 0);
        IComponent *fx = nullptr;
        CHECK(f->createInstance(cl.cid, IComponent::iid, (void **)&fx) == 0 && fx);
        CHECK(fx->initialize(nullptr) == 0);
        IAudioProcessor *proc = nullptr;
        IEditController *ctl = nullptr;
        CHECK(fx->queryInterface(IAudioProcessor::iid, (void **)&proc) == 0);
        CHECK(fx->queryInterface(IEditController::iid, (void **)&ctl) == 0);
        ProcessSetup setup{kRealtime, kSample32, 256, 48000};
        CHECK(!proc->setupProcessing(setup));
        CHECK(!fx->setActive(true));
        CHECK(!proc->setProcessing(true));
        CHECK(proc->getLatencySamples() == 128);
        puts("VST3 48000 Hz latency 128 samples");
        auto v = ctl->createView(ViewType::kEditor);
        CHECK(v);
        ViewRect bounds;
        CHECK(!v->getSize(&bounds));
        NSWindow *win = [[NSWindow alloc]
            initWithContentRect:NSMakeRect(0, 0, bounds.getWidth(), bounds.getHeight())
                      styleMask:NSWindowStyleMaskBorderless
                        backing:NSBackingStoreBuffered
                          defer:NO];
        CHECK(!v->attached((__bridge void *)win.contentView, kPlatformTypeNSView));
        [win setFrameOrigin:NSMakePoint(-8000, -8000)];
        [win orderBack:nil];
        NSView *w = win.contentView.subviews.firstObject;
        CHECK([NSStringFromClass(w.class) isEqual:@"LXDRNativeVSTCanvas"]);
        float x[256]{}, l[256], r[256], *in[] = {x, x}, *out[] = {l, r};
        x[0] = .25;
        AudioBusBuffers a, z;
        a.numChannels = z.numChannels = 2;
        a.channelBuffers32 = in;
        z.channelBuffers32 = out;
        ProcessContext ctx{};
        ctx.tempo = 150;
        ctx.state = ProcessContext::kTempoValid;
        ProcessData d;
        d.symbolicSampleSize = kSample32;
        d.numSamples = 256;
        d.inputs = &a;
        d.outputs = &z;
        d.numInputs = d.numOutputs = 1;
        d.processContext = &ctx;
        CHECK(!ctl->setParamNormalized(16, 0));
        double sum = 0;
        for (int i = 0; i < 175; i++) {
            CHECK(!proc->process(d));
            for (int j = 0; j < 256; j++)
                sum += l[j] * l[j] + r[j] * r[j];
        }
        CHECK(sum > 0 && isfinite(sum));
        wait(1.5);
        click(w, 648, 431);
        type(w, "0,51 s\r");
        CHECK(ctl->getParamNormalized(25) == 1.);
        wait(1.5);
        capture(w, @"Faders.png");
        click(w, 648, 431);
        type(w, "24 ms\r");
        CHECK(std::abs(ctl->getParamNormalized(25) - 12. / 255) < 1e-6);
        click(w, 600, 126); // Large Hall
        ctx.tempo = 110;
        CHECK(!ctl->setParamNormalized(16, 9. / 15)); // 1/4T
        CHECK(!proc->process(d));
        wait(1.);
        capture(w, @"Sync.png");
        mouse(w, NSEventTypeLeftMouseDown, 648, 523);
        CHECK(std::abs(ctl->getParamNormalized(16) - 9. / 15) < 1e-6);
        mouse(w, NSEventTypeLeftMouseDragged, 648, 533);
        CHECK(ctl->getParamNormalized(16) == 0);
        CHECK(std::abs(ctl->getParamNormalized(25) - 166. / 255) < 1e-6);
        mouse(w, NSEventTypeLeftMouseUp, 648, 533);
        wait(.8);
        capture(w, @"Manual.png");
        click(w, 645, 126); // Large+Stage
        CHECK(!ctl->setParamNormalized(16, 3. / 15));
        for (int i = 0; i < 3; i++)
            click(w, 767, 580);
        click(w, 99, 431);
        type(w, "72 ms\r");
        CHECK(std::abs(ctl->getParamNormalized(38) - 36. / 255) < 1e-6);
        click(w, 246, 732);
        type(w, "23,5%\r");
        CHECK(std::abs(ctl->getParamNormalized(2) - .235) < 1e-6);
        click(w, 493, 733);
        type(w, "4:1\r");
        CHECK(std::abs(ctl->getParamNormalized(6) - 58. / 72) < 1e-6);
        click(w, 480, 166);
        wait(.8);
        capture(w, @"VST3.png");
        int pointX = 107 + std::lround(548 * 72. / 150);
        mouse(w, NSEventTypeLeftMouseDown, pointX, 207);
        mouse(w, NSEventTypeLeftMouseDragged, pointX + 73, 220);
        mouse(w, NSEventTypeLeftMouseUp, pointX + 73, 220);
        CHECK(std::abs(ctl->getParamNormalized(38) - 46. / 255) < 1e-6);
        CHECK(ctl->getParamNormalized(32) < 14. / 26);
        puts("VST3 native typed delay, wet, ring, reflection drag PASS");
        ProbeHandler handler;
        CHECK(!ctl->setComponentHandler(&handler));
        auto choose = [&](int q, int frames) {
            click(w, 365, 43);
            click(w, 350, 72 + q * 24);
            wait(.1);
            CHECK(proc->getLatencySamples() == frames);
        };
        choose(1, 192);
        choose(2, 441);
        CHECK(handler.changes == 2);
        MemoryStream data;
        CHECK(!fx->getState(&data));
        CHECK(data.getSize() > 8 && !memcmp(data.getData(), "LX01", 4));
        choose(0, 128);
        CHECK(!data.seek(0, 0, nullptr));
        CHECK(!fx->setState(&data));
        CHECK(proc->getLatencySamples() == 441);
        CHECK(!proc->setProcessing(false));
        CHECK(!fx->setActive(false));
        CHECK(!fx->setActive(true));
        CHECK(!proc->setProcessing(true));
        CHECK(!proc->process(d));
        CHECK(proc->getLatencySamples() == 441);
        uint32_t tag = 0x4c584434;
        memcpy(data.getData(), &tag, 4);
        MemoryStream legacy(data.getData(), data.getSize());
        CHECK(fx->setState(&legacy) != kResultOk);
        CHECK(proc->getLatencySamples() == 441);
        CHECK(handler.changes == 4);
        printf("VST3 quality, %d latency callbacks, restart, recall and old-bank rejection PASS\n",
               handler.changes);
        ctl->setComponentHandler(nullptr);
        click(w, 654, 164);
        w = nil;
        CHECK(!v->removed());
        v->release();
        wait(.1);
        v = ctl->createView(ViewType::kEditor);
        CHECK(v);
        CHECK(!v->attached((__bridge void *)win.contentView, kPlatformTypeNSView));
        w = win.contentView.subviews.firstObject;
        CHECK(w);
        [win orderOut:nil];
        w = nil;
        CHECK(!v->removed());
        v->release();
        wait(.1);
        proc->setProcessing(false);
        fx->setActive(false);
        proc->release();
        ctl->release();
        fx->terminate();
        fx->release();
        f->release();
        leave();
        CFRelease(b);
        puts("PASS");
    }
}
