#pragma once
#include "pixels.hpp"
#include <chrono>
#include <string_view>
namespace lx {
enum class Key {
    Up,
    Down,
    Left,
    Right,
    Home,
    End,
    Prev,
    Next,
    Enter,
    Escape,
    Backspace,
    Delete,
    Tab,
    All,
    Search,
    Undo,
    Redo
};
// Single-line editor for the ASCII program bank and numeric values.
// The same font metrics drive the mouse hit test, selection and caret.
class TextField {
    struct State {
        std::string value;
        int cursor = 0, anchor = 0;
    };
    State current;
    std::vector<State> undo, redo;
    int limit = 24;
    int first = 0;
    using Clock = std::chrono::steady_clock;
    Clock::time_point lastEdit = Clock::now();
    bool caret = true;
    int left() const { return std::min(current.cursor, current.anchor); }
    int right() const { return std::max(current.cursor, current.anchor); }
    int size() const { return int(current.value.size()); }
    int word(int from, int step) const;
    void restart();
    void moveTo(int pos, bool extend);
    void replace(int begin, int end, std::string_view text);

  public:
    void reset(std::string text, int maximum);
    const std::string &text() const { return current.value; }
    std::string selected() const { return text().substr(left(), right() - left()); }
    void selectAll();
    bool key(Key key, bool extend, bool byWord);
    bool insert(std::string_view value);
    void pointer(relex::EditorRect box, int x, bool extend, bool twice);
    void paint(relex::EditorPixels &, relex::EditorRect box);
    bool tick();
};
} // namespace lx
