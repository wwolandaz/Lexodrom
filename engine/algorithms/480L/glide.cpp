// Generated from glide.dsp by tools/generate.py.
#include "graph.hpp"
namespace rg {
Stereo kernel_480L_glide(Dsp &d, uint32_t n, int L, int R) {
    if (d.p[1]) d.b[(n-d.p[0])&65535] = d.s[0];
    const int tapA1 = d.a[(n-d.p[2])&65535];
    const int sum_1 = Dsp::mac18(tapA1, d.p[6], 256, d.a[(n-d.p[4])&65535]);
    const int acc1 = Dsp::mac18(Dsp::mac18(tapA1, d.p[8], 128, sum_1), d.p[10], 256, tapA1);
    if (d.p[13]) d.a[(n-d.p[12])&65535] = acc1;
    const int tapB1 = d.b[(n-d.p[3])&65535];
    const int sum_4 = Dsp::mac18(tapB1, d.p[7], 256, d.b[(n-d.p[5])&65535]);
    const int acc2 = Dsp::mac18(Dsp::mac18(tapB1, d.p[9], 128, sum_4), d.p[11], 256, tapB1);
    if (d.p[15]) d.b[(n-d.p[14])&65535] = acc2;
    const int tapB3 = d.b[(n-d.p[17])&65535];
    const int tapB4 = d.b[(n-d.p[25])&65535];
    if (d.p[32]) d.b[(n-d.p[31])&65535] = Dsp::mac18(d.s[3], d.p[30], 16, 0);
    const int tapA3 = d.a[(n-d.p[16])&65535];
    const int tapA4 = d.a[(n-d.p[24])&65535];
    const int tapA5 = d.a[(n-d.p[33])&65535];
    if (d.p[39]) d.a[(n-d.p[38])&65535] = Dsp::mac18(L, d.p[36], 16, 0);
    const int sum_9 = Dsp::mac18(d.a[(n-d.p[40])&65535], d.p[42], 256, 0);
    const int acc5 = Dsp::mac18(d.a[(n-d.p[43])&65535], d.p[46], 256, sum_9);
    if (d.p[49]) d.a[(n-d.p[48])&65535] = acc5;
    const int sum_11 = Dsp::mac18(d.b[(n-d.p[41])&65535], d.p[44], 256, 0);
    const int acc6 = Dsp::mac18(d.b[(n-d.p[45])&65535], d.p[47], 256, sum_11);
    const int tapB7 = d.b[(n-d.p[35])&65535];
    if (d.p[51]) d.b[(n-d.p[50])&65535] = acc6;
    const int sum_15 = Dsp::mac18(acc5, d.p[54], 16, Dsp::mac18(acc5, d.p[52], 256, L));
    const int acc8 = Dsp::mac18(Dsp::mac18(tapB7, d.p[37], 16, 0), d.p[57], 256, sum_15);
    if (d.p[60]) d.a[(n-d.p[59])&65535] = acc8;
    if (d.p[62]) d.a[(n-d.p[61])&65535] = acc8;
    const int sum_19 = Dsp::mac18(acc6, d.p[55], 16, Dsp::mac18(acc6, d.p[53], 256, R));
    const int sum_21 = Dsp::mac18(acc6, d.p[58], 16, Dsp::mac18(acc6, d.p[56], 16, sum_19));
    const int acc11 = Dsp::mac18(Dsp::mac18(tapA5, d.p[34], 16, 0), d.p[63], 256, sum_21);
    if (d.p[65]) d.b[(n-d.p[64])&65535] = acc11;
    const int sum_25 = Dsp::mac18(acc1, d.p[20], 16, Dsp::mac18(tapA3, d.p[18], 256, 0));
    const int acc15 = Dsp::mac18(tapA3, d.p[22], 256, Dsp::mac18(tapB3, d.p[19], 256, 0));
    const int acc16 = Dsp::mac18(tapB3, d.p[23], 256, Dsp::mac18(acc1, d.p[21], 16, sum_25));
    const int acc19 = Dsp::mac18(acc16, d.p[28], 256, Dsp::mac18(tapA4, d.p[26], 256, 0));
    const int acc20 = Dsp::mac18(acc15, d.p[29], 256, Dsp::mac18(tapB4, d.p[27], 256, 0));
    const Stereo out{d.s[1], d.s[2]};
    d.s[0] = acc11;
    d.s[1] = acc19;
    d.s[2] = acc20;
    d.s[3] = R;
    return out;
}
} // namespace rg
