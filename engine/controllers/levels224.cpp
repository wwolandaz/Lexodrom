#include "vintage.hpp"
namespace rg {
// 14 and 24 are six-return networks. Each fader waits for pickup at
// the recalled centre. Rising and falling moves share a two-count gap.
int Vintage::levelScan(int key) {
    auto &s = levels[key];
    const int delta = s.raw - s.latch;
    if (delta >= 0 && delta <= 2)
        return delta == 0 ? 462 : delta == 1 ? 494 : 516;
    const bool up = delta > 0, first = !s.picked;
    s.latch = s.raw - 2 * up;
    const bool high = key == 0 || key == 3;
    const int pair = spec->count - 1;
    const int pickup = first ? (high || s.latch == 128 ? 112 : 97) : 0;
    const int scan = 19 * key - 18 * (key >= 3) + 61 * up;
    dirty = true;
    if (first && (high ? s.latch > 128 : s.latch < 128))
        return spec->miss[0] + scan + 23 * !high;
    s.picked = true;
    const int gain = s.latch / 4;
    const bool changed = s.code != s.latch;
    s.code = s.latch;
    if (changed) {
        const auto &out = spec->route.output[key];
        const int delay = 4409 + 323 * key - 9 * pair + pickup + 61 * up;
        for (int i = 0; i < spec->count; ++i)
            post(time - 107 + delay + 220 * i, {out.parameter + i, out.latch + 9 * i}, gain);
    }
    // Display update depends on the binary gain and the decimal tens.
    int cost = 24904 + 391 * pair + scan + pickup + 35 * (101 * gain / 640);
    for (int bits = gain; bits; bits &= bits - 1)
        cost += 10;
    return cost - (changed ? 0 : 272 + 220 * spec->count);
}
} // namespace rg
