#pragma once
#include <algorithm>
#include <cmath>
#include "headroom.hpp"
#include "controllers/headroom.hpp"

namespace lx {
// One meter for the native input, after processing the send. Left and right
// share the most heavily driven channel. Overload latches are independent
// of the five lamps, whose top threshold (245/256) is below full scale.
class HeadroomMeter {
public:
 enum : unsigned { ADC=32, DSP=64, DAC=128 };
private:
 relex::Headroom meter;
 rg::Headroom pcm;
 unsigned peak=0,frames=0,adcHold=0,dspHold=0,dacHold=0;
 const unsigned hold;
 const double rate;
 void sample(unsigned value,bool clipped,bool overload=false){
   if(clipped)adcHold=hold;else if(adcHold)--adcHold;
   if(overload)dspHold=hold;else if(dspHold)--dspHold;
   if(dacHold)--dacHold;
   peak=std::max(peak,value);
   if(++frames==128){
     meter.advance(float(peak),0,frames,rate);
     frames=peak=0;
   }
 }
public:
 explicit HeadroomMeter(double native):hold(unsigned(std::lround(native))),rate(native){}
 void mono(int word,bool is70,bool overload=false){
   unsigned code=unsigned(std::abs(word))>>7;
   if(is70){
     pcm.step(word,overload);
     code=unsigned(pcm.read());
   }
   sample(code,word<=-32768||word>=32767,overload);
 }
 void stereo(int l,int r,bool is300){
   const int scale=is300?524288:131072;
   const int ceiling=is300?524272:131068;
   const unsigned level=unsigned(std::max(std::abs(l),std::abs(r)))>>(is300?11:9);
   sample(level,std::min(l,r)<=-scale||std::max(l,r)>=ceiling);
 }
 void wet(int l,int r,int scale,int quantum=1){
   if(std::min(l,r)<=-scale||std::max(l,r)>=scale-quantum)dacHold=hold;
 }
 unsigned mask()const{
   return (meter.mask()&31)|(adcHold?ADC:0u)|(dspHold?DSP:0u)|(dacHold?DAC:0u);
 }
};
}
