#import <Cocoa/Cocoa.h>
#import <AudioUnit/AUCocoaUIView.h>
#import <AudioToolbox/AudioToolbox.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#define CHECK(x)                                                                                       \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "Failed at line %d: %s\n", __LINE__, #x);                                  \
            exit(1);                                                                                   \
        }                                                                                              \
    } while (0)
static void wait(double t) {
    NSDate *until = [NSDate dateWithTimeIntervalSinceNow:t];
    while (until.timeIntervalSinceNow > 0)
        @autoreleasepool {
            [NSRunLoop.currentRunLoop runMode:NSDefaultRunLoopMode beforeDate:until];
        }
}
static void mouse(NSView *v, NSEventType type, int x, int y, int count = 1) {
    auto pt = [v convertPoint:NSMakePoint(x, y) toView:nil];
    auto event = [NSEvent mouseEventWithType:type
                                    location:pt
                               modifierFlags:0
                                   timestamp:0
                                windowNumber:v.window.windowNumber
                                     context:nil
                                 eventNumber:1
                                  clickCount:count
                                    pressure:1];
    if (type == NSEventTypeLeftMouseDown)
        [v mouseDown:event];
    if (type == NSEventTypeLeftMouseDragged)
        [v mouseDragged:event];
    if (type == NSEventTypeLeftMouseUp)
        [v mouseUp:event];
}
static void click(NSView *v, int x, int y, int count = 1) {
    mouse(v, NSEventTypeLeftMouseDown, x, y, count);
    mouse(v, NSEventTypeLeftMouseUp, x, y, count);
}
static void type(NSView *v, const char *text) {
    for (; *text; text++) {
        auto s = [NSString stringWithFormat:@"%c", *text];
        [v keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown
                                          location:NSZeroPoint
                                     modifierFlags:0
                                         timestamp:0
                                      windowNumber:v.window.windowNumber
                                           context:nil
                                        characters:s
                       charactersIgnoringModifiers:s
                                         isARepeat:NO
                                           keyCode:*text == '\r' ? 36 : 0]];
    }
}
static void capture(NSView *v, NSString *path) {
    CHECK(v && v.subviews.count == 0 && v.bounds.size.width == 866);
    wait(.15);
    auto rep = [v bitmapImageRepForCachingDisplayInRect:v.bounds];
    [v cacheDisplayInRect:v.bounds toBitmapImageRep:rep];
    CHECK([[rep representationUsingType:NSBitmapImageFileTypePNG properties:@{}] writeToFile:path
                                                                                  atomically:YES]);
}
static OSStatus beat(void *x, double *pos, double *bpm) {
    *pos = 0;
    *bpm = *(double *)x;
    return 0;
}
static OSStatus audio(void *, AudioUnitRenderActionFlags *, const AudioTimeStamp *t, UInt32, UInt32 n,
                      AudioBufferList *b) {
    for (int ch = 0; ch < b->mNumberBuffers; ch++) {
        float *p = (float *)b->mBuffers[ch].mData;
        for (int i = 0; i < n; i++)
            p[i] = (int(t->mSampleTime) + i) % 53 ? 0 : .5;
    }
    return 0;
}
#ifndef VST_SMOKE
int main() {
    @autoreleasepool {
        [NSApplication sharedApplication];
        [NSApp setActivationPolicy:NSApplicationActivationPolicyProhibited];
        AudioComponentDescription d = {'aufx', 'Lxdr', 'Rlex', 0, 0};
        AudioUnit u = nullptr;
        auto a = AudioComponentFindNext(nullptr, &d);
        CHECK(a);
        CHECK(!AudioComponentInstanceNew(a, &u));
        AudioUnitCocoaViewInfo info{};
        UInt32 len = sizeof info;
        CHECK(!AudioUnitGetProperty(u, kAudioUnitProperty_CocoaUI, 0, 0, &info, &len));
        NSBundle *bundle = [NSBundle bundleWithURL:(__bridge NSURL *)info.mCocoaAUViewBundleLocation];
        CHECK(bundle);
        id<AUCocoaUIBase> factory =
            [[bundle classNamed:(__bridge NSString *)info.mCocoaAUViewClass[0]] new];
        CHECK(factory);
        double bpm = 120;
        HostCallbackInfo cb{};
        cb.hostUserData = &bpm;
        cb.beatAndTempoProc = beat;
        CHECK(!AudioUnitSetProperty(u, kAudioUnitProperty_HostCallbacks, 0, 0, &cb, sizeof cb));
        AURenderCallbackStruct src{audio, nullptr};
        CHECK(!AudioUnitSetProperty(u, kAudioUnitProperty_SetRenderCallback, kAudioUnitScope_Input, 0,
                                    &src, sizeof src));
        CHECK(!AudioUnitInitialize(u));
        double latency = 0;
        len = sizeof latency;
        CHECK(!AudioUnitGetProperty(u, kAudioUnitProperty_Latency, 0, 0, &latency, &len));
        AudioStreamBasicDescription fmt{};
        len = sizeof fmt;
        CHECK(!AudioUnitGetProperty(u, kAudioUnitProperty_StreamFormat, kAudioUnitScope_Output, 0, &fmt,
                                    &len));
        printf("AU %.0f Hz latency %.3f samples\n", fmt.mSampleRate, latency * fmt.mSampleRate);
        CHECK(fmt.mSampleRate != 44100 || std::lround(latency * fmt.mSampleRate) == 118);
        auto view = [factory uiViewForAudioUnit:u withSize:NSZeroSize];
        CHECK(view);
        NSWindow *win = [[NSWindow alloc] initWithContentRect:view.bounds
                                                    styleMask:NSWindowStyleMaskBorderless
                                                      backing:NSBackingStoreBuffered
                                                        defer:NO];
        win.contentView = view;
        [win setFrameOrigin:NSMakePoint(-8000, -8000)];
        [win orderBack:nil];
        auto param = [&](int k) {
            float v;
            CHECK(!AudioUnitGetParameter(u, k, 0, 0, &v));
            return v;
        };
        auto set = [&](int k, float v) { CHECK(!AudioUnitSetParameter(u, k, 0, 0, v, 0)); };
        AudioTimeStamp t{};
        t.mFlags = kAudioTimeStampSampleTimeValid;
        auto run = [&] {
            double e = 0;
            for (int i = 0; i < 130; i++) {
                struct {
                    UInt32 n;
                    AudioBuffer b[2];
                } block{2, {{1, 1024, nullptr}, {1, 1024, nullptr}}};
                AudioUnitRenderActionFlags flags = 0;
                CHECK(!AudioUnitRender(u, &flags, &t, 0, 256, (AudioBufferList *)&block));
                t.mSampleTime += 256;
                for (auto &b : block.b)
                    for (int n = 0; n < 256; n++) {
                        float f = ((float *)b.mData)[n];
                        e += f * f;
                    }
            }
            CHECK(std::isfinite(e) && e > 0);
            return e;
        };
        printf("Audio energy %f\n", run());
        wait(1.6);
        CHECK([NSStringFromClass(view.class) isEqual:@"LXDRNativeAUCanvas"]);
        click(view, 130, 734);
        type(view, "-3.5 dB\r");
        CHECK(param(1) == -3.5);
        click(view, 505, 48);
        click(view, 510, 128);
        CHECK(param(16) == 2);
        click(view, 501, 734);
        type(view, "-12 dB\r");
        CHECK(param(6) == 24);
        click(view, 760, 578);
        click(view, 760, 578);
        run();
        wait(.9);
        capture(view, @"AU.png");
        click(view, 480, 166);
        wait(.1);
        capture(view, @"Reflections.png");
        click(view, 500, 711);
        type(view, "-9\r");
        CHECK(param(5) == -9 && param(6) == 24);
        click(view, 569, 723, 2);
        CHECK(param(5) == -9 && param(6) == 36);
        click(view, 200, 129);
        type(view, "224 hall\r");
        CHECK(param(0) == 0);
        auto manual = param(25);
        click(view, 646, 434);
        type(view, "31 ms\r");
        CHECK(param(25) == manual);
        set(16, 0);
        click(view, 646, 434);
        type(view, "31 ms\r");
        CHECK(fabs(param(25) - 7. / 255) < .00001);
        auto sendKey = [&](unsigned short code, NSEventModifierFlags mods = 0) {
            [view keyDown:[NSEvent keyEventWithType:NSEventTypeKeyDown
                                                 location:NSZeroPoint
                                            modifierFlags:mods
                                                timestamp:0
                                             windowNumber:win.windowNumber
                                                  context:nil
                                               characters:@""
                              charactersIgnoringModifiers:@""
                                                isARepeat:NO
                                                  keyCode:code]];
        };
        click(view, 646, 434);
        sendKey(119);
        sendKey(123, NSEventModifierFlagShift);
        capture(view, @"Selection.png");
        type(view, "5\r");
        CHECK(fabs(param(25) - 11. / 255) < .00001);
        puts("AU native shift + arrow selection and partial replacement PASS");
        click(view, 655, 164);
        auto verifyZoom = [&] {
            UInt32 size = 4;
            int ms = 0;
            CHECK(!AudioUnitGetProperty(u, 'LxZm', 0, 0, &ms, &size) && ms == 6000);
        };
        verifyZoom();
        win.contentView = nil;
        view = nil;
        wait(.1);
        view = [factory uiViewForAudioUnit:u withSize:NSZeroSize];
        CHECK(view);
        win.contentView = view;
        wait(.6);
        verifyZoom();
        capture(view, @"Reopened.png");
        click(view, 198, 130);
        type(view, "480 hall");
        capture(view, @"Search.png");
        [win orderOut:nil];
        win.contentView = nil;
        view = nil;
        wait(.1);
        CFRelease(info.mCocoaAUViewBundleLocation);
        CFRelease(info.mCocoaAUViewClass[0]);
        AudioUnitUninitialize(u);
        AudioComponentInstanceDispose(u);
        puts("AU native UI, typed values, dynamics, search, sync, 224 PDL, zoom, reopen PASS");
    }
}
#endif
