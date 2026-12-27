#include "laws.hpp"
#include <algorithm>
namespace rg {
void Decay::startSecond(const ClockPhase &c) {
    secondary = true;
    skew = c.skew;
    t = c.secondPoll;
    idle = c.secondIdle;
    remaining = c.secondRemaining - (idle == 0);
    divider = c.secondDivider;
}
// A nonempty stereo report can cross the end of a host service quantum.
// Costs are in 8 MHz clocks. Convert the absolute time only once.
int64_t Decay::publishSecond(int transfer) const {
    const bool edge = phase == 0 || phase == 4;
    int extra = 0;
    if (!group) {
        if (load == 1)
            extra = edge ? 0 : phase == 1 ? 522 : 512;
        else if (load == 4)
            extra = edge ? 520 : phase == 3 ? 514 : 0;
        else
            extra = edge ? 514 : 518;
    } else if (group == 6 && edge && load < 4) {
        extra = 522;
    } else if ((group == 7 || group == 8) && phase == 1 && maintenance == 14 && !refresh) {
        extra = 512;
    } else if (group == 11 || group == 12) {
        if (phase == 1 && load < 4)
            extra = load == 1 ? 522 : 518;
        if (edge && load == 4)
            extra = 516;
    }
    return slaveTime(timer + transfer + extra);
}
void Decay::follow(const Decay &master, int *p, bool delivered) {
    static constexpr int hall[] = {199, 205, 231, 235, 12, 16};
    static constexpr int room[] = {199, 205, 44, 48, 219, 223};
    const int *edges = skew ? hall : room;
    for (int i = 0; i < 6; ++i)
        if (due[i] == frame)
            p[edges[i]] = pending[i];
    // Silence leaves both ports unchanged. A zero on only one side
    // is part of a valid pair, so both ports must be replaced together.
    if (edit.running)
        edit.publish(frame, p);
    if (dif.running)
        dif.publish(frame, p);
    if (delivered && master.secondDelivery >= 0) {
        secondDelivery = master.secondDelivery + (skew ? 1 : 5);
        std::copy_n(master.ports, 2, block);
    }
    // Publish only up to this audio boundary. Running a future transfer
    // immediately can overwrite a gain still waiting for its latch.
    const auto boundary = frame * 80;
    if (secondDelivery >= 0 && secondDelivery <= boundary) {
        advance(secondDelivery);
        std::copy_n(block, 2, ports);
        secondDelivery = -1;
    }
    advance(boundary);
    ++frame;
}
} // namespace rg
