Buffer allFaders(Hosts& h,State& s,bool edit){
 h.write(s);h.start();
 Buffer out(48000);
 uint32_t seed=8847;
 for(int i=0;i<320;++i){
   if(edit&&i<6)h.control(i,(i&1)?.1f:.9f);
   if(edit&&i>=12&&i<18){
      int j=17-i;h.control(j,float((j*31+49)%198+30)/255.f);
   }
   for(int j=0;j<B;++j)for(int ch=0;ch<2;++ch){
      seed=1664525*seed+1013904223;
      h.x.ptr[ch][j]=i>=128&&i<160?(int(seed>>16)-32768)/400000.f:0;
   }
   h.block(B);
   for(int ch=0;ch<2;++ch){
      REQUIRE(!memcmp(h.a.ptr[ch],h.v.ptr[ch],B*sizeof(float)));
      if(i>=128)for(int j=0;j<B;++j){
         int k=(i-128)*B+j;
         if(k<48000)out[k][ch]=h.a.ptr[ch][j];
      }
   }
 }
 if(edit){
    s=h.read();
    for(int j=0;j<6;j++)REQUIRE(s.values[preset][j]==(j*31+49)%198+30);
 }
 h.stop();return out;
}
void joint(Hosts& h,const State& init){

 puts("id\tmode\tbefore\tafter\tdelta_dB\tidentical");
 for(int p=0;p<13;++p)for(int q=0;q<3;++q)@autoreleasepool{
   preset=p;mode=q;
   State s=init;s.program=p;s.quality=q;
   auto live=allFaders(h,s,true);
   auto reload=allFaders(h,s,false);
   double a=energy(live),b=energy(reload);
   REQUIRE(isfinite(a)&&isfinite(b)&&a&&b);
   printf("%s\t%d\t%.10g\t%.10g\t%.6f\t%d\n",programs[p].id,q,a,b,10*log10(b/a),live==reload);
   fflush(stdout);
 }
}
