#ifndef L224X_BOARD_AUDIO_HPP
#define L224X_BOARD_AUDIO_HPP

#include "analog_filter.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

class L224XBoardAudio {
public:
    void configure300(double host_rate) {
        reset();
        mono=false;
        filter_enabled=false;
        // 300L service manual §3-28. U5 is a DC servo, approximately 1 Hz.
        // The anti-alias RC and DAC filter are part of the SRC kernels.
        input_hp=coupling(1./(2*3.14159265358979323846),host_rate);
    }

    void configure(double host_rate, bool pcm70) {
        reset();
        mono = pcm70;
        const double edge = pcm70 ? 15250. : 20000.;
        filter_enabled = host_rate > 2 * edge;
        if (filter_enabled) {
            // Nominal 9-pole elliptic hybrid at 1 rad/s, 0.05 dB ripple, 75 dB stopband.
            static const AnalogPole prototype[] = {
                {-0.3638644181101005, 0.4797549850445127, -1.023836476677829, -0.5643530367608292},
                {-0.2224196598315853, 0.7987217754957779, 0.2908846569034434, 0.5993429742793255},
                {-0.1071357230679563, 0.9593625298780626, 0.08183619432167923, -0.2635534090597336},
                {-0.03078374855184417, 1.022046968230736, -0.06351861689398425, 0.03498712010343323},
                {-0.4371407620953145, 0, 0.7161815388527351, 0},
            };
            constexpr double pi = 3.14159265358979323846;
            analog_filter_init(&hybrid, prototype, 1, 2 * pi * edge / host_rate, 1.);
        }

        if (pcm70) {
            // 060-04146 sheet 9: C56/C57 into R57, C23/C52 or C8/C9 into the wet VCA.
            input_hp = coupling(10000. * 47.01e-6, host_rate);
            output_hp = coupling(20000. * 47.01e-6, host_rate);
        } else {
            // 060-04377 sheet 1: U63 high-pass, C195/C196, R197/R198 and R192/R193.
            constexpr double c = .68e-6, r_feedback = 33200., r_ground = 13300.;
            constexpr double gain = 1 + 4220. / 1500.;
            constexpr double a1 = c * (2 * r_feedback + (1 - gain) * r_ground);
            constexpr double a2 = c * c * r_feedback * r_ground;
            input_hp = bilinear({0, 0, a2, a1, a2}, 2 * host_rate);
            // 060-04377 sheets 5/6: line coupling into a nominal 10 kΩ load.
            output_hp = coupling(10000. * 47.01e-6, host_rate);
        }
    }

    void reset() {
        in = {};
        out = {};
        unity_frames = {};
    }

    void input(float &left, float &right) {
        left = filter(in[0], left, input_hp);
        if (!mono) right = filter(in[1], right, input_hp);
    }

    void output(float &left, float &right, unsigned pair=0) {
        left = filter(out[2*pair], left, output_hp);
        right = filter(out[2*pair+1], right, output_hp);
    }

    int32_t adc480(float sample, unsigned channel) {
        // 480L service §4.5.5: 16-bit SAR and a retriggerable 75 ms gain window.
        auto &remaining = unity_frames[channel];
        if (std::abs(sample) > .25f) remaining = 3600;
        const int shift = remaining ? 4 : 1;
        if (remaining) --remaining;
        const float scaled = std::fmin(32767.f, std::fmax(-32768.f, sample * (131072.f / shift)));
        return shift * static_cast<int32_t>(std::lrintf(scaled));
    }

private:
    struct Transfer { double b0, b1, b2, a1, a2; };
    struct Biquad { double b0, b1, b2, a1, a2; };
    struct State {
        double first = 0, second = 0;
        double process(double input, const Biquad &c) {
            const double output = c.b0 * input + first;
            first = c.b1 * input - c.a1 * output + second;
            second = c.b2 * input - c.a2 * output;
            return output;
        }
    };
    struct Channel { AnalogState lpf; State hp; };

    static Biquad coupling(double rc, double rate) {
        return bilinear({0, rc, 0, rc, 0}, 2 * rate);
    }

    static Biquad bilinear(Transfer s, double scale) {
        const double b1 = s.b1 * scale, b2 = s.b2 * scale * scale;
        const double a1 = s.a1 * scale, a2 = s.a2 * scale * scale;
        const double norm = 1 / (1 + a1 + a2);
        if (s.a2 == 0)
            return {(s.b0 + b1) * norm, (s.b0 - b1) * norm, 0, (1 - a1) * norm, 0};
        return {(s.b0 + b1 + b2) * norm, 2 * (s.b0 - b2) * norm, (s.b0 - b1 + b2) * norm,
                2 * (1 - a2) * norm, (1 - a1 + a2) * norm};
    }

    float filter(Channel &state, double sample, const Biquad &hp) const {
        if (filter_enabled) sample = analog_filter_step(&hybrid, &state.lpf, 1, sample);
        return static_cast<float>(state.hp.process(sample, hp));
    }

    bool mono = false;
    bool filter_enabled = false;
    AnalogFilter hybrid{};
    Biquad input_hp{}, output_hp{};
    std::array<Channel, 2> in{};
    std::array<Channel, 4> out{};
    std::array<unsigned, 2> unity_frames{};
};
#endif
