Stereo kernel_480L_echo(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_echo(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        15,1,-1024,1026,-1024,16,-1024,-1024,1026,-1024,0,-1024,1025,1,255,0,
        -1024,0,256,1,1025,1,255,0,255,0,512,1,256,1,255,12,
        255,0,768,1,512,1,-1024,14,255,12,12,1,768,1,-1024,16,
        -1024,14,14,1,12,1,-1024,12,-1024,16,16,1,14,1,-1024,14,
        -1024,12,16,1,-1024,16,-1024,14,-1024,12,-1024,16,-1024,14,-1024,12,
        -1024,16,-1024,14,-1024,-1024,16,8,8,19,-1024,8,-1024,8,19,-1024,
        -1024,-1024,16,64059,18,1,-1024,19,1,16,64041,64000,1,18,1,-1024,
        64248,-1024,19,1,64000,1,-1024,-1024,64191,64060,1,64060,-1024,64752,-1024,64041,
        1,64060,1,-1024,-1024,64606,64249,1,64249,-1024,0,-1024,64191,1,16,19,
        1,64249,1,0,0,-1024,0,0,16,19,1,-128,1024,1,0,0,
        0,-64,-128,1024,1,-1024,0,-64,0,-128,10,1,-1024,0,0,-64,
        -128,10,1,-1024,0,-64,0,-128,12,1,-1024,0,0,-64,-128,12,
        1,-1024,10,-64,1024,-1024,12,-1024,11,14,1,1024,-1024,14,-1024,13,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,-2048,-1,-2048,-1,-2048,-2048,-1,-2048,0,-2048,-1,-1,-1,0,
        -2048,0,-1,-1,-1,-1,-1,0,-1,0,-1,-1,-1,-1,-1,-1,
        -1,0,-1,-1,-1,-1,-2048,-1,-1,-1,-1,-1,-1,-1,-2048,-1,
        -2048,-1,-1,-1,-1,-1,-2048,-1,-2048,-1,-1,-1,-1,-1,-2048,-1,
        -2048,-1,-1,-1,-2048,-1,-2048,-1,-2048,-1,-2048,-1,-2048,-1,-2048,-1,
        -2048,-1,-2048,-1,-2048,-2048,-1,-1,-1,-1,-2048,-1,-2048,-1,-1,-2048,
        -2048,-2048,-1,-1,-1,-1,-2048,-1,-1,-1,-1,-1,-1,-1,-1,-2048,
        -1,-2048,-1,-1,-1,-1,-2048,-2048,-1,-1,-1,-1,-2048,-1,-2048,-1,
        -1,-1,-1,-2048,-2048,-1,-1,-1,-1,-2048,0,-2048,-1,-1,-1,-1,
        -1,-1,-1,-1,0,-2048,0,0,-1,-1,-1,-1,-1,-1,-1,0,
        0,-1,-1,-1,-1,-2048,0,-1,0,-1,-1,-1,-2048,0,0,-1,
        -1,-1,-1,-2048,0,-1,0,-1,-1,-1,-2048,0,0,-1,-1,-1,
        -1,-2048,-1,-1,-1,-2048,-1,-2048,-1,-1,-1,-1,-2048,-1,-2048,-1,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_echo",d.p,origin,mask,208);
#endif
        return kernel_480L_echo(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    b[(n-15)&65535] = d.s[4];
    const int sum_2 = fast422::mac18(a[(n-1026)&65535], d.p[6], 256, 0);
    const int acc2 = fast422::mac18(fast422::mac18(d.s[1], d.p[2], 256, d.s[0]), d.p[9], 256, sum_2);
    const int tapA2 = a[(n-d.p[10])&65535];
    a[(n-1025)&65535] = acc2;
    const int tapA3 = a[(n-d.p[15])&65535];
    a[(n-256)&65535] = fast422::mac18(tapA2, 255, 256, 0);
    const int sum_5 = fast422::mac18(d.s[3], d.p[4], 256, d.s[2]);
    const int acc4 = fast422::mac18(b[(n-16)&65535], d.p[7], 256, sum_5);
    const int sum_7 = fast422::mac18(b[(n-1026)&65535], d.p[11], 256, 0);
    const int tapB3 = b[(n-d.p[17])&65535];
    b[(n-1025)&65535] = fast422::mac18(acc4, d.p[16], 256, sum_7);
    const int tapA4 = a[(n-d.p[23])&65535];
    a[(n-512)&65535] = fast422::mac18(tapA3, 255, 256, 0);
    const int tapB4 = b[(n-d.p[25])&65535];
    b[(n-256)&65535] = fast422::mac18(tapB3, 255, 256, 0);
    const int tapA5 = a[(n-12)&65535];
    a[(n-768)&65535] = fast422::mac18(tapA4, 255, 256, 0);
    const int tapB5 = b[(n-d.p[33])&65535];
    b[(n-512)&65535] = fast422::mac18(tapB4, 255, 256, 0);
    const int tapA6 = a[(n-14)&65535];
    a[(n-12)&65535] = fast422::mac18(tapA5, d.p[38], 256, 0);
    const int tapB6 = b[(n-12)&65535];
    b[(n-768)&65535] = fast422::mac18(tapB5, 255, 256, 0);
    const int tapA7 = a[(n-16)&65535];
    a[(n-14)&65535] = fast422::mac18(tapA6, d.p[46], 256, 0);
    const int tapB7 = b[(n-14)&65535];
    b[(n-12)&65535] = fast422::mac18(tapB6, d.p[48], 256, 0);
    const int tapA8 = a[(n-12)&65535];
    a[(n-16)&65535] = fast422::mac18(tapA7, d.p[54], 256, 0);
    const int tapB8 = b[(n-16)&65535];
    b[(n-14)&65535] = fast422::mac18(tapB7, d.p[56], 256, 0);
    const int tapB9 = b[(n-12)&65535];
    b[(n-16)&65535] = fast422::mac18(tapB8, d.p[64], 256, 0);
    const int acc17 = fast422::mac18(L, 16, 16, 0);
    const int tapA9 = a[(n-14)&65535];
    const int tapA10 = a[(n-16)&65535];
    const int tapA11 = a[(n-12)&65535];
    const int tapA14 = a[(n-19)&65535];
    const int tapA15 = a[(n-64059)&65535];
    a[(n-18)&65535] = acc17;
    a[(n-19)&65535] = acc17;
    const int acc18 = fast422::mac18(tapA15, d.p[102], 128, acc17);
    a[(n-64000)&65535] = acc18;
    const int acc19 = fast422::mac18(R, 16, 16, 0);
    const int tapB10 = b[(n-14)&65535];
    const int tapB11 = b[(n-16)&65535];
    const int tapB12 = b[(n-12)&65535];
    const int tapB15 = b[(n-19)&65535];
    const int tapB16 = b[(n-64041)&65535];
    b[(n-18)&65535] = acc19;
    b[(n-19)&65535] = acc19;
    const int acc20 = fast422::mac18(tapB16, d.p[113], 128, acc19);
    b[(n-64000)&65535] = acc20;
    const int tapA16 = a[(n-64248)&65535];
    const int acc21 = fast422::mac18(tapA16, d.p[118], 128, fast422::mac18(acc18, d.p[111], 256, tapA15));
    a[(n-64060)&65535] = acc21;
    const int tapB17 = b[(n-64191)&65535];
    const int tapB18 = b[(n-64060)&65535];
    b[(n-64041)&65535] = fast422::mac18(acc20, d.p[119], 256, tapB16);
    const int acc23 = fast422::mac18(tapB17, d.p[126], 128, tapB18);
    b[(n-64060)&65535] = acc23;
    const int tapA17 = a[(n-64752)&65535];
    const int acc24 = fast422::mac18(tapA17, d.p[131], 128, fast422::mac18(acc21, d.p[124], 256, tapA16));
    a[(n-64249)&65535] = acc24;
    const int tapB19 = b[(n-64606)&65535];
    const int tapB20 = b[(n-64249)&65535];
    b[(n-64191)&65535] = fast422::mac18(acc23, d.p[132], 256, tapB17);
    const int tapA18 = a[(n-d.p[138])&65535];
    a[(n-19)&65535] = fast422::mac18(acc24, d.p[137], 256, tapA17);
    const int acc27 = fast422::mac18(tapB19, d.p[139], 128, tapB20);
    b[(n-64249)&65535] = acc27;
    const int tapB21 = b[(n-d.p[150])&65535];
    b[(n-19)&65535] = fast422::mac18(acc27, d.p[149], 256, tapB19);
    const int tapA19 = a[(n-d.p[148])&65535];
    const int tapA20 = a[(n-d.p[151])&65535];
    a[(n-1024)&65535] = fast422::mac18(tapA18, 16, 16, 0);
    const int tapB22 = b[(n-d.p[159])&65535];
    const int tapB23 = b[(n-d.p[160])&65535];
    b[(n-1024)&65535] = fast422::mac18(tapB21, 16, 16, 0);
    const int sum_39 = fast422::mac18(tapA19, -64, 128, fast422::mac18(tapA19, -128, 256, tapA20));
    const int tapA21 = a[(n-d.p[166])&65535];
    const int tapA22 = a[(n-d.p[168])&65535];
    a[(n-10)&65535] = fast422::mac18(sum_39, d.p[165], 256, tapA19);
    const int sum_42 = fast422::mac18(tapB22, -64, 128, fast422::mac18(tapB22, -128, 256, tapB23));
    const int tapB24 = b[(n-d.p[173])&65535];
    const int tapB25 = b[(n-d.p[174])&65535];
    b[(n-10)&65535] = fast422::mac18(sum_42, d.p[172], 256, tapB22);
    const int sum_45 = fast422::mac18(tapA21, -64, 128, fast422::mac18(tapA21, -128, 256, tapA22));
    const int tapA23 = a[(n-d.p[180])&65535];
    const int tapA24 = a[(n-d.p[182])&65535];
    a[(n-12)&65535] = fast422::mac18(sum_45, d.p[179], 256, tapA21);
    const int sum_48 = fast422::mac18(tapB24, -64, 128, fast422::mac18(tapB24, -128, 256, tapB25));
    const int tapB26 = b[(n-d.p[187])&65535];
    const int tapB27 = b[(n-d.p[188])&65535];
    b[(n-12)&65535] = fast422::mac18(sum_48, d.p[186], 256, tapB24);
    const int sum_51 = fast422::mac18(tapA23, -64, 128, fast422::mac18(tapA23, -128, 256, tapA24));
    const int tapA25 = a[(n-10)&65535];
    const int tapA26 = a[(n-1024)&65535];
    const int tapA27 = a[(n-12)&65535];
    a[(n-14)&65535] = fast422::mac18(sum_51, d.p[193], 256, tapA23);
    const int acc36 = fast422::mac18(tapA9, d.p[68], 256, fast422::mac18(tapA8, d.p[62], 256, 0));
    const int acc38 = fast422::mac18(tapA10, d.p[72], 256, acc36);
    const int acc39 = fast422::mac18(tapB10, d.p[74], 256, fast422::mac18(tapB9, d.p[70], 256, 0));
    const int acc41 = fast422::mac18(tapB11, d.p[78], 256, acc39);
    const int acc42 = fast422::mac18(tapA9, d.p[80], 256, fast422::mac18(tapA11, d.p[76], 256, 0));
    const int acc45 = fast422::mac18(tapB10, d.p[85], 256, fast422::mac18(tapB12, d.p[82], 256, 0));
    const int sum_64 = fast422::mac18(acc41, 8, 16, fast422::mac18(tapA10, d.p[84], 256, acc42));
    const int acc47 = fast422::mac18(acc38, 8, 16, fast422::mac18(tapB11, d.p[90], 256, acc45));
    const int acc48 = fast422::mac18(tapA14, d.p[92], 256, 0);
    const int acc50 = fast422::mac18(fast422::mac18(acc41, 8, 16, sum_64), d.p[95], 256, acc48);
    const int sum_71 = fast422::mac18(tapB15, d.p[96], 256, 0);
    const int acc51 = fast422::mac18(fast422::mac18(acc38, 8, 16, acc47), d.p[97], 256, sum_71);
    const int acc52 = fast422::mac18(tapB26, -64, 128, fast422::mac18(tapB26, -128, 256, tapB27));
    const int acc53 = fast422::mac18(tapA25, d.p[197], 256, tapA26);
    const int acc54 = fast422::mac18(acc52, d.p[199], 256, tapB26);
    const int acc55 = fast422::mac18(tapA27, d.p[204], 256, acc53);
    const int tapA28 = a[(n-14)&65535];
    const int acc56 = fast422::mac18(b[(n-11)&65535], d.p[206], 256, b[(n-1024)&65535]);
    const int tapB30 = b[(n-13)&65535];
    const Stereo out{d.s[5], d.s[6]};
    d.s[0] = acc55;
    d.s[1] = tapA28;
    d.s[2] = acc56;
    d.s[3] = tapB30;
    d.s[4] = acc54;
    d.s[5] = acc50;
    d.s[6] = acc51;
    return out;
}
