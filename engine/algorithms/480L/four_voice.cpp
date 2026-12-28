// Generated from four_voice.dsp by tools/generate.py.
#include "graph.hpp"
namespace rg {
Stereo kernel_480L_four_voice(Dsp &d, uint32_t n, int L, int R) {
    const int acc1 = Dsp::mac18(d.b[(n-d.p[2])&65535], d.p[3], 16, 0);
    const int sum_3 = Dsp::mac18(d.a[(n-d.p[5])&65535], d.p[6], 256, Dsp::mac18(L, d.p[4], 16, 0));
    const int tapA2 = d.a[(n-d.p[0])&65535];
    if (d.p[12]) d.a[(n-d.p[11])&65535] = Dsp::mac18(acc1, d.p[9], 256, sum_3);
    const int sum_6 = Dsp::mac18(R, d.p[7], 16, 0);
    const int sum_7 = Dsp::mac18(d.b[(n-d.p[8])&65535], d.p[10], 256, sum_6);
    const int sum_8 = Dsp::mac18(Dsp::mac18(tapA2, d.p[1], 16, 0), d.p[14], 256, sum_7);
    if (d.p[16]) d.b[(n-d.p[15])&65535] = sum_8;
    const int tapA4 = d.a[(n-d.p[18])&65535];
    if (d.p[21]) d.a[(n-d.p[20])&65535] = Dsp::mac18(d.a[(n-d.p[13])&65535], d.p[17], 256, 0);
    const int tapB4 = d.b[(n-d.p[25])&65535];
    if (d.p[27]) d.b[(n-d.p[26])&65535] = Dsp::mac18(d.b[(n-d.p[19])&65535], d.p[24], 256, 0);
    const int sum_12 = Dsp::mac18(d.a[(n-d.p[23])&65535], d.p[28], 256, 0);
    const int acc7 = Dsp::mac18(Dsp::mac18(tapA4, d.p[22], 256, 0), d.p[31], 256, sum_12);
    const int tapA6 = d.a[(n-d.p[32])&65535];
    if (d.p[35]) d.a[(n-d.p[34])&65535] = acc7;
    const int sum_15 = Dsp::mac18(d.b[(n-d.p[30])&65535], d.p[33], 256, 0);
    const int acc9 = Dsp::mac18(Dsp::mac18(tapB4, d.p[29], 256, 0), d.p[38], 256, sum_15);
    const int tapB6 = d.b[(n-d.p[39])&65535];
    if (d.p[41]) d.b[(n-d.p[40])&65535] = acc9;
    const int sum_17 = Dsp::mac18(tapB6, d.p[43], 256, 0);
    const int acc10 = Dsp::mac18(d.b[(n-d.p[44])&65535], d.p[45], 256, sum_17);
    const int sum_19 = Dsp::mac18(tapA6, d.p[36], 256, 0);
    const int acc11 = Dsp::mac18(d.a[(n-d.p[37])&65535], d.p[42], 256, sum_19);
    const int sum_22 = Dsp::mac18(acc10, d.p[47], 256, Dsp::mac18(acc11, d.p[46], 256, 0));
    if (d.p[50]) d.a[(n-d.p[49])&65535] = sum_22;
    const int sum_24 = Dsp::mac18(acc11, d.p[53], 256, Dsp::mac18(acc10, d.p[48], 256, 0));
    if (d.p[55]) d.b[(n-d.p[54])&65535] = sum_24;
    const int acc12 = Dsp::mac18(L, d.p[51], 256, 0);
    const int acc13 = Dsp::mac18(d.a[(n-d.p[52])&65535], d.p[56], 256, acc12);
    const int acc14 = Dsp::mac18(R, d.p[57], 256, 0);
    const int acc15 = Dsp::mac18(d.b[(n-d.p[58])&65535], d.p[59], 256, acc14);
    const Stereo out{d.s[1], d.s[2]};
    const int nextState1 = d.s[3];
    const int nextState2 = d.s[0];
    d.s[0] = acc15;
    d.s[1] = nextState1;
    d.s[2] = nextState2;
    d.s[3] = acc13;
    return out;
}
} // namespace rg
