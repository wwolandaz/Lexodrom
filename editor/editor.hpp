#pragma once
#include "view.hpp"
#include "text_field.hpp"
#include <future>
#include <optional>
namespace lx {
using Rect = relex::EditorRect;
using std::string;
enum class Popup { None, Bank, Quality, Note, Tap };
struct Knob {
    int x, y, r;
    Rect field;
};
inline constexpr Knob knobs[] = {{},
                                 {83, 723, 27, {114, 723, 60, 20}},
                                 {209, 723, 28, {242, 723, 56, 20}},
                                 {322, 738, 13, {359, 729, 59, 19}},
                                 {322, 708, 13, {359, 699, 59, 19}},
                                 {543, 723, 20, {472, 701, 40, 20}},
                                 {543, 723, 31, {472, 725, 40, 20}},
                                 {666, 719, 16, {637, 740, 58, 20}},
                                 {729, 719, 17, {700, 740, 58, 20}},
                                 {790, 719, 17, {760, 740, 59, 20}}};
inline constexpr int zooms[] = {150, 600, 1000, 3000, 6000};
inline constexpr Rect zoomButtons[] = {
    {463, 156, 51, 20}, {519, 156, 50, 20}, {574, 156, 29, 20}, {608, 156, 28, 20}, {641, 156, 29, 20}};
inline constexpr Rect browser{68, 108, 507, 38}, quality{319, 30, 85, 24}, note{497, 41, 58, 17},
    reference{562, 41, 58, 17};
inline constexpr Rect toggles[] = {
    {587, 693, 44, 21}, {587, 719, 44, 21}, {757, 28, 61, 20}, {757, 51, 61, 20}};
inline constexpr Rect graph{107, 190, 548, 136};
inline constexpr int listSize = 13;
inline int faderX(int i) {
    return 99 + 110 * i;
}
inline Rect field(int i) {
    return {faderX(i) - 40, 419, 80, 30};
}
inline Rect track(int i) {
    return {faderX(i) - 37, 455, 74, 207};
}
inline Rect dot(int n, int i) {
    return {777 - n * 11 / 2 + i * 11, 468, 11, 14};
}
inline int baseId(int k) {
    return k >= CompTh && k <= CompRel ? k - 3 : k;
}
inline Rect inputBox(int k) {
    return k >= Start ? field((k - Start) % 6) : knobs[baseId(k)].field;
}
class Editor {
  public:
    Editor(Read, Edit, int);
    ~Editor();
    bool poll();
    const uint32_t *paint();
    void down(int, int, bool twice = false, bool extend = false);
    void move(int, int, bool shift = false);
    void up();
    void leave();
    void wheel(int, int, int, bool);
    bool key(Key, bool shift = false, bool byWord = false);
    std::string selection() const { return typing() ? fieldText.selected() : std::string{}; }
    bool paste(std::string_view);
    void cut() {
        if (!selection().empty())
            key(Key::Delete);
    }

    bool type(char);
    void blur();
    bool typing() const { return input || popup == Popup::Bank; }
    int scaleMs() const { return zoom; }
    bool measured() const { return response.ready && !pending; }

  private:
    Read read;
    Edit edit;
    Display frame{};
    const Snapshot &s = frame.s;
    const Preset &preset() const { return bank[s.program]; }

    Timing timing{};
    Snapshot resolved{};
    bool synced(int k) const { return timing.syncedPredelay(k - Start); }
    relex::EditorPixels canvas;
    int zoom, page = 0, active = -1, focus = 0, hoverX = -1, hoverY = -1;
    bool dirty = true, meterDirty = true, overRing = false;
    enum class Drag { None, Control, Point, Scroll, Text };
    struct Capture {
        Drag kind{};
        int k = 0, x = 0, y = 0, start = 0, other = 0;
    };
    Capture drag;
    struct Entry {
        int id;
        string original;
        bool invalid = false;
    };
    std::optional<Entry> input;
    Popup popup = Popup::None;
    std::vector<int> results;
    TextField fieldText;
    Rect textBox() const;
    int cursor = 0, top = 0;

    Response response;
    std::atomic<bool> cancel{false};
    std::future<Response> task;
    uint64_t job = 0;
    int pending = 0;
    int pages() const { return (preset().n + 5) / 6; }
    bool comp() const { return value(Ring) > 36; }
    bool off() const { return value(Ring) == 36; }
    int mapped(int i) const { return comp() && i >= Threshold && i <= Release ? i + 3 : i; }
    bool tapEnabled() const;
    int value(int k) const;
    Spec range(int k) const;
    void set(int k, int x, bool explicitEdit = false);
    void refresh();
    void showPage(int);
    void begin(int);
    bool finish(bool keep = false);
    void open(Popup);
    void search();
    void choose(int);
    void scroll(int);
    Rect menu() const;
    int rowHeight() const { return popup == Popup::Bank ? 31 : 24; }
    string option(Popup, int i) const;
    int options() const;
    int hit(int x, int y) const;
    int tapFor(int i) const;
    int hitTap(int x, int y) const;
    double tapUnit(int i, int raw) const;
    int nearest(int i, double v) const;
    double fraction(int k, int v) const;
    int inverse(int k, double f) const;
    string label(int k, bool editing = false) const;
    std::optional<int> parse(int k, string text) const;
    int tapX(int i) const;
    int tapY(int i) const;
    bool visible(int i) const;
    void drawShell();
    void drawGraph();
    void drawFaders();
    void drawStrip();
    void drawHeader();
    void drawMeters();
    void drawPopup();
    void drawInput(int k, Rect r, unsigned color, int size, int align = 1);
};
string decimal(double v, int digits = 1, bool trim = true);
} // namespace lx
