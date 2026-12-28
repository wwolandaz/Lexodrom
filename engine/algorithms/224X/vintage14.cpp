// Generated from vintage14.dsp by tools/generate.py.
#include "graph.hpp"
namespace rg {
Stereo kernel_224X_vintage14(Dsp &d, uint32_t n, int L, int /*mono*/) {
    auto &p=d.p; auto &a=d.a;
    const int tapA2 = a[(n-13330)&65535];
    const int mix_3 = Dsp::mix16(Dsp::mix16(Dsp::mix16(0, L, 16), a[(n-28218)&65535], -1), tapA2, -1);
    const int tapA3 = a[(n-6666)&65535];
    const int tapA4 = a[(n-143)&65535];
    a[(n-6528)&65535] = (mix_3 >> 3);
    const int mix_6 = Dsp::mix16(0, (Dsp::mix16(Dsp::mix16(0, tapA3, p[0]), tapA4, 31) >> 3), 22);
    const int tapA6 = a[(n-8230)&65535];
    const int tapA7 = a[(n-1278)&65535];
    a[(n-0)&65535] = (Dsp::mix16(mix_6, a[(n-1)&65535], 10) >> 3);
    const int mix_10 = Dsp::mix16(0, (Dsp::mix16(Dsp::mix16(0, tapA6, p[1]), tapA7, 31) >> 3), 22);
    const int tapA9 = a[(n-13330)&65535];
    const int tapA10 = a[(n-2401)&65535];
    a[(n-1088)&65535] = (Dsp::mix16(mix_10, a[(n-1089)&65535], 10) >> 3);
    const int mix_14 = Dsp::mix16(0, (Dsp::mix16(Dsp::mix16(0, tapA9, p[2]), tapA10, 31) >> 3), 22);
    a[(n-2176)&65535] = (Dsp::mix16(mix_14, a[(n-2177)&65535], 10) >> 3);
    const int tapA13 = a[(n-28218)&65535];
    const int mix_18 = Dsp::mix16(Dsp::mix16(Dsp::mix16(0, L, 16), a[(n-13330)&65535], 1), tapA13, 1);
    const int tapA14 = a[(n-1)&65535];
    const int tapA15 = a[(n-1089)&65535];
    const int tapA16 = a[(n-2177)&65535];
    const int tapA17 = a[(n-3265)&65535];
    const int tapA18 = a[(n-4353)&65535];
    const int tapA19 = a[(n-5441)&65535];
    const int tapA20 = a[(n-24750)&65535];
    const int tapA21 = a[(n-3546)&65535];
    a[(n-19648)&65535] = (mix_18 >> 3);
    const int mix_21 = Dsp::mix16(0, (Dsp::mix16(Dsp::mix16(0, tapA20, p[3]), tapA21, 31) >> 3), 22);
    const int tapA23 = a[(n-22982)&65535];
    const int tapA24 = a[(n-4726)&65535];
    a[(n-3264)&65535] = (Dsp::mix16(mix_21, a[(n-3265)&65535], 10) >> 3);
    const int mix_25 = Dsp::mix16(0, (Dsp::mix16(Dsp::mix16(0, tapA23, p[4]), tapA24, 31) >> 3), 22);
    const int tapA26 = a[(n-28218)&65535];
    const int tapA27 = a[(n-5997)&65535];
    a[(n-4352)&65535] = (Dsp::mix16(mix_25, a[(n-4353)&65535], 10) >> 3);
    const int mix_29 = Dsp::mix16(0, (Dsp::mix16(Dsp::mix16(0, tapA26, p[5]), tapA27, 31) >> 3), 22);
    a[(n-5440)&65535] = (Dsp::mix16(mix_29, a[(n-5441)&65535], 10) >> 3);
    const int mix_33 = Dsp::mix16(Dsp::mix16(Dsp::mix16(0, tapA14, 1), tapA15, 2), tapA16, 11);
    const int blend13 = Dsp::mix16(Dsp::mix16(Dsp::mix16(mix_33, tapA17, 22), tapA18, 28), tapA19, 31) >> 3;
    const int mix_38 = Dsp::mix16(Dsp::mix16(0, a[(n-1)&65535], 31), a[(n-1089)&65535], 30);
    const int mix_40 = Dsp::mix16(Dsp::mix16(mix_38, a[(n-2177)&65535], 21), a[(n-3265)&65535], 10);
    const int mix_42 = Dsp::mix16(Dsp::mix16(mix_40, a[(n-4353)&65535], 4), a[(n-5441)&65535], 1);
    const Stereo out{blend13, (mix_42 >> 3)};
    return out;
}
} // namespace rg
