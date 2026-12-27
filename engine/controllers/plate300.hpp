#pragma once
#include <cstdint>

namespace rg::plate300 {
// Single Plate RANDOMNESS. A parked lane retains its five-pair network
// state. At recall all second gains start at -128, all first gains at 64.
constexpr int period(int code) {
    if (!code)
        return 0;
    const int divider = 255 * (100 - code) / 100;
    return 3 * divider + 2;
}
// A command to a parked Plate is serviced on a 500 Hz clock. The
// request needs 25 frames before the tick, then one further tick and
// 23 frames until lane 0 starts counting. Lane 1 follows 38 frames later.
// Frame zero selects the recall path with no queue latency.
constexpr int launchDelay(int64_t frame, int lane) {
    if (!frame)
        return 0;
    const int phase = int(frame % 96);
    return (phase + 25) / 96 * 96 + 2 * 96 + 23 - phase + 38 * lane;
}
} // namespace rg::plate300
