#pragma once
#include "hall_wander.hpp"
#include <algorithm>
#include <array>
namespace rg {
struct HallPersistence {
    using Draw = WanderLaw::Draw;
    // Number of proposals shorter than x for one sign. Include the two
    // point masses and distribute the remaining ranks as in HallWander.
    static int less(int sign, int x) {
        static constexpr auto cdf = []() {
            std::array<std::array<int, 513>, 2> a{};
            for (int s = 0; s < 2; s++) {
                a[s][1] = s ? 5 : 19;
                a[s][257] = s ? 15 : 4;
                for (int b = 0; b < 32; b++) {
                    const int n = HallWander::weights[s][b], skip = (b == 0 || b == 16);
                    for (int k = 0; k < n; k++)
                        ++a[s][1 + 16 * b + skip + (2 * k + 1) * (16 - skip) / (2 * n)];
                }
                for (int k = 1; k <= 512; k++)
                    a[s][k] += a[s][k - 1];
            }
            return a;
        }();
        return cdf[sign][std::clamp(x, 0, 512)];
    }
    // Current address is depth samples below the origin. Downward
    // proposals can bounce off the low endpoint. Upward proposals
    // reaching the high endpoint reverse, possibly landing on low.
    static int mass(int depth, int clearance, int radius) {
        return less(1, depth) + less(1, 512) - less(1, 2 * radius - clearance) +
               less(0, std::max(depth, clearance + 1));
    }
    static bool stays(Draw d, int depth, int clearance, int radius) {
        return d.positive ? d.step < depth || d.step >= 2 * radius - clearance
                          : d.step < depth || d.step <= clearance;
    }
    static int prediction(int radius, int depth, int clearance, int direction) {
        // Residual after the geometric reflection law, in 1/1280 units.
        // Columns describe decreasing, unchanged and increasing addresses.
        constexpr int bias[][3] = {
            {76, 23, 54}, {45, -63, -49}, {-15, -93, -22}, {-16, -85, 7}, {24, -34, 61}};
        int band = (radius >= 177) + (radius >= 270) + (radius >= 323) + (radius >= 512);
        return std::clamp(mass(depth, clearance, radius) + bias[band][direction + 1], 0, 1280);
    }
    int direction = 0, age = 0, credit[4]{};
    int lastLow = 0, lastRadius = 0;

    // Error diffusion in four groups: after one, two, three,
    // or at least four consecutive turns below the delay origin.
    // Keep the unmodified proposal unless continuation has drifted too far.
    void balanceDraw(Draw &d, int offset, int low, int radius, int index) {
        if (lastLow != low || lastRadius != radius) {
            *this = {};
            lastLow = low;
            lastRadius = radius;
        }
        choose(d, offset, low, radius, index, age >= 2 ? 1536 : 1280, age >= 2 ? 48 : -12);
    }
    void choose(Draw &d, int offset, int low, int radius, int index, int limit, int boost) {
        int depth = -offset, gap = offset - low;
        if (depth <= 0 || gap < 0 || low + 2 * radius <= 0)
            return;
        int bucket = std::clamp(age - 1, 0, 3);
        int p = std::clamp(prediction(radius, depth, gap, direction) + boost, 0, 1280);
        int &balance = credit[bucket];
        bool keep = stays(d, depth, gap, radius);
        int err = balance + p - (keep ? 1280 : 0);
        if (index >= 192 && (keep ? err < -limit : err > limit)) {
            // Try the opposite direction, then two independent histogram ranks.
            Draw other{d.step, !d.positive};
            for (int j = 0; j < 3; j++) {
                if (stays(other, depth, gap, radius) != keep) {
                    d = other;
                    err += keep ? 1280 : -1280;
                    break;
                }
                if (j == 2)
                    break;
                unsigned v = HallWander::mix(index + 1407u * (j + 1));
                other = HallWander::sample(v % 8, (v / 8) % 160, 0);
            }
        }
        balance = std::clamp(err, -limit - 1280, limit + 1280);
    }
    void record(int previous, int current) {
        direction = (current > previous) - (current < previous);
        age = current < 0 ? std::min(age + 1, 4) : 0;
    }
};
} // namespace rg
