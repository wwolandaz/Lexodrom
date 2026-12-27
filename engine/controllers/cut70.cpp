#include "filter70.hpp"

namespace rg {
// The audio coefficients are set by Filter70. Only the cost of moving the
// encoder and the resulting attenuation recovery belong to the clock here.
// Coalesce a second request into the remaining travel of the encoder.
void RoomClock::rotate(int key, int from, int to) {
    if (key != filter || detent == destination) {
        filter = key;
        lanes = 0;
        detent = from;
        nextStep = 96 * (now + 448);
    }
    destination = to;
}

void RoomClock::step(Motion &m, int sample) {
    if (detent != destination && nextStep < poll + 36 && (nextStep < poll || publication < poll)) {
        // Approximate panel cadence. The actual master can skip a regular
        // conversion or send a longer packet across a scan boundary.
        filterStep(m, nextStep + 1500, nextStep + 2950);
        nextStep += 1600 * 96;
        return;
    }
    run(m, message(), sample);
}

void RoomClock::filterStep(Motion &m, int64_t keyTime, int64_t valueTime) {
    // A three-byte command occupies the same latch as the peak detector.
    // Short polls continue to accept timer events until the packet is ready.
    auto waitFor = [&](int delay, int64_t time) {
        poll += delay;
        advance(-10);
        while (poll <= time) {
            poll += 29;
            advance(-10);
        }
    };
    waitFor(81, keyTime);
    waitFor(116, valueTime);
    before = detent;
    detent += destination > detent ? 1 : -1;
    const bool plate = m.spec->gainCount == 10;
    const bool v3 = m.spec->id[3] == '3';
    poll += 92 + 5 * v3;
    advance(108);
    const bool both = job == 3;
    if (both)
        job = 1;
    if (job)
        poll += service(m);
    job = both ? 2 : 0;
    while (interrupt <= poll + 143)
        interrupt += 768;

    // A new setting is committed lane by lane. Interrupts can occur
    // between any two grants. The factory calculation time is calibrated
    // with the original size and decay, also used after other edits.
    poll += 3088 - 92 + m.spec->durationCost + (plate ? 601 : 623);
    lanes = filter == 6 ? 4 : plate ? 12 : 8;
    for (int i = 0; i < lanes; ++i) {
        int cost;
        if (filter == 6) {
            // The first pair uses the complement of the second pair.
            const int value = i < 2 ? 31 - detent : 1 + detent;
            constexpr int base[] = {2706, 685, 902, 685};
            cost = base[i] + 8 * (value > 16) - 8 * (value == 16);
        } else {
            const int ratio = Filter70::diffusionRatio(plate, i);
            const int raw = Filter70::diffusionRaw(plate, detent, i);
            cost = i == 0 ? 3697 : i % 2 ? 644 : 1381 - 11 * (ratio == 4);
            cost += 8 * (raw < 16) - 8 * (raw == 16) - 4 * (raw > 26 && i % 2 == 0);
        }
        poll += cost + 58 * v3;
        advance(-10);
        grant[i] = poll;
    }
    poll += 270 + (filter == 6 ? 10864 : 10624);
    if (m.optimize)
        m.envelope.level = std::max(1, m.envelope.level);
    advance(-10);
}

void RoomClock::applyFilter(int *p, bool plate) {
    if (lanes) {
        for (int i = 0; i < lanes; ++i) {
            constexpr int order[] = {1, 3, 0, 2};
            const int lane = filter == 6 ? order[i] : i;
            const bool second = lane >= lanes / 2;
            const int64_t frame = grant[i] / 96 + (!second || grant[i] % 96 > (plate ? 47 : 48));
            Filter70::lane(p, plate, filter, now < frame ? before : detent, lane);
        }
        if (now > grant[lanes - 1] / 96)
            lanes = 0;
    } else if (detent != destination) {
        Filter70::set(p, plate, filter, detent);
    }
}
} // namespace rg
