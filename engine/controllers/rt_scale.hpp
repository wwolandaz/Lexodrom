#pragma once
namespace rg {
// Shared panel times, before size scaling and integer truncation.
// Random Hall's extra position 64 is a separate mode in random_decay480.hpp.
inline int rtTime(int code) {
    static constexpr int duration[] = {
        242,  291,  329,  363,  395,  425,  454,   483,   512,   541,   570,   600,  629,
        660,  691,  723,  755,  789,  824,  860,   897,   935,   975,   1017,  1061, 1106,
        1154, 1203, 1256, 1311, 1369, 1430, 1495,  1564,  1637,  1715,  1799,  1888, 1984,
        2088, 2200, 2321, 2453, 2598, 2757, 2932,  3126,  3344,  3588,  3864,  4179, 4543,
        4967, 5468, 6069, 6802, 7719, 8897, 10468, 12666, 15963, 21456, 32441, 65393};
    return duration[code];
}
} // namespace rg
