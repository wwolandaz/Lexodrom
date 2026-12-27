#pragma once
#include <algorithm>

namespace rg::rtHfCut480 {
// RT HF CUT in the Hall and Room/Plate feedback loops. The returning
// signal uses an 8-bit weight. Filter history uses a 4-bit weight, so
// discard the low nibble of the complement before applying either path.
inline void apply(int *p, int code) {
    const int input = 4 * std::max(1, code);
    const int history = (256 - input) / 16;
    p[189] = p[193] = input;
    p[191] = p[197] = history;
}
} // namespace rg::rtHfCut480
