#pragma once
namespace rg::lock70 {
// Empirical two-clock oscillation shared by the Six Voice readers.
// The normal cycle alternates a positive and a negative command.
// Each leg can hold either polarity for a whole number of cycles.
// No dependence on head speed, program, feedback or the audio clock.
constexpr int begin = 1119, leg = 12, end = begin + 8 * leg + 8;
constexpr int direction(int lane, int epoch) {
    const int age = epoch - begin;
    const int phase = age / leg;
    const bool up = (age % 2) != 0;
    const bool launch = phase < 2, cross = phase == 2, rebound = phase == 3;
    const bool settle = phase == 4 || phase == 5;
    const bool release = phase == 6, finish = phase >= 7;
    switch (lane) {
    case 0:
        return up || launch || rebound || release ? 1 : -1;
    case 1: // The second head falls during the crossing and release.
        if (cross || release)
            return -1;
        return (settle || finish) == up ? 1 : -1;
    case 2:
        return up || launch || settle || age >= 8 * leg + 4 ? 1 : -1;
    case 3:
        return cross || (release && !up) ? 1 : -1;
    default: // The back pair separates only on the rebound.
        return up || phase == 1 || (lane == 5 && rebound) || ((release || finish) && age < 8 * leg + 4)
                   ? 1
                   : -1;
    }
}
} // namespace rg::lock70
