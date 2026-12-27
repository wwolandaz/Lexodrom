#pragma once
#include <algorithm>
#include <cstdlib>
#include <cstdint>

namespace rg {
// 300L dual delay, static flange mode. Both interpolators are driven by
// a single Q8 head, with a displacement of 965.5 samples. The factory
// start sweep ends at fraction 248 of cell zero.
struct Flange300 {
    int edges[6]{};
    int position = 248, target = 0, step = 0, remaining = 0;
    int64_t next = 269;
    void approach() {
        const int delta = target - position / 256;
        if (!delta) {
            remaining = 0;
            return;
        }
        const int sign = delta > 0 ? 1 : -1;
        const int distance = std::abs(delta);
        const int speed = std::min(13, 1 + (distance - 1) / 8);
        const int cells = distance - (speed - 1) * 8;
        const int phase = sign > 0 ? position % 256 : 255 - position % 256;
        // At each crossing of an eight-cell threshold the speed falls
        // one unit. The clock continues for 3..7 more frames before it
        // latches. Each half-cell crossing shifts the five-frame poll.
        const int cross = (256 * cells - phase + speed - 1) / speed;
        const int shift = 2 * cells - (phase >= 128);
        remaining = cross + 3 + (shift % 5 + 5 - (cross + 3) % 5) % 5;
        step = sign * speed;
    }
    void set(int value, int64_t tick) {
        target = std::min(value, 958);
        const auto start = std::max<int64_t>(269, tick + 10);
        next = start + ((next - start) % 5 + 5) % 5;
        approach();
        if (!remaining)
            next += 4;
    }
    void sample(int64_t tick, int *p) {
        if (!remaining || tick < next)
            return;
        position += step;
        auto head = [p](int a, int b, int gain, int base, int q) {
            p[a] = base + q / 256;
            p[b] = p[a] - 1;
            p[gain] = q % 256 - 255;
        };
        head(edges[0], edges[1], edges[2], 5002, position);
        head(edges[3], edges[4], edges[5], 5967, position + 128);
        if (!--remaining) {
            next = tick;
            approach();
        }
    }
};
} // namespace rg
