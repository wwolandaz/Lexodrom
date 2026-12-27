#pragma once
#include <cstdint>

namespace rg::mix480 {
struct Gains {
    int dry, wet;
};

// The eight chords approximate a quarter sine. Their nine Q16
// endpoints are round(65536*sin(k*pi/16)), with unity capped at 65535.
// Interpolate each direction from its own starting point. A descending
// slope must truncate towards zero BEFORE taking the high byte.
constexpr Gains crossfade(int code, int width, int last) {
    if (code == last)
        return {0, 255};
    constexpr uint16_t level[] = {0, 12785, 25080, 36410, 46341, 54491, 60547, 64277, 65535};
    const int segment = code / width, offset = code % width;
    auto interp = [&](int i, int step) {
        const int a = level[i], b = level[i + step];
        return (a + (b - a) * offset / width) / 256;
    };
    return {interp(8 - segment, -1), interp(segment, 1)};
}

constexpr Gains gains(int code) {
    return crossfade(code, 32, 255);
}
constexpr Gains pan(int code) {
    return crossfade(code, 14, 112);
}

// At a chord boundary the controller skips interpolation. Chords 5
// and 7 share the service times of 4 and 1 respectively. Full wet
// uses the factory clock, so only the other twelve need offsets.
constexpr int clockBand(int code) {
    if (code == 255)
        return 12;
    const int chord = code / 32;
    const int group = chord == 7 ? 1 : chord - (chord >= 5);
    return 2 * group + (code % 32 != 0);
}

inline void ambience(int *p, int code) {
    const auto g = gains(code);
    p[127] = p[135] = g.dry;
    p[133] = p[140] = g.wet;
}

// Random Hall. The shelf adds a direct term to the filtered return.
// The input gain feeding the reverb has full resolution. The moving
// delay addresses belong to SPIN/WANDER even when the input is muted.
inline void randomShelf(int *p, int code) {
    p[108] = p[112] = code / 16;
}
inline void randomLevel(int *p, int code) {
    p[129] = p[138] = code;
}

// Only the last two multiply-add pairs change. Both input paths and
// the entire feedback network keep running even at the dry endpoint.
inline void randomHall(int *p, int code) {
    const auto g = gains(code);
    p[115] = p[117] = g.dry;
    p[118] = p[121] = g.wet;
}

// Hall and Room/Plate share the output stage, six edges apart.
inline void reverb(int *p, bool room, int code) {
    const auto g = gains(code);
    const int base = room ? 109 : 115;
    p[base] = p[base + 4] = g.dry;
    p[base + 5] = p[base + 8] = g.wet;
}

inline void concert(int *p, int code) {
    const auto g = gains(code);
    p[86] = p[92] = g.dry;
    p[91] = p[93] = g.wet;
}
} // namespace rg::mix480
