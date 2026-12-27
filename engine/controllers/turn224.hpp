#pragma once
#include <cstdint>
namespace rg {
// All modulation heads take the selected lane of one common choice.
// The first hold has fixed polarities, independent of the random seed.
struct Turn224 {
    static constexpr uint32_t initial = 0x19234ea5u;
    static int signBit(uint32_t state, int lane, bool startup) {
        if (startup)
            return lane == 3 || lane == 4 || lane == 7;
        return (state >> lane) & 1;
    }
    static void advance(uint32_t &state) {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
    }
};
} // namespace rg
