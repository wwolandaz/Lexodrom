#pragma once
#include "turns70.hpp"
namespace rg::departure70 {
// After the last shared reflection the leader leaves on the inward leg.
// Its descent has an early shelf, a short rebound and a lower turn.
inline int lead(int t, int &x) {
    using swing70::pulse;
    using turns70::follow;
    if (t == 95)
        x = swing70::position(32 * 252 + 6, 1);
    if (t < 120)
        return follow(x, 216 - 2 * (t - 95) - pulse(t, 108, 0, 4, 40));
    if (t < 140)
        return follow(x, std::max(0, 160 - 8 * (t - 120) + pulse(t, 128, 0, 4, 38)));
    if (t < 143)
        return follow(x, 0);
    if (t < 148)
        return follow(x, 24 + 12 * std::max(0, t - 144));
    if (t < 156)
        return follow(x, t < 153 ? 20 : 0);
    if (t < 178) {
        const int rise = std::max(pulse(t, 163, 0, 5, 42), pulse(t, 170, 0, 5, 64));
        return follow(x, (t < 174 ? 16 : 0) + rise);
    }
    return follow(x, 12 + pulse(t, 180, 0, 3, 40));
}
} // namespace rg::departure70
