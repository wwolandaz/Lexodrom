#include "editor.hpp"
#include "relex_dsp.h"
#include "predelay.hpp"
#include <cstdio>
#include <cstdlib>
#include <cstring>
using namespace lx;
using namespace std;
#define REQUIRE(x)                                                                                     \
    do {                                                                                               \
        if (!(x)) {                                                                                    \
            fprintf(stderr, "at %d, p=%d, %s\n", __LINE__, b.selected(), #x);                          \
            exit(1);                                                                                   \
        }                                                                                              \
    } while (0)
int main() {
    Bank b;
    int count = 0, pages = 0, taps = 0, delays = 0, scale = 0;
    Editor e(
        [&](Display &d) {
            d.read(b);
            return true;
        },
        [&](int id, int v) {
            if (id == ZoomEdit)
                scale = v;
            else if (id == QualityEdit)
                b.setQuality(v);
            else
                b.set(id, v);
        },
        3000);
    auto click = [&](int x, int y, bool reset = false) {
        e.down(x, y, reset);
        e.up();
    };
    auto type = [&](string t) {
        for (auto c : t)
            REQUIRE(e.type(c));
        e.key(Key::Enter);
    };
    auto enter = [&](int i, string t) {
        click(faderX(i), 433);
        type(t);
        REQUIRE(!e.typing());
    };
    click(220, 122);
    type("224 hall");
    REQUIRE(b.selected() == 0);
    for (int i = 0; i < 5; i++) {
        click(zoomButtons[i].x + 2, 163);
        REQUIRE(scale == zooms[i] && e.scaleMs() == scale);
    }
    for (int p = 0; p < Count; p++) {
        REQUIRE(e.scaleMs() == 6000 && p == b.selected() && bank[p].title && bank[p].number);
        auto &pr = bank[p];
        REQUIRE(rd_count() == Count && rd_at(p) && !strcmp(rd_at(p)->id, pr.id));
        for (int other = 0; other < p; other++)
            REQUIRE(strcmp(bank[other].id, pr.id) != 0);
        auto &m = bank[p];
        for (int t = 0; t < m.count; t++) {
            auto a = m.taps[t];
            REQUIRE(a.level >= 0 && a.level < pr.n && a.delay >= 0 && a.delay < pr.n &&
                    a.delay != a.level);
            taps++;
        }
        for (int page = 0; page * 6 < pr.n; page++) {
            if (page)
                click(761, 571);
            pages++;
            for (int i = 0; i < 6 && page * 6 + i < pr.n; i++) {
                int j = page * 6 + i, k = j + Start;
                auto &c = pr.c[j];
                count++;
                REQUIRE(c.name && strlen(c.name) > 0 && b.get(k) == c.initial);
                for (int v : {c.lo, c.hi}) {
                    enter(i, "#" + to_string(v));
                    REQUIRE(b.get(k) == v);
                    click(faderX(i), 433);
                    e.key(Key::Enter);
                    REQUIRE(b.get(k) == v);
                }
                click(faderX(i), 544, true);
                REQUIRE(b.get(k) == c.initial);
            }
            auto pixels = e.paint();
            REQUIRE(pixels && ((pixels[2 * 160 * 1732 + 2 * 103] >> 8) & 255) < 70);
        }
        if (auto q = pdl::forId(pr.id)) {
            for (int code = 0; code < 256; code++) {
                enter(5, "#" + to_string(code));
                REQUIRE(b.get(25) == code);
                enter(5, decimal(q->display(code)) + " ms");
                REQUIRE(b.get(25) == code);
                if (code > q->stop) {
                    enter(5, "#0");
                    enter(5, decimal(q->display(code)) + " ms");
                    REQUIRE(b.get(25) == q->stop);
                }
                delays++;
            }
        }
        click(643, 126);
    }
    REQUIRE(b.selected() == 0);
    click(221, 131);
    type("480-2 large+stage");
    REQUIRE(b.selected() == Default);
    click(495, 734);
    type("4:1");
    REQUIRE(b.get(Ring) == 58);
    click(744, 749);
    type("23 ms");
    REQUIRE(b.get(CompAtk) == 23);
    click(495, 734);
    type("-12 dB");
    REQUIRE(b.get(Ring) == 24);
    click(744, 749);
    type("56ms");
    REQUIRE(b.get(Attack) == 56 && b.get(CompAtk) == 23);
    click(382, 711);
    type("5.25 kHz");
    REQUIRE(b.get(HF) == 5250);
    click(382, 711);
    type("nope");
    REQUIRE(e.typing() && b.get(HF) == 5250);
    e.key(Key::Escape);
    click(250, 731);
    type("25,5%");
    REQUIRE(b.get(Wet) == 255);
    click(254, 731);
    e.type('5');
    e.key(Key::Tab);
    REQUIRE(b.get(Wet) == 50 && e.typing());
    e.key(Key::Escape);
    e.down(99, 545);
    e.move(99, 472);
    e.up();
    REQUIRE(b.get(Start) == 63);
    click(99, 477, true);
    REQUIRE(b.get(Start) == bank[Default].c[0].initial);
    click(100, 431);
    b.set(Program, 0);
    e.poll();
    REQUIRE(!e.typing());
    for (int i = 0; i < 6; i++) {
        b.headroom = 1 << i;
        e.poll();
        e.paint();
    }
    // Large Hall: keep the manual position separate from tempo, including mid-edit changes.
    constexpr int pdl = Start + 5;
    int x = faderX(5);
    b.set(Program, Default - 1);
    b.set(SyncNote, 9);
    enter(5, "24 ms"); // still editable while waiting for the first tempo
    REQUIRE(b.get(pdl) == 12);
    click(x, 433);
    REQUIRE(e.typing() && e.paste("80"));
    b.clock(110);
    e.poll();
    REQUIRE(!e.typing() && !e.key(Key::End));
    auto s = b.snapshot(b.selected());
    auto timing = resolve(s);
    REQUIRE(timing.syncedPredelay(5) && decimal(timing.ms) == "363.6" && s.ctl[5] == 181);
    auto marker = [&](int y) {
        using Pixels = relex::EditorPixels;
        return e.paint()[Pixels::scale * (y * Pixels::pixelWidth + x)] & 0xffffff;
    };
    click(x, 433);
    REQUIRE(e.typing());
    e.key(Key::Escape);
    e.down(x, 523);
    e.move(x, 523);
    REQUIRE(b.get(SyncNote) == 9 && b.get(pdl) == 12 && marker(523) == 0xffcc59);
    e.move(x, 524);
    REQUIRE(b.get(SyncNote) == 0 && b.get(pdl) == 179 && marker(525) == 0x86ffb0);
    e.move(x, 533);
    e.up();
    REQUIRE(b.get(pdl) == 166);
    b.set(SyncNote, 9);
    e.poll();
    e.wheel(x, 530, 1, false);
    REQUIRE(b.get(SyncNote) == 0 && b.get(pdl) == 182);
    b.set(SyncNote, 9);
    b.set(pdl, 181); // automation matches the native sync position
    click(x, 523);
    REQUIRE(b.get(SyncNote) == 9);
    e.key(Key::Down);
    REQUIRE(b.get(SyncNote) == 0 && b.get(pdl) == 180);
    b.set(SyncNote, 9);
    click(faderX(4), 433);
    e.key(Key::Tab);
    REQUIRE(e.typing() && b.get(SyncNote) == 9);
    type("362 ms"); // same native step, drop the fractional extension
    REQUIRE(b.get(SyncNote) == 0 && b.get(pdl) == 181);
    b.set(SyncNote, 9);
    click(x, 523, true);
    REQUIRE(b.get(SyncNote) == 0 && b.get(pdl) == 12);
    b.set(SyncNote, 9);
    enter(5, "24 ms"); // matches the stored manual setting
    REQUIRE(b.get(SyncNote) == 0 && b.get(pdl) == 12);
    b.set(SyncNote, 4); // longer than the native 510 ms range
    s = b.snapshot(b.selected());
    timing = resolve(s);
    REQUIRE(decimal(timing.ms) == "545.5" && s.ctl[5] == 255);
    b.set(SyncNote, 0);
    e.down(x, 634);
    b.set(SyncNote, 9);
    e.poll();
    b.set(SyncNote, 0);
    e.poll();
    e.move(x, 475);
    e.up();
    REQUIRE(b.get(pdl) == 12);
    enter(5, "64 ms");
    REQUIRE(b.get(pdl) == 32);
    printf("%d programs, %d pages, %d controls min/max and reset, %d tap pairs, %d predelay codes, "
           "input and switching PASS\n",
           Count, pages, count, taps, delays);
}
