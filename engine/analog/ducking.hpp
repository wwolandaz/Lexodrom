#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <string>

namespace relex::dynamics {

// One automatable slot crosses Off. The two sides have independent timing.
enum Control : unsigned { Ring, Threshold, Attack, Release, CompThreshold, CompAttack, CompRelease,
                          External, MidOnly, AutoGain, Count };
inline constexpr int center=36;
struct Spec {
    int low,high,initial;
    constexpr int steps() const { return high-low; }
};
inline constexpr Spec specs[Count]={
    {0,2*center,center}, {-60,0,-24}, {1,250,10}, {10,3000,350},
    {-60,0,-24}, {1,250,10}, {10,3000,350}, {0,1,0}, {0,1,0}, {0,1,1}
};
inline constexpr bool timeControl(unsigned i) {
    return i==Attack || i==Release || i==CompAttack || i==CompRelease;
}
// Ratios in tenths. The final stop has zero output slope above threshold.
inline constexpr int ratios[]={
    10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,28,30,32,34,37,40,
    45,50,55,60,70,80,90,100,120,150,200,300,500,0
};
static_assert(std::size(ratios)==center+1);
inline int ratioSlot(double ratio) {
    if (!std::isfinite(ratio)) return 2*center;
    for (int i=0;i<center-1;++i)
        if (ratio*20<ratios[i]+ratios[i+1]) return center+i;
    return 2*center-1;
}
inline std::string ringLabel(int slot,bool includeMode=false) {
    const int pos=slot-center;
    if (!pos) return "Off";
    if (pos<0) return (includeMode ? "Duck " : "")+std::to_string(pos)+" dB";
    const int r=ratios[pos];
    std::string text=includeMode ? "Comp " : "";
    if (!r) return text+"Inf:1";
    text+=std::to_string(r/10);
    if (r%10) text+="."+std::to_string(r%10);
    return text+":1";
}

struct Settings {
    std::array<int,Count> value{};
    constexpr Settings() {
        for (unsigned i=0;i<Count;++i) value[i]=specs[i].initial;
    }
    int slot(unsigned i) const { return value[i]-specs[i].low; }
    void setSlot(unsigned i,int v) { value[i]=specs[i].low+v; }
};
struct Meters { float gain=1, key=0; };

// The original duck-only development build stored enabled, threshold,
// depth, attack and release as five offsets.
inline constexpr int previousSlots=5;
inline constexpr int previousMax[previousSlots]={1,60,36,249,2990};
inline Settings previous(const int *slots) {
    Settings s;
    s.value[Ring]=center-(slots[0] ? slots[2] : 0);
    s.setSlot(Threshold,slots[1]);
    s.setSlot(Attack,slots[3]);
    s.setSlot(Release,slots[4]);
    return s;
}

// Compare the wet energy before and after gain reduction, including when
// the detector is external. Track the average loss, not the inverse of each
// gain change. The same makeup factor preserves both stereo images.
class AutoMakeup {
    static constexpr double maxGain=3.9810717055349722; // +12 dB
    double input=0,output=0,averageIn=0,averageOut=0;
    double gain=1,target=1,retention=0,rise=0,fall=0,noiseFloor=0;
    double recentPeak=0,windowPeak=0,peakDecay=0,ceiling=1,ceilingTarget=1,blend=0;
    unsigned quiet=0,hold=0;

public:
    void prepare(double rate,unsigned window) {
        retention=std::exp(-double(window)/(rate*.65));
        rise=-std::expm1(-1./(rate*.25));
        fall=-std::expm1(-1./(rate*.12));
        peakDecay=std::exp(-double(window)/(rate*12.));
        blend=-std::expm1(-1./(rate*.002));
        noiseFloor=window*1.e-8; // -80 dBFS summed power
        hold=unsigned(std::ceil(rate*.25/window));
    }

    double process(const std::array<float,4> &wet,double peak,double reduction,bool windowEnd) {
        double power=0;
        for (double v:wet) power+=v*v;
        windowPeak=std::max(windowPeak,peak);
        input+=power;
        output+=power*reduction*reduction;
        if (windowEnd) {
            // Budget for release using the original wet peaks. Use past
            // windows only so the current waveform is never hard clipped.
            recentPeak=std::max(recentPeak*peakDecay,windowPeak);
            constexpr double headroom=.84139514; // -1.5 dBFS
            ceilingTarget=headroom/std::clamp(recentPeak,headroom/maxGain,headroom);
            windowPeak=0;
            if (input>noiseFloor && output<input*.9999) quiet=0;
            else if (quiet<hold) ++quiet;
            if (quiet==hold) {
                // Return to unity after a gap or a sustained absence of GR.
                averageIn=averageOut=0;
                target=1;
            } else if (input>noiseFloor) {
                averageIn=retention*averageIn+input;
                averageOut=retention*averageOut+output;
                target=std::clamp(std::sqrt(averageIn/averageOut),1.,maxGain);
            }
            input=output=0;
        }
        gain+=(target-gain)*(target>gain ? rise : fall);
        if (target==1 && gain<1.0000001) gain=1;
        ceiling+=(ceilingTarget-ceiling)*blend;
        return std::min(gain*reduction,ceiling);
    }
};

// Linked gain across the wet pairs. No lookahead, allocations or changes
// to either board. Separate gain ramps avoid a discontinuity in the Side
// channel when switching between stereo and Mid-only operation.
class Processor {
    Settings settings;
    double rate=0;
    float threshold=1,floor=1,slope=0,attack=1,release=1;
    float previousPeak=0,peak=0,lastKey=-1,target=1,meter=0,meterDecay=1;
    AutoMakeup makeup;
    double makeupMix=1;
    unsigned makeupRamp=0;
    double level=1,applied=1,side=1;
    unsigned window=1,left=1,fade=0;
    bool enabled=false,comp=false,external=false,midOnly=false;
    double sideStep=0;
    unsigned sideRamp=0;
public:
    bool active() const { return enabled || fade; }
    Meters meters() const { return {float(level),meter}; }
    void begin(const Settings &s,double hz) {
        if (s.value==settings.value && rate==hz) return;
        const bool was=enabled,wasComp=comp,wasExternal=external;
        const int pos=s.value[Ring]-center;
        enabled=pos!=0;
        comp=pos>0;
        external=s.value[External]!=0;
        rate=hz;
        window=std::max(1u,unsigned(std::lround(.005*hz)));
        if (!wasComp || !comp) {
            makeupMix=s.value[AutoGain];
            makeupRamp=0;
        } else if (settings.value[AutoGain]!=s.value[AutoGain]) {
            makeupRamp=window;
        }
        settings=s;
        // Fade the *net* gain when leaving Comp. The boost and reduction
        // must not be released separately, which would cause a level spike.
        if (was && (!enabled || wasComp!=comp || (comp && external!=wasExternal))) {
            fade=applied!=1 ? window : 0;
            level=1;
            makeup={};
        }
        if (!enabled) {
            meter=0;
            return;
        }
        const bool mid=!comp && s.value[MidOnly];
        if (!was && !fade) { side=mid ? 0 : 1; sideRamp=0; }
        else if (mid!=midOnly) {
            sideRamp=window;
            sideStep=((mid ? 0. : 1.)-side)/window;
        }
        midOnly=mid;
        if (!was || comp!=wasComp || external!=wasExternal) {
            previousPeak=peak=meter=0;
            left=window;
        }
        if (comp) makeup.prepare(rate,window);
        left=std::min(left,window);
        lastKey=-1;
        const unsigned offset=comp ? CompThreshold-Threshold : 0;
        threshold=std::pow(10.f,s.value[Threshold+offset]*.05f);
        floor=comp ? 0.f : std::pow(10.f,pos*.05f);
        slope=comp && ratios[pos] ? 1.f-10.f/ratios[pos] : 1.f;
        attack=float(-std::expm1(-1000./(hz*s.value[Attack+offset])));
        release=float(-std::expm1(-1000./(hz*s.value[Release+offset])));
        meterDecay=float(std::exp(-12./hz));
    }

    void process(std::array<float,4> &wet,float dryL,float dryR,float ext) {
        const float wetPeak=comp ? std::max({std::abs(wet[0]),std::abs(wet[1]),
                                            std::abs(wet[2]),std::abs(wet[3])}) : 0.f;
        if (enabled) {
            const float input=external ? ext : comp ? wetPeak : std::max(std::abs(dryL),std::abs(dryR));
            // Adjacent 5 ms peak windows bridge waveform zero crossings.
            peak=std::max(peak,input);
            const float key=std::max(peak,previousPeak);
            if (!--left) {
                previousPeak=peak;
                peak=0;
                left=window;
            }
            meter=std::max(key,meter*meterDecay);
            if (key!=lastKey) {
                lastKey=key;
                target=1.f;
                if (key>threshold) {
                    const float ratio=threshold/key;
                    target=comp && slope!=1 ? std::pow(ratio,slope) : std::max(floor,ratio);
                }
            }
            level+=(target-level)*(target<level ? attack : release);
        }
        if (sideRamp) {
            side+=sideStep;
            if (!--sideRamp) side=midOnly ? 0. : 1.;
        }
        double net=level;
        if (comp) {
            // Keep the estimate warm for A/B comparisons. Blend only the
            // makeup, leaving the detector and gain-reduction meter intact.
            const double matched=makeup.process(wet,wetPeak,level,left==window);
            if (makeupRamp) {
                makeupMix+=(settings.value[AutoGain]-makeupMix)/makeupRamp;
                --makeupRamp;
            }
            if (makeupMix==1) net=matched;
            else if (makeupMix>0) net+=makeupMix*(matched-level);
        }
        if (fade) {
            applied+=(net-applied)/fade;
            --fade;
        } else applied=net;
        const float gain=float(applied);
        if (gain==1.f) return;
        if (side==1.) {
            for (float &v:wet) v*=gain;
        } else {
            for (unsigned i:{0u,2u}) {
                const float mid=.5f*(wet[i]+wet[i+1]);
                const float delta=mid*(gain-1.f);
                if (side==0.) {
                    wet[i]+=delta;
                    wet[i+1]+=delta;
                } else {
                    const float diff=.5f*(wet[i]-wet[i+1])*float(side)*(gain-1.f);
                    wet[i]+=delta+diff;
                    wet[i+1]+=delta-diff;
                }
            }
        }
    }
};
} // namespace relex::dynamics
