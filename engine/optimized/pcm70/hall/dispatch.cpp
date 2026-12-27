#include "graph.hpp"
#ifdef __aarch64__
#include <arm_neon.h>
#endif
namespace rg {
Stereo commonHall(Dsp&,uint32_t,int,int);
namespace {
#include "layout.inc"
static_assert(paramCount>=std::size(mask));
}
bool commonRoutes(const int *p){
#ifdef __aarch64__
    // Four independent chains. Zero on all lanes iff every folded word agrees.
    auto a=vdupq_n_s32(0),b=a,c=a,d=a;
    for(int i=0;i<int(std::size(mask));i+=16){
        auto diff=[&](int j){
            return (vld1q_s32(p+j)^vld1q_s32(expected+j))&vld1q_s32(mask+j);
        };
        a|=diff(i); b|=diff(i+4); c|=diff(i+8); d|=diff(i+12);
    }
    return vmaxvq_u32(vreinterpretq_u32_s32(a|b|c|d))==0;
#else
    for(int i=0;i<int(std::size(mask));i++)if(mask[i]&&p[i]!=expected[i])return false;
    return true;
#endif
}
}
