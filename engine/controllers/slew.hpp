#pragma once
namespace rg {
struct Timing {
    int delay, stride, bass, entry[6], exit[6];
};
struct SlewProfile {
    const char *id;
    int edge;
    Timing direction[2];
};
struct Slew {
    const Timing *clock = nullptr;
    int from = 0, to = 0, time = 0, step = 0;
    void start(const char *id, int edge, int a, int b, bool restore);
    bool advance(int &value);
};
} // namespace rg
