#pragma once
#include "continuous_src.hpp"

namespace m300::analog {
// M300 060-07443 sheets 2/3, emphasis off. Input R16/C13.
inline constexpr L224XContinuousSRC::AnalogStage input{0,0,51.*10e-9,0};
// U12/U16: R56, R55, R53, C59, C57, C56. Factor the third-order
// denominator into a real RC and a conjugate pair. PCM56 runs at 8 Fs.
constexpr double r1=432.,r2=340.,r3=340.,c1=10e-9,c2=47e-9,c3=1e-9;
constexpr double a=r1*c1+(r1+r2+r3)*c3;
constexpr double b=r1*c1*(r2+r3)*c3+(r1+r2)*c2*r3*c3;
constexpr double c=r1*r2*r3*c1*c2*c3;
constexpr double rc=1./338832.27791626;
inline constexpr L224XContinuousSRC::AnalogStage output{a-rc,c/rc,rc,8};
constexpr double check=(output.quadratic+rc*output.linear)/b;
static_assert(check>.99999999 && check<1.00000001);

// 300L service manual 3-28/29: 16-bit analog converters, 20-bit DSP bus.
// Stock approximates DAC quantization at the DSP rate before interpolation.
// Digital and Modern retain the extended DSP resolution.
inline int32_t quantize(float sample) {
    return int32_t(lrintf(fminf(32767.f,fmaxf(-32768.f,sample*32768.f))));
}
inline int32_t adc(float sample,bool stockAnalog) {
    if (stockAnalog) return 16*quantize(sample);
    return int32_t(lrintf(fminf(524287.f,fmaxf(-524288.f,sample*524288.f))));
}

inline float dac(float sample) {
    return quantize(sample)/32768.f;
}
}
