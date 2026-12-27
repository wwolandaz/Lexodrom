#include "echo_chorus.hpp"
namespace rg {
// Three launch seeds inferred from independent direction tests. Voice 1
// shares its seed with Concert. Later turns use a procedural generator.
int EchoLane::heading(unsigned n) {
    constexpr uint32_t seed[] = {0xaf37e86du, 0x00374020u, 0xa125a904u};
    // Marginal upward counts over successive 16-turn intervals. Only
    // occupancy is calibrated. The permutation is generated independently.
    constexpr int up[][3] = {{8, 8, 6}, {9, 8, 7}, {5, 6, 6}, {7, 2, 5},  {5, 3, 1},
                             {4, 3, 1}, {2, 3, 2}, {0, 3, 1}, {5, 6, 7},  {9, 8, 9},
                             {4, 3, 7}, {6, 3, 5}, {9, 9, 8}, {11, 9, 10}};
    unsigned mask = 0;
    for (int i = 0; i < 3; i++) {
        if (n < 32) {
            mask |= ((seed[i] >> (31 - n)) & 1u) << i;
            continue;
        }
        // One stream for all programs and speeds. Chosen on silent
        // motion using displacement, reversals and pair occupancy.
        constexpr unsigned stream = 375;
        uint32_t w = seed[i] + 0x9e3779b9u * (n / 16 + 16 * stream);
        auto draw = [&]() {
            w ^= w << 13;
            w ^= w >> 17;
            w ^= w << 5;
            return w;
        };
        if (n >= 256) {
            constexpr unsigned probability[] = {128, 92, 113};
            if ((draw() >> 24) < probability[i])
                mask |= 1u << i;
            continue;
        }
        int left = up[n / 16 - 2][i];
        for (unsigned j = 0; j <= (n & 15); j++) {
            const bool positive = (uint64_t(draw()) * (16 - j) >> 32) < unsigned(left);
            if (j == (n & 15) && positive)
                mask |= 1u << i;
            left -= positive;
        }
    }
    return mask;
}

// Skip the first monotone descent during setup. Each pass has a shared
// service cost and three separately timed writes, in voice order.
void EchoLane::reset(int lead, int code) {
    *this = EchoLane{};
    const auto rate = echoRate(code);
    const int changes = 904 / rate.step;
    const int passes = 24 + (changes - 1) * rate.passes;
    poll = passes % 33;
    turn = 248 - passes / 33;
    time = -lead + (changes - 1) * (1453 + 331 * (rate.passes - 1)) + 262 * (passes / 33);
    for (auto &v : voices)
        v.weight = 908 - changes * rate.step;
    time += 2 * 351; // finish the two remaining writes of this cycle
}
void EchoLane::cycle(int code, int proposal) {
    const auto rate = echoRate(code);
    head = count = 0;
    // Durations are in controller clocks (80 per audio frame).
    time += 400 + 331 * (rate.passes - 1);
    poll += rate.passes;
    while (poll >= 33) {
        poll -= 33;
        time += 262;
        if (!--turn) {
            turn = 32;
            time += 97;
            unsigned mask = proposal < 0 ? heading(decisions) : proposal;
            ++decisions;
            for (int i = 0; i < 3; i++) {
                int direction = mask & (1u << i) ? 1 : -1;
                voices[i].slope *= direction * voices[i].direction;
                voices[i].direction = direction;
            }
        }
    }
    // A tap moves only when its weight has faded. At the page
    // boundary a reversal consumes time but makes no write.
    for (int i = 0; i < 3; i++) {
        auto &v = voices[i];
        int next = v.weight + v.slope * rate.step;
        if (next < 4 && v.weight > 4 && v.direction > 0) {
            next = 4;
            time += 382;
        } else if (next > 260 || next < 4) {
            const int side = next < 4;
            const int tap = v.delay[side] + v.direction * 2;
            v.slope = -v.slope;
            if (tap < 0 || tap > 255) {
                time += (side ? 511 : 521) + 18 * (i - 1);
                v.direction = -v.direction;
                continue;
            }
            const bool rising = v.direction > 0;
            time += side ? (rising ? 694 : 697) : (rising ? 698 : 684);
            v.delay[side] = tap;
            queue[count++] = {time - (side ? 221 : rising ? 228 : 214), i, side, tap};
            next = v.weight + v.slope * rate.step;
        } else
            time += 358 + (v.slope < 0 ? 7 * v.direction : 0);
        v.weight = next;
        queue[count++] = {time, i, 2, std::min(255, next)};
    }
}
namespace {
constexpr int pairs[6][2] = {{148, 151}, {159, 160}, {166, 168}, {173, 174}, {180, 182}, {187, 188}};
constexpr int gains[6] = {165, 172, 179, 186, 193, 199};
} // namespace
void EchoLane::publish(int lane, int code, int64_t end, int *p) {
    for (;;) {
        if (head == count) {
            if (time >= end)
                return;
            cycle(code);
            continue;
        }
        const auto &e = queue[head];
        const int voice = 2 * e.voice + lane;
        // An address and its following weight can land in different frames.
        const int phase = 100 - 6 * e.voice - 2 * lane;
        if (e.at + phase + (e.field == 2 ? 0 : 4 - e.field) >= end)
            return;
        if (e.field == 2)
            p[gains[voice]] = e.value;
        else
            p[pairs[voice][e.field]] = 256 * (e.voice + 1) + e.value;
        ++head;
    }
}
void EchoChorus::start(const EchoSpec &s, int x, int64_t frame, int *p) {
    code = x;
    // Until its first move a tap reads the start of its own page.
    for (int i = 0; i < 6; i++) {
        p[pairs[i][0]] = p[pairs[i][1]] = 256 * (i / 2 + 1);
        p[gains[i]] = 0;
    }
    if (!x)
        return;
    for (int l = 0; l < 2; l++) {
        auto &lane = lanes[l];
        const int lead = l ? (x < 10 ? s.leadBSlow : s.leadBFast) : s.leadA;
        lane.reset(lead, x);
        lane.publish(l, x, 0, p);
        lane.time += 80 * frame;
        for (int j = lane.head; j < lane.count; j++)
            lane.queue[j].at += 80 * frame;
    }
}
void EchoChorus::sample(int64_t frame, int *p) {
    if (code)
        for (int l = 0; l < 2; l++)
            lanes[l].publish(l, code, 80 * (frame + 1), p);
}
} // namespace rg
