#pragma once

namespace rg {
// Delay coordinates for the two single-machine rotating reverbs.
struct Room300 {
    static constexpr int scale(int size) { return 16 + 2 * size + size / 4; }
    static void decay(int *p, int size, int rt, int bass, bool linked);
    static void plateDecay(int *p, int size, int rt, int bass, bool linked);
    static void hall(int *p, int size, int spread, int predelay, bool linked);
    static void plate(int *p, int size, int spread, int predelay, bool linked);
    static void ambience(int *p, int size, int predelay, bool resized);
};
} // namespace rg
