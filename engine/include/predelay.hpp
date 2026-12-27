#pragma once
#include <algorithm>
#include <string_view>
namespace lx::pdl {
struct Route {
    std::string_view id;
    int first,second,stride,stop,baseMs;
    bool split=false;
    constexpr int samples(int code) const {return stride*std::clamp(code,0,stop);}
    constexpr double display(int code) const {return baseMs+samples(code)/34.;}
    void apply(int* graph,const int* factory,int code) const {
        const int delay=samples(code);
        graph[first]=factory[first]+delay;
        if(second>=0)graph[second]=factory[second]+delay;
    }
};
inline constexpr Route routes[]={
#define PDL(...) {__VA_ARGS__},
#include "predelay.inc"
#undef PDL
};
inline constexpr const Route* forId(std::string_view id){
    for(const auto &p:routes)if(p.id==id)return &p;
    return nullptr;
}
}
