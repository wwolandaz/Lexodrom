#pragma once
#include "turns70.hpp"

namespace rg::dips70 {
// Empirical envelopes in nominal samples. Each turn is 256 service
// rounds. All three readers use a reflected guide, including when
// the running tap has a different stride. The only output is a sign.
using swing70::pulse;
using turns70::follow;

// Two upper reflections precede the first descent. During the second
// one, staying above the rail reverses the fractional phase of the dip.
inline int first(int t, int &x) {
    if (t < 215 || t >= 300)
        return 0;
    int target;
    if (t < 225)
        target = 202 + pulse(t, 216, 0, 2, 34) + pulse(t, 223, 1, 2, 54);
    else if (t < 246)
        target = 202 - 16 * std::max(0, (t - 225) / 7) - pulse(t, 244, 0, 2, 16);
    else if (t < 274) {
        const int shelf = t < 251 ? 186 : 154;
        target = shelf - pulse(t, 254, 0, 3, 46) - pulse(t, 261, 0, 2, 20) - pulse(t, 267, 0, 2, 20) +
                 pulse(t, 258, 0, 2, 18);
    } else if (t < 288)
        target = 170 + 8 * std::max(0, t - 277) + pulse(t, 280, 0, 2, 16);
    else
        target = 228 - pulse(t, 290, 0, 2, 18) + pulse(t, 299, 0, 2, 20);
    return follow(x, target);
}

// A lower shelf and two short rebounds before returning at full stride.
inline int second(int t, int &x) {
    if (t < 505 || t >= 562)
        return 0;
    int target;
    if (t < 531)
        target = 180 - pulse(t, 506, 0, 2, 32) - pulse(t, 516, 0, 3, 32) - pulse(t, 519, 0, 2, 16) -
                 pulse(t, 523, 0, 2, 16);
    else if (t < 545)
        target = t < 537 ? 148 : 100;
    else
        target = 116 + pulse(t, 548, 0, 2, 20) + pulse(t, 553, 0, 3, 36) + pulse(t, 556, 0, 2, 16) +
                 16 * std::max(0, t - 558);
    return follow(x, target);
}

// At the crest the guide crosses the upper rail once every four turns.
inline int crest(int t, int &x) {
    if (t < 562 || t >= 592)
        return 0;
    int target = 256;
    if (t >= 568 && t < 584)
        target = t < 570 || t >= 580 ? 244 : 256 - pulse((t - 570) % 4, 3, 0, 1, 20);
    if (t >= 588)
        target = 228 + 16 * std::max(0, t - 590);
    return follow(x, target);
}

// Return to the low shelf with a damped rebound.
inline int descent(int t, int &x) {
    if (t < 598 || t >= 620)
        return 0;
    return follow(x, 196 + pulse(t, 601, 0, 2, 18) - 10 * std::max(0, t - 607) -
                         pulse(t, 609, 0, 1, 16) + pulse(t, 619, 0, 1, 16));
}

// Move the leading guide into the low hold, then lower its target
// to the edge before the climb. Leaving on the reflected leg changes
// the fractional address of the next excursion. The nominal guide
// is independent of the actual stride and never writes to the audio tap.
inline int lead(int t, int &x) {
    if (t < 497)
        return follow(x, t < 494 ? 8 : 0);
    if (t < 506)
        return follow(x, t < 502 ? 54 : 38);
    if (t < 514)
        return follow(x, 150);
    if (t < 521)
        return follow(x, t < 518 ? 134 : 86);
    if (t < 530)
        return follow(x, 102);
    if (t < 541)
        return follow(x, 86 + pulse(t, 535, 0, 3, 36) + pulse(t, 538, 0, 2, 16));
    // Two shallow rebounds separate the short holds. The wider
    // triangle crosses the other voices on their ascent.
    if (t < 560)
        return follow(x, (t < 556 ? 102 : 86) + pulse(t, 544, 0, 3, 36) + pulse(t, 549, 0, 2, 18));
    return follow(x, 110 + pulse(t, 564, 0, 4, 64) + pulse(t, 567, 0, 2, 32) - pulse(t, 571, 0, 2, 16));
}

// The two readers separate as the third drops. The leader makes two
// smaller excursions while the high reader reflects twice and travels
// inward by four strides. Both use the same nominal page and stride.
inline int rebound(int lane, int t, int &x) {
    if (lane == 0) {
        if (t < 600)
            return follow(x, 70 + pulse(t, 578, 1, 2, 16) + pulse(t, 587, 0, 2, 16) -
                                 pulse(t, 590, 0, 2, 16) + pulse(t, 596, 1, 2, 16));
        return follow(x, 102 + pulse(t, 603, 0, 2, 18) + pulse(t, 606, 0, 3, 38) +
                             pulse(t, 611, 0, 2, 18) - pulse(t, 614, 0, 2, 16));
    }
    if (t < 597)
        return 0;
    if (t < 602)
        return follow(x, t < 599 ? 206 : 256);
    if (t < 606)
        return follow(x, t < 604 ? 244 : 256);
    const int distance = std::abs(t - 610);
    if (distance == 4)
        return follow(x, 256);
    if (distance < 4)
        return follow(x, 194 + turns70::stride * std::abs(t - 609));
    return follow(x, t < 616 ? 228 : 256);
}

// During each dip one other reader moves toward the third. The first
// reader leads the early descent. The second joins the later rise.
inline int steer(int lane, int t, int &x) {
    if (lane < 2 && t >= 575 && t < 620)
        return rebound(lane, t, x);
    if (lane == 0 && t >= 228 && t < 268) {
        const int bumps = pulse(t, 234, 0, 2, 18) + pulse(t, 240, 0, 2, 18);
        if (t < 245)
            return follow(x, (t < 232 ? 106 : 122) + bumps);
        if (t < 250)
            return follow(x, 90);
        return follow(x, t < 260 ? 154 : 170);
    }
    // The second reader steps down one stride per three turns and
    // rebounds before the other two reach their lower shelves.
    if (lane == 1 && t >= 512 && t < 530) {
        if (t < 520)
            return follow(x, 218 - 16 * ((t - 512) / 3) - pulse(t, 519, 0, 2, 16));
        return follow(x, 234 - pulse(t, 526, 0, 2, 18) + 16 * std::max(0, t - 527));
    }
    if (lane == 0 && t >= 480 && t < 575)
        return lead(t, x);
    if (lane == 1 && t >= 541 && t < 562) {
        if (t < 548)
            return follow(x, t < 544 ? 164 : 148);
        if (t < 557)
            return follow(x, 228);
        return follow(x, t < 559 ? 244 : 256);
    }
    if (lane != 2)
        return 0;
    // At the middle bend the third reader holds a lower shelf
    // through the crossing. Keep the nominal guide continuous so
    // the stochastic return starts on the correct leg.
    if (t >= 350 && t < 369) {
        int shelf = t < 354 ? 164 : t < 357 ? 148 : t < 359 ? 132 : t < 363 ? 148 : 132;
        return follow(x, shelf);
    }
    if (t >= 392 && t < 400)
        return follow(x, t < 396 ? 132 : t < 399 ? 116 : 100);
    if (t >= 412 && t < 418)
        return follow(x, t < 415 ? 180 : 132);
    // One more low reflection delays the rise. A shallow shelf
    // on the way up restores the normal stride before the crest.
    if (t >= 418 && t < 428) {
        const int target = t < 420 ? 132 : 196 + 16 * std::max(0, t - 426);
        return follow(x, target);
    }
    if (t < 300)
        return first(t, x);
    if (t < 562)
        return second(t, x);
    if (t < 592)
        return crest(t, x);
    return descent(t, x);
}
} // namespace rg::dips70
