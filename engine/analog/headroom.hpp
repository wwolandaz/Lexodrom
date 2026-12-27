#pragma once
#include <cstdint>

namespace relex {
// One byte per channel, low five bits in order 24, 18, 12, 6, 0 dB.
// Keep masks (not bar lengths) so the LARC's held peak stays independent.
inline unsigned larc224Lights(unsigned word) {
    unsigned lights=0;
    for (unsigned i=0;i<5;++i) lights|=((word>>(4+2*i))&1u)<<i;
    return lights;
}

inline unsigned headroomLevel(float adc) {
    return (adc>=16)+(adc>=32)+(adc>=64)+(adc>=128)+(adc>=245);
}

// For meters that supply peaks rather than LED states. Count audio frames,
// independent of the GUI timer and of the host's callback size.
class Headroom {
    struct Channel {
        unsigned level=0, remaining=0;
        unsigned advance(unsigned next,unsigned frames,unsigned hold,unsigned step) {
            while (level>next && frames>=remaining) {
                frames-=remaining;
                --level;
                remaining=step;
            }
            if (next>=level) {
                level=next;
                remaining=hold;
            } else remaining-=frames;
            return (1u<<level)-1u;
        }
    } channels[2];
    uint32_t lights=0;
public:
    uint32_t mask() const { return lights; }
    void advance(float left,float right,unsigned frames,double rate) {
        const unsigned hold=unsigned(rate*.16), step=unsigned(rate*.05);
        lights=channels[0].advance(headroomLevel(left),frames,hold,step)
             | channels[1].advance(headroomLevel(right),frames,hold,step)<<8;
    }
};
}
