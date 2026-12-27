#pragma once

#include "ducking.hpp"
#include <algorithm>
#include <cmath>
#include <memory>
#include <new>

namespace relex {

// Fold each return independently after Dry/Wet. A duplicated mono dry
// signal must retain its original level.
inline float monoReturn(float left, float right) {
    return 0.5f * (left + right);
}

// Belongs to the host instance, so the dry path survives a ROM swap. Mix
// once after the wet crossfade, even when the host pulls Aux before Main.
class DryWetMixer {
    struct Stereo { float left, right, key; };
    std::unique_ptr<Stereo[]> history;
    unsigned capacity=0, write=0, valid=0;
    unsigned delay=0, oldDelay=0, tapLeft=0, tapFrames=1;
    unsigned rampLeft=0;
    float wet=1, target=1, increment=0;
    // MUTE silences both returns without changing Dry/Wet or stopping the tail.
    unsigned muteLeft=0;
    float returnGain=1, returnTarget=1, returnStep=0;
    Stereo dry{};
    dynamics::Processor dynamicsProcessor;

    Stereo read(unsigned offset) const {
        if (offset>valid || offset>=capacity) return {};
        return history[write>=offset ? write-offset : capacity-offset+write];
    }

    void advance(float left,float right,float ext) {
        // Capture both channels before the host overwrites in-place inputs.
        history[write]={std::isfinite(left) ? left : 0.f,std::isfinite(right) ? right : 0.f,ext};
        if (muteLeft) {
            returnGain+=returnStep;
            if (!--muteLeft) returnGain=returnTarget;
        }
        if (rampLeft) {
            wet+=increment;
            if (!--rampLeft) wet=target;
        }
        if (wet!=1.f || dynamicsProcessor.active()) {
            dry=read(delay);
            if (tapLeft) {
                const Stereo old=read(oldDelay);
                const float blend=float(tapLeft)/tapFrames;
                dry.left+=blend*(old.left-dry.left);
                dry.right+=blend*(old.right-dry.right);
                dry.key+=blend*(old.key-dry.key);
            }
        }
        if (tapLeft) --tapLeft;
        if (++write==capacity) write=0;
        if (valid<capacity) ++valid;
    }

public:
    bool prepare(unsigned maxLatency) {
        if (capacity<=maxLatency) {
            auto *next=new(std::nothrow) Stereo[std::size_t(maxLatency)+1]{};
            if (!next) return false;
            history.reset(next);
            capacity=maxLatency+1;
        }
        reset();
        return true;
    }

    void reset() { write=valid=rampLeft=tapLeft=0; dynamicsProcessor={}; }
    dynamics::Meters meters() const { return dynamicsProcessor.meters(); }

    void begin(float percent,double rate,unsigned latency,bool muted=false,const dynamics::Settings &ducking={}) {
        dynamicsProcessor.begin(ducking,rate);
        const float next=std::clamp(percent,0.f,100.f)/100.f;
        const unsigned frames=std::max(1u,unsigned(std::lround(rate*.005)));
        const float gain=muted ? 0.f : 1.f;
        if (!valid) {
            returnGain=returnTarget=gain;
            muteLeft=0;
            wet=target=next;
            delay=latency;
            return;
        }
        if (gain!=returnTarget) {
            returnTarget=gain;
            muteLeft=frames;
            returnStep=(gain-returnGain)/frames;
        }
        if (target!=next) {
            target=next;
            rampLeft=frames;
            increment=(target-wet)/frames;
        }
        if (latency!=delay) {
            // AU reports the active board's delay. Fade between read taps
            // instead of splicing two unrelated points in the input.
            oldDelay=delay;
            delay=latency;
            tapFrames=tapLeft=frames;
        }
    }

    // Capture all four returns before writing a possibly in-place host bus.
    // Delay the external key by exactly the same tap as the direct signal.
    void process(std::array<float,4> &frame,float l,float r,float keyL=0,float keyR=0) {
        const float key=std::max(std::isfinite(keyL) ? std::abs(keyL) : 0.f,
                                 std::isfinite(keyR) ? std::abs(keyR) : 0.f);
        advance(l,r,key);
        if (dynamicsProcessor.active()) dynamicsProcessor.process(frame,dry.left,dry.right,dry.key);
        if (returnGain!=1.f) for (auto &v:frame) v*=returnGain;
        if (wet==1.f) return;
        if (!wet) { frame={dry.left,dry.right,0,0}; return; }
        frame[0]=dry.left*(1.f-wet)+frame[0]*wet;
        frame[1]=dry.right*(1.f-wet)+frame[1]*wet;
        frame[2]*=wet;
        frame[3]*=wet;
    }
};

} // namespace relex
