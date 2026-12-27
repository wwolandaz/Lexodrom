#pragma once
namespace rg::taps300 {
// Ambience stores the same dry tap address in both channels.
constexpr int dry(int code) {
    return 75001 + 4 * code;
}
// A single Hall or Plate has two address regions. The first stereo pair has
// a one-sample lane offset. Both long lines also have an adjacent read
// for feedback, hence two addresses per knob.
constexpr int shortTap(int code, int offset) {
    return 60000 + 96 * code + offset;
}
constexpr int longTap(int code, int offset) {
    return 125000 + 96 * code + offset;
}
// Dual Mono and Cascade share two banks. Delay and output taps
// advance four cells at a time. Flanger and all-pass taps advance one.
constexpr int pairDelay(int code, int left) {
    return (left ? 127001 : 6951) + 4 * code;
}
constexpr int pairShort(int code, int origin) {
    return origin + code;
}
constexpr int level(int code) {
    return code;
}
constexpr int feedback(int code) {
    return 17 * (code - 15);
}
} // namespace rg::taps300
