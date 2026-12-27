#include "slew.hpp"
#include "presets.hpp"
#include <algorithm>
#include <cstring>
#include <cstdlib>
namespace rg {

void Slew::start(const char *id, int edge, int a, int b, bool restore) {
    clock = nullptr;
    if (auto p = lookupPreset(id)) {
        for (size_t i = 0; i < p->rampCount; ++i)
            if (edge == p->ramps[i].edge) {
                clock = &p->ramps[i].direction[restore];
                break;
            }
    }
    step = 0;
    from = a;
    to = b;
    time = clock ? clock->delay : 0;
    if (clock && clock->bass && to > from)
        time += 15 * clock->stride;
}
// 192 controller ticks per sample on the measured studio ramps. The first
// and last six intervals vary as other smoothers enter and leave service.
bool Slew::advance(int &v) {
    if (step >= 64)
        return true;
    if (clock && time >= 192) {
        time -= 192;
        return false;
    }
    if (clock && clock->bass) {
        v += (v < to) - (v > to);
        int stride = to > from ? (step % 2 ? 17 : 16) : (step % 2 ? 31 : 30);
        time += clock->stride * stride - 192;
        ++step;
        return v == to;
    }
    if (++step >= 64) {
        v = to;
        return true;
    }
    if (clock) {
        time += (step <= 6    ? clock->entry[step - 1]
                 : step >= 58 ? clock->exit[step - 58]
                              : clock->stride) -
                192;
    }
    int sign = from < 0 || (!from && to < 0) ? -1 : 1;
    int delta = 4 * (std::abs(to) - std::abs(from)) + 2;
    int value = sign * ((256 * std::abs(from) + delta * step) / 256);
    v = std::clamp(value, std::min(from, to), std::max(from, to));
    return false;
}
} // namespace rg
