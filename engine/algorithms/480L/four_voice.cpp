// 480L/four_voice
// Четыре голоса задержки. Сигнал собирается из двух банков кольцевой памяти.
// Один вызов вычисляет кадр n. В d.p лежат параметры, в d.s сохраняются межкадровые значения.
// Кольцевая память — d.a и d.b. Порядок чтения, записи и округления влияет на результат.
// Файлы пресетов в presets/480L/
//   480-51.hpp, 480-52.hpp, 480-53.hpp, 480-54.hpp, 480-55.hpp
//   480-56.hpp, 480-57.hpp, 480-58.hpp, 480-59.hpp, 480-60.hpp
#include "graph.hpp"
namespace rg {
Stereo kernel_480L_four_voice(Dsp &d,uint32_t n,int L,int R){
    const int v0=d.b[(n-d.p[2])&65535];
    const int v1=Dsp::mac18(v0,d.p[3],(16),(0));
    const int v2=d.a[(n-d.p[5])&65535];
    const int v3=Dsp::mac18(L,d.p[4],(16),(0));
    const int v4=Dsp::mac18(v2,d.p[6],(256),v3);
    const int v5=Dsp::mac18(v1,d.p[9],(256),v4);
    const int v6=d.a[(n-d.p[0])&65535];
    if(d.p[12])d.a[(n-d.p[11])&65535]=v5;
    const int v7=Dsp::mac18(v6,d.p[1],(16),(0));
    const int v8=d.b[(n-d.p[8])&65535];
    const int v9=Dsp::mac18(R,d.p[7],(16),(0));
    const int v10=Dsp::mac18(v8,d.p[10],(256),v9);
    const int v11=Dsp::mac18(v7,d.p[14],(256),v10);
    if(d.p[16])d.b[(n-d.p[15])&65535]=v11;
    const int v12=d.a[(n-d.p[13])&65535];
    const int v13=Dsp::mac18(v12,d.p[17],(256),(0));
    const int v14=d.a[(n-d.p[18])&65535];
    if(d.p[21])d.a[(n-d.p[20])&65535]=v13;
    const int v15=d.b[(n-d.p[19])&65535];
    const int v16=Dsp::mac18(v15,d.p[24],(256),(0));
    const int v17=d.b[(n-d.p[25])&65535];
    if(d.p[27])d.b[(n-d.p[26])&65535]=v16;
    const int v18=Dsp::mac18(v14,d.p[22],(256),(0));
    const int v19=d.a[(n-d.p[23])&65535];
    const int v20=Dsp::mac18(v19,d.p[28],(256),(0));
    const int v21=Dsp::mac18(v18,d.p[31],(256),v20);
    const int v22=d.a[(n-d.p[32])&65535];
    if(d.p[35])d.a[(n-d.p[34])&65535]=v21;
    const int v23=Dsp::mac18(v17,d.p[29],(256),(0));
    const int v24=d.b[(n-d.p[30])&65535];
    const int v25=Dsp::mac18(v24,d.p[33],(256),(0));
    const int v26=Dsp::mac18(v23,d.p[38],(256),v25);
    const int v27=d.b[(n-d.p[39])&65535];
    if(d.p[41])d.b[(n-d.p[40])&65535]=v26;
    const int v28=d.b[(n-d.p[44])&65535];
    const int v29=Dsp::mac18(v27,d.p[43],(256),(0));
    const int v30=Dsp::mac18(v28,d.p[45],(256),v29);
    const int v31=d.a[(n-d.p[37])&65535];
    const int v32=Dsp::mac18(v22,d.p[36],(256),(0));
    const int v33=Dsp::mac18(v31,d.p[42],(256),v32);
    const int v34=Dsp::mac18(v33,d.p[46],(256),(0));
    const int v35=Dsp::mac18(v30,d.p[47],(256),v34);
    if(d.p[50])d.a[(n-d.p[49])&65535]=v35;
    const int v36=Dsp::mac18(v30,d.p[48],(256),(0));
    const int v37=Dsp::mac18(v33,d.p[53],(256),v36);
    if(d.p[55])d.b[(n-d.p[54])&65535]=v37;
    const int v38=Dsp::mac18(L,d.p[51],(256),(0));
    const int v39=d.a[(n-d.p[52])&65535];
    const int v40=Dsp::mac18(v39,d.p[56],(256),v38);
    const int v41=Dsp::mac18(R,d.p[57],(256),(0));
    const int v42=d.b[(n-d.p[58])&65535];
    const int v43=Dsp::mac18(v42,d.p[59],(256),v41);
    const Stereo out{d.s[1],d.s[2]};
    const int t0=v43;
    const int t1=d.s[3];
    const int t2=d.s[0];
    const int t3=v40;
    d.s[0]=t0;
    d.s[1]=t1;
    d.s[2]=t2;
    d.s[3]=t3;
    return out;
}
}
