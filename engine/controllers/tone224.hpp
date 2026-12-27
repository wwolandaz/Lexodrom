#pragma once
#include <algorithm>
#include <initializer_list>
namespace rg::tone224 {
// F3 and F4 split a unit gain between two paths. F5 interpolates
// three consecutive sections of a common family of gain curves.
enum Shape { Direct, Complement, A, B, C, D, E, F, G, H, I, J, K };
struct Term {
    int edge;
    Shape shape;
    int sign = 1;
};
struct Route {
    int recall;
    bool fromBelow;
    int scan, update; // missed scan and mean additional work after pickup
    std::initializer_list<Term> terms;
};
constexpr int gain(Shape shape, int code) {
    const int step = std::max(1, code / 8);
    if (shape == Direct)
        return step;
    if (shape == Complement)
        return 32 - step;
    constexpr int ends[][4] = {{30, 30, 30, 5},  {15, 20, 25, 2},  {5, 10, 17, 30}, {3, 8, 13, 20},
                               {1, 5, 15, 31},   {31, 29, 18, 0},  {10, 15, 20, 0}, {25, 16, 7, 3},
                               {16, 16, 16, 10}, {16, 16, 16, 26}, {2, 10, 12, 0}};
    const auto &v = ends[shape - A];
    const int scaled = 3 * code, j = scaled / 256;
    // Truncate the signed increment, including on falling segments.
    return v[j] + (v[j + 1] - v[j]) * (scaled % 256) / 256;
}
struct Slider {
    int latch = 0;
    bool picked = false;
    void edit(const Route &route, int physical, int *p) {
        if (physical >= latch && physical <= latch + 2)
            return;
        latch = physical - (physical > latch ? 2 : 0);
        if (!picked) {
            if (route.fromBelow ? latch < route.recall : latch > route.recall)
                return;
            picked = true;
        }
        for (auto t : route.terms)
            p[t.edge] = t.sign * gain(t.shape, latch);
    }
};
} // namespace rg::tone224
