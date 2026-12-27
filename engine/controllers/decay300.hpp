#pragma once
#include <cstdint>
namespace rg {
struct Decay300 {
    bool plate, linked;
    int bass;
    struct Gains {
        int mid, low;
    }; // unsigned Q15 magnitudes
    static int duration(int detent);
    // Settled graph weights for one reverb loop. Band correction is
    // signed Q4. A single Hall or Plate has a Q8 mid, a paired room Q4.
    struct Loop {
        int mid, low;
    };
    enum class Network { Hall, Plate, Pair };
    static Loop loop(Network type, int scale, int rt, int bass, bool linked);
    Gains gains(int detent) const;
    int displacement(int64_t elapsed, int limit, int period, int stages, int lane, int from, int to,
                     int pan = -1, int *release = nullptr) const;
};
} // namespace rg
