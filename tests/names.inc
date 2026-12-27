#include "predelay.hpp"
void names(Hosts& h){
 CFArrayRef a=nullptr; UInt32 len=sizeof a;
 OK(AudioUnitGetProperty(h.au,kAudioUnitProperty_FactoryPresets,0,0,&a,&len));
 REQUIRE(a&&CFArrayGetCount(a)==Count);
 IUnitInfo* info=nullptr;OK(h.ctl->queryInterface(IUnitInfo::iid,(void**)&info));
 ProgramListInfo list{};OK(info->getProgramListInfo(0,list));REQUIRE(list.programCount==Count);
 lx::Bank defaults;
 puts("slot\tid\tAU_and_VST3\tVST3_fader_values");
 for(int i=0;i<Count;i++){
   auto entry=static_cast<const AUPreset*>(CFArrayGetValueAtIndex(a,i));
   char au[256];REQUIRE(entry->presetNumber==i);
   REQUIRE(CFStringGetCString(entry->presetName,au,sizeof au,kCFStringEncodingUTF8));
   REQUIRE(!strcmp(au,programs[i].name));
   String128 title{},parameter{};
   OK(info->getProgramName(list.id,i,title));
   OK(h.ctl->getParamStringByValue(0,double(i)/(Count-1),parameter));
   for(size_t j=0;j<=strlen(au);j++)REQUIRE(title[j]==au[j]&&parameter[j]==au[j]);
   printf("%d\t%s\t%s",i+1,programs[i].id,au);

   h.program(i);
   auto s=defaults.snapshot(i);
   for(int k=0;k<programs[i].n;k++){
     auto& c=programs[i].c[k];
     auto id=AudioUnitParameterID(lx::Start+k);
     for(int raw:{c.lo,c.initial,c.hi}){
       float v=lx::Bank::norm(id,i,raw);
       auto expected=lx::units::hostLabel(s,k,lx::Bank::raw(id,i,v));
       OK(h.ctl->getParamStringByValue(id,v,parameter));
       for(size_t j=0;j<=expected.size();j++)REQUIRE(parameter[j]==expected[j]);
       AudioUnitParameterStringFromValue a{id,&v,nullptr};
       UInt32 size=sizeof a;
       OK(AudioUnitGetProperty(h.au,kAudioUnitProperty_ParameterStringFromValue,0,0,&a,&size));
       char text[193];
       REQUIRE(a.outString && CFStringGetCString(a.outString,text,sizeof text,kCFStringEncodingUTF8));
       REQUIRE(expected==text);
       AudioUnitParameterValueFromString read{id,a.outString,0};
       size=sizeof read;
       OK(AudioUnitGetProperty(h.au,kAudioUnitProperty_ParameterValueFromString,0,0,&read,&size));
       CFRelease(a.outString);
       ParamValue parsed=-1;
       OK(h.ctl->getParamValueByString(id,parameter,parsed));
       REQUIRE(lx::Bank::raw(id,i,read.outValue)==lx::Bank::raw(id,i,parsed));
       REQUIRE(lx::units::hostLabel(s,k,lx::Bank::raw(id,i,parsed))==expected);
     }
     if(programs[i].model!=0)continue;
     char expected[128];
     if(k==5)if(auto route=lx::pdl::forId(programs[i].id)){
       for(int x=255;x>=0;x--){
         snprintf(expected,sizeof expected,"PREDELAY %g ms",route->display(x));
         OK(h.ctl->getParamStringByValue(lx::Start+k,double(x)/255,parameter));
         for(size_t j=0;j<=strlen(expected);j++)REQUIRE(parameter[j]==expected[j]);
       }
     }
     printf("\t%s",lx::units::hostLabel(s,k,c.initial).c_str());
   }
   puts("");
 }
 info->release(); CFRelease(a);
}
