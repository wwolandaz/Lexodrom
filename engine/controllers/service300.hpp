#pragma once
#include <cstdint>
namespace rg {
// Residual service time in 1/192-frame units for the bass request during
// a group of six mid-gain ramps. These are response curves over the phase
// of ONE scan. There is no oscillator history or program-specific stream.
// Calibration and cross-check: tools/calibrate123.py, tools/latency123.py.
struct Service300 {
    static int pickup(int elapsed, int sweep, bool polling, bool midUp) {
        if (elapsed < 0)
            return 1 - 192 * elapsed;
        if (sweep > 500) {
            // Stage handoff. 255 marks bins without a measurement.
            // The first thirteen phases may be reached by polling.
            static constexpr uint8_t handoff[3][3][25] = {
                {
                    // 1557 clocks
                    {1, 3, 3, 8, 2, 9, 3, 8, 7, 5, 6, 6, 6},
                    {3, 3, 4, 5, 3, 11, 8, 4, 4, 6, 7, 1, 8, 4, 6, 7, 1, 2, 1, 0, 4, 6, 0, 8, 193},
                    {255, 2, 2, 0, 255, 2, 255, 1,   5,   255, 0,   5,  0,
                     0,   3, 4, 5, 9,   3, 255, 255, 255, 0,   255, 255},
                },
                {
                    // 1560 clocks
                    {1, 3, 5, 0, 5, 2, 6, 11, 10, 8, 9, 9, 9},
                    {6, 6, 0, 8, 2, 2, 11, 0, 7, 1, 10, 4, 11, 7, 1, 10, 4, 5, 0, 3, 7, 2, 3, 1, 1},
                    {255, 1, 255, 3, 255, 1, 255, 0,   2,   7, 3,   8,  3,
                     3,   6, 0,   1, 2,   6, 255, 255, 255, 3, 255, 255},
                },
                {
                    // 1605 clocks
                    {1, 3, 5, 0, 5, 2, 3, 14, 255, 9, 6, 6, 255},
                    {3, 5, 6, 3, 10, 6,  0, 6,  255, 255, 255, 5, 3,
                     5, 9, 6, 8, 6,  11, 7, 12, 6,   1,   0,   7},
                    {255, 255, 255, 1, 255, 9, 255, 8,   5,   255, 4,  3,  6,
                     255, 3,   7,   5, 0,   9, 255, 255, 255, 255, 12, 255},
                },
            };
            const int index = elapsed - (polling ? 0 : 12);
            if (index < 0 || index >= (polling ? 13 : 25))
                return 0;
            const int row = sweep == 1557 ? 0 : sweep == 1560 ? 1 : 2;
            const int residual = handoff[row][polling ? 0 : 1 + midUp][index];
            return residual == 255 ? 0 : residual;
        }
        if (polling) {
            if (!elapsed)
                return 1;
            if (!sweep)
                return elapsed == 1;
            if (elapsed == 1)
                return 3;
            if (elapsed == 2)
                return sweep == 460;
            return (elapsed == 3 ? 6 : 0) + (sweep == 463 ? 3 : 0);
        }
        // Time from the scan start to notification, in whole frames.
        // A simultaneous sweep adds either 460 or 463 clocks of work
        // before the ramps. Each row starts at the first busy frame.
        static constexpr uint8_t plain[2][25] = {
            {14, 1, 3, 5, 2, 1, 8, 6, 7, 1, 1, 10, 6, 6, 0, 9, 6, 13, 9, 3, 9, 3, 4, 3, 1},
            {14, 3, 2, 1, 6, 1, 1, 1, 2, 3, 7, 1, 8, 5, 6, 5, 0, 3, 2, 1, 0, 4, 2, 31}};
        static constexpr uint8_t forward[2][25] = {
            {10, 4, 1, 3, 17, 3, 3, 2, 0, 2, 3, 6, 10, 5, 6, 2, 3, 3, 1, 4, 0, 6, 8, 0, 14},
            {4, 6, 6, 2, 0, 6, 7, 3, 12, 5, 3, 4, 1, 5, 3, 2, 5, 7, 6, 3, 1, 0, 5, 2}};
        static constexpr uint8_t reverse[2][25] = {
            {13, 7, 4, 0, 1, 0, 2, 5, 3, 5, 6, 2, 2, 2, 2, 5, 6, 6, 0, 7, 3, 9, 1, 3, 0},
            {0, 9, 1, 5, 3, 1, 2, 0, 0, 8, 6, 7, 4, 8, 6, 5, 8, 0, 2, 6, 4, 3, 8, 5}};
        const int index = elapsed - (sweep ? 6 : 3);
        if (index < 0 || index >= 25 - int(midUp))
            return 0;
        if (!sweep)
            return plain[midUp][index];
        return (sweep == 463 ? reverse : forward)[midUp][index];
    }
    static int release(int elapsed, int sweep, bool polling, bool midUp, bool bassUp) {
        const int residual = pickup(elapsed, sweep, polling, midUp);
        const int ticks = 2145 - 25 * bassUp + residual;
        // The mailbox becomes available in advance of the end of the
        // write. Dispatch at the next frame boundary.
        return 1 + (ticks - 12) / 192;
    }
};
} // namespace rg
