#pragma once
namespace rg {
// One fade weight and two adjacent delay reads per channel.
// Speeds are in units of 1/256 sample per frame.
struct GlideStart {
    int speed, remaining, coast;
    int panelSpeed, maxShift, returnPolls, swingPolls, destination;
    int serviceSkew = 0; // measured extra pre-audio latency, in frames
};
struct GlideHead {
    int a, b, weight, sign, speed, remaining, coast;
    int direction = 1, pause = 0;
    bool atTurn = false, carry = false, polled = false, first = true;
    struct Feedback {
        int elapsed = 0, first = 0, origin = 0, target = 0, delta = 0, cross = 0;
        void start(int from, int to, int latency);
        void sample(int &gain);
    } gain;
    int latency = 0, service = 0, activity = 0;
    bool seek = false;
    bool tracking = false, brake = false, accelerated = false, holdOutput = false;
    struct Edit {
        int pd = 0, width = 0, rate = 0, maximum = 0, wait = 0, hold = 0;
    } pending;
    bool transfer = false, reverse = false;
    void approach(int dir);
    void edit(int pd, int width, int rate, int maximum, int wait, int hold);
    void accept();
    void resume(int hold);
    int launchLimit = 29;
    int goal = 0, swing = 0, lower = 0, upper = 0, shift = 0, pollPeriod = 0;
    static int travel(int rate, int maximum) { return (256 - rate) * maximum * 25 / 192; }
    void configure(int pd, int width, int rate, int maximum);
    void recall(int pd, int width, int rate, int maximum, int frames, int lane, int *p);
    void feedback(int from, int to);
    void start(const GlideStart &, int lane, const int *p);
    void sample(const GlideStart &, int lane, int *p, int input = 0);
};
} // namespace rg
