#include "graph.hpp"
#ifdef __aarch64__
#include <arm_neon.h>
#endif
namespace rg {
namespace delay_layout {
#include "delay.inc"
}
namespace mod_delay_layout {
#include "mod_delay.inc"
}
namespace six_voice_layout {
#include "six_voice.inc"
}
namespace cascade_layout {
#include "cascade.inc"
}
// Equality of every folded word, not a hash. Padded lanes are ignored.
template<size_t N>
static bool matches(const int* p,const int (&expected)[N],const int (&mask)[N]){
    static_assert(N<=paramCount && N%16==0);
#ifdef __aarch64__
    auto a=vdupq_n_s32(0),b=a,c=a,d=a;
    for(size_t i=0;i<N;i+=16){
        auto delta=[&](int j){
            return (vld1q_s32(p+j)^vld1q_s32(expected+j))&vld1q_s32(mask+j);
        };
        a|=delta(i); b|=delta(i+4); c|=delta(i+8); d|=delta(i+12);
    }
    return vmaxvq_u32(vreinterpretq_u32_s32(a|b|c|d))==0;
#else
    for(size_t i=0;i<N;++i)if(mask[i] && p[i]!=expected[i])return false;
    return true;
#endif
}
bool delayRoutes(const int* p){return matches(p,delay_layout::expected,delay_layout::mask);}
bool mod_delayRoutes(const int* p){return matches(p,mod_delay_layout::expected,mod_delay_layout::mask);}
bool six_voiceRoutes(const int* p){return matches(p,six_voice_layout::expected,six_voice_layout::mask);}
bool cascadeRoutes(const int* p){return matches(p,cascade_layout::expected,cascade_layout::mask);}
}
