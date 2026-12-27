#pragma once
#include <algorithm>
#include <cstdint>

namespace rg::duration70 {
// PCM70 V3 Duration follows the slave ROM scale, without storing ROM bytes.
// Code 493..531 becomes index 0..38. Scale is 2*min(46, 8+index).
// Each tap keeps a base delay. The slave scales that base in three zones
// and writes the ones-complement address. A scaled delay above 32767 is
// relocated against edge 26 by the remaining-memory headroom.
inline int scale(int code) {
    const int index = std::clamp(code, 493, 531) - 493;
    return 2 * std::min(46, 8 + index);
}
inline void mul(int gain, int delta, int &hl, int &high) {
    hl = 0;
    high = 0;
    gain &= 255;
    for (int i = 0; i < 8; ++i) {
        const int carry = (hl >> 15) & 1;
        hl = (hl << 1) & 0xffff;
        const int next = (gain >> 7) & 1;
        gain = ((gain << 1) & 255) | carry;
        int overflow = 0;
        if (next) {
            const int sum = hl + delta;
            hl = sum & 0xffff;
            overflow = sum > 0xffff;
        }
        if (overflow)
            gain = (gain + 1) & 255;
    }
    high = gain;
}
inline int zone(int delay, int origin, int gain) {
    int hl = 0, high = 0;
    mul(gain, delay - origin, hl, high);
    for (int i = 0; i < 4; ++i) {
        const int carry = (hl >> 15) & 1;
        hl = (hl << 1) & 0xffff;
        high = ((high << 1) & 255) | carry;
    }
    return origin + ((high << 8) | (hl >> 8));
}
inline int samples(int base, int code) {
    const int gain = scale(code);
    if (base <= 139)
        return base;
    if (base <= 2616)
        return zone(base, 139, gain);
    if (base <= 7718)
        return zone(base, 2617, gain);
    return base - 7718 + zone(7718, 2617, gain) + 1;
}
inline int address(int base, int code) {
    return 65535 - samples(base, code);
}
inline void limit(int *p, int code) {
    auto overflow = [&](int edge) { return 65535 - p[edge] > 32767; };
    if (code >= 530) {
        const int headroom = code == 530 ? 1361 : 341;
        for (int edge : {14, 1017})
            if (overflow(edge))
                p[edge] = p[26] - headroom;
    }
    if (code >= 518) {
        constexpr int headroom[] = {8938, 7990, 7449, 6907, 6559, 5553, 5011,
                                    4470, 3996, 3014, 2506, 1998, 1458, 494};
        for (int edge : {866, 1792})
            if (overflow(edge))
                p[edge] = p[26] - headroom[code - 518];
    }
}
} // namespace rg::duration70
