#pragma once
#include "turns70.hpp"
#include "departure70.hpp"
#include "dips70.hpp"

namespace rg::sweep70 {
// Guide distances are samples on a nominal 256-sample page. Each
// turn chooses a sign for the real scan, even at non-default depth.
// Zero delegates to the stochastic part of the common generator.
inline int firstReturn(int lane, int t, int &x) {
    using swing70::pulse;
    using turns70::follow;
    if (lane == 0 && t < 184)
        return departure70::lead(t, x);
    if (t < 154) {
        // Initialise only the nominal guide, never the delay line.
        if (t == 148)
            x = 32 * (lane == 1 ? 252 : 226);
        if (lane == 1)
            return follow(x, std::min(256, 228 + 16 * ((t - 148) / 2)));
        return follow(x, t == 148 ? 214 : 256);
    }
    if (lane == 0 && t >= 184 && t < 198) {
        // Two short reflections flank the rebound of the first voice.
        if (t < 192)
            return follow(x, t == 187 ? 24 : 0);
        return follow(x, t < 195 ? 24 : 44);
    }
    if (lane == 1 && t >= 179 && t < 208) {
        if (t < 186)
            return follow(x, t < 181 ? 206 : 218);
        if (t < 194)
            return follow(x, 244);
        return follow(x, (t - 194) % 4 < 2 ? 256 : 244);
    }
    if (lane == 2 && t >= 178 && t < 210) {
        // Upward excursion between two dips. Then alternate just
        // inside the upper edge, without crossing it.
        if (t < 185)
            return follow(x, t == 178 || t >= 182 ? 256 : 234);
        if (t < 192)
            return follow(x, t < 189 ? 218 : 248);
        return follow(x, t < 194 ? 228 : 244);
    }
    if (lane == 1 && t >= 154 && t < 176) {
        // Short upper reflection separating two shallow shelves.
        const int target = t < 163 ? 228 : t < 165 ? 256 : t < 173 ? 218 : 256;
        return follow(x, target);
    }
    if (lane == 2 && t >= 159 && t < 178) {
        const int target =
            228 + pulse(t, 161, 0, 2, 28) + pulse(t, 169, 0, 1, 18) - pulse(t, 174, 0, 2, 20);
        return follow(x, t >= 175 ? 256 : target);
    }
    return 0;
}
// During the approach the second guide crosses the upper rail in
// pairs. The hold doubles in length as the third guide rises. Use a
// lower target for the inward leg, just inside the 256-sample page.
inline int upperPair(int t, int &x) {
    using swing70::pulse;
    using turns70::follow;
    if (t == 623)
        return follow(x, 232);
    if (t < 633)
        return follow(x, t < 632 && (t - 624) % 4 < 2 ? 256 : 244);
    if (t < 645)
        return follow(x, 212 - pulse(t, 640, 0, 3, 40) - pulse(t, 642, 1, 1, 10));
    if (t < 650)
        return follow(x, 256);
    if (t < 658)
        return follow(x, 212);
    if (t < 665)
        return follow(x, t < 660 ? 246 : 228);
    if (t < 670)
        return follow(x, t < 668 ? 256 : 244);
    return follow(x, t < 682 && (t - 670) % 8 < 4 ? 256 : 244);
}
inline int approach(int lane, int t, int &x) {
    using swing70::pulse;
    using turns70::follow;
    if (lane == 0 && t >= 644 && t < 656) {
        int level = 28 + 16 * std::max(648 - t, 0);
        return follow(x, level + pulse(t, 648, 0, 1, 8) + pulse(t, 654, 0, 2, 14));
    }
    if (lane == 2 && t >= 646 && t < 682) {
        if (t < 653)
            return follow(x, 68);
        if (t < 665)
            return follow(x, 100 + pulse(t, 658, 1, 2, 18) - pulse(t, 654, 0, 2, 16));
        if (t < 666)
            return follow(x, 132);
        if (t < 672)
            return follow(x, 132 + pulse(t, 667, 0, 2, 24) + 16 * std::max(0, t - 670));
        return follow(x, 180 - pulse(t, 677, 0, 2, 16) + 16 * std::max(0, t - 679));
    }
    if (t < 646) {
        if (lane == 0) {
            const int shelf = t < 632 ? 118 : 86;
            return follow(x, shelf + pulse(t, 628, 0, 2, 20) - pulse(t, 641, 0, 2, 20));
        }
        if (lane == 2) {
            const int centre = t < 638 ? 52 : 68;
            return follow(x, centre + pulse(t, 624, 0, 2, 24) + pulse(t, 631, 0, 3, 40));
        }
    }
    if (lane == 0 && t >= 656) {
        // Low reflection, rebound, then upward travel at full stride.
        if (t < 658)
            return follow(x, 0);
        if (t < 665)
            return follow(x, 48 + pulse(t, 662, 0, 3, 34));
        if (t < 682)
            return follow(x, std::min(256, 50 + 16 * (t - 664)) - pulse(t, 674, 0, 2, 22));
        if (t < 688)
            return follow(x, t < 684 ? 216 : 248);
        return follow(x, t < 693 || t == 695 ? 256 : 234);
    }
    if (lane == 1 && t >= 623) {
        if (t < 688)
            return upperPair(t, x);
        return follow(x, (t - 688) % 5 == 0 ? 256 : 232);
    }
    if (lane == 2 && t >= 682) {
        const int down = 16 * std::max(0, t - 683);
        const int shelf = 16 * std::clamp(t - 689, 0, 2);
        return follow(x, 220 - down + shelf);
    }
    return 0;
}
inline int exit(int lane, int t, int &x) {
    using swing70::pulse;
    using turns70::follow;
    if (t < 731) {
        if (lane == 0) {
            if (t >= 714 && t < 720)
                return follow(x, t < 716 ? 232 : t < 718 ? 256 : 246);
            return follow(x, t == 725 ? 232 : 256);
        }
        if (lane == 1)
            return follow(x, t == 712 || t >= 716 ? 256 : 196);
        if (t < 716)
            return 0;
        if (t < 721)
            return follow(x, t < 718 ? 24 : t == 720 ? 48 : 56);
        return follow(x, std::min(130, 52 + 16 * std::max(0, t - 725)));
    }
    // Lead descends, second voice briefly dips, third rises in steps.
    if (t < 746) {
        if (lane == 0) {
            const int down = 16 * std::max(t - 735, 0);
            return follow(x, t == 733 ? 232 : std::max(152, 256 - down));
        }
        if (lane == 1)
            return follow(x, 246 - pulse(t, 735, 0, 4, 60) - pulse(t, 739, 0, 2, 24));
        const int level = 148 + pulse(t, 734, 0, 2, 26) - pulse(t, 739, 0, 2, 22);
        return follow(x, level + 16 * std::max(t - 740, 0));
    }
    if (lane == 2)
        return follow(x, std::min(246, 148 + 16 * (t - 742)));
    return 0;
}
inline int steer(int lane, int t, int &x) {
    if (lane >= 3)
        return 0;
    if (t >= 148 && t < 210)
        return firstReturn(lane, t, x);
    if (t >= 215 && t < 620)
        return dips70::steer(lane, t, x);
    if (t >= 620 && t < 696)
        return approach(lane, t, x);
    if (lane == 2 && t >= 696 && t < 703)
        return turns70::follow(x, t < 701 ? 36 : 8);
    if (t >= 712 && t < 752)
        return exit(lane, t, x);
    if (lane == 2 && t >= 888 && t < 898) {
        // A pair of inward strokes every eight turns, plus a shorter
        // half-cycle stroke on the return.
        const int phase = (t - 888) % 8;
        return phase == 1 || phase == 2 || phase == 5 ? -1 : 1;
    }
    return 0;
}
} // namespace rg::sweep70
