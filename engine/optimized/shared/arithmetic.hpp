#pragma once
#include "graph.hpp"
#include <bit>
#include <iterator>
#if defined(__aarch64__)
#include <arm_neon.h>
#endif
namespace rg::fast422 {
// Inputs up to 2^20, ring and register values bounded by those inputs or
// native saturation. The route check also bounds every multiplier to
// [-1024,1023], so all products and accumulations fit in a signed int32.
inline int mac18(int x,int gain,int scale,int acc){
    // The reference kernel rounds down, including negative non-integer products.
    return Dsp::clip18(((x*gain)>>std::countr_zero(unsigned(scale)))+acc);
}
// A fixed lane must match exactly. A live gain is shifted up by 1024,
// then checked for any bit above bit 10. All other lanes are ignored.
// Use unsigned arithmetic so even out-of-contract values are well-defined.
template<size_t N>
inline bool matches(const int* p,const int (&origin)[N],const int (&mask)[N]){
    static_assert(N%16==0 && N<=paramCount);
#if defined(__aarch64__)
    auto a=vdupq_n_u32(0),b=a,c=a,d=a;
    auto load=[](const int* x){return vreinterpretq_u32_s32(vld1q_s32(x));};
    auto delta=[&](int i){return (load(p+i)-load(origin+i))&load(mask+i);};
    for(int i=0;i<int(N);i+=16){
        a|=delta(i); b|=delta(i+4); c|=delta(i+8); d|=delta(i+12);
    }
    return vmaxvq_u32(a|b|c|d)==0;
#else
    for(size_t i=0;i<N;i++)
        if((unsigned(p[i])-unsigned(origin[i]))&unsigned(mask[i]))return false;
    return true;
#endif
}
#ifdef TRACE_ROUTES
void miss(const char*,const int*,const int*,const int*,int);
#endif
}
