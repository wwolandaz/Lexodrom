#pragma once

#include <algorithm>
#include <cmath>

namespace relex {

// The outer stops disconnect the filters. Keep frequencies in whole Hz
// in both hosts and in the per-model settings.
struct SendCuts {
    static constexpr int low=20, split=1000, high=20000;
    int lf=low, hf=high;
};

// Stereo Butterworth sections in topology-preserving state-variable form.
// One coefficient set per band, independent integrators for L and R.
class SendFilter {
    struct Section {
        static constexpr double damping=1.4142135623730951;
        struct State { double band=0,low=0; } state[2];
        double g=0, inv=1, mix=0;
        double target=0, amount=0, delta=0, mixDelta=0;
        unsigned remaining=0;

        void tune(double value) {
            g=value;
            inv=1./(1.+g*(g+damping));
        }

        void set(int hz,bool on,double rate,bool fresh) {
            amount=on ? 1. : 0.;
            // Fade out at the last active cutoff. A stopped section starts
            // at the new cutoff, then fades in without sweeping the band.
            target=on ? std::tan(3.141592653589793*std::min(hz/rate,.49)) : g;
            if (fresh || !mix) tune(target);
            if (fresh) mix=amount;
            remaining=g==target && mix==amount ? 0 : std::max(1u,unsigned(rate*.01));
            if (remaining) {
                delta=(target-g)/remaining;
                mixDelta=(amount-mix)/remaining;
            }
        }

        template<bool highPass> void process(float &left,float &right) {
            if (!mix && !remaining) return;
            if (remaining) {
                --remaining;
                tune(remaining ? g+delta : target);
                mix=remaining ? mix+mixDelta : amount;
                if (!remaining && !mix) {
                    state[0]=state[1]={};
                    return;
                }
            }
            auto sample=[&](State &s,float &x) {
                const double input=std::isfinite(x) ? x : 0.;
                const double high=(input-s.low-(damping+g)*s.band)*inv;
                const double band=s.band+g*high;
                const double low=s.low+g*band;
                s.band=2*band-s.band;
                s.low=2*low-s.low;
                x=float(input+mix*((highPass ? high : low)-input));
            };
            sample(state[0],left);
            sample(state[1],right);
        }
        void flushTiny() {
            for (auto &s:state) {
                if (std::abs(s.band)<1.e-30) s.band=0;
                if (std::abs(s.low)<1.e-30) s.low=0;
            }
        }
    } lowCut,highCut;
    SendCuts cuts;
    double sampleRate=0;
public:
    bool begin(SendCuts next,double rate) {
        const bool fresh=sampleRate!=rate;
        if (fresh) lowCut=highCut={};
        if (fresh || cuts.lf!=next.lf) lowCut.set(next.lf,next.lf>SendCuts::low,rate,fresh);
        if (fresh || cuts.hf!=next.hf) highCut.set(next.hf,next.hf<SendCuts::high,rate,fresh);
        sampleRate=rate;
        cuts=next;
        if (!lowCut.mix && !highCut.mix && !lowCut.remaining && !highCut.remaining) return false;
        lowCut.flushTiny();
        highCut.flushTiny();
        return true;
    }
    void process(float &left,float &right) {
        lowCut.process<true>(left,right);
        highCut.process<false>(left,right);
    }
};
}
