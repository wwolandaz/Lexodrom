Stereo kernel_480L_multitap(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_multitap(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        0,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,
        -1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,
        -1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,
        -1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,65004,65004,-1024,0,
        -1024,-1024,0,-1024,65003,1,-1024,-1024,65003,1,16,-1024,-1024,39000,1,-1024,
        65005,-1024,-1024,-1024,0,65005,65004,1,-1024,39000,1,255,65007,0,-1024,-1024,
        -1024,65004,1,65006,1,255,65007,255,64059,-1024,-1024,-1024,65006,1,64000,1,
        255,64041,-1024,64248,-1024,-1024,64000,1,64060,1,-1024,64191,-1024,64752,64060,-1024,
        64041,1,-1024,64060,1,64249,1,-1024,64606,-1024,0,64249,-1024,64191,1,-1024,
        0,64249,1,65535,1,-1024,0,-1024,0,-1024,0,-1024,0,0,1,-1024,
        0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,
        -2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,
        -2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,
        -2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-1,-1,-2048,0,
        -2048,-2048,0,-2048,-1,-1,-2048,-2048,-1,-1,-1,-2048,-2048,-1,-1,-2048,
        -1,-2048,-2048,-2048,-1,-1,-1,-1,-2048,-1,-1,-1,-1,-1,-2048,-2048,
        -2048,-1,-1,-1,-1,-1,-1,-1,-1,-2048,-2048,-2048,-1,-1,-1,-1,
        -1,-1,-2048,-1,-2048,-2048,-1,-1,-1,-1,-2048,-1,-2048,-1,-1,-2048,
        -1,-1,-2048,-1,-1,-1,-1,-2048,-1,-2048,0,-1,-2048,-1,-1,-2048,
        0,-1,-1,-1,-1,-2048,0,-2048,0,-2048,0,-2048,0,-1,-1,-2048,
        0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,0,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_multitap",d.p,origin,mask,171);
#endif
        return kernel_480L_multitap(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    const unsigned magnitude=unsigned(d.p[0]<0?-d.p[0]:d.p[0]);
    const unsigned low=n?unsigned(d.s[6]):(magnitude&31);
    const int gain=(d.p[0]>0?1:-1)*int((magnitude&224)|low);
    d.s[6] = int(magnitude&31);
    const int sum_1 = fast422::mac18(d.s[1], d.p[2], 256, d.s[0]);
    const int sum_2 = fast422::mac18(a[(n-d.p[3])&65535], d.p[6], 256, sum_1);
    const int acc1 = fast422::mac18(a[(n-d.p[7])&65535], d.p[10], 256, sum_2);
    const int sum_4 = fast422::mac18(a[(n-d.p[11])&65535], d.p[14], 256, acc1);
    const int sum_5 = fast422::mac18(a[(n-d.p[15])&65535], d.p[18], 256, sum_4);
    const int acc2 = fast422::mac18(a[(n-d.p[19])&65535], d.p[22], 256, sum_5);
    const int sum_7 = fast422::mac18(a[(n-d.p[23])&65535], d.p[26], 256, acc2);
    const int sum_8 = fast422::mac18(a[(n-d.p[27])&65535], d.p[30], 256, sum_7);
    const int acc3 = fast422::mac18(a[(n-d.p[31])&65535], d.p[34], 256, sum_8);
    const int sum_10 = fast422::mac18(a[(n-d.p[35])&65535], d.p[38], 256, acc3);
    const int sum_11 = fast422::mac18(a[(n-d.p[39])&65535], d.p[42], 256, sum_10);
    const int acc4 = fast422::mac18(a[(n-d.p[43])&65535], d.p[46], 256, sum_11);
    const int sum_13 = fast422::mac18(a[(n-d.p[47])&65535], d.p[50], 256, acc4);
    const int sum_14 = fast422::mac18(a[(n-d.p[51])&65535], d.p[54], 256, sum_13);
    const int acc5 = fast422::mac18(a[(n-d.p[55])&65535], d.p[58], 256, sum_14);
    const int sum_16 = fast422::mac18(a[(n-d.p[59])&65535], d.p[64], 256, 0);
    const int tapA16 = a[(n-65004)&65535];
    a[(n-65003)&65535] = fast422::mac18(acc5, d.p[67], 256, sum_16);
    const int sum_18 = fast422::mac18(d.s[3], gain, 256, d.s[2]);
    const int sum_19 = fast422::mac18(b[(n-d.p[1])&65535], d.p[4], 256, sum_18);
    const int acc7 = fast422::mac18(b[(n-d.p[5])&65535], d.p[8], 256, sum_19);
    const int sum_21 = fast422::mac18(b[(n-d.p[9])&65535], d.p[12], 256, acc7);
    const int sum_22 = fast422::mac18(b[(n-d.p[13])&65535], d.p[16], 256, sum_21);
    const int acc8 = fast422::mac18(b[(n-d.p[17])&65535], d.p[20], 256, sum_22);
    const int sum_24 = fast422::mac18(b[(n-d.p[21])&65535], d.p[24], 256, acc8);
    const int sum_25 = fast422::mac18(b[(n-d.p[25])&65535], d.p[28], 256, sum_24);
    const int acc9 = fast422::mac18(b[(n-d.p[29])&65535], d.p[32], 256, sum_25);
    const int sum_27 = fast422::mac18(b[(n-d.p[33])&65535], d.p[36], 256, acc9);
    const int sum_28 = fast422::mac18(b[(n-d.p[37])&65535], d.p[40], 256, sum_27);
    const int acc10 = fast422::mac18(b[(n-d.p[41])&65535], d.p[44], 256, sum_28);
    const int sum_30 = fast422::mac18(b[(n-d.p[45])&65535], d.p[48], 256, acc10);
    const int sum_31 = fast422::mac18(b[(n-d.p[49])&65535], d.p[52], 256, sum_30);
    const int acc11 = fast422::mac18(b[(n-d.p[53])&65535], d.p[56], 256, sum_31);
    const int sum_33 = fast422::mac18(b[(n-d.p[57])&65535], d.p[62], 256, acc11);
    const int acc12 = fast422::mac18(b[(n-d.p[63])&65535], d.p[65], 256, sum_33);
    const int sum_35 = fast422::mac18(b[(n-d.p[66])&65535], d.p[70], 256, 0);
    const int tapB18 = b[(n-65004)&65535];
    b[(n-65003)&65535] = fast422::mac18(acc12, d.p[71], 256, sum_35);
    a[(n-39000)&65535] = fast422::mac18(L, 16, 16, 0);
    const int acc14 = fast422::mac18(R, d.p[79], 256, fast422::mac18(L, d.p[75], 256, 0));
    const int sum_40 = fast422::mac18(a[(n-65005)&65535], d.p[82], 16, 0);
    const int acc15 = fast422::mac18(acc14, d.p[83], 16, sum_40);
    a[(n-65004)&65535] = acc15;
    const int tapB19 = b[(n-65005)&65535];
    b[(n-39000)&65535] = Dsp::clip18(R);
    const int acc17 = fast422::mac18(R, d.p[81], 256, fast422::mac18(L, d.p[76], 256, 0));
    const int acc18 = fast422::mac18(acc17, d.p[95], 16, fast422::mac18(tapB19, d.p[88], 16, 0));
    b[(n-65004)&65535] = acc18;
    const int acc19 = fast422::mac18(acc14, 255, 256, acc15);
    const int sum_49 = fast422::mac18(a[(n-65007)&65535], d.p[94], 16, 0);
    const int acc20 = fast422::mac18(acc19, d.p[96], 16, sum_49);
    a[(n-65006)&65535] = acc20;
    const int acc21 = fast422::mac18(acc17, 255, 256, acc18);
    const int sum_52 = fast422::mac18(b[(n-65007)&65535], d.p[105], 16, 0);
    const int acc22 = fast422::mac18(acc21, d.p[106], 16, sum_52);
    b[(n-65006)&65535] = acc22;
    const int tapA19 = a[(n-64059)&65535];
    const int acc23 = fast422::mac18(tapA19, d.p[107], 128, fast422::mac18(acc19, 255, 256, acc20));
    a[(n-64000)&65535] = acc23;
    const int tapB21 = b[(n-64041)&65535];
    const int acc24 = fast422::mac18(tapB21, d.p[116], 128, fast422::mac18(acc21, 255, 256, acc22));
    b[(n-64000)&65535] = acc24;
    const int tapA20 = a[(n-64248)&65535];
    const int acc25 = fast422::mac18(tapA20, d.p[117], 128, fast422::mac18(acc23, d.p[114], 256, tapA19));
    a[(n-64060)&65535] = acc25;
    const int tapB22 = b[(n-64191)&65535];
    const int tapB23 = b[(n-64060)&65535];
    b[(n-64041)&65535] = fast422::mac18(acc24, d.p[122], 256, tapB21);
    const int acc27 = fast422::mac18(tapB22, d.p[127], 128, tapB23);
    b[(n-64060)&65535] = acc27;
    const int tapA21 = a[(n-64752)&65535];
    const int sum_62 = fast422::mac18(acc25, d.p[124], 256, tapA20);
    const int acc28 = fast422::mac18(tapA21, d.p[130], 128, sum_62);
    a[(n-64249)&65535] = acc28;
    const int tapB24 = b[(n-64606)&65535];
    const int tapB25 = b[(n-64249)&65535];
    b[(n-64191)&65535] = fast422::mac18(acc27, d.p[135], 256, tapB22);
    const int acc30 = fast422::mac18(tapB24, d.p[140], 128, tapB25);
    b[(n-64249)&65535] = acc30;
    const int sum_66 = fast422::mac18(acc28, d.p[137], 256, tapA21);
    const int tapA23 = a[(n-d.p[144])&65535];
    a[(n-65535)&65535] = fast422::mac18(a[(n-d.p[138])&65535], d.p[143], 256, sum_66);
    const int sum_68 = fast422::mac18(acc30, d.p[149], 256, tapB24);
    const int tapB27 = b[(n-d.p[154])&65535];
    b[(n-0)&65535] = fast422::mac18(b[(n-d.p[150])&65535], d.p[153], 256, sum_68);
    const int acc33 = fast422::mac18(tapA23, d.p[151], 256, 0);
    const int acc34 = fast422::mac18(a[(n-d.p[152])&65535], d.p[155], 256, acc33);
    const int acc35 = fast422::mac18(tapB27, d.p[159], 256, 0);
    const int acc36 = fast422::mac18(a[(n-d.p[156])&65535], d.p[161], 256, acc34);
    const int acc37 = fast422::mac18(b[(n-d.p[160])&65535], d.p[163], 256, acc35);
    const int acc38 = fast422::mac18(a[(n-d.p[162])&65535], d.p[165], 256, acc36);
    const int acc39 = fast422::mac18(b[(n-d.p[164])&65535], d.p[167], 256, acc37);
    const int tapB30 = b[(n-d.p[168])&65535];
    const int acc40 = fast422::mac18(a[(n-d.p[166])&65535], d.p[169], 256, acc38);
    const int tapA28 = a[(n-d.p[170])&65535];
    const Stereo out{d.s[4], d.s[5]};
    d.s[0] = acc40;
    d.s[1] = tapA28;
    d.s[2] = acc39;
    d.s[3] = tapB30;
    d.s[4] = tapA16;
    d.s[5] = tapB18;
    return out;
}
