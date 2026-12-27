#include "text_field.hpp"
#include <algorithm>
#include <cctype>
namespace lx {
using namespace std;
void TextField::restart() {
    caret = true;
    lastEdit = Clock::now();
}
bool TextField::tick() {
    bool now =
        left() == right() &&
        (chrono::duration_cast<chrono::milliseconds>(Clock::now() - lastEdit).count() / 530) % 2 == 0;
    bool changed = now != caret;
    caret = now;
    return changed;
}
void TextField::reset(string initial, int maximum) {
    limit = maximum;
    current = {std::move(initial)};
    first = 0;
    undo.clear();
    redo.clear();
    selectAll();
}
void TextField::selectAll() {
    current.anchor = 0;
    current.cursor = size();
    restart();
}
void TextField::moveTo(int pos, bool extend) {
    current.cursor = clamp(pos, 0, size());
    if (!extend)
        current.anchor = current.cursor;
    restart();
}
void TextField::replace(int begin, int end, string_view value) {
    if (begin == end && value.empty())
        return;
    if (undo.size() == 64)
        undo.erase(undo.begin());
    undo.push_back(current);
    redo.clear();
    current.value.replace(begin, end - begin, value);
    moveTo(begin + int(value.size()), false);
}
bool TextField::insert(string_view input) {
    // Reject the whole paste if it would truncate a number or silently change its sign.
    string value;
    while (!input.empty()) {
        if (input.starts_with("−")) {
            value += '-';
            input.remove_prefix(3);
        } else if (input.starts_with("∞")) {
            value += "inf";
            input.remove_prefix(3);
        } else if (input.starts_with("\xc2\xa0")) {
            value += ' ';
            input.remove_prefix(2);
        } else {
            unsigned char c = input.front();
            input.remove_prefix(1);
            if (c == '\n' || c == '\r' || c == '\t')
                c = ' ';
            if (c < 32 || c > 126)
                return false;
            value += char(c);
        }
        if (size() - (right() - left()) + int(value.size()) > limit)
            return false;
    }
    if (value.empty())
        return false;
    replace(left(), right(), value);
    return true;
}
int TextField::word(int at, int step) const {
    auto inWord = [](char c) {
        return std::isalnum(static_cast<unsigned char>(c)) || c == '.' || c == ',';
    };
    if (step < 0) {
        while (at > 0 && !inWord(text()[at - 1]))
            --at;
        while (at > 0 && inWord(text()[at - 1]))
            --at;
    } else {
        while (at < size() && inWord(text()[at]))
            ++at;
        while (at < size() && !inWord(text()[at]))
            ++at;
    }
    return at;
}
bool TextField::key(Key k, bool extend, bool byWord) {
    int at = current.cursor;
    int step = k == Key::Left || k == Key::Backspace ? -1 : 1;
    int next = byWord ? word(at, step) : clamp(at + step, 0, size());
    switch (k) {
    case Key::All:
        selectAll();
        break;
    case Key::Home:
    case Key::End:
        moveTo(k == Key::Home ? 0 : size(), extend);
        break;
    case Key::Left:
    case Key::Right:
        if (!extend && left() != right() && !byWord)
            next = step < 0 ? left() : right();
        moveTo(next, extend);
        break;
    case Key::Delete:
    case Key::Backspace:
        if (left() != right())
            replace(left(), right(), "");
        else
            replace(min(at, next), max(at, next), "");
        break;
    case Key::Undo:
    case Key::Redo: {
        auto &from = k == Key::Undo ? undo : redo;
        auto &to = k == Key::Undo ? redo : undo;
        if (!from.empty()) {
            to.push_back(current);
            current = from.back();
            from.pop_back();
            restart();
        }
        break;
    }
    default:
        return false;
    }
    return true;
}

namespace {
struct Layout {
    int start, end, origin;
    array<int, 57> advances{};
    Layout(relex::EditorRect box, const string &text, int cursor, int &first) {
        int n = int(text.size());
        for (int i = 0; i < n; i++)
            advances[i + 1] = advances[i] + relex::EditorPixels::advance(text[i], 12);
        int available = (box.w - 12) * 512;
        first = clamp(first, 0, cursor);
        while (first < cursor && advances[cursor] - advances[first] > available)
            ++first;
        while (first > 0 && advances[n] - advances[first - 1] <= available)
            --first;
        start = first;
        end = start;
        while (end < n && advances[end + 1] - advances[start] <= available)
            ++end;
        origin = box.x + 6;
        if (box.w < 120 && !start && end == n)
            origin += (available - advances[n]) / 1024;
    }
    int x(int i) const {
        return origin + (advances[clamp(i, start, end)] - advances[start] + 256) / 512;
    }
};
} // namespace
void TextField::pointer(relex::EditorRect box, int x, bool extend, bool twice) {
    Layout layout(box, text(), current.cursor, first);
    int i = layout.start;
    while (i < layout.end && 2 * x >= layout.x(i) + layout.x(i + 1))
        ++i;
    if (extend && x < box.x)
        i = max(0, layout.start - 1);
    if (extend && x >= box.x + box.w)
        i = min(size(), layout.end + 1);
    if (twice && size()) {
        int a = min(i, size() - 1), b = a;
        auto space = [&](int index) { return text()[index] == ' '; };
        while (a > 0 && space(a - 1) == space(a))
            --a;
        while (b < size() && space(b) == space(a))
            ++b;
        moveTo(a, false);
        moveTo(b, true);
    } else
        moveTo(i, extend);
}
void TextField::paint(relex::EditorPixels &c, relex::EditorRect box) {
    Layout layout(box, text(), current.cursor, first);
    int a = layout.x(left()), b = layout.x(right());
    int y = box.y + (box.h - 16) / 2;
    if (a != b)
        c.fill({a, y, b - a, 16}, 0x247652, 2);
    if (text().empty() && box.w >= 120)
        c.text({box.x + 10, box.y, box.w - 16, box.h}, "Search presets…", 0x94c5a9, 13);
    c.text({layout.origin, box.y, box.x + box.w - layout.origin - 2, box.h},
           text().substr(layout.start, layout.end - layout.start), 0xf5fff8, 12, true);
    if (caret && a == b)
        c.fill({a, y + 1, 1, 14}, 0xbcffcf);
}
} // namespace lx
