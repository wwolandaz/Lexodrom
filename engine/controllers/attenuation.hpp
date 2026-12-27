#pragma once
#include <algorithm>
// One shared, symmetric crossfade. Extra loss in 0.4 dB steps.
// Integer slopes between measured knees. The half steps round in
// opposite directions on either side of the 4 percent knee.
constexpr int loss70(int x) {
    if (x <= 0)
        return 225; // Nominal 90 dB floor. The mixer mutes at zero.
    if (x <= 2)
        return 191 - 37 * x;
    if (x <= 4)
        return 148 - 31 * x / 2;
    if (x <= 8)
        return 115 - (15 * x + 1) / 2;
    if (x < 12)
        return 78 - 3 * x;
    if (x < 16)
        return 67 - 2 * x;
    if (x == 16)
        return 36;
    if (x < 29)
        return 51 - x;
    if (x < 35)
        return 52 - x;
    if (x < 40)
        return 53 - x;
    if (x < 43)
        return 54 - x;
    if (x < 46)
        return 55 - x;
    if (x < 56)
        return 33 - (x + 1) / 2;
    if (x < 58)
        return 5;
    if (x < 61)
        return 4;
    if (x < 66)
        return 3;
    if (x < 72)
        return 2;
    return x < 84;
}
constexpr int attenuation(int percent, int db) {
    if (!percent)
        return 255;
    return std::min(255, loss70(percent) + (12 - db) * 5 / 2);
}
