#pragma once
#include "feedback480.hpp"
#include <array>
#include <cstdint>
namespace rg {
// RT MID on one of the two independent controllers. Times are in ticks
// of the 3.84 MHz clock, relative to the command. The host sends three
// mid requests, then low feedback and the detector configuration.
struct RtRequests480 {
    int posted[5]{}, accepted[5]{};
};
struct RtSlot480 {
    Feedback480 ramp;
    int passes = 0, cost = 0, finish = 0, setup = 0;
    void set(int from, int q, int sign, bool low);
};
struct RtService480 {
    RtSlot480 mid, bass;
    int work[5]{}, entry[4]{}, passes = 0, wait = 0;
    int first = 0, release = 0;
    bool room = false, second = false;

    void configure(bool isRoom, bool other, int position, int midStart, int midQ, int bassStart,
                   int bassQ, int bassSign);
    // The specified poll is the poll without interruptions. Its duration
    // includes the level calculation. A request may miss this poll.
    bool schedule(int poll, int duration, const RtRequests480 &requests);
    int latch(int slot) const;
    int edge(int slot) const;
};
// Incremental publication. No list of writes is materialized.
struct RtCursor480 {
    int pass = 0, slot = 0, request = 0, clock = 0, next = 0, value = 0, index = 0;
    bool advance(const RtService480 &plan, const RtRequests480 &requests);
};
struct RtRecovery480 {
    int half = 0, full = 0, limit = 0;
    bool done = false;
    void start(int previous, int ceiling) {
        half = previous / 4;
        full = 0;
        limit = ceiling;
        done = false;
    }
    // Up to eight updates of three pairs, each with separate saturation.
    int step(int (&offset)[6]);
};
} // namespace rg
namespace rg {
// One incoming edit. The host and detector clocks are independent.
struct RtEdit480 {
    RtService480 plan;
    RtRequests480 messages;
    RtCursor480 cursor;
    RtRecovery480 recovery;
    int64_t origin = 0;
    int paid = 0, interrupt = 0;
    bool superseded = false;
    bool queued = false, running = false, restarting = false;
    void start(int64_t frame, bool room, bool second, int position, int depth, int oldGain, int mid,
               int midQ, int bass, int bassQ, int sign);
    void publish(int64_t frame, int *params);
};
} // namespace rg
