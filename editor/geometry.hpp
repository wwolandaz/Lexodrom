#pragma once
#include <array>
#include <string>
#include <vector>
#include <cstdint>
namespace relex {
struct EditorRect {
    int x, y, w, h;
    bool contains(int px, int py) const { return px >= x && py >= y && px < x + w && py < y + h; }
    EditorRect inset(int n) const { return {x + n, y + n, w - 2 * n, h - 2 * n}; }
};
} // namespace relex
