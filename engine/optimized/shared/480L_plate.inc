Stereo kernel_480L_plate(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_plate(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        64,-1024,0,0,1,-1024,0,-128,0,0,1,64,-1024,0,0,1,
        -1024,0,-128,0,0,1,64,128,0,0,1,8,0,-128,0,-6,
        0,0,1,6,0,-128,0,-8,0,8,0,6,0,6,0,6,
        0,-8,0,-1024,0,6,0,-8,-6,0,0,0,8,0,8,0,
        6,0,6,0,-1024,0,8,0,8,-6,0,8,6,2975,8,0,
        6,0,-8,0,-1024,6,0,0,-8,0,8,6,0,8,0,6,
        0,-1024,0,8,0,-1024,262,-6,0,6,0,-1024,-1024,0,-1024,0,
        -1024,266,-1024,262,261,1,-1024,-1024,-1024,266,265,-1024,-1024,264,1,265,
        -1024,264,1,16,10,0,265,1,16,-1024,10,0,270,1,265,1,
        -1024,0,-1024,0,270,1,-1024,-1024,0,0,1,-1024,0,-1024,0,0,
        1,-1024,-1024,0,0,1,-1024,-1024,40960,1,0,1,-1024,-1024,40960,1,
        -1024,-1024,257,-1024,0,256,1,-1024,257,-1024,0,-1024,0,-1024,0,256,
        1,-1024,0,64,0,1,-1024,0,-128,0,0,1,64,-1024,259,0,
        1,-128,0,-1024,0,1,-1024,259,-1024,258,1,-1024,-1024,0,-1024,0,
        -1024,258,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-2048,0,0,-1,-2048,0,-1,0,0,-1,-1,-2048,0,0,-1,
        -2048,0,-1,0,0,-1,-1,-1,0,0,-1,-1,0,-1,0,-1,
        0,0,-1,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-2048,0,-1,0,-1,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-2048,0,-1,0,-1,-1,0,-1,-1,-1,-1,0,
        -1,0,-1,0,-2048,-1,0,-1,-1,0,-1,-1,0,-1,0,-1,
        0,-2048,0,-1,0,-2048,-1,-1,0,-1,0,-2048,-2048,0,-2048,0,
        -2048,-1,-2048,-1,-1,-1,-2048,-2048,-2048,-1,-1,-2048,-2048,-1,-1,-1,
        -2048,-1,-1,-1,-1,0,-1,-1,-1,-2048,-1,0,-1,-1,-1,-1,
        -2048,0,-2048,0,-1,-1,-2048,-2048,0,0,-1,-2048,0,-2048,0,0,
        -1,-2048,-2048,0,0,-1,-2048,-2048,-1,-1,0,-1,-2048,-2048,-1,-1,
        -2048,-2048,-1,-2048,0,-1,-1,-2048,-1,-2048,0,-2048,0,-2048,0,-1,
        -1,-2048,0,-1,0,-1,-2048,0,-1,0,0,-1,-1,-2048,-1,0,
        -1,-1,0,-2048,0,-1,-2048,-1,-2048,-1,-1,-2048,-2048,0,-2048,0,
        -2048,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_plate",d.p,origin,mask,227);
#endif
        return kernel_480L_plate(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    const int acc1 = fast422::mac18(d.s[1], 64, 128, d.s[0]);
    a[(n-d.p[3])&65535] = acc1;
    const int tapA1 = a[(n-d.p[8])&65535];
    a[(n-d.p[9])&65535] = fast422::mac18(acc1, -128, 256, d.s[6]);
    const int tapB1 = b[(n-d.p[6])&65535];
    const int sum_3 = fast422::mac18(d.s[3], d.p[1], 256, d.s[2]);
    const int sum_4 = fast422::mac18(b[(n-d.p[2])&65535], d.p[5], 16, sum_3);
    const int acc3 = fast422::mac18(tapB1, 64, 128, sum_4);
    b[(n-d.p[14])&65535] = acc3;
    const int tapB3 = b[(n-d.p[19])&65535];
    b[(n-d.p[20])&65535] = fast422::mac18(acc3, -128, 256, tapB1);
    const int tapA2 = a[(n-d.p[17])&65535];
    const int sum_7 = fast422::mac18(tapA1, d.p[12], 256, 0);
    const int sum_8 = fast422::mac18(a[(n-d.p[13])&65535], d.p[16], 16, sum_7);
    const int acc5 = fast422::mac18(tapA2, 64, 128, sum_8);
    a[(n-d.p[25])&65535] = acc5;
    const int tapA4 = a[(n-d.p[30])&65535];
    a[(n-d.p[33])&65535] = fast422::mac18(acc5, -128, 256, tapA2);
    const int sum_11 = fast422::mac18(tapA4, -128, 256, 0);
    const int sum_12 = fast422::mac18(a[(n-d.p[38])&65535], 8, 16, sum_11);
    const int acc7 = fast422::mac18(a[(n-d.p[42])&65535], 6, 16, sum_12);
    const int sum_14 = fast422::mac18(a[(n-d.p[46])&65535], -8, 16, acc7);
    const int sum_15 = fast422::mac18(a[(n-d.p[50])&65535], 6, 16, sum_14);
    const int acc8 = fast422::mac18(a[(n-d.p[54])&65535], -6, 16, sum_15);
    const int sum_17 = fast422::mac18(a[(n-d.p[57])&65535], 8, 16, acc8);
    const int sum_18 = fast422::mac18(a[(n-d.p[61])&65535], 6, 16, sum_17);
    const int acc9 = fast422::mac18(a[(n-d.p[65])&65535], d.p[68], 16, sum_18);
    const int sum_20 = fast422::mac18(tapB3, 128, 256, 0);
    const int sum_21 = fast422::mac18(b[(n-d.p[24])&65535], 8, 16, sum_20);
    const int acc10 = fast422::mac18(b[(n-d.p[28])&65535], -6, 16, sum_21);
    const int sum_23 = fast422::mac18(b[(n-d.p[32])&65535], 6, 16, acc10);
    const int sum_24 = fast422::mac18(b[(n-d.p[36])&65535], -8, 16, sum_23);
    const int acc11 = fast422::mac18(b[(n-d.p[40])&65535], 6, 16, sum_24);
    const int sum_26 = fast422::mac18(b[(n-d.p[44])&65535], 6, 16, acc11);
    const int acc12 = fast422::mac18(b[(n-d.p[48])&65535], d.p[51], 16, sum_26);
    const int sum_28 = fast422::mac18(b[(n-d.p[52])&65535], -8, 16, 0);
    const int acc13 = fast422::mac18(b[(n-d.p[59])&65535], 8, 16, sum_28);
    const int sum_31 = fast422::mac18(b[(n-d.p[63])&65535], 6, 16, acc13);
    const int sum_32 = fast422::mac18(b[(n-d.p[67])&65535], 8, 16, sum_31);
    const int acc14 = fast422::mac18(b[(n-d.p[71])&65535], -6, 16, sum_32);
    const int sum_34 = fast422::mac18(b[(n-d.p[74])&65535], 6, 16, acc14);
    const int sum_35 = fast422::mac18(b[(n-2975)&65535], 6, 16, sum_34);
    const int acc15 = fast422::mac18(b[(n-d.p[81])&65535], d.p[84], 16, sum_35);
    const int acc16 = fast422::mac18(acc9, 8, 16, fast422::mac18(acc9, 8, 16, acc15));
    const int sum_40 = fast422::mac18(b[(n-d.p[94])&65535], d.p[97], 16, acc16);
    const int acc17 = fast422::mac18(b[(n-d.p[98])&65535], d.p[101], 16, sum_40);
    const int sum_42 = fast422::mac18(b[(n-262)&65535], d.p[107], 256, 0);
    const int acc18 = fast422::mac18(acc17, d.p[112], 256, sum_42);
    const int tapB22 = b[(n-266)&65535];
    b[(n-261)&65535] = acc18;
    b[(n-264)&65535] = fast422::mac18(acc18, d.p[123], 256, fast422::mac18(tapB22, d.p[119], 256, 0));
    const int sum_47 = fast422::mac18(acc12, 8, 16, fast422::mac18(a[(n-d.p[69])&65535], 8, 16, 0));
    const int acc19 = fast422::mac18(acc12, 8, 16, sum_47);
    const int sum_49 = fast422::mac18(a[(n-d.p[79])&65535], -8, 16, acc19);
    const int sum_50 = fast422::mac18(a[(n-d.p[83])&65535], 6, 16, sum_49);
    const int acc20 = fast422::mac18(a[(n-d.p[86])&65535], -8, 16, sum_50);
    const int sum_52 = fast422::mac18(a[(n-d.p[89])&65535], 6, 16, acc20);
    const int sum_53 = fast422::mac18(a[(n-d.p[92])&65535], 6, 16, sum_52);
    const int acc21 = fast422::mac18(a[(n-d.p[96])&65535], 8, 16, sum_53);
    const int sum_55 = fast422::mac18(a[(n-d.p[100])&65535], -6, 16, acc21);
    const int sum_56 = fast422::mac18(a[(n-d.p[104])&65535], 6, 16, sum_55);
    const int acc22 = fast422::mac18(a[(n-d.p[106])&65535], d.p[108], 16, sum_56);
    const int sum_58 = fast422::mac18(a[(n-d.p[109])&65535], d.p[110], 16, acc22);
    const int acc23 = fast422::mac18(a[(n-d.p[111])&65535], d.p[114], 16, sum_58);
    const int sum_60 = fast422::mac18(a[(n-262)&65535], d.p[118], 16, 0);
    const int acc24 = fast422::mac18(acc23, d.p[120], 16, sum_60);
    const int sum_62 = fast422::mac18(a[(n-266)&65535], d.p[124], 256, 0);
    const int tapA27 = a[(n-265)&65535];
    a[(n-264)&65535] = fast422::mac18(acc24, d.p[128], 256, sum_62);
    const int tapA28 = a[(n-d.p[133])&65535];
    a[(n-265)&65535] = fast422::mac18(L, 16, 16, 0);
    const int acc27 = fast422::mac18(tapA28, d.p[137], 128, fast422::mac18(L, 10, 16, 0));
    a[(n-270)&65535] = acc27;
    const int tapB23 = b[(n-265)&65535];
    const int tapB24 = b[(n-d.p[139])&65535];
    b[(n-265)&65535] = fast422::mac18(R, 16, 16, 0);
    const int acc29 = fast422::mac18(tapB24, d.p[146], 128, fast422::mac18(R, 10, 16, 0));
    const int tapB25 = b[(n-d.p[147])&65535];
    b[(n-270)&65535] = acc29;
    const int tapA29 = a[(n-d.p[145])&65535];
    const int sum_70 = fast422::mac18(acc27, d.p[144], 256, tapA28);
    const int acc30 = fast422::mac18(tapA29, d.p[150], 128, sum_70);
    a[(n-d.p[153])&65535] = acc30;
    const int tapB26 = b[(n-d.p[152])&65535];
    const int sum_72 = fast422::mac18(acc29, d.p[151], 256, tapB24);
    const int acc31 = fast422::mac18(tapB26, d.p[157], 128, sum_72);
    b[(n-d.p[159])&65535] = acc31;
    const int tapA30 = a[(n-d.p[156])&65535];
    const int sum_74 = fast422::mac18(acc30, d.p[155], 256, tapA29);
    const int acc32 = fast422::mac18(tapA30, d.p[161], 128, sum_74);
    const int tapA31 = a[(n-d.p[158])&65535];
    a[(n-d.p[164])&65535] = acc32;
    a[(n-40960)&65535] = fast422::mac18(acc32, d.p[166], 256, tapA30);
    const int tapB27 = b[(n-d.p[163])&65535];
    const int sum_77 = fast422::mac18(acc31, d.p[162], 256, tapB26);
    const int acc33 = fast422::mac18(tapB27, d.p[167], 128, sum_77);
    b[(n-d.p[170])&65535] = acc33;
    b[(n-40960)&65535] = fast422::mac18(acc33, d.p[173], 256, tapB27);
    const int sum_81 = fast422::mac18(fast422::mac18(tapB25, d.p[172], 256, 0), d.p[177], 256, 0);
    const int acc34 = fast422::mac18(a[(n-257)&65535], d.p[179], 16, sum_81);
    const int tapA33 = a[(n-d.p[180])&65535];
    a[(n-256)&65535] = acc34;
    const int sum_84 = fast422::mac18(fast422::mac18(tapA31, d.p[176], 256, 0), d.p[183], 256, 0);
    const int acc35 = fast422::mac18(b[(n-257)&65535], d.p[187], 16, sum_84);
    const int tapB29 = b[(n-d.p[188])&65535];
    b[(n-256)&65535] = acc35;
    const int tapA34 = a[(n-d.p[190])&65535];
    const int sum_86 = fast422::mac18(tapA33, d.p[185], 256, acc34);
    const int sum_87 = fast422::mac18(a[(n-d.p[186])&65535], d.p[189], 16, sum_86);
    const int acc36 = fast422::mac18(tapA34, 64, 128, sum_87);
    a[(n-d.p[196])&65535] = acc36;
    const int tapA36 = a[(n-d.p[201])&65535];
    a[(n-d.p[202])&65535] = fast422::mac18(acc36, -128, 256, tapA34);
    const int tapB30 = b[(n-d.p[199])&65535];
    const int sum_90 = fast422::mac18(tapB29, d.p[193], 256, acc35);
    const int sum_91 = fast422::mac18(b[(n-d.p[194])&65535], d.p[198], 256, sum_90);
    const int acc38 = fast422::mac18(tapB30, 64, 128, sum_91);
    b[(n-d.p[207])&65535] = acc38;
    const int tapB32 = b[(n-d.p[210])&65535];
    b[(n-d.p[212])&65535] = fast422::mac18(acc38, -128, 256, tapB30);
    const int sum_94 = fast422::mac18(tapA36, d.p[205], 256, 0);
    const int acc40 = fast422::mac18(a[(n-259)&65535], d.p[211], 256, sum_94);
    a[(n-258)&65535] = acc40;
    const int sum_96 = fast422::mac18(tapB32, d.p[214], 256, 0);
    const int acc41 = fast422::mac18(b[(n-259)&65535], d.p[219], 256, sum_96);
    b[(n-258)&65535] = acc41;
    const int sum_98 = fast422::mac18(tapA36, d.p[216], 256, 0);
    const int acc42 = fast422::mac18(acc40, d.p[220], 256, sum_98);
    const int acc43 = fast422::mac18(a[(n-d.p[221])&65535], d.p[222], 16, acc42);
    const int tapA39 = a[(n-d.p[223])&65535];
    const int acc44 = fast422::mac18(tapB32, d.p[224], 256, 0);
    const Stereo out{d.s[4], d.s[5]};
    d.s[0] = acc43;
    d.s[1] = tapA39;
    d.s[2] = acc44;
    d.s[3] = acc41;
    d.s[4] = tapA27;
    d.s[5] = tapB23;
    d.s[6] = tapA39;
    return out;
}
