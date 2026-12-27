#include "editor.hpp"
#include <cmath>
#include <sstream>
namespace lx {
using namespace std;
// Analysis runs outside both the host audio callback and the window event loop.
static Response measure(const Snapshot &snapshot, const atomic<bool> &cancelled) noexcept {
    try {
        return analysis(snapshot, cancelled);
    } catch (...) {
        return {};
    }
}
Editor::Editor(Read b, Edit e, int ms)
    : read(std::move(b)), edit(std::move(e)), zoom(validZoom(ms) ? ms : DefaultZoomMs) {
    refresh();
}
Editor::~Editor() {
    cancel = true;
    if (task.valid())
        task.wait();
}
void Editor::refresh() {
    Display next{};
    if (!read(next) || unsigned(next.s.program) >= Count)
        return;
    if (frame.headroom != next.headroom || frame.reduction != next.reduction ||
        frame.detector != next.detector)
        meterDirty = true;
    if (next.version != frame.version || s.hostHz != next.s.hostHz || s.bpm != next.s.bpm) {
        if (s.program != next.s.program) {
            page = 0;
            active = -1;
            focus = 0;
            input.reset();
            drag = {};
            response.ready = false;
        } else if ((next.s.mix[Ring - 1] > 36) != comp() || (next.s.mix[Ring - 1] == 36) != off()) {
            if (input && input->id >= Ring && input->id <= CompRel)
                input.reset();
            if (drag.kind == Drag::Control && drag.k >= Threshold && drag.k <= CompRel)
                drag = {};
            if (focus >= Threshold && focus <= CompRel)
                focus = 0;
        }
        resolved = next.s;
        auto nextTiming = resolve(resolved);
        // Cancel an old manual gesture only when the host first takes control.
        auto newlySynced = [&](int k) { return nextTiming.syncedPredelay(k - Start) && !synced(k); };
        if (input && newlySynced(input->id)) {
            input.reset();
            if (drag.kind == Drag::Text)
                drag = {};
        }
        if (drag.kind == Drag::Control && newlySynced(drag.k))
            drag = {};
        if (newlySynced(focus))
            focus = 0;
        timing = nextTiming;
        dirty = true;
        pending = 3;
        cancel = true;
    }
    frame = next;
}
bool Editor::poll() {
    refresh();
    if (typing() && fieldText.tick())
        dirty = true;
    if (task.valid() && task.wait_for(chrono::seconds(0)) == future_status::ready) {
        auto r = task.get();
        if (job == frame.version && r.ready) {
            response = r;
            dirty = true;
        }
    }
    if (pending && !task.valid() && !--pending) {
        cancel = false;
        job = frame.version;
        try {
            task = async(launch::async, measure, s, cref(cancel));
        } catch (...) {
            dirty = true;
        }
    }
    return dirty || meterDirty;
}
void Editor::set(int k, int x, bool explicitEdit) {
    auto r = range(k);
    // Some factory defaults are outside the manually adjustable range.
    if (!explicitEdit || x != r.initial)
        x = clamp(x, r.lo, r.hi);
    const bool takeOver = synced(k);
    // A click or a sub-step movement leaves Sync on. Typed values and resets
    // can deliberately select the native step under a fractional delay.
    if (x == value(k) && !(takeOver && explicitEdit))
        return;
    if (k >= Start)
        active = k - Start;
    // Set the manual position first so turning Sync off cannot recall a stale delay.
    if (!takeOver || x != s.ctl[k - Start])
        edit(k, x);
    if (takeOver)
        edit(SyncNote, 0);
    refresh();
    dirty = true;
}
void Editor::showPage(int n) {
    if (pages()) {
        page = (n + pages()) % pages();
        focus = 0;
        dirty = true;
    }
}
bool Editor::tapEnabled() const {
    return !value(SyncNote) || !s.bpm || string_view(timing.kind) == "TAP";
}
int Editor::options() const {
    switch (popup) {
    case Popup::Quality:
        return 3;
    case Popup::Note:
        return 16;
    case Popup::Tap:
        return 7;
    case Popup::Bank:
        return int(results.size());
    default:
        return 0;
    }
}
string Editor::option(Popup group, int i) const {
    static const char *notes[] = {"Off",  "1/32", "1/16", "1/8",   "1/4",   "1/2",  "1/32T", "1/16T",
                                  "1/8T", "1/4T", "1/2T", "1/32.", "1/16.", "1/8.", "1/4.",  "1/2."};
    static const char *modes[] = {"LIVE", "HIGH", "STUDIO"};
    if (group == Popup::Quality)
        return modes[i];
    if (group == Popup::Tap)
        return i ? "Tap " + to_string(i) : "Auto";
    return notes[i];
}
Rect Editor::menu() const {
    if (popup == Popup::Bank)
        return {68, 153, 508, 31 * listSize + 52};
    Rect r = popup == Popup::Quality ? quality : popup == Popup::Tap ? reference : note;
    return {r.x, r.y + r.h + 3, popup == Popup::Quality ? 161 : 91, options() * 24 + 8};
}
static string lower(string text) {
    for (auto &c : text)
        if (c >= 'A' && c <= 'Z')
            c += 'a' - 'A';
    return text;
}
void Editor::search() {
    results.clear();
    cursor = 0;
    istringstream stream(lower(fieldText.text()));
    vector<string> tokens;
    for (string word; stream >> word;)
        tokens.push_back(word);
    constexpr const char *models[] = {"224x", "pcm70", "480l", "300l"};
    for (int i = 0; i < Count; i++) {
        auto &m = bank[i];
        auto str = lower(string(m.id) + " " + m.number + " " + m.title + " " + models[bank[i].model]);
        if (all_of(tokens.begin(), tokens.end(),
                   [&](auto &w) { return str.find(w) != string::npos; })) {
            if (i == s.program)
                cursor = results.size();
            results.push_back(i);
        }
    }
    top = clamp(cursor - 5, 0, max(0, options() - listSize));
    dirty = true;
}
void Editor::open(Popup p) {
    popup = p;
    top = cursor = 0;
    focus = 0;
    dirty = true;
    if (p == Popup::Bank) {
        fieldText.reset("", 56);
        search();
    } else
        cursor = p == Popup::Quality ? s.quality : value(p == Popup::Note ? SyncNote : Reference);
}
void Editor::choose(int i) {
    auto p = popup;
    if (i < 0 || i >= options())
        return;
    popup = Popup::None;
    dirty = true;
    if (p == Popup::Bank)
        set(Program, results[i]);
    else if (p == Popup::Quality) {
        edit(QualityEdit, i);
        refresh();
    } else
        set(p == Popup::Note ? SyncNote : Reference, i);
}
void Editor::scroll(int i) {
    if (!options())
        return;
    cursor = clamp(i, 0, options() - 1);
    if (popup == Popup::Bank)
        top = clamp(top, max(0, cursor - listSize + 1), cursor);
    dirty = true;
}
void Editor::begin(int k) {
    focus = k;
    auto text = label(k, true);
    input = Entry{k, text};
    fieldText.reset(text, 24);
    dirty = true;
}
bool Editor::finish(bool keep) {
    if (input) {
        auto &e = *input;
        dirty = true;
        if (fieldText.text() != e.original) {
            auto v = parse(e.id, fieldText.text());
            if (!v && keep) {
                e.invalid = true;
                fieldText.selectAll();
                return false;
            }
            int k = e.id;
            input.reset();
            if (v)
                set(k, *v, true);
        } else
            input.reset();
    }
    return true;
}
void Editor::blur() {
    finish();
    popup = Popup::None;
    focus = 0;
    up();
    leave();
    dirty = true;
}
int Editor::hit(int x, int y) const {
    for (int i = 0; i < 6 && page * 6 + i < preset().n; ++i)
        if (track(i).contains(x, y))
            return Start + page * 6 + i;
    for (int i = 1; i <= 9; ++i) {
        auto a = knobs[i];
        int dx = x - a.x, dy = y - a.y;
        if (i == Threshold ? abs(dx) < 23 && abs(dy) < 19 : dx * dx + dy * dy <= a.r * a.r)
            return i > Ring && off() ? 0 : mapped(i);
    }
    return 0;
}
int Editor::tapX(int i) const {
    int k = preset().taps[i].delay;
    return graph.x + lround(graph.w * tapUnit(k, s.ctl[k]) / zoom);
}
int Editor::tapY(int i) const {
    auto t = preset().taps[i];
    return 258 +
           (t.right ? 1 : -1) * lround(68 * clamp(1 + tapUnit(t.level, s.ctl[t.level]) / 48, 0., 1.));
}
bool Editor::visible(int i) const {
    auto t = preset().taps[i];
    double ms = tapUnit(t.delay, s.ctl[t.delay]);
    return ms <= zoom && (zoom < 1000 || ms > 600 || tapFor(active) == i);
}
int Editor::hitTap(int x, int y) const {
    int best = -1, distance = 121;
    for (int i = preset().count - 1; i >= 0; --i)
        if (visible(i)) {
            int dx = tapX(i) - x, dy = tapY(i) - y, d = dx * dx + dy * dy;
            if (d < distance) {
                best = i;
                distance = d;
            }
        }
    return best;
}
Rect Editor::textBox() const {
    if (input) {
        auto r = inputBox(input->id);
        if (r.w < 60) {
            r.x -= (60 - r.w) / 2;
            r.w = 60;
        }
        return r;
    }
    auto r = menu();
    return {r.x + 8, r.y + 7, r.w - 134, 32};
}
void Editor::down(int x, int y, bool twice, bool extend) {
    refresh();
    if (typing() && textBox().contains(x, y)) {
        fieldText.pointer(textBox(), x, extend, twice);
        drag = {Drag::Text, 0, x, y};
        dirty = true;
        return;
    }
    finish();
    up();
    dirty = true;
    focus = 0;
    if (popup != Popup::None) {
        auto r = menu();
        int offset = popup == Popup::Bank ? 46 : 4;
        if (!r.contains(x, y)) {
            popup = Popup::None;
            return;
        }
        if (popup == Popup::Bank) {
            if (y < r.y + offset) {
                if (x > r.x + r.w - 34)
                    popup = Popup::None;
                return;
            }
            if (x >= r.x + r.w - 15) {
                drag.kind = Drag::Scroll;
                move(x, y);
                return;
            }
        }
        if (y >= r.y + offset && y < r.y + r.h - 4)
            choose(top + (y - r.y - offset) / rowHeight());
        return;
    }
    if (browser.contains(x, y)) {
        open(Popup::Bank);
        return;
    }
    if (quality.contains(x, y)) {
        open(Popup::Quality);
        return;
    }
    if (note.contains(x, y)) {
        open(Popup::Note);
        return;
    }
    if (reference.contains(x, y) && tapEnabled()) {
        open(Popup::Tap);
        return;
    }
    int buttons[] = {External, comp() ? AutoGain : MidOnly, Mute, Bypass};
    for (int i = 0; i < 4; i++)
        if (toggles[i].contains(x, y) && (!off() || i >= 2)) {
            set(buttons[i], !value(buttons[i]));
            return;
        }
    for (int i = 0; i < 2; i++) {
        if (Rect{581 + 47 * i, 108, 41, 38}.contains(x, y)) {
            set(Program, (s.program + Count + (i ? 1 : -1)) % Count);
            return;
        }
        if (Rect{742, 499 + 62 * i, 70, 49}.contains(x, y)) {
            showPage(page + (i ? 1 : -1));
            return;
        }
    }
    for (int i = 0; i < pages(); i++)
        if (dot(pages(), i).contains(x, y)) {
            showPage(i);
            return;
        }
    for (int i = 0; i < 5; i++)
        if (zoomButtons[i].contains(x, y)) {
            zoom = zooms[i];
            edit(ZoomEdit, zoom);
            return;
        }
    int t = hitTap(x, y);
    if (t >= 0) {
        auto a = preset().taps[t];
        active = a.level;
        showPage(active / 6);
        drag = {Drag::Point, t, x, y, s.ctl[a.delay], s.ctl[a.level]};
        return;
    }
    for (int i = 0; i < 6 && page * 6 + i < preset().n; i++)
        if (field(i).contains(x, y)) {
            begin(Start + page * 6 + i);
            drag = {Drag::Text, 1, x, y};
            return;
        }
    for (int i = 1; i <= (off() ? 6 : 9); i++)
        if (knobs[i].field.contains(x, y)) {
            begin(mapped(i));
            drag = {Drag::Text, 1, x, y};
            return;
        }
    int k = hit(x, y);
    if (!k)
        return;
    focus = k;
    if (twice) {
        set(k, range(k).initial, true);
        return;
    }
    if (k >= Start) {
        double center = 642 - 167 * fraction(k, value(k));
        if (abs(center - y) > 19)
            set(k, inverse(k, (642 - y) / 167.));
    }
    drag = {Drag::Control, k, x, y, value(k)};
}
void Editor::move(int x, int y, bool fine) {
    if (drag.kind == Drag::Text) {
        if (typing()) {
            if (drag.k) {
                if (abs(x - drag.x) < 3)
                    return;
                fieldText.pointer(textBox(), drag.x, false, false);
                drag.k = 0;
            }
            fieldText.pointer(textBox(), x, true, false);
            dirty = true;
        }
        return;
    }
    bool over = hit(x, y) == Ring;
    if (over != overRing) {
        overRing = over;
        dirty = true;
    }
    if (popup != Popup::None) {
        auto r = menu();
        int offset = popup == Popup::Bank ? 46 : 4;
        if (drag.kind == Drag::Scroll) {
            top = lround(clamp((y - r.y - offset) / (31. * listSize), 0., 1.) *
                         max(0, options() - listSize));
            dirty = true;
        } else if (r.contains(x, y) && y >= r.y + offset && x < r.x + r.w - 12) {
            int i = top + (y - r.y - offset) / rowHeight();
            if (i != cursor && i < min(options(), top + (popup == Popup::Bank ? listSize : options())))
                scroll(i);
        }
        return;
    }
    if (graph.contains(x, y) || hoverX >= 0) {
        hoverX = graph.contains(x, y) ? x : -1;
        hoverY = y;
        dirty = true;
    }
    auto a = drag;
    int dx = x - a.x, dy = y - a.y;
    if (a.kind == Drag::Point) {
        auto tap = preset().taps[a.k];
        int i = tap.delay, j = tap.level;
        int delay =
            abs(dx) > 2
                ? nearest(i, clamp(tapUnit(i, a.start) + dx * double(zoom) / graph.w, 0., double(zoom)))
                : a.start;
        int level =
            abs(dy) > 2
                ? nearest(j, clamp(max(-48., tapUnit(j, a.other)) + (tap.right ? dy : -dy) * 48. / 68,
                                   -48., 0.))
                : a.other;
        set(Start + i, delay);
        set(Start + j, level);
        active = abs(dx) > abs(dy) ? i : j;
        showPage(active / 6);
    } else if (a.kind == Drag::Control) {
        int k = a.k;
        bool vertical = k >= Start || baseId(k) == Threshold;
        double scale = k >= Start ? 167 : vertical ? 54 : 152;
        set(k,
            inverse(k, fraction(k, a.start) + ((vertical ? 0 : dx) - dy) / (scale * (fine ? 7 : 1))));
    }
}
void Editor::up() {
    if (drag.kind != Drag::None)
        dirty = true;
    drag = {};
}
void Editor::leave() {
    if (hoverX >= 0 || overRing)
        dirty = true;
    hoverX = -1;
    overRing = false;
}
void Editor::wheel(int x, int y, int step, bool fine) {
    if (popup == Popup::Bank) {
        top = clamp(top - 3 * step, 0, max(0, options() - listSize));
        cursor = clamp(cursor, top, top + listSize - 1);
        dirty = true;
        return;
    }
    if (popup != Popup::None) {
        scroll(cursor - step);
        return;
    }
    int k = hit(x, y);
    if (!k)
        return;
    finish();
    auto r = range(k);
    set(k, clamp(value(k), r.lo, r.hi) +
               step * (fine || k >= Start ? 1 : max(1, int(lround((r.hi - r.lo) / 200.)))));
}
bool Editor::paste(string_view text) {
    if (!typing() || !fieldText.insert(text))
        return false;
    dirty = true;
    if (input)
        input->invalid = false;
    else
        search();
    return true;
}
bool Editor::type(char c) {
    if (c < 32 || c > 126)
        return false;
    if (!typing()) {
        if (c != '/')
            return false;
        open(Popup::Bank);
        return true;
    }
    paste(string_view(&c, 1));
    return true;
}
bool Editor::key(Key k, bool shift, bool byWord) {
    dirty = true;
    if (k == Key::Escape) {
        input.reset();
        popup = Popup::None;
        up();
        return true;
    }
    if (typing()) {
        auto before = fieldText.text();
        if (fieldText.key(k, shift, byWord)) {
            if (before != fieldText.text()) {
                if (input)
                    input->invalid = false;
                else
                    search();
            }
            return true;
        }
    }
    if (input) {
        if (k == Key::Tab || k == Key::Enter) {
            int current = input->id;
            if (!finish(true) || k == Key::Enter)
                return true;
            vector<int> ids;
            for (int i = 0; i < 6 && page * 6 + i < preset().n; i++)
                ids.push_back(Start + page * 6 + i);
            for (int i = 1; i <= (off() ? 6 : 9); i++)
                ids.push_back(mapped(i));
            int j = int(find(ids.begin(), ids.end(), current) - ids.begin()) + (shift ? -1 : 1);
            if (unsigned(j) < ids.size())
                begin(ids[j]);
        }
        return true;
    }
    if (popup != Popup::None) {
        if (k == Key::Enter)
            choose(cursor);
        if (k == Key::Up || k == Key::Down)
            scroll(cursor + (k == Key::Up ? -1 : 1));
        if (k == Key::Home || k == Key::End)
            scroll(k == Key::Home ? 0 : options() - 1);
        if (k == Key::Prev || k == Key::Next)
            scroll(cursor + (k == Key::Prev ? -listSize : listSize));
        return true;
    }
    if (k == Key::Search) {
        open(Popup::Bank);
        return true;
    }
    if (k == Key::Prev || k == Key::Next) {
        showPage(page + (k == Key::Prev ? -1 : 1));
        return true;
    }
    if (!focus)
        return false;
    int id = focus;
    auto r = range(id);
    switch (k) {
    case Key::Up:
    case Key::Right:
        set(id, value(id) + (shift ? 10 : 1));
        break;
    case Key::Down:
    case Key::Left:
        set(id, value(id) - (shift ? 10 : 1));
        break;
    case Key::Backspace:
        set(id, r.initial, true);
        break;
    case Key::Home:
        set(id, r.lo);
        break;
    case Key::End:
        set(id, r.hi);
        break;
    case Key::Enter:
        begin(id);
        break;
    default:
        return false;
    }
    return true;
}
} // namespace lx
