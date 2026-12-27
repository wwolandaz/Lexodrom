#include "editor.hpp"
#include <cstdlib>
#include <cstdio>
using namespace lx;
#define CHECK(expr)                                                                                    \
    do {                                                                                               \
        if (!(expr)) {                                                                                 \
            std::fprintf(stderr, "check %d: %s\n", __LINE__, #expr);                                   \
            std::exit(1);                                                                              \
        }                                                                                              \
    } while (0)
int main() {
    Bank b;
    Editor e(
        [&](Display &d) {
            d.read(b);
            return true;
        },
        [&](int k, int v) { b.set(k, v); }, 3000);
    auto click = [&](int x, int y) {
        e.down(x, y);
        e.up();
    };
    auto key = [&](Key k, bool shift = false, bool word = false) { CHECK(e.key(k, shift, word)); };
    auto all = [&]() {
        key(Key::All);
        return e.selection();
    };
    click(250, 733);
    CHECK(e.selection() == "100");
    key(Key::Home);
    key(Key::Right);
    key(Key::End, true);
    CHECK(e.selection() == "00");
    CHECK(e.paste("2.5%"));
    CHECK(b.get(Wet) == 1000);
    key(Key::Undo);
    CHECK(e.selection() == "00");
    key(Key::Redo);
    CHECK(all() == "12.5%");
    key(Key::End);
    key(Key::Left);
    key(Key::Left, true);
    CHECK(e.selection() == "5");
    e.cut();
    CHECK(all() == "12.%");
    key(Key::Home);
    key(Key::Right);
    key(Key::Delete);
    CHECK(all() == "1.%");
    key(Key::Right);
    key(Key::Backspace);
    CHECK(all() == "1.");
    e.paste("23,5%");
    key(Key::Enter);
    CHECK(b.get(Wet) == 235);
    click(132, 732);
    CHECK(e.paste("−3.5 dB"));
    key(Key::Tab);
    CHECK(b.get(Input) == -35);
    CHECK(e.selection() == "23.5");
    key(Key::Tab, true);
    CHECK(e.selection() == "-3.5");
    CHECK(!e.paste("−3€"));
    CHECK(!e.paste(std::string(25, '1')));
    CHECK(e.selection() == "-3.5");
    CHECK(e.paste("bad"));
    key(Key::Enter);
    CHECK(e.selection() == "bad");
    key(Key::Escape);
    CHECK(!e.typing() && b.get(Input) == -35);
    click(500, 734);
    CHECK(e.paste("∞:1"));
    key(Key::Enter);
    CHECK(b.get(Ring) == 72);
    click(245, 734);
    CHECK(e.paste("50%"));
    e.blur();
    CHECK(b.get(Wet) == 500);
    click(220, 120);
    CHECK(e.paste("224 small hall"));
    key(Key::Left, false, true);
    key(Key::Left, true, true);
    CHECK(e.selection() == "small ");
    e.cut();
    CHECK(all() == "224 hall");
    key(Key::Home);
    key(Key::Right, true);
    CHECK(e.selection() == "2");
    e.down(82, 176);
    int edge =
        82 +
        (2 * relex::EditorPixels::advance('2', 12) + relex::EditorPixels::advance('4', 12) + 256) / 512;
    e.move(edge, 176);
    e.up();
    CHECK(e.selection() == "224");
    e.down(121, 174, true);
    e.up();
    CHECK(e.selection() == "hall");
    key(Key::Enter);
    CHECK(b.selected() == 0);
    click(646, 432);
    CHECK(e.selection() == "24");
    CHECK(e.paste("#123"));
    key(Key::Home);
    key(Key::Right);
    key(Key::Right, true);
    CHECK(e.selection() == "1");
    e.type('2');
    key(Key::Enter);
    CHECK(b.get(Start + 5) == 223);
    click(646, 432);
    CHECK(e.paste(std::string(24, '9')));
    e.paint();
    key(Key::Home);
    e.paint();
    key(Key::End, true);
    CHECK(e.selection().size() == 24);
    e.paint();
    key(Key::Escape);
    CHECK(b.get(Start + 5) == 223);
    click(220, 120);
    CHECK(e.paste(std::string(56, 'w')));
    e.paint();
    key(Key::Home);
    e.paint();
    key(Key::End, true);
    CHECK(e.selection().size() == 56);
    e.paint();
    key(Key::Escape);
    puts("Shared text editor: mouse, word selection, replace, delete, undo/redo, units, invalid input, "
         "cancel, Tab, scroll PASS");
}
