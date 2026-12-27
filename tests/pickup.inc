// Measure the same final fader value reached directly, after travelling to
// the other end, and by reloading the serialized state into a fresh processor.
using Buffer=vector<array<float,2>>;
static Buffer stepResponse(Hosts& h,State& s,int j,int path,int end){
 h.write(s);h.start();
 Buffer r(preset<13?48000:preset==38?240000:72000);unsigned seed=getenv("PROBE_SEED")?atoi(getenv("PROBE_SEED")):76021;
 const int start=getenv("PROBE_START")?atoi(getenv("PROBE_START")):24576;
 for(int i=0;i<start+int(r.size());i+=B){
   if(path==2&&i==0)h.control(j,preset<13?(end?0.f:1.f):(end?.25f:.75f));
   if((path==1||path==2)&&i==8192)h.control(j,preset<13?float(end):(end?.75f:.25f));
   int n=min(B,start+int(r.size())-i);
   for(int k=0;k<n;k++){
     seed=seed*1664525+1013904223;
     float x=i+k>=start&&i+k<start+8192?(int(seed>>16)-32768)/400000.f:0;
     h.x.ptr[0][k]=h.x.ptr[1][k]=x;
   }
   h.block(n);
   for(int ch=0;ch<2;ch++){
     REQUIRE(!memcmp(h.a.ptr[ch],h.v.ptr[ch],n*sizeof(float)));
     if(i>=start)for(int k=0;k<n;k++)r[i-start+k][ch]=h.a.ptr[ch][k];
   }
 }
 if(path==2)s=h.read();
 h.stop();return r;
}
double energy(const Buffer& r){
 double e=0;for(auto& f:r)for(double v:f)e+=v*v;return e;
}
bool same(const Buffer& a,const Buffer& b){return a==b;}
void pickup(Hosts& h,State initial,int from,int stride){
 mode=0;
 for(int p=from;p<13;p+=stride)@autoreleasepool{
    preset=p;initial.program=p;
    auto base=stepResponse(h,initial,0,0,0);
    for(int j=0;j<6;j++)for(int end:{0,1}){
       State s=initial;
       auto direct=stepResponse(h,s,j,1,end);
       auto via=stepResponse(h,s,j,2,end);
       REQUIRE(s.values[p][j]==end*255);
       auto reload=stepResponse(h,s,j,3,end);
       printf("%s\t%d\t%d\t%d\t%d\t%d\t%d\t%.8g\t%.8g\t%.8g\t%.8g\t%.5f\n",programs[p].id,j+1,end*255,same(base,direct),same(base,via),same(base,reload),same(direct,reload),energy(base),energy(direct),energy(via),energy(reload),10*log10(energy(reload)/energy(via)));fflush(stdout);
    }
 }
}
void recall(Hosts& h,State initial,int from,int stride){
 mode=0;
 for(int p=13+from;p<Count;p+=stride)@autoreleasepool{
    preset=p;initial.program=p;
    const auto& pr=programs[p];
    int j=selectControl(p);
    if(j==5&&pr.model==3&&pr.c[6].initial==99&&string_view(pr.c[5].name).starts_with("LEFT DELAY"))j=17;
    State s=initial;
    int end=pr.c[j].initial<(pr.c[j].hi+pr.c[j].lo)/2;
    auto via=stepResponse(h,s,j,2,end);
    auto reload=stepResponse(h,s,j,3,end);
    double a=energy(via),b=energy(reload);
    printf("%s\t%d\t%d\t%d\t%.10g\t%.10g\t%.6f\n",pr.id,j+1,s.values[p][j],same(via,reload),a,b,(a&&b)?10*log10(b/a):NAN);
    fflush(stdout);
 }
}
