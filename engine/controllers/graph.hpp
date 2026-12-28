#pragma once
#include <cstdint>
#include <algorithm>
#include <cstdlib>
#include <vector>
namespace rg {
constexpr int paramCount = 2112;
struct Stereo {
    int32_t left, right, auxL = 0, auxR = 0;
};
struct Dsp {
    std::vector<int32_t> a, b;
    explicit Dsp(int model = 70) : a(model == 300 ? 262144 : 65536), b(model == 300 ? 262144 : 65536) {}
    int32_t s[16]{}, p[paramCount]{};
    static int mac20(int x, int gain, int scale, int add) {
        return int(std::clamp<int64_t>(int64_t(x) * gain / scale + add, -524288, 524287));
    }
    static int mix16(int acc, int x, int gain) {
        const int sign = gain < 0 ? -1 : 1, m = std::abs(gain);
        auto limit = [](int v) { return std::clamp(v, -262144, 262143); };
        acc = limit(acc + sign * (m >> 4) * 4 * x);
        acc = limit(acc + sign * ((m >> 2) & 3) * x);
        return limit(acc + sign * ((m & 2 ? x >> 1 : 0) + (m & 1 ? x >> 2 : 0)));
    }
    bool invalid[22]{}, missing[2][65536]{}, invalidate = false;
    bool overload = false;
    static int route(int index, int first, int second, int third, int other) {
        return index == 0 ? first : index == 1 ? second : index == 2 ? third : other;
    }
    void monitor18(int value) {
        if (value < -131072 || value > 131071)
            overload = true;
    }
    static int clip18(int x) { return std::clamp(x, -131072, 131071); }
    static int mac18(int x, int gain, int scale, int acc) {
        const int v = x * gain;
        return clip18((v < 0 ? v - scale + 1 : v) / scale + acc);
    }
};
using Kernel = Stereo (*)(Dsp &, uint32_t, int, int);
} // namespace rg
