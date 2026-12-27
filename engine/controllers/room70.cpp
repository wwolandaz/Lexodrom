#include "motion.hpp"
#include "bindings.hpp"

namespace rg {
// Chamber and Plate use the same five-bit RT MID gain at each diffusion
// stage. Binding rows live in bindings.hpp.

int RoomDecay::difference(bool plate, int low, int mid) {
    // Q8 slopes fitted across all 32 LOW positions at each MID.
    static constexpr int chamberSlope[] = {239, 181, 151, 123, 106, 87, 76};
    static constexpr int plateSlope[] = {239, 202, 175, 148, 123, 110, 95, 83, 74};
    const int scale =
        plate ? (mid < 23 ? 256 : plateSlope[mid - 23]) : (mid < 25 ? 256 : chamberSlope[mid - 25]);
    return std::clamp((low - mid) * scale / 256, -7, 7);
}

int RoomDecay::duration(int mid) const {
    // One normalized curve, with a separate Q8 time scale at each
    // measured factory size. Round the product once before reciprocation.
    static constexpr int q16[] = {540,  540,  752,  842,  1019, 1082,  1203,  1308,  1397,  1576, 1668,
                                  1864, 2053, 2247, 2421, 2598, 2759,  3162,  3530,  3919,  4283, 4854,
                                  5334, 6069, 7021, 7938, 9336, 11216, 14981, 20507, 32731, 65536};
    return int((int64_t(scale) * q16[mid] + (1 << 23)) >> 24);
}

void Motion::roomRT(int *p, int low, int mid, int previous, int definition) {
    const auto &law = spec->room;
    const bool plate = spec->gainCount == 10;
    if (plate)
        for (auto &b : plateMid)
            b.write(p, mid, 1);
    else
        for (auto &b : chamberMid)
            b.write(p, mid, 1);

    const int diff = law.difference(plate, low, mid);
    int *cross = p + (plate ? 558 : 484);
    const int mag = std::abs(diff);
    cross[0] = (mag >> 1) & 1;
    cross[1] = mag & 1;
    cross[4] = mag >> 2;
    cross[5] = (mag & 3) != 0;
    cross[13] = (diff > 0) - (diff < 0);

    if (previous < 0) {
        // Preserve the current base gains across unrelated edits.
        for (int i = 0; i < spec->gainCount; ++i)
            spec->bindings[i].write(p, gains[i], i % 2 ? -1 : 1);
        return;
    }
    if (spec->gate) {
        if (gate.open)
            gate.current = mid;
    }
    const int duration = law.duration(mid);
    envelope.decay = 65536 / duration;
    // Longest observed short interval was 119, shortest long one 125.
    envelope.rate = duration >= 120 ? 20 : law.shortPeriod;
    // A long-to-short transition takes effect on the first detent
    // crossing the threshold. The slow counter runs through the edit.
    pendingRate = 0;
    if (envelope.period != envelope.rate && !envelope.falling) {
        const int step = mid > previous ? 1 : -1;
        int at = previous;
        while (at != mid && (law.duration(at) >= 120) != (duration >= 120))
            at += step;
        pendingRate = 840 + 1536 * std::max(0, std::abs(at - previous) - 1);
    }
    int outerLimit = law.outer, innerLimit = law.inner;
    if (definition >= 0) {
        const int level = (63 - 59 * std::clamp(definition, 0, 99) / 92) / 2;
        outerLimit = std::min(16, level * 5 / 4);
        innerLimit = std::min(16, level * 3 / 4);
    }
    for (int i = 0; i < spec->gainCount; ++i) {
        const bool outer = plate || i % 6 < 2;
        gains[i] = outer ? std::min(outerLimit, 5 * mid / 4) : std::min(innerLimit, 3 * mid / 4);
        spec->bindings[i].write(p, gains[i], i % 2 ? -1 : 1);
    }
}
} // namespace rg
