#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>

namespace relex::tempo {
// The low nibble is a stable division ID in project state. Upper bits
// select Auto (first active tap) or one of six reference taps.
struct Choice {
    uint8_t code=0;
    unsigned division() const { return code&15; }
    unsigned tap() const { return code>>4; }
    static bool valid(unsigned v) { return v<=0x6f && (!v || (v&15)); }
    static constexpr const char *names[]={"Off","1/32","1/16","1/8","1/4","1/2",
        "1/32T","1/16T","1/8T","1/4T","1/2T","1/32.","1/16.","1/8.","1/4.","1/2."};
    double beats() const {
        const unsigned d=division();
        if (!d) return 0;
        return (1u<<((d-1)%5))*(d<=5 ? 1./8 : d<=10 ? 1./12 : 3./16);
    }
    double ms(double bpm) const { return bpm>0 ? 60000.*beats()/bpm : 0; }
};
struct Clock {
    double bpm=0;
    // Note Sync holds the last tempo. MIDI pulses need a live host clock.
    bool available=bpm>0;
    void offer(double value) {
        available=std::isfinite(value) && value>=1 && value<=10000;
        if (available) bpm=value;
    }
};
enum Kind : uint8_t { Send, Delay, Rate, Unavailable, Predelay };
struct Status {
    double bpm=0;
    float milliseconds=0;
    Choice choice{};
    Kind kind=Send;
    uint8_t taps=0,reference=0;
    bool limited=false;
    uint8_t predelayPosition=0;  // effective ADC position, separate from the manual edit
    bool extended=false;
    uint32_t predelayMask=0;  // ROM parameter IDs on the selected 480/300 machine
    bool midiClock=false,clockRunning=false;
    bool syncedPredelay() const { return kind==Predelay && choice.division() && bpm>0; }
};
struct Command { uint32_t engine,machine,code; };

// Each update starts with the unscaled hardware values. One shared limit
// preserves the pattern even if the longest tap runs out of delay memory.
struct Pattern {
    double value[8]{},limit[8]{};
    unsigned reference=0;
    double factor=1;
    double scale(unsigned tap,unsigned count,double target) {
        // Ignore very short chorus offsets when choosing a rhythmic anchor.
        // Selection depends only on the source pattern, never the host BPM.
        double longest=0;
        for (unsigned i=0;i<count;i++) longest=std::max(longest,value[i]);
        if (tap && tap<=count && value[tap-1]>0) reference=tap-1;
        else {
            reference=0;
            while (reference<count && (!value[reference] || value[reference]*4<longest)) ++reference;
        }
        if (reference==count) return 0;
        factor=target/value[reference];
        for (unsigned i=0;i<8;i++) if (value[i]>0 && limit[i]>0)
            factor=std::min(factor,limit[i]/value[i]);
        return factor*value[reference];
    }
};
}
