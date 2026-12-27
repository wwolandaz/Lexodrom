#pragma once
#include <algorithm>
#include <cstdlib>
namespace rg {
// One visit of the 480L feedback smoother. The bus presents only the
// integer magnitude. A new request starts from that visible value.
struct Feedback480 {
    int magnitude = 0, goal = 0, increment = 0, polarity = 1;
    void start(int current, int targetQ8, int sign) {
        magnitude = std::abs(current) * 256;
        goal = targetQ8 & ~1;
        polarity = sign;
        int distance = std::abs(goal - magnitude);
        increment = 2 * ((distance / 128) | 1);
    }
    bool advance(int &value) {
        magnitude += std::clamp(goal - magnitude, -increment, increment);
        value = polarity * (magnitude / 256);
        return magnitude == goal;
    }
};
} // namespace rg
