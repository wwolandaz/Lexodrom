#include "decay224.hpp"
namespace rg {
// The DSP scanner remains responsible for movement and for the reference API.
// A virtual fader supplies a value directly. Evaluate the same coefficient
// writes without advancing the scanner or sending a synthetic gesture.
void Vintage::absolute224(int* out,const int* values,const int* defaults) {
    if(spec->route.law==MidRoute::Level){
        for(int key=0;key<6;++key){
            if(values[key]==defaults[key])continue;
            const auto edge=spec->route.output[key].parameter;
            for(int k=0;k<spec->count;++k)out[edge+k]=values[key]/4;
        }
        return;
    }
    if(values[0]==defaults[0]&&values[1]==defaults[1])return;
    Vintage work=*this;
    work.waiting=0;
    work.code=values[0];work.mid=values[1];
    if(values[1]!=defaults[1]){
        work.previousMid=spec->mid;
        work.applyMid(0,0);
        for(int i=0;i<work.waiting;i++){
            const auto& u=work.pending[i];
            out[u.parameter]=u.value;
        }
    }
    if(values[0]!=defaults[0]){
        const int channels=spec->count-12;
        for(int i=0;i<channels;++i)out[spec->gain[i].parameter]=decay224::difference(work.code,work.mid);
        for(int i=0;i<4;i++){
            const int g=work.sectionGain(i);
            const auto* e=spec->gain+channels+3*i;
            out[e[0].parameter]=g;out[e[1].parameter]=32-g*g/32;out[e[2].parameter]=-g;
        }
    }
}
void Group224::absolute224(int* out,const int* values,const int* defaults){
    const int a=spec->sliders[0].key,b=spec->sliders[1].key;
    if(count==6){
        // Program 0C F3 controls the free-running walk. Retain the current
        // heads, direction sequence and phase when the rate changes.
        const int v=values[2]/8;
        const int nextStep=std::max(1,v-15),nextDivider=std::max(1,17-v);
        if(step!=nextStep||divider!=nextDivider){
            step=nextStep;divider=nextDivider;wait=std::min(wait,divider);
        }
    }
    if(values[a]==defaults[a]&&values[b]==defaults[b])return;
    Group224 work;
    work.count=count;work.spec=spec;work.first=false;
    work.bass=values[a];work.mid=values[b];
    // No scan is scheduled. Select the coefficient-writing branch of gains()
    // once for each changed axis and commit the last write to each edge.
    work.live.scan=12000;
    work.band=&work.live;
    for(int axis=0;axis<2;++axis){
        const int key=axis?b:a;
        if(values[key]==defaults[key])continue;
        work.active=axis;work.position=values[key];
        work.used=0;work.gains(0);
        for(int i=0;i<work.used;++i)out[work.queue[i].edge]=work.queue[i].value;
    }
}
}
void lx_absolute224(rd_engine* unit,const int* values,const int* defaults,const int* previous){
    const auto& pr=unit->preset;
    auto& m=*unit->motion;
    auto* p=unit->dsp.p;
    // Clock-only controls retain the original service timing.
    for(int i=0;i<6;++i){
        const auto& field=pr.panel->fields[i];
        if(previous[i]!=values[i]&&(field.route==rg::Controller||
                (pr.movement->pairCount==6&&(i<2||i==5))))
            rd_set(unit,field.info.key,values[i]);
    }
    // Rebuild only control-owned words from the factory patch. Delay memory,
    // filter history and each moving tap's four live words stay intact.
    int result[128];
    const int n=int(pr.info.edge_count);
    if(n>128)return;
    std::copy_n(pr.initial,n,result);
    if(pr.vintage)m.vintage.absolute224(result,values,defaults);
    else m.group.absolute224(result,values,defaults);
    for(int i=0;i<6;++i){
        auto tone=pr.panel->fields[i].tone;
        if(tone&&values[i]!=defaults[i])
            for(auto term:tone->terms)result[term.edge]=term.sign*rg::tone224::gain(term.shape,values[i]);
    }
    if(auto v=pr.vintage){
        for(int i=0;i<v->heads*4;++i){
            int e=v->motion[i].parameter;result[e]=p[e];
        }
    }else{
        for(int i=0;i<pr.movement->pairCount;++i){
            int e=pr.movement->group->heads[i].edge;
            std::copy_n(p+e,4,result+e);
        }
    }
    // Re-evaluate after every control rebuild, including edits to F1–F5.
    if(unit->predelay)unit->predelay->apply(result,pr.initial,values[5]);
    std::copy_n(result,n,p);
}
