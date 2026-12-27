#pragma once
#include <algorithm>
#include <cstdint>
namespace rg {
struct EchoSpec {
    int code, leadA, leadBSlow, leadBFast;
};
struct EchoRate {
    int passes, step;
};
constexpr EchoRate echoRate(int code) {
    constexpr int passes[] = {0, 71, 41, 26, 16, 10, 6, 4, 3, 2, 1, 1, 1, 1};
    constexpr int step[] = {8, 16, 24, 40};
    return {passes[code], code ? step[std::max(0, code - 10)] : 0};
}
struct EchoLane {
    struct Voice {
        int delay[2] = {219, 220};
        int weight = 4, slope = -1, direction = -1;
    } voices[3];
    int poll = 0, turn = 248, decisions = 0;
    int64_t time = 0;
    struct Event {
        int64_t at;
        int voice, field, value;
    };
    Event queue[6]{};
    int count = 0, head = 0;
    void reset(int lead, int code);
    void cycle(int code, int proposal = -1);
    void publish(int lane, int code, int64_t end, int *p);
    static int heading(unsigned decision);
};
struct EchoChorus {
    EchoLane lanes[2];
    int code = 0;
    void start(const EchoSpec &s, int x, int64_t frame, int *p);
    void sample(int64_t frame, int *p);
};
} // namespace rg
