// 480L/glide
// Задержки со скольжением. Два соседних чтения и дробный вес образуют интерполятор.
// Один вызов вычисляет кадр n. В d.p лежат параметры, в d.s сохраняются межкадровые значения.
// Кольцевая память — d.a и d.b. Порядок чтения, записи и округления влияет на результат.
// Файлы пресетов в presets/480L/
//   480-142.hpp, 480-143.hpp
#include "graph.hpp"
namespace rg {
Stereo kernel_480L_glide(Dsp &d,uint32_t n,int L,int R){
    if(d.p[1])d.b[(n-d.p[0])&65535]=d.s[0];
    const int v0=d.a[(n-d.p[2])&65535];
    const int v1=d.a[(n-d.p[4])&65535];
    const int v2=Dsp::mac18(v0,d.p[6],(256),v1);
    const int v3=Dsp::mac18(v0,d.p[8],(128),v2);
    const int v4=Dsp::mac18(v3,d.p[10],(256),v0);
    if(d.p[13])d.a[(n-d.p[12])&65535]=v4;
    const int v5=d.b[(n-d.p[3])&65535];
    const int v6=d.b[(n-d.p[5])&65535];
    const int v7=Dsp::mac18(v5,d.p[7],(256),v6);
    const int v8=Dsp::mac18(v5,d.p[9],(128),v7);
    const int v9=Dsp::mac18(v8,d.p[11],(256),v5);
    if(d.p[15])d.b[(n-d.p[14])&65535]=v9;
    const int v10=Dsp::mac18(d.s[3],d.p[30],(16),(0));
    const int v11=d.b[(n-d.p[17])&65535];
    const int v12=d.b[(n-d.p[25])&65535];
    if(d.p[32])d.b[(n-d.p[31])&65535]=v10;
    const int v13=Dsp::mac18(L,d.p[36],(16),(0));
    const int v14=d.a[(n-d.p[16])&65535];
    const int v15=d.a[(n-d.p[24])&65535];
    const int v16=d.a[(n-d.p[33])&65535];
    if(d.p[39])d.a[(n-d.p[38])&65535]=v13;
    const int v17=d.a[(n-d.p[43])&65535];
    const int v18=d.a[(n-d.p[40])&65535];
    const int v19=Dsp::mac18(v18,d.p[42],(256),(0));
    const int v20=Dsp::mac18(v17,d.p[46],(256),v19);
    if(d.p[49])d.a[(n-d.p[48])&65535]=v20;
    const int v21=d.b[(n-d.p[45])&65535];
    const int v22=d.b[(n-d.p[41])&65535];
    const int v23=Dsp::mac18(v22,d.p[44],(256),(0));
    const int v24=Dsp::mac18(v21,d.p[47],(256),v23);
    const int v25=d.b[(n-d.p[35])&65535];
    if(d.p[51])d.b[(n-d.p[50])&65535]=v24;
    const int v26=Dsp::mac18(v25,d.p[37],(16),(0));
    const int v27=Dsp::mac18(v20,d.p[52],(256),L);
    const int v28=Dsp::mac18(v20,d.p[54],(16),v27);
    const int v29=Dsp::mac18(v26,d.p[57],(256),v28);
    if(d.p[60])d.a[(n-d.p[59])&65535]=v29;
    if(d.p[62])d.a[(n-d.p[61])&65535]=v29;
    const int v30=Dsp::mac18(v16,d.p[34],(16),(0));
    const int v31=Dsp::mac18(v24,d.p[53],(256),R);
    const int v32=Dsp::mac18(v24,d.p[55],(16),v31);
    const int v33=Dsp::mac18(v24,d.p[56],(16),v32);
    const int v34=Dsp::mac18(v24,d.p[58],(16),v33);
    const int v35=Dsp::mac18(v30,d.p[63],(256),v34);
    if(d.p[65])d.b[(n-d.p[64])&65535]=v35;
    const int v36=Dsp::mac18(v14,d.p[18],(256),(0));
    const int v37=Dsp::mac18(v11,d.p[19],(256),(0));
    const int v38=Dsp::mac18(v4,d.p[20],(16),v36);
    const int v39=Dsp::mac18(v4,d.p[21],(16),v38);
    const int v40=Dsp::mac18(v14,d.p[22],(256),v37);
    const int v41=Dsp::mac18(v11,d.p[23],(256),v39);
    const int v42=Dsp::mac18(v15,d.p[26],(256),(0));
    const int v43=Dsp::mac18(v12,d.p[27],(256),(0));
    const int v44=Dsp::mac18(v41,d.p[28],(256),v42);
    const int v45=Dsp::mac18(v40,d.p[29],(256),v43);
    const Stereo out{d.s[1],d.s[2]};
    const int t0=v35;
    const int t1=v44;
    const int t2=v45;
    const int t3=R;
    d.s[0]=t0;
    d.s[1]=t1;
    d.s[2]=t2;
    d.s[3]=t3;
    return out;
}
}
