#pragma once
#include "panel.hpp"
#include <algorithm>
namespace rg::motion70 {
// Free-running service estimates. A Hall scan gets more expensive as
// the number of rail crossings grows. Durations are in 0.001 frames.
constexpr int directionTicks = 1; // units of 64 scans
// The factory calibration includes both active and skipped scans.
// For a new band, bill each skipped scan at the measured idle rate.
// Active work grows with stride as more address pairs cross a rail.
inline int hallPeriod(const Wave &w, const Profile &profile) {
    if (w.depth == profile.wave.depth && w.every == profile.wave.every)
        return profile.cycleLength + 330 * std::max(0, w.depth - 4);
    const bool update = w.firstHead >= 0 || w.remaining <= 1;
    return update ? 27000 + 355 * (w.depth - 1) : 19000;
}
// CHORUSING 0..99. Both families change bands at 25, 50 and 78.
// Code zero holds the readers. The next 15 codes shorten the interval,
// then each scan advances by a progressively larger nominal stride.
struct Band {
    int code;
    constexpr explicit Band(int position) : code(std::clamp(position - 462, 0, 99) * 25 / 78) {}
    constexpr int step() const { return std::max(1, code - 15); }
    constexpr int interval() const { return std::max(1, 17 - code); }
    constexpr int every() const { return code ? interval() : 0; }
};
// A zero override preserves the calibrated launch when the edit stays
// in the factory band. The live weights belong to the moving readers.
inline int delayOverride(int position, int initial) {
    return Band(position).code == Band(initial).code ? 0 : position;
}
inline int hallSpeed(int depth, int base) {
    return 1 + depth * (64 + std::min(base, 255 - base) / 2) / 128;
}
inline void hall(Wave &w, const Wave &initial, int position, bool reset) {
    Band b(position);
    w.depth = reset ? initial.depth : b.step();
    w.every = reset ? initial.every : b.every();
    w.remaining = std::clamp(w.remaining, 1, std::max(1, w.every));
    for (auto &h : w.heads)
        h.speed = hallSpeed(w.depth, h.base);
}
struct DelayBand : Band {
    using Band::Band;
    // Average duration of one active update in thousandths of a sample.
    // Direction ticks continue during the intervening idle scans.
    int period(int voices, bool triangle) const {
        // Fit elapsed time between equal positions, including turns.
        // For stride two the third reader incurs an extra fixed cost
        // shared by the remaining readers. All times are in 1/1000 frame.
        if (voices > 0 && step() == 2 && interval() == 1) {
            const int first = triangle ? 18670 : 18770;
            const int each = triangle ? 7510 : 7605;
            const int extra = voices >= 3 ? (triangle ? 90 : 120) : 0;
            return first + (voices - 1) * each + extra - (triangle && voices == 2 ? 40 : 0);
        }
        const int idle = triangle ? 18190 : 18210 + 100 * voices;
        const int n = step() - 1;
        int active;
        if (triangle) {
            // Constant strides cross a tap after floor(32/stride)
            // updates. At an exact half-tap the phase lands on the rail.
            const int span = 32 / step();
            const int crossing = 6250 / span - 6250 / 32 - (step() == 16 ? 210 : 0);
            active = 11000 + voices * (7380 + crossing);
        } else {
            // S slows down at the edges. Estimate the mean extra work
            // from the stride and number of simultaneously moving heads.
            const int extra = n * (80 + 10 * voices) + n * n * (12 - voices) / 2;
            active = 11060 + voices * (7470 + extra);
        }
        return active + (interval() - 1) * idle;
    }
};
// Idle scan overhead in thousandths of a frame, measured from the
// spacing of weight changes after a factory depth command.
inline int scanOverhead(int voices, int divider, int stride, bool triangle) {
    const int idle = 9 * (voices - 2) * (divider - 1);
    const int fractional = triangle && stride > 0 && 32 % stride ? 180 : 0;
    return idle + fractional;
}
inline double delay(ChorusHead &h, int &period, int &divider, int voices, int position, double original,
                    int initialVoices, bool triangle, bool editedBank = false) {
    if (position == 0 && editedBank) {
        DelayBand band(462);
        band.code = divider > 1 ? 17 - divider : 15 + std::abs(h.step);
        period = band.period(voices, triangle);
        return original;
    }
    if (position == 0) {
        period = period * (voices + 2) / (initialVoices + 2);
        return original;
    }
    DelayBand b(position);
    if (!b.code)
        return 0;
    divider = b.interval();
    period = b.period(voices, triangle);
    h.step = h.step < 0 ? -b.step() : b.step();
    return 1;
}
} // namespace rg::motion70
