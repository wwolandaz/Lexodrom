#pragma once
#include <algorithm>
#include <cmath>
#include <memory>
#include <array>
namespace lx::converter {
enum Quality { Live, High, Studio, Modes };
inline int delay(double in,double out,int quality=Live) {
    if(quality==Studio)return std::min(512,128*int(std::ceil(in/out)));
    const double halfWidth=std::max((quality==High?96.:64.)/48000.,44./std::min(in,out));
    return std::min(512,int(std::lround(halfWidth*in)));
}
inline double hostClock(double sr){return std::llround(sr*1000.)/1000.;}
inline unsigned frames(double sr,double native,int quality=Live){
    double host=hostClock(sr);
    return unsigned(std::lround(delay(host,native,quality)+host/native*delay(native,host,quality)));
}
// Each rate converter owns a single history and clock. Coefficient banks are
// built before playback or on the preset loader. Switching only changes views.
struct Rows {
    float* data{};
    int width{};
    float* operator[](int i) const {return data+i*width;}
};
struct Kernel {
    std::unique_ptr<float[]> weights;
    int taps{};
    Rows view() const {return {weights.get(),taps};}
};
}
