#include "rt480.hpp"
namespace rg {
void RtSlot480::set(int from, int q, int sign, bool low) {
    ramp.start(from, q, sign);
    int delta = std::abs(ramp.goal - ramp.magnitude);
    passes = (delta + ramp.increment - 1) / ramp.increment;
    // The sign latch needs one write even for equal magnitudes.
    if (low && !passes && from * sign < 0)
        passes = 1;
    bool upward = q > ramp.magnitude;
    cost = 808 - 100 * low + 18 * (q & 1) - 38 * upward;
    setup = 8 * (q & 1) - 30 * (upward || !q);
    finish = -2;
    if (q < ramp.magnitude) {
        finish -= 10 + 10 * (delta % ramp.increment == 0);
        if (ramp.magnitude < passes * ramp.increment)
            finish += 18;
    }
}
void RtService480::configure(bool isRoom, bool other, int position, int midStart, int midQ,
                             int bassStart, int bassQ, int bassSign) {
    room = isRoom;
    second = other;
    mid.set(midStart, midQ, 1, false);
    bass.set(bassStart, bassQ, bassSign, true);
    work[0] = 1595 + 8 * second + mid.setup;
    work[1] = 1699 + mid.setup;
    work[2] = 1823 - 10 * (second && !room) + mid.setup;
    work[3] = 1839 + 10 * room + 8 * (bassSign < 0) + bass.setup;
    int ones = 0;
    for (int bits = position; bits > 0; bits >>= 1)
        ones += bits & 1;
    work[4] = 7613 + 24 * (position >= 16) + 42 * (position >= 32) + 66 * ones;
}
bool RtService480::schedule(int poll, int duration, const RtRequests480 &requests) {
    const int closing = poll + duration;
    if (requests.posted[0] > closing - 134)
        return false;
    // Remove time already spent on earlier requests. If the message is
    // posted while the scan closes, wait for its acceptance in 46-tick
    // quanta. Missing the first wakeup leaves a 512-quantum timeout.
    int spent = 0, ready[5];
    wait = 0;
    for (int j = 0; j < 5; ++j) {
        ready[j] = requests.accepted[j] - closing - spent;
        spent += work[j];
    }
    auto waiting = [](int arrival) { return 36 + 46 * ((arrival + 91 + 45) / 46); };
    int prior = 0;
    for (int j = 0; j < 3; ++j) {
        if (requests.posted[j] - prior <= closing - 134 && ready[j] > -127) {
            int delay = waiting(ready[j]);
            if (delay == 36)
                delay = std::min(82 + 512 * 46, waiting(ready[j + 1]));
            wait = std::max(0, delay);
        }
        prior += work[j];
    }
    int stagger = 0;
    entry[0] = 0;
    for (int j = 1; j < 4; ++j) {
        // Only registered slots contribute to a pass. A late request
        // joins on the next pass even when its own slot is still ahead.
        int stride = 185 + j * mid.cost;
        int elapsed = ready[j] - 14 - wait + mid.cost * stagger;
        entry[j] = std::max(0, (elapsed + stride - 1) / stride);
        stagger += entry[j];
    }
    passes = std::max(entry[2] + mid.passes, entry[3] + bass.passes);
    int idle = 4 * passes - 3 * mid.passes - bass.passes - stagger;
    int effort = 185 * passes + 280 * idle +
                 3 * (mid.cost * mid.passes + mid.finish * (mid.passes != 0)) +
                 bass.cost * bass.passes + bass.finish * (bass.passes != 0);
    first = closing - 41 + wait;
    release = closing - 21 + spent + wait + effort;
    return true;
}
int RtService480::edge(int j) const {
    constexpr int hall[2][4] = {{186, 224, 10, 229}, {185, 221, 6, 227}};
    constexpr int plate[2][4] = {{186, 217, 37, 42}, {185, 213, 34, 40}};
    return (room ? plate : hall)[second][j];
}
int RtService480::latch(int j) const {
    constexpr int hall[2][4] = {{58, 73, 1, 75}, {56, 71, 79, 73}};
    constexpr int plate[2][4] = {{62, 73, 11, 13}, {60, 71, 9, 11}};
    return (room ? plate : hall)[second][j];
}
bool RtCursor480::advance(const RtService480 &plan, const RtRequests480 &requests) {
    if (!pass && !slot)
        clock = plan.first;
    while (pass < plan.passes) {
        int j = slot;
        int task = pass - plan.entry[j];
        if (!slot && pass)
            clock += 185;
        if (++slot == 4) {
            slot = 0;
            ++pass;
        }
        if (task < 0)
            continue;
        const auto &branch = j == 3 ? plan.bass : plan.mid;
        if (task >= branch.passes) {
            clock += 280;
            continue;
        }
        clock += branch.cost + branch.finish * (task + 1 == branch.passes);
        // The low latch is ten ticks beyond the end of its service.
        int end = clock + 10 * (j == 3);
        while (request < 5 && requests.accepted[request] <= end - 4) {
            end += plan.work[request];
            clock += plan.work[request];
            ++request;
        }
        auto &r = branch.ramp;
        int d = (task + 1) * r.increment;
        int mag = r.magnitude + std::clamp(r.goal - r.magnitude, -d, d);
        int sign = j == 3 ? r.polarity : (plan.second && j == 0 ? -1 : 1);
        index = j;
        value = sign * (mag / 256);
        next = end;
        return true;
    }
    return false;
}
int RtRecovery480::step(int (&offset)[6]) {
    half = std::min(limit / 2, half + 8);
    full = std::min(limit, full + 16);
    done = full == limit;
    const bool split = half == limit / 2;
    int time = split ? 576 : 572;
    for (int i = 0; i < 6; ++i) {
        if (i)
            time += done ? 363 + 8 * !(i & 1) : split ? 359 + 32 * !(i & 1) : 379 + 8 * !(i & 1);
        offset[i] = time;
    }
    return done ? 2589 : split ? 2637 : 2685;
}
} // namespace rg
namespace rg {
void RtEdit480::start(int64_t frame, bool room, bool second, int position, int depth, int oldGain,
                      int mid, int midQ, int bassStart, int bassQ, int sign) {
    *this = {};
    origin = 80 * frame;
    queued = true;
    plan.configure(room, second, position, mid, midQ, bassStart, bassQ, sign);
    recovery.start(oldGain, 8 * std::min(position, 16));
    // Host service estimate, fitted on even detents. Normalization requires
    // more shifts at low magnitudes. Actual interrupt alignment is unresolved.
    int shifts = 0, ones = 0;
    for (int x = std::max(1, midQ); x < 32768; x *= 2)
        ++shifts;
    for (int x = position; x > 0; x >>= 1)
        ones += x & 1;
    int prepare = 108200 + 1000 * shifts - 140 * ones - 600 * (position >= 32) - 200 * (position >= 16);
    int submit = 7600 + 40 * shifts + 100 * (position >= 16);
    int low = 245400 + 1900 * shifts - 650 * ones - 2300 * (position >= 32) - 400 * (position >= 16) -
              1250 * (depth >= 10) + 2600 * (sign < 0) + 1450 * (!bassQ);
    for (int i = 0; i < 3; ++i)
        messages.posted[i] = prepare + (3 * second + i) * submit;
    messages.posted[3] = low + 7400 * second;
    messages.posted[4] = low + 20200 + 3800 * second - 350 * (depth >= 10);
    for (int i = 0; i < 5; ++i)
        messages.accepted[i] = messages.posted[i] + 520;
}
void RtEdit480::publish(int64_t frame, int *params) {
    while (running) {
        const int j = cursor.index;
        if ((origin + cursor.next + 161 - plan.latch(j)) / 80 > frame)
            break;
        if (!superseded)
            params[plan.edge(j)] = cursor.value;
        running = cursor.advance(plan, messages);
    }
}
} // namespace rg
