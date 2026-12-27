#include "predelay.hpp"
void names(Hosts& h){
 CFArrayRef a=nullptr; UInt32 len=sizeof a;
 OK(AudioUnitGetProperty(h.au,kAudioUnitProperty_FactoryPresets,0,0,&a,&len));
 REQUIRE(a&&CFArrayGetCount(a)==Count);
 IUnitInfo* info=nullptr;OK(h.ctl->queryInterface(IUnitInfo::iid,(void**)&info));
 ProgramListInfo list{};OK(info->getProgramListInfo(0,list));REQUIRE(list.programCount==Count);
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
   if(programs[i].model!=0){puts("");continue;}
   h.program(i);
   REQUIRE(programs[i].n==6);
   for(int k=0;k<6;k++){
     auto& c=programs[i].c[k];
     char expected[128];snprintf(expected,sizeof expected,"%s %d",c.name,c.initial);
     if(k==5)if(auto route=lx::pdl::forId(programs[i].id)){
       for(int x=255;x>=0;x--){
         snprintf(expected,sizeof expected,"PREDELAY %g ms",route->display(x));
         OK(h.ctl->getParamStringByValue(lx::Start+k,double(x)/255,parameter));
         for(size_t j=0;j<=strlen(expected);j++)REQUIRE(parameter[j]==expected[j]);
       }
     }
     OK(h.ctl->getParamStringByValue(lx::Start+k,double(c.initial-c.lo)/(c.hi-c.lo),parameter));
     for(size_t j=0;j<=strlen(expected);j++)REQUIRE(parameter[j]==expected[j]);
     printf("\t%s",expected);
   }
   puts("");
 }
 info->release(); CFRelease(a);
}
