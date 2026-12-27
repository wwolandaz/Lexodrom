#pragma once
#include "graph.hpp"

namespace rg::fast423 {
// For m=|g| the partial products have the same sign. With a bounded
// accumulator, the last rail therefore subsumes both intermediate rails.
// The hardware shifts half and quarter terms independently. floor(m*x/4)
// overcounts by one exactly when m and x both end with the bits 11.
inline int mix(int acc,int x,int g){
    const int m=std::abs(g);
    const int64_t q=(int64_t(m)*x>>2)-int((m&x&3)==3);
    return int(std::clamp<int64_t>(acc+(g<0?-q:q),-262144,262143));
}
// Constant gains are reduced to immediate shifts/adds by the compiler.
// The generator only omits a rail when both endpoints are in range.
template<int G,bool clip> inline int fixed(int acc,int x){
    constexpr int m=G<0?-G:G;
    const int v=(m/4)*x+((m&2)?x>>1:0)+((m&1)?x>>2:0);
    const int sum=acc+(G<0?-v:v);
    if constexpr(clip)return std::clamp(sum,-262144,262143);
    return sum;
}
}
