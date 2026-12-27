#include "glide.hpp"
#include <algorithm>
#include <cstdlib>
namespace rg {
// Reserve the travel during a velocity change before applying the window.
// A zero shift fixes the two thresholds at the nominal delay.
void GlideHead::configure(int pd, int width, int rate, int maximum) {
    shift = maximum;
    pollPeriod = 256 - rate;
    swing = travel(rate, maximum);
    const int clearance = std::max(width, swing) + 10;
    const int center = 2001 + 4 * pd + (4 * pd <= clearance ? clearance : 0);
    const int span = maximum ? std::max(0, width - swing) : 0;
    lower = center - span;
    upper = center + span;
    // Even on a short return, traverse the full window plus the ramp.
    swing += 2 * span;
    goal = (direction > 0) != atTurn ? upper : lower;
    brake = false;
}
void GlideHead::recall(int pd, int width, int rate, int maximum, int frames, int lane, int *p) {
    *this = {};
    a = 3001;
    b = 3000;
    weight = 0;
    sign = 1;
    direction = -1;
    speed = 1;
    atTurn = true;
    tracking = true;
    configure(pd, width, rate, maximum);
    // The first transfer begins at address 3001. Below a 1200-sample
    // displacement the motor uses the slower approach. If the initial
    // address is inside the window, move directly to its upper limit.
    launchLimit = pd < 550 ? 9 : 29;
    atTurn = upper > a;
    if (!atTurn)
        goal = std::min(lower, a - 1 - swing);
    else if (lower > a)
        goal = std::max(upper, a - 1 + swing);
    remaining = pollPeriod;
    while (frames-- > 0)
        sample({}, lane, p);
}
void GlideHead::start(const GlideStart &g, int lane, const int *p) {
    a = p[2 + lane];
    b = p[4 + lane];
    weight = p[10 + lane];
    sign = b > a ? 1 : -1;
    speed = g.speed;
    remaining = g.remaining;
    coast = g.coast;
}
void GlideHead::Feedback::start(int from, int to, int latency) {
    elapsed = 0;
    origin = from;
    target = to;
    delta = 4 * std::abs(to - from) + 2;
    cross = from * to < 0 ? (256 * std::abs(from) + delta - 1) / delta : 0;
    first = latency * 80 + (std::abs(from) > std::abs(to) || cross ? 5 : 27);
}
void GlideHead::Feedback::sample(int &gain) {
    if (!first)
        return;
    // A falling magnitude runs more slowly. On crossing zero the
    // fractional residue is cleared and polarity latches 15 ticks early.
    const int t = elapsed++ * 80 - 11 - first;
    if (t < 0) {
        gain = origin;
        return;
    }
    const bool down = std::abs(origin) > std::abs(target);
    int n = 1 + t / (down ? 921 : 873);
    int raw = std::abs(origin) * 256 + (down ? -1 : 1) * delta * n;
    int polarity = origin ? origin : target;
    if (cross) {
        int turn = (cross - 1) * 921 + 24;
        if (t >= turn) {
            n = cross + (t - turn >= 923 ? 1 + (t - turn - 923) / 873 : 0);
            raw = (n - cross) * delta;
            polarity = target;
        } else {
            n = std::min(cross - 1, 1 + t / 921);
            raw = std::abs(origin) * 256 - n * delta;
            if (t >= turn - 15)
                polarity = target;
        }
    }
    if (n >= 65) {
        gain = target;
        first = 0;
    } else
        gain = (polarity < 0 ? -1 : 1) * std::max(0, raw / 256);
}
void GlideHead::feedback(int from, int to) {
    // Approximate panel and meter service latency in the two observed
    // load regimes. Actual arrival varies by several frames.
    const int busy = activity ? 5 : 0;
    const bool rising = from * to >= 0 && std::abs(from) < std::abs(to);
    latency = 449 + busy;
    gain.start(from, to, 478 + busy - rising);
    const int falling = gain.cross ? gain.cross : (rising ? 0 : 64);
    const int ramp = 64 * 873 - 2 + 48 * falling + (gain.cross ? 26 : 0);
    const int onset = gain.first - 80 * (latency - 1);
    // The return leg uses a longer restart service than the initial sweep.
    const int release = first ? 1210 : 1363;
    service = (onset + ramp + release + 40) / 80;
}
void GlideHead::edit(int pd, int width, int rate, int maximum, int wait, int hold) {
    pending = {pd, width, rate, maximum, wait, hold};
}
// A large live predelay change reserves 1,000 samples for braking.
// On the return leg the last few hundred samples run at panel speed.
void GlideHead::approach(int dir) {
    const int center = (lower + upper) / 2;
    const int distance = (center - a) * dir;
    launchLimit = distance < 1200 ? 9 : 29;
    if (distance >= 1200)
        goal = center - dir * 1000;
}
// A gain update restarts the fade at unit speed, without moving either
// read or emptying the line. Use the current window even after a live PDL.
void GlideHead::resume(int hold) {
    pause = std::min(4096, pause + hold);
    speed = 1;
    sign = 1;
    direction = b > a ? 1 : -1;
    if (a < lower)
        goal = upper;
    if (a > upper)
        goal = lower;
    atTurn = (goal > a ? 1 : -1) != direction;
    transfer = first = true;
    launchLimit = 29;
    remaining = pollPeriod;
    polled = carry = holdOutput = reverse = brake = accelerated = false;
}
void GlideHead::accept() {
    const auto &e = pending;
    const int dir = atTurn ? -direction : direction;
    const int previous = goal;
    const bool braking = brake;
    tracking = true;
    configure(e.pd, e.width, e.rate, e.maximum);
    // Compare the destination to the page of the moving read. A
    // nearby target ahead changes the next leg, keeping this endpoint.
    const int page = (a + 255) & ~255;
    const int distance = ((lower + upper) / 2 - page) * dir;
    if (!e.hold && distance >= 0 && distance < 1128) {
        goal = previous;
        brake = braking;
        return;
    }
    if (e.hold) {
        resume(e.hold);
        return;
    }
    launchLimit = 29;
    transfer = true;
    reverse = distance < 0;
    if (!reverse)
        goal = (lower + upper) / 2 - dir * 1000;
}
void GlideHead::sample(const GlideStart &g, int lane, int *p, int input) {
    if (input > 512 || input < -512)
        activity = 1024;
    else if (activity)
        --activity;
    gain.sample(p[52 + lane]);
    if (pending.wait && !--pending.wait)
        accept();
    const bool finished = latency && !--latency;
    if (finished && tracking)
        resume(service);
    else if (finished) {
        // The controller keeps the two taps and restarts the fade at
        // unit speed. Other channels and the delay memory keep running.
        tracking = reverse = transfer = holdOutput = false;
        pause = service;
        service = 0;
        speed = 1;
        sign = 1;
        remaining = 256 - g.panelSpeed;
        direction = b > a ? 1 : -1;
        atTurn = (g.destination > a ? 1 : -1) != direction;
        seek = first = true;
        coast = 0;
        polled = carry = false;
    }
    // Tap A normally latches one frame before the upper reflection.
    // The extra address byte and the velocity poll both inhibit that lead.
    if (holdOutput) {
        holdOutput = launchLimit == 9 && pause > 1;
        --pause;
        return;
    }
    const int next = weight + sign * speed;
    const bool split = (a >> 8) != (b >> 8);
    const int stride = 2 * direction;
    bool lead = next > 255 && !pause && !atTurn && !polled && !split &&
                (a >> 8) == ((a + stride) >> 8) && (b >> 8) == ((b + stride) >> 8);
    p[2 + lane] = a + (lead ? stride : 0);
    p[4 + lane] = b;
    p[10 + lane] = (split || carry) && !pause && next >= 0 && next <= 255 ? next : weight;
    carry = false;
    if (pause) {
        --pause;
        return;
    }
    if (next > 255) {
        if (atTurn) {
            direction = -direction;
            atTurn = false;
        } else {
            carry = split;
            a += stride;
        }
        if (polled)
            --remaining;
        const bool extra = tracking ? ((brake || accelerated) && (a >> 8) != ((goal - 1) >> 8))
                                    : speed < 29 && first && (seek || (direction < 0 && next <= 270));
        if (polled && extra) {
            pause = 1;
            // On the last odd tap of a page the service slot precedes
            // publication of both the address and its folded gain.
            holdOutput = tracking && (a & 255) == 255;
        }
        sign = -1;
        weight = 511 - next;
    } else if (next < 0) {
        carry = split;
        b += stride;
        if (carry)
            remaining += 2;
        if (reverse)
            pause = 1;
        sign = 1;
        weight = -1 - next;
    } else {
        if (sign > 0 && !split)
            --remaining;
        weight = next;
    }
    // A fold on the last unit-speed poll completes both tap updates
    // before the turnaround service can take the head.
    if (tracking && brake && speed == 1 && !remaining && (weight == 255 || sign < 0)) {
        polled = false;
        return;
    }
    polled = remaining == 0;
    if (!polled)
        return;
    // Only uninterrupted rising steps count towards a speed update.
    if (tracking) {
        accelerated = false;
        remaining = first ? 257 : pollPeriod + 1;
        // The address counter runs backwards. The comparator sees an
        // odd byte, leaving room for the neighbouring reads on its page.
        const int low = (-goal) & 255;
        const int stop = goal + low - std::clamp(low | 1, 5, 247);
        if (!atTurn && (reverse || (direction > 0 ? a >= stop : a < stop)))
            brake = true;
        if (!brake) {
            const int maxSpeed = (first || transfer) ? launchLimit : std::max(1, shift - 1);
            if (speed < maxSpeed) {
                accelerated = true;
                ++speed;
                if (!atTurn && weight < 2 * (speed - 1))
                    pause = 1;
            }
        } else if (speed > 1) {
            --speed;
            if (speed == 1)
                --remaining;
            if (weight < 2 * (speed + 1))
                pause = 1;
        } else {
            const int pivot = a + 1;
            const int distance = direction > 0 ? pivot - lower : upper - pivot;
            pause = shift && distance > swing ? 10 : 11;
            goal = direction > 0 ? std::min(lower, pivot - swing) : std::max(upper, pivot + swing);
            atTurn = true;
            first = false;
            brake = false;
            // The short unit-speed sweep counts the reversal poll.
            remaining = std::max(1, pollPeriod - (shift == 2 && launchLimit == 9));
            if (transfer) {
                // After braking, approach a distant target in the new
                // direction. Only the last traverse uses the panel speed.
                first = distance > 1200;
                transfer = first;
                reverse = false;
                if (first)
                    approach(-direction);
                if (distance < 0) {
                    goal = direction > 0 ? upper : lower;
                    atTurn = false;
                }
            }
            // Reversing here would place the next target below the
            // guard. Continue upwards by a full sweep before returning.
            if (direction > 0 && goal <= 2010) {
                goal = pivot + swing;
                atTurn = false;
                pause = 13;
                holdOutput = true;
            }
        }
        return;
    }
    remaining = first ? 257 : 257 - g.panelSpeed;
    if (seek) {
        const int distance = std::abs(a - g.destination);
        // Distance needed for discrete braking, including reflections.
        if (100 * distance > 107 * speed * (speed + 1)) {
            if (speed < 29) {
                ++speed;
                if (weight < 2 * (speed - 1))
                    pause = 1;
            }
            return;
        }
        seek = false;
    }
    if (coast > 0) {
        --coast;
        if (!first && speed < g.maxShift - 1)
            ++speed;
        if (!coast && speed == 1)
            --remaining;
    } else if (speed > 1) {
        --speed;
        if (speed == 1)
            --remaining;
        if (weight < 2 * (speed + 1))
            pause = 1;
    } else {
        pause = first ? 10 : 11;
        atTurn = true;
        coast = first ? g.returnPolls : g.swingPolls;
        first = false;
        remaining = 256 - g.panelSpeed;
    }
}
} // namespace rg
