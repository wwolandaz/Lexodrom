Stereo kernel_480L_concert(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_concert(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        0,1,0,-1024,260,-1024,0,1,0,1,0,1,-1024,-1024,260,0,
        0,1,-1024,-1024,0,259,1,-1024,260,-1024,-1024,0,259,1,15,264,
        -1024,260,-1024,0,-1024,15,264,-1024,0,-1024,263,1,1251,-1024,0,270,
        1,263,1,-1024,0,0,270,1,-1024,-1024,0,-1024,0,-1024,-1024,0,
        -1024,0,-1024,0,-1024,0,-1024,0,-1024,262,-1024,0,-1024,0,-1024,-1024,
        262,-1024,257,-1024,261,1,-1024,-1024,257,261,1,-1024,-1024,-1024,16,0,
        12,256,1,40000,1,16,0,12,256,1,641,40000,1,270,-1024,589,
        270,1,270,-1024,1250,-1024,270,1,-1024,-1024,1100,641,1,-1024,0,-1024,
        0,589,1,-1024,1250,1,-1024,0,0,1,0,-1024,0,-1024,1100,1,
        0,0,1,-1024,0,1,-1024,0,0,1,0,-1024,0,-1024,0,1,
        0,0,1,-1024,0,1,-1024,0,0,1,0,-1024,0,-1024,0,1,
        0,0,1,-1024,0,1,-1024,0,0,1,0,-1024,0,-1024,0,1,
        0,0,1,-128,0,1,-1024,0,0,-64,-128,0,1,-1024,0,-64,
        0,-1024,0,1,-1024,0,0,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,-1,0,-2048,-1,-2048,0,-1,0,-1,0,-1,-2048,-2048,-1,-1,
        0,-1,-2048,-2048,-1,-1,-1,-2048,-1,-2048,-2048,0,-1,-1,-1,-1,
        -2048,-1,-2048,0,-2048,-1,-1,-2048,0,-2048,-1,-1,-1,-2048,0,-1,
        -1,-1,-1,-2048,0,0,-1,-1,-2048,-2048,0,-2048,0,-2048,-2048,0,
        -2048,0,-2048,0,-2048,0,-2048,0,-2048,-1,-2048,0,-2048,0,-2048,-2048,
        -1,-2048,-1,-2048,-1,-1,-2048,-2048,-1,-1,-1,-2048,-2048,-2048,-1,0,
        -1,-1,-1,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-1,-2048,-1,
        -1,-1,-1,-2048,-1,-2048,-1,-1,-2048,-2048,-1,-1,-1,-2048,0,-2048,
        0,-1,-1,-2048,-1,-1,-2048,0,0,-1,0,-2048,0,-2048,-1,-1,
        0,0,-1,-2048,0,-1,-2048,0,0,-1,0,-2048,0,-2048,0,-1,
        0,0,-1,-2048,0,-1,-2048,0,0,-1,0,-2048,0,-2048,0,-1,
        0,0,-1,-2048,0,-1,-2048,0,-1,-1,0,-2048,0,-2048,0,-1,
        0,-1,-1,-1,0,-1,-2048,0,0,-1,-1,0,-1,-2048,0,-1,
        0,-2048,0,-1,-2048,0,0,0,0,0,0,0,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_concert",d.p,origin,mask,214);
#endif
        return kernel_480L_concert(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    a[(n-d.p[0])&65535] = d.s[0];
    const int tapB1 = b[(n-d.p[2])&65535];
    b[(n-d.p[6])&65535] = d.s[1];
    const int tapA1 = a[(n-260)&65535];
    a[(n-d.p[8])&65535] = fast422::mac18(d.s[0], d.p[3], 256, d.s[5]);
    const int acc2 = fast422::mac18(d.s[2], d.p[5], 128, tapB1);
    b[(n-d.p[10])&65535] = acc2;
    const int tapB2 = b[(n-260)&65535];
    b[(n-d.p[16])&65535] = fast422::mac18(acc2, d.p[13], 256, d.s[2]);
    a[(n-259)&65535] = fast422::mac18(d.s[7], d.p[19], 256, fast422::mac18(tapA1, d.p[12], 256, 0));
    b[(n-259)&65535] = fast422::mac18(d.s[6], d.p[25], 256, fast422::mac18(tapB2, d.p[18], 256, 0));
    const int sum_10 = fast422::mac18(d.s[7], d.p[23], 256, 0);
    const int sum_11 = fast422::mac18(a[(n-260)&65535], d.p[26], 16, sum_10);
    const int acc4 = fast422::mac18(a[(n-d.p[27])&65535], 15, 16, sum_11);
    const int sum_13 = fast422::mac18(a[(n-264)&65535], d.p[36], 256, 0);
    const int acc5 = fast422::mac18(acc4, d.p[39], 256, sum_13);
    const int tapA5 = a[(n-d.p[40])&65535];
    a[(n-263)&65535] = acc5;
    const int tapA6 = a[(n-1251)&65535];
    a[(n-270)&65535] = acc5;
    const int sum_15 = fast422::mac18(d.s[6], d.p[32], 256, 0);
    const int sum_16 = fast422::mac18(b[(n-260)&65535], d.p[34], 16, sum_15);
    const int acc6 = fast422::mac18(b[(n-d.p[35])&65535], 15, 16, sum_16);
    const int sum_18 = fast422::mac18(b[(n-264)&65535], d.p[41], 256, 0);
    const int acc7 = fast422::mac18(acc6, d.p[45], 256, sum_18);
    const int tapB6 = b[(n-d.p[46])&65535];
    b[(n-263)&65535] = acc7;
    const int tapB7 = b[(n-d.p[53])&65535];
    b[(n-270)&65535] = acc7;
    const int sum_20 = fast422::mac18(tapA6, d.p[51], 256, 0);
    const int sum_21 = fast422::mac18(a[(n-d.p[52])&65535], d.p[56], 256, sum_20);
    const int acc8 = fast422::mac18(tapB6, d.p[59], 256, sum_21);
    const int sum_23 = fast422::mac18(a[(n-d.p[60])&65535], d.p[62], 256, acc8);
    const int sum_24 = fast422::mac18(a[(n-d.p[63])&65535], d.p[66], 16, sum_23);
    const int acc9 = fast422::mac18(a[(n-d.p[67])&65535], d.p[68], 16, sum_24);
    const int acc10 = fast422::mac18(a[(n-d.p[69])&65535], d.p[72], 16, acc9);
    const int sum_27 = fast422::mac18(a[(n-262)&65535], d.p[78], 256, 0);
    const int acc11 = fast422::mac18(acc10, d.p[81], 256, sum_27);
    const int tapA13 = a[(n-257)&65535];
    a[(n-261)&65535] = acc11;
    const int sum_29 = fast422::mac18(tapB7, d.p[57], 256, 0);
    const int sum_30 = fast422::mac18(b[(n-d.p[58])&65535], d.p[61], 256, sum_29);
    const int acc12 = fast422::mac18(tapA5, d.p[64], 256, sum_30);
    const int sum_32 = fast422::mac18(b[(n-d.p[65])&65535], d.p[70], 256, acc12);
    const int sum_33 = fast422::mac18(b[(n-d.p[71])&65535], d.p[74], 16, sum_32);
    const int acc13 = fast422::mac18(b[(n-d.p[75])&65535], d.p[76], 16, sum_33);
    const int acc14 = fast422::mac18(b[(n-d.p[77])&65535], d.p[79], 16, acc13);
    const int sum_36 = fast422::mac18(b[(n-262)&65535], d.p[83], 256, 0);
    const int acc15 = fast422::mac18(acc14, d.p[87], 256, sum_36);
    const int tapB14 = b[(n-257)&65535];
    b[(n-261)&65535] = acc15;
    const int tapA14 = a[(n-d.p[95])&65535];
    a[(n-256)&65535] = fast422::mac18(L, 16, 16, 0);
    a[(n-40000)&65535] = fast422::mac18(L, 12, 16, 0);
    const int tapB15 = b[(n-d.p[102])&65535];
    b[(n-256)&65535] = fast422::mac18(R, 16, 16, 0);
    b[(n-40000)&65535] = fast422::mac18(R, 12, 16, 0);
    const int tapA15 = a[(n-641)&65535];
    const int acc18 = fast422::mac18(tapA15, d.p[110], 128, a[(n-270)&65535]);
    a[(n-270)&65535] = acc18;
    const int tapB16 = b[(n-589)&65535];
    const int acc19 = fast422::mac18(tapB16, d.p[117], 128, b[(n-270)&65535]);
    b[(n-270)&65535] = acc19;
    const int tapA17 = a[(n-1250)&65535];
    const int acc20 = fast422::mac18(tapA17, d.p[120], 128, fast422::mac18(acc18, d.p[115], 256, tapA15));
    a[(n-641)&65535] = acc20;
    const int tapB18 = b[(n-1100)&65535];
    const int acc21 = fast422::mac18(tapB18, d.p[127], 128, fast422::mac18(acc19, d.p[121], 256, tapB16));
    b[(n-589)&65535] = acc21;
    const int tapA18 = a[(n-d.p[126])&65535];
    const int tapA19 = a[(n-d.p[128])&65535];
    a[(n-1250)&65535] = fast422::mac18(acc20, d.p[125], 256, tapA17);
    const int acc23 = fast422::mac18(tapA18, d.p[131], 128, tapA19);
    a[(n-d.p[136])&65535] = acc23;
    const int tapB19 = b[(n-d.p[135])&65535];
    const int tapB20 = b[(n-d.p[138])&65535];
    b[(n-1100)&65535] = fast422::mac18(acc21, d.p[134], 256, tapB18);
    const int acc25 = fast422::mac18(tapB19, d.p[141], 128, tapB20);
    b[(n-d.p[145])&65535] = acc25;
    const int tapA20 = a[(n-d.p[140])&65535];
    const int tapA21 = a[(n-d.p[144])&65535];
    a[(n-d.p[148])&65535] = fast422::mac18(acc23, d.p[139], 256, tapA18);
    const int acc27 = fast422::mac18(tapA20, d.p[147], 128, tapA21);
    a[(n-d.p[152])&65535] = acc27;
    const int tapB21 = b[(n-d.p[151])&65535];
    const int tapB22 = b[(n-d.p[154])&65535];
    b[(n-d.p[158])&65535] = fast422::mac18(acc25, d.p[150], 256, tapB19);
    const int acc29 = fast422::mac18(tapB21, d.p[157], 128, tapB22);
    b[(n-d.p[161])&65535] = acc29;
    const int tapA22 = a[(n-d.p[156])&65535];
    const int tapA23 = a[(n-d.p[160])&65535];
    a[(n-d.p[164])&65535] = fast422::mac18(acc27, d.p[155], 256, tapA20);
    const int acc31 = fast422::mac18(tapA22, d.p[163], 128, tapA23);
    a[(n-d.p[168])&65535] = acc31;
    const int tapB23 = b[(n-d.p[167])&65535];
    const int tapB24 = b[(n-d.p[170])&65535];
    b[(n-d.p[174])&65535] = fast422::mac18(acc29, d.p[166], 256, tapB21);
    const int acc33 = fast422::mac18(tapB23, d.p[173], 128, tapB24);
    b[(n-d.p[177])&65535] = acc33;
    const int tapA24 = a[(n-d.p[172])&65535];
    const int tapA25 = a[(n-d.p[176])&65535];
    a[(n-d.p[180])&65535] = fast422::mac18(acc31, d.p[171], 256, tapA22);
    const int acc35 = fast422::mac18(tapA24, d.p[179], 128, tapA25);
    a[(n-0)&65535] = acc35;
    const int tapB25 = b[(n-d.p[183])&65535];
    const int tapB26 = b[(n-d.p[186])&65535];
    b[(n-d.p[190])&65535] = fast422::mac18(acc33, d.p[182], 256, tapB23);
    const int acc37 = fast422::mac18(tapB25, d.p[189], 128, tapB26);
    b[(n-0)&65535] = acc37;
    const int tapA26 = a[(n-d.p[188])&65535];
    const int tapA27 = a[(n-d.p[192])&65535];
    a[(n-d.p[196])&65535] = fast422::mac18(acc35, d.p[187], 256, tapA24);
    const int tapB27 = b[(n-d.p[199])&65535];
    const int tapB28 = b[(n-d.p[200])&65535];
    b[(n-d.p[203])&65535] = fast422::mac18(acc37, d.p[198], 256, tapB25);
    const int sum_67 = fast422::mac18(tapA26, -64, 128, fast422::mac18(tapA26, -128, 256, tapA27));
    const int tapA28 = a[(n-d.p[206])&65535];
    const int tapA29 = a[(n-d.p[208])&65535];
    a[(n-d.p[210])&65535] = fast422::mac18(sum_67, d.p[205], 256, tapA26);
    const int acc41 = fast422::mac18(acc11, d.p[91], 256, fast422::mac18(tapA13, d.p[86], 256, 0));
    const int acc42 = fast422::mac18(acc15, d.p[93], 256, fast422::mac18(tapB14, d.p[92], 256, 0));
    const int acc43 = fast422::mac18(tapB27, -64, 128, fast422::mac18(tapB27, -128, 256, tapB28));
    const int acc44 = fast422::mac18(tapA28, d.p[209], 128, tapA29);
    const int acc45 = fast422::mac18(acc43, d.p[212], 256, tapB27);
    const int tapB29 = b[(n-d.p[213])&65535];
    const Stereo out{d.s[3], d.s[4]};
    d.s[0] = acc44;
    d.s[1] = acc45;
    d.s[2] = tapB29;
    d.s[3] = acc41;
    d.s[4] = acc42;
    d.s[5] = tapA28;
    d.s[6] = tapA14;
    d.s[7] = tapB15;
    return out;
}
