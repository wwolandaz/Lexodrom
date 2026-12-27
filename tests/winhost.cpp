#include <windows.h>
#include "pluginterfaces/vst/ivstaudioprocessor.h"
#include "pluginterfaces/vst/ivsteditcontroller.h"
#include "pluginterfaces/vst/ivstunits.h"
#include "pluginterfaces/gui/iplugview.h"
#include "public.sdk/source/common/memorystream.h"
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace Steinberg;
using namespace Steinberg::Vst;
#define CHECK(x)                                                                                       \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "failure at %d %s winerr %lu\n", __LINE__, #x, GetLastError());            \
            exit(1);                                                                                   \
        }                                                                                              \
    } while (0)
int main(int argc, char **argv) {
    CHECK(argc == 2);
    auto mod = LoadLibraryA(argv[1]);
    CHECK(mod);
    auto entry = (bool (*)())GetProcAddress(mod, "InitDll");
    auto leave = (bool (*)())GetProcAddress(mod, "ExitDll");
    auto create = (IPluginFactory * (*)()) GetProcAddress(mod, "GetPluginFactory");
    CHECK(entry && leave && create && entry());
    auto f = create();
    PClassInfo cl;
    CHECK(f && f->getClassInfo(0, &cl) == 0 && !strcmp(cl.name, "Lexodrom"));
    IComponent *fx = nullptr;
    CHECK(!f->createInstance(cl.cid, IComponent::iid, (void **)&fx));
    CHECK(!fx->initialize(nullptr));
    IAudioProcessor *proc = nullptr;
    IEditController *ctl = nullptr;
    IUnitInfo *unit = nullptr;
    CHECK(!fx->queryInterface(IAudioProcessor::iid, (void **)&proc));
    CHECK(!fx->queryInterface(IEditController::iid, (void **)&ctl));
    CHECK(!ctl->queryInterface(IUnitInfo::iid, (void **)&unit));
    ProgramListInfo list{};
    CHECK(!unit->getProgramListInfo(0, list) && list.programCount == 299);
    CHECK(ctl->getParameterCount() == 69 && fx->getBusCount(kAudio, kOutput) == 1);
    ProcessSetup setup{kRealtime, kSample32, 256, 48000};
    CHECK(!proc->setupProcessing(setup));
    float x[256]{}, l[256], r[256], *in[] = {x, x}, *out[] = {l, r};
    AudioBusBuffers a, z;
    a.numChannels = z.numChannels = 2;
    a.channelBuffers32 = in;
    z.channelBuffers32 = out;
    ProcessData d;
    d.symbolicSampleSize = kSample32;
    d.numSamples = 256;
    d.inputs = &a;
    d.outputs = &z;
    d.numInputs = d.numOutputs = 1;
    for (int p = 0; p < 299; p++) {
        String128 title{}, label{};
        CHECK(!unit->getProgramName(list.id, p, title));
        CHECK(!ctl->getParamStringByValue(0, p / 298., label) && !memcmp(title, label, sizeof(title)));
        CHECK(!ctl->setParamNormalized(0, p / 298.));
        if (p == 73) {
            String128 text{};
            ParamValue position = 0;
            CHECK(!ctl->getParamStringByValue(25, 1., text));
            CHECK(!memcmp(text, u"PREDELAY 510 ms", sizeof(u"PREDELAY 510 ms")));
            CHECK(!ctl->getParamValueByString(25, text, position) && position == 1.);
        }
        MemoryStream data;
        CHECK(!fx->getState(&data) && data.getSize() > 8 && !memcmp(data.getData(), "LX01", 4));
        CHECK(!data.seek(0, 0, nullptr) && !fx->setState(&data));
        CHECK(!fx->setActive(true));
        CHECK(!proc->setProcessing(true));
        CHECK(proc->getLatencySamples() == 128);
        unsigned seed = 89283;
        double sum = 0;
        for (int t = 0; t < 282; t++) {
            for (int i = 0; i < 256; i++) {
                seed = 1664525 * seed + 1013904223;
                x[i] = t >= 16 && t < 54 ? (int(seed >> 16) - 32768) / 400000.f : 0;
            }
            CHECK(!proc->process(d));
            for (int i = 0; i < 256; i++)
                sum += l[i] * l[i] + r[i] * r[i];
        }
        printf("%d\t%.10g\n", p, sum);
        fflush(stdout);
        CHECK(std::isfinite(sum) && sum > 0);
        CHECK(!proc->setProcessing(false));
        CHECK(!fx->setActive(false));
    }
    auto hwnd = CreateWindowW(L"STATIC", L"Host", WS_OVERLAPPEDWINDOW, 0, 0, 900, 860, nullptr, nullptr,
                              GetModuleHandle(nullptr), nullptr);
    CHECK(hwnd);
    for (int n = 0; n < 2; n++) {
        auto v = ctl->createView(ViewType::kEditor);
        CHECK(v);
        CHECK(!v->attached(hwnd, kPlatformTypeHWND));
        for (int i = 0; i < 60; i++) {
            MSG m;
            while (PeekMessage(&m, 0, 0, 0, PM_REMOVE)) {
                TranslateMessage(&m);
                DispatchMessage(&m);
            }
            Sleep(10);
        }
        HWND child = GetWindow(hwnd, GW_CHILD);
        CHECK(child);
        CHECK(!GetWindow(child, GW_CHILD));
        CHECK(!GetModuleHandleW(L"WebView2Loader.dll"));
        auto click = [&](int x, int y) {
            SendMessageW(child, WM_LBUTTONDOWN, MK_LBUTTON, MAKELPARAM(x, y));
            SendMessageW(child, WM_LBUTTONUP, 0, MAKELPARAM(x, y));
        };
        auto type = [&](const char *text) {
            for (; *text; text++)
                SendMessageW(child, WM_CHAR, *text, 0);
            SendMessageW(child, WM_KEYDOWN, VK_RETURN, 0);
        };
        click(220, 122);
        type("480-2 large+stage");
        CHECK(std::abs(ctl->getParamNormalized(0) - 73. / 298.) < 1e-6);
        click(770, 580);
        click(770, 580);
        click(770, 580);
        click(99, 431);
        type("72 ms");
        CHECK(std::abs(ctl->getParamNormalized(38) - 36. / 255) < 1e-6);
        click(250, 730);
        type("23.5%");
        CHECK(std::abs(ctl->getParamNormalized(2) - .235) < 1e-6);
        click(250, 730);
        SendMessageW(child, WM_KEYDOWN, VK_HOME, 0);
        SendMessageW(child, WM_KEYDOWN, VK_DELETE, 0);
        type("4");
        CHECK(std::abs(ctl->getParamNormalized(2) - .435) < 1e-6);
        click(495, 735);
        type("4:1");
        CHECK(std::abs(ctl->getParamNormalized(6) - 58. / 72) < 1e-6);
        click(365, 43);
        click(342, 96);
        CHECK(proc->getLatencySamples() == 192);
        click(365, 43);
        click(342, 78);
        CHECK(proc->getLatencySamples() == 128);
        click(485, 165);
        InvalidateRect(child, nullptr, FALSE);
        SendMessageW(child, WM_PAINT, 0, 0);
        HDC dc = GetDC(child);
        CHECK(dc);
        auto image = CreateCompatibleDC(dc);
        auto bitmap = CreateCompatibleBitmap(dc, 866, 806);
        auto old = SelectObject(image, bitmap);
        SendMessageW(child, WM_PRINTCLIENT, WPARAM(image), PRF_CLIENT);
        auto screen = GetPixel(image, 104, 160), panel = GetPixel(image, 48, 405),
             selected = GetPixel(image, 468, 161);
        CHECK(GetGValue(screen) < 80 && GetRValue(panel) > 175 && GetGValue(selected) > 160);
        SelectObject(image, old);
        DeleteObject(bitmap);
        DeleteDC(image);
        ReleaseDC(child, dc);
        click(600, 122);
        CHECK(std::abs(ctl->getParamNormalized(0) - 72. / 298.) < 1e-6);
        puts("Native editor pixels, search, typed delay and wet, ring, SRC, zoom, previous OK");
        CHECK(!v->removed());
        v->release();
    }
    DestroyWindow(hwnd);
    unit->release();
    ctl->release();
    proc->release();
    CHECK(!fx->terminate());
    fx->release();
    f->release();
    CHECK(leave());
    CHECK(FreeLibrary(mod));
    puts("299 programs, state, 128 samples, two editor cycles, unload PASS");
}
