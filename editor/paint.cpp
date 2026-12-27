#include "editor.hpp"
#include <cmath>
namespace lx {
using namespace std;
using Pixels = relex::EditorPixels;
constexpr unsigned ink = 0x272924, green = 0x73ffa8, light = 0xb0ffcc, muted = 0x94c5a9,
                   edge = 0x24965c, screen = 0x081c14, amber = 0xffcc59;
static unsigned mixColor(unsigned a, unsigned b, double t) {
    unsigned c = 0;
    for (int i = 0; i < 24; i += 8)
        c |= unsigned(((a >> i) & 255) * (1 - t) + ((b >> i) & 255) * t) << i;
    return c;
}
static void bevel(Pixels &c, Rect r, int radius, unsigned top, unsigned bottom) {
    c.fill(r, bottom, radius);
    for (int i = 0; i < r.h; i++) {
        int dy = max({radius - i - 1, i - r.h + radius, 0});
        int offset = radius - int(round(sqrt(radius * radius - dy * dy)));
        c.fill({r.x + offset, r.y + i, r.w - 2 * offset, 1}, mixColor(top, bottom, double(i) / r.h));
    }
}
static void glass(Pixels &c, Rect r) {
    c.fill({r.x - 1, r.y, r.w + 2, r.h + 1}, 0xf7f5ed, 5);
    c.fill(r, 0x776f63, 5);
    c.fill(r.inset(1), 0x04100a, 4);
    bevel(c, r.inset(3), 3, 0x112d20, 0x071a11);
}
static void arrow(Pixels &c, int x, int y, int dx, int dy, unsigned color, int width = 2, int r = 5) {
    for (int sign : {1, -1})
        c.line(x + dx * r / 2, y + dy * r / 2, x - dx * r / 2 + sign * dy * r,
               y - dy * r / 2 + sign * dx * r, color, width);
}
static void button(Pixels &c, Rect r, bool on = false) {
    c.fill({r.x, r.y + 1, r.w, r.h}, 0x77736c, 5);
    c.fill(r, on ? 0x136238 : 0x88857d, 5);
    bevel(c, r.inset(1), 4, on ? 0x97ffba : 0xf4f2e9, on ? 0x42d890 : 0xc2beb7);
}
void Editor::drawShell() {
    auto &c = canvas;
    c.fill({0, 0, Width, Height}, 0x151618);
    c.fill({2, 4, 862, 799}, 20, 21);
    bevel(c, {3, 4, 860, 796}, 20, 0xfaf7ef, 0x9d998f);
    c.fill({10, 11, 846, 784}, 0xc2bfb6, 16);
    c.fill({11, 12, 844, 781}, 0xfbf9f2, 15);
    bevel(c, {12, 14, 842, 778}, 14, 0xe7e5dd, 0xd4d1c8);
    for (int x : {30, 836})
        for (int y : {32, 773}) {
            c.fill({x - 8, y - 7, 16, 16}, 0xf4f2e8, 8);
            bevel(c, {x - 7, y - 7, 14, 14}, 7, 0x8e8a84, 0xc6c1b7);
            c.fill({x - 3, y - 3, 6, 6}, 0x454640, 2);
            c.line(x - 2, y + 2, x + 2, y - 2, 0x191916);
        }
    c.fill({40, 81, 786, 298}, 0xf8f6ef, 18);
    c.fill({41, 82, 784, 295}, 0x848179, 18);
    bevel(c, {42, 83, 782, 294}, 17, 0x231e1d, 0x625d5b);
    c.fill({48, 90, 770, 281}, 0x050806, 12);
    bevel(c, {50, 92, 766, 277}, 11, 0x092018, 0x040f0b);
    c.line(688, 108, 688, 355, 0x286343);
    c.line(718, 395, 718, 642, 0xa7a49b);
    c.line(719, 395, 719, 642, 0xf4f2ed);
    c.line(271, 30, 271, 69, 0xa3a097);
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 24; ++j)
            c.fill({48 + i * 9 + (23 - j) / 3, 37 + j, 7, 1}, i == 0   ? 0x10563f
                                                              : i == 1 ? 0x177953
                                                                       : 0x19ac73);
    c.wordmark();
    c.fill({41, 675, 784, 97}, 0xf4f2ea, 13);
    c.fill({42, 676, 782, 95}, 0x45483f, 12);
    bevel(c, {44, 678, 778, 90}, 10, 0x10281e, 0x071b13);
}
void Editor::drawHeader() {
    auto &c = canvas;
    c.text({281, 30, 37, 24}, "SRC", ink, 12, true, 1);
    glass(c, quality);
    constexpr const char *names[] = {"LIVE", "HIGH", "STUDIO"};
    c.text({327, 30, 57, 24}, names[s.quality], light, 12, true);
    arrow(c, 393, 41, 0, 1, green, 2, 4);
    double hz = s.hostHz > 0 ? s.hostHz : 48000;
    auto latency = Core::latency(hz, s.quality);
    c.text({278, 55, 135, 17},
           to_string(latency) + " smp  ·  " + decimal(1000. * latency / hz, 2, false) + " ms", 0x36453b,
           11, true, 1);
    c.text({449, 39, 46, 20}, "SYNC", ink, 12, true, 1);
    for (auto r : {note, reference}) {
        bool ref = r.x == reference.x;
        bool enabled = !ref || tapEnabled(), on = !ref && value(SyncNote);
        button(c, r);
        if (on)
            c.fill(r.inset(1), 0x135737, 4);
        auto color = on ? light : enabled ? ink : 0x777a72;
        int t = value(Reference);
        c.text({r.x + 1, r.y, 43, 17},
               ref ? (t ? "Tap " + to_string(t) : "Auto") : option(Popup::Note, value(SyncNote)), color,
               11, true, 1);
        arrow(c, r.x + 49, r.y + 8, 0, 1, color, 1, 3);
    }
    glass(c, {626, 30, 125, 38});
    c.text({630, 32, 117, 18}, (s.bpm ? decimal(s.bpm, 2) : "--") + " BPM", light, 12, true, 1);
    string target = !value(SyncNote) ? "SYNC OFF"
                    : !s.bpm         ? "WAITING FOR DAW"
                             : string(timing.kind) + (timing.tap ? to_string(timing.tap) : "") + " " +
                                   decimal(timing.ms) + " ms" + (timing.limit ? " MAX" : "");
    c.text({629, 48, 119, 16}, target, green, target.size() > 15 ? 10 : 11, true, 1);
    for (int i = 2; i < 4; i++) {
        button(c, toggles[i], value(i == 2 ? Mute : Bypass));
        c.text(toggles[i], i == 2 ? "MUTE" : "BYPASS", ink, 11, true, 1);
    }
    for (int i = 0; i < 2; i++) {
        Rect r{581 + 47 * i, 108, 41, 38};
        c.fill(r, edge, 4);
        c.fill(r.inset(1), screen, 4);
        arrow(c, r.x + 20, 127, i ? 1 : -1, 0, green, 2, 6);
    }
    c.fill(browser, edge, 5);
    c.fill(browser.inset(1), 0x0a271b, 4);
    bevel(c, {69, 109, 74, 36}, 3, 0x8affba, 0x49da90);
    auto id = string(preset().id);
    c.text({69, 109, 74, 36}, id.substr(0, id.find('-')), screen, 15, true, 1);
    c.text({156, 108, 368, 38}, preset().title, light, 20, true);
    arrow(c, 551, 127, 0, 1, light, 2, 6);
}
void Editor::drawInput(int k, Rect r, unsigned color, int size, int align) {
    if (input && input->id == k) {
        r = textBox();
        canvas.fill(r, input->invalid ? 0xff755e : green, 4);
        canvas.fill(r.inset(1), screen, 3);
        fieldText.paint(canvas, r);
    } else
        canvas.text(r, label(k), color, size, true, align);
}
void Editor::drawFaders() {
    auto &c = canvas;
    for (int i = 0; i < 6 && page * 6 + i < preset().n; i++) {
        int x = faderX(i), k = Start + 6 * page + i;
        auto a = range(k);
        string title = a.name;
        int fs = title.size() > 16 ? 9 : title.size() > 12 ? 10 : 11;
        auto split = title.find(' ', title.size() / 3);
        if (title.size() > 16 && split != string::npos) {
            c.text({x - 54, 393, 108, 12}, title.substr(0, split), ink, fs, true, 1);
            c.text({x - 54, 404, 108, 12}, title.substr(split + 1), ink, fs, true, 1);
        } else
            c.text({x - 54, 396, 108, 22}, title, ink, fs, true, 1);
        glass(c, field(i));
        const bool locked = synced(k);
        const auto length = label(k).size();
        drawInput(k, field(i), locked ? amber : green, length > 10 ? 11 : length > 7 ? 13 : 16);
        for (int j = 0; j <= 10; j++) {
            int y = 475 + lround(16.7 * j), w = j % 2 ? 21 : 27;
            for (int sign : {-1, 1})
                c.line(x + sign * 10, y, x + sign * w, y, j % 2 ? 0x848075 : 0x57534a, j % 2 ? 1 : 2);
        }
        c.fill({x - 6, 472, 12, 173}, 0xbebbb2, 5);
        c.fill({x - 5, 473, 10, 171}, 0x0d0c0b, 4);
        c.fill({x - 1, 474, 5, 169}, 0x262523, 3);
        // The cap stops at the native limit. The readout includes the extra send delay.
        int position = locked ? resolved.ctl[k - Start] : value(k);
        int y = 642 - lround(167 * fraction(k, position));
        c.fill({x - 30, y - 14, 60, 38}, 0x9f9c94, 6);
        c.fill({x - 29, y - 13, 58, 34}, 0x56544f, 5);
        c.fill({x - 28, y - 18, 56, 36}, 0x100e0c, 5);
        bevel(c, {x - 27, y - 17, 54, 34}, 4, 0x585650, 0x1e1e1c);
        for (int h = -13; h <= 14; h += 3) {
            c.line(x - 23, y + h, x + 23, y + h, 0x181818);
            c.line(x - 23, y + h + 1, x + 23, y + h + 1, 0x504f49);
        }
        c.fill({x - 27, y - 5, 54, 10}, 0x11100f);
        c.fill({x - 27, y - 1, 54, 3}, locked ? amber : position == a.initial ? 0xfffae7 : 0x86ffb0);
    }
    c.text({739, 395, 76, 24}, "PAGE", ink, 14, true, 1);
    glass(c, {742, 419, 70, 31});
    c.text({742, 419, 70, 31}, to_string(page + 1) + "  /  " + to_string(pages()), green, 16, true, 1);
    for (int j = 0; j < pages(); j++) {
        auto r = dot(pages(), j);
        c.fill({r.x + 2, 472, 7, 7}, j == page ? 0x14bd5d : 0x777268, 4);
    }
    for (int j = 0; j < 2; j++) {
        Rect r{743, 499 + 62 * j, 69, 48};
        c.fill({743, r.y + 3, 69, 47}, 0x69665e, 7);
        c.fill(r, ink, 6);
        button(c, r.inset(1));
        arrow(c, 777, r.y + 23, 0, j ? 1 : -1, pages() == 1 ? 0x98958c : ink, 3, 8);
    }
}
void Editor::drawMeters() {
    auto &c = canvas;
    unsigned mask = frame.headroom;
    c.text({693, 108, 111, 21}, "HEADROOM", light, 12, true, 1);
    for (int i = 0; i < 6; i++) {
        int y = 140 + i * 34;
        bool lit = i ? mask & (1u << (5 - i)) : mask & 224;
        unsigned color = i == 0 ? 0xff5b50 : i == 1 ? 0xffbc40 : i == 2 ? 0xffe453 : green;
        c.fill({708, y, 42, 14}, mixColor(screen, color, lit ? 1. : .43), 3);
        c.fill({709, y + 1, 40, 12}, mixColor(screen, color, lit ? .9 : .20), 2);
        c.text({753, y - 3, 40, 20}, i ? to_string(6 * (i - 1)) : "CLIP", i <= 2 ? color : light,
               i ? 14 : 12, true, 1);
    }
    string text;
    for (int i = 0; i < 3; i++)
        if (mask & (32 << i)) {
            if (!text.empty())
                text += " / ";
            text += i == 0 ? "ADC" : i == 1 ? "DSP" : "DAC";
        }
    c.fill({691, 333, 119, 27}, 0x05120d);
    c.text({691, 333, 119, 22}, text.empty() ? "dB" : text, text.empty() ? muted : 0xff8b79,
           text.size() > 10 ? 10 : 13, true, 1);
}
void Editor::drawGraph() {
    auto &c = canvas;
    bool early = zoom < 1000;
    int current = tapFor(active);
    c.text({69, 156, 163, 20},
           string(early ? "REFLECTIONS" : "TAIL") + (pending || task.valid() ? "  ·  UPDATING"
                                                     : response.ready        ? ""
                                                                             : "  ·  NO DATA"),
           green, 11, true);
    for (int i = 0; i < 5; i++) {
        Rect r = zoomButtons[i];
        bool on = zoom == zooms[i];
        c.fill(r, edge, 4);
        c.fill(r.inset(1), on ? green : screen, 3);
        c.text(r, i < 2 ? to_string(zooms[i]) + " ms" : to_string(zooms[i] / 1000) + " s",
               on ? screen : green, 11, true, 1);
    }
    for (int i = 0; i <= 24; i++) {
        int x = graph.x + lround(i * graph.w / 24.);
        c.fill({x, 190, 1, 137}, i % 4 ? 0x113525 : 0x215437);
        if (i % 4 == 0) {
            string time = early || !i ? to_string(i * zoom / 24) + " ms"
                                      : decimal(i * zoom / 24000., zoom == 1000 ? 2 : 1, false) + " s";
            c.text({i == 0    ? x
                    : i == 24 ? x - 70
                              : x - 35,
                    335, 70, 18},
                   time, muted, 11, true,
                   i == 0    ? 0
                   : i == 24 ? 2
                             : 1);
        }
    }
    for (int i = -4; i <= 4; ++i) {
        int y = 258 + i * 17;
        c.fill({107, y, 549, 1}, i % 2 ? 0x153c2a : 0x215b3e);
        c.text({67, y - 8, 32, 16}, !i ? "OFF" : to_string(12 * abs(i) - 48), muted, 10, true, 2);
    }
    c.text({67, 335, 30, 18}, "dB", muted, 11, true, 1);
    bool quiet = early && preset().count;
    for (int side = 0; side < 2; side++) {
        unsigned color = side ? 0x52eacb : green;
        c.text({658, side ? 294 : 203, 15, 17}, side ? "R" : "L", color, 11, true, 1);
        if (!response.ready)
            continue;
        int count = early ? zoom : zoom / 10;
        double held = -60;
        int lastX = 107, lastY = 258;
        auto y = [&](double db) {
            return 258 + int(lround(68 * clamp(1 + db / 48, 0., 1.))) * (side ? 1 : -1);
        };
        for (int i = 0; i <= count; i++) {
            int x = 107 + lround(i * 548. / count);
            double db = response.bins[(early ? 1200 : 0) + 600 * side + min(i, 599)] * .1;
            held = max(db, held - (early ? 1.1 : 1.6));
            int now = y(held);
            c.fill({lastX, min(258, now), x - lastX, abs(now - 258)},
                   mixColor(screen, color, quiet ? .045 : .14));
            c.fill({lastX, min(258, y(db)), 1, abs(y(db) - 258)},
                   mixColor(screen, color, quiet ? .10 : .34));
            if (i)
                c.line(lastX, lastY, x, now, mixColor(screen, color, quiet ? .46 : 1));
            lastY = now;
            lastX = x;
        }
    }
    c.line(107, 258, 655, 258, 0xace1c2);
    for (int pass = 0; pass < 2; pass++)
        for (int i = 0; i < preset().count; i++) {
            if (!visible(i) || pass != (current == i))
                continue;
            auto a = preset().taps[i];
            int x = tapX(i), y = tapY(i);
            unsigned color = pass ? 0xfffec2 : a.right ? 0x52eacb : green;
            for (int j = min(258, y); j < max(258, y); j += 6)
                c.fill({x - 1, j, 2, 3}, color);
            if (early && y != 258)
                c.text({x - 9, y + (a.right ? 6 : -20), 18, 14}, to_string(i + 1), color, 11, true, 1);
            c.fill({x - 5, y - 5, 10, 10}, color, 2);
            if (!pass)
                c.fill({x - 3, y - 3, 6, 6}, screen);
        }
    string readout;
    if (hoverX >= 0 && drag.kind != Drag::Point) {
        current = hitTap(hoverX, hoverY);
        if (current < 0) {
            for (int y = 190; y <= 324; y += 6)
                c.fill({hoverX, y, 1, 3}, light);
            readout = to_string(lround((hoverX - 107) * double(zoom) / 548)) + " ms";
        }
    }
    if (current >= 0) {
        auto a = preset().taps[current];
        readout = "#" + to_string(current + 1) + (a.right ? " R    " : " L    ") +
                  label(Start + a.delay) + "     " + label(Start + a.level);
    }
    c.text({233, 156, 219, 20}, readout, light, 12, true, 2);
}
void Editor::drawStrip() {
    auto &c = canvas;
    c.fill({52, 687, 762, 76}, 0x0c2118);
    for (int x : {175, 301, 421, 579})
        c.line(x, 694, x, 753, 0x34513f);
    unsigned dull = 0x577563;
    auto spoke = [&](int x, int y, double a, int from, int to, unsigned color, int w) {
        c.line(x + lround(from * sin(a)), y - lround(from * cos(a)), x + lround(to * sin(a)),
               y - lround(to * cos(a)), color, w);
    };
    for (int i : {1, 2, 3, 4, 5, 8, 9}) {
        auto [x, y, r, box] = knobs[i];
        int k = mapped(i);
        bool disabled = i > 6 && off();
        int v = value(k);
        double angle = 2.35 * (k == Output ? v / (v < 0 ? 600. : 240.) : 2 * fraction(k, v) - 1);
        if (i == 1 || i == 2)
            for (int j = -12; j <= 12; j++) {
                double a = j * 2.35 / 12;
                spoke(x, y, a, 24, 27,
                      (i == 1 ? a >= min(0., angle) && a <= max(0., angle) : a <= angle) ? green : dull,
                      1);
            }
        int radius = i <= 2 || i == 5 ? 19 : i <= 4 ? 11 : 10;
        c.fill({x - radius, y - radius, 2 * radius, 2 * radius}, dull, radius);
        radius--;
        c.fill({x - radius, y - radius, 2 * radius, 2 * radius}, 0x21372b, radius);
        c.arc(x, y, radius - 1, -2.5, 2.5, 0x3b5546, 1);
        spoke(x, y, angle, radius / 2, radius - 3, disabled ? dull : 0xe7ffef, 2);
        if (i >= 8) {
            c.arc(x, y, 13, -2.35, 2.35, dull, 2);
            if (!disabled)
                c.arc(x, y, 13, -2.35, angle, green, 2);
        }
    }
    for (int i = 0; i < 2; i++) {
        int x = i ? 244 : 118;
        c.text({x, 702, 56, 19}, i ? "Dry/Wet" : "Input", muted, 12, true);
        drawInput(i + 1, knobs[i + 1].field, green, label(i + 1).size() > 7 ? 11 : 13, 0);
    }
    for (int i : {3, 4}) {
        c.text({341, knobs[i].y - 9, 17, 18}, i == 3 ? "LF" : "HF", muted, 11, true);
        drawInput(i, knobs[i].field, green, 11);
    }
    int x = 543, y = 723, slot = value(Ring) - 36;
    float angle = slot * 2.36 / 36;
    c.arc(x, y, 26, -2.36, 2.36, 0x496555, 7);
    c.arc(x, y, 26, min(0.f, angle), max(0.f, angle), slot < 0 ? 0x914b57 : 0xffbf6a, 7);
    float gain = 2.36 * clamp(-20. * log10(max(.0001f, frame.reduction)) / 36., 0., 1.);
    if (slot < 0)
        c.arc(x, y, 26, max(-gain, angle), 0, 0xff8089, 7);
    if (slot > 0)
        c.arc(x, y, 21, 0, gain, 0xff975c, 2);
    for (float a : {angle, 0.f})
        spoke(x, y, a, 22, 29, 0xffefd6, 2);
    c.text({427, 701, 47, 20}, "Output", muted, 11, true);
    c.text({427, 725, 48, 20},
           off()    ? "Dynamics"
           : comp() ? "Comp"
                    : "Duck",
           muted, off() ? 9 : 11, true);
    drawInput(Output, knobs[Output].field, green, label(Output).size() > 6 ? 9 : 11, 2);
    drawInput(Ring, knobs[Ring].field, off() ? muted : comp() ? 0xffc779 : 0xff9099, 11, 2);
    if (off() && overRing && drag.kind == Drag::None && !input && popup == Popup::None) {
        Rect r{449, 650, 188, 22};
        c.fill(r, screen, 5);
        c.text(r, "Duck   <   Outer ring   >   Comp", light, 11, true, 1);
    }
    for (int i = 0; i < 2; i++) {
        int id = i ? (comp() ? AutoGain : MidOnly) : External;
        bool on = !off() && value(id);
        c.fill(toggles[i], 0x030c07, 4);
        c.fill(toggles[i].inset(1), on ? green : 0x253d31, 3);
        c.text(toggles[i], i ? (comp() ? "AUTO" : "M/S") : "EXT",
               off() ? dull
               : on  ? screen
                     : muted,
               10, true, 1);
    }
    for (int i = 7; i <= 9; i++) {
        auto a = knobs[i];
        c.text({a.x - 29, 685, 58, 17},
               i == 7   ? "Threshold"
               : i == 8 ? "Attack"
                        : "Release",
               off() ? dull : muted, 10, true, 1);
        drawInput(mapped(i), a.field, off() ? dull : green, 12);
    }
    for (int i = 0; i < 5; ++i)
        c.line(653, 707 + i * 6, 679, 707 + i * 6, dull);
    c.fill({662, 703, 9, 34}, 0x040b09, 2);
    int h = off() ? 0 : lround(30 * clamp(1. + log10(max(.001f, frame.detector)) / 3., 0., 1.));
    c.fill({664, 735 - h, 5, h}, green);
    int yy = 709 - lround(value(mapped(Threshold)) * .35);
    c.fill({655, yy - 5, 22, 10}, 0x020c08, 2);
    c.fill({657, yy - 3, 18, 6}, off() ? dull : muted, 2);
    c.line(661, yy, 671, yy, light);
}
void Editor::drawPopup() {
    auto &c = canvas;
    Rect r = menu();
    bool bankMenu = popup == Popup::Bank;
    c.fill({r.x - 2, r.y + 2, r.w + 4, r.h + 3}, 0x05140b, 8);
    c.fill(r, edge, 6);
    c.fill(r.inset(1), screen, 5);
    if (bankMenu) {
        c.fill(textBox(), 0x123c29, 4);
        fieldText.paint(c, textBox());
        c.text({r.x + r.w - 125, r.y + 7, 88, 32}, to_string(options()) + " / 299", muted, 12, true, 1);
        c.text({r.x + r.w - 37, r.y + 6, 34, 32}, "×", light, 20, true, 1);
        if (!options())
            c.text({r.x, r.y + 109, r.w, 40}, "No matching presets", light, 14, true, 1);
        int h = 31 * listSize;
        if (options() > listSize)
            c.fill({r.x + r.w - 10, r.y + 46 + h * top / options(), 5, h * listSize / options()}, edge,
                   2);
    }
    for (int j = 0; j < (bankMenu ? listSize : options()) && top + j < options(); ++j) {
        int i = top + j;
        Rect row{r.x + 4, r.y + (bankMenu ? 46 : 4) + j * rowHeight(), r.w - (bankMenu ? 19 : 8),
                 rowHeight()};
        bool on = i == cursor;
        auto col = on ? screen : light;
        if (on)
            c.fill(row, green, 3);
        if (bankMenu) {
            auto &a = bank[results[i]];
            string id = a.id;
            c.text({r.x + 10, row.y, 50, row.h}, id.substr(0, id.find('-')), on ? screen : green, 12,
                   true, 1);
            c.text({r.x + 73, row.y, 300, row.h}, a.title, col, 14, true);
            c.text({r.x + r.w - 117, row.y, 87, row.h}, a.number, col, 12, true, 2);
        } else {
            string title = option(popup, i);
            if (popup == Popup::Quality)
                title += "   " + to_string(Core::latency(s.hostHz, i)) + " smp";
            c.text(row, title, col, 12, true, 1);
        }
    }
}
const uint32_t *Editor::paint() {
    if (dirty) {
        drawShell();
        drawHeader();
        drawGraph();
        drawFaders();
    }
    if (dirty || meterDirty) {
        drawStrip();
        drawMeters();
        if (popup != Popup::None)
            drawPopup();
    }
    dirty = meterDirty = false;
    return canvas.data();
}
} // namespace lx
