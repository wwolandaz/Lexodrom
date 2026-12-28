Stereo kernel_480L_hall(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_hall(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        0,1,0,1,-1024,0,-1024,0,0,1,-1024,0,-1024,0,1,-1024,
        -1024,0,0,1,0,1,-1024,0,-128,0,0,1,6,0,-128,0,
        8,0,6,0,-8,0,8,0,6,0,-8,0,-8,0,6,0,
        6,0,-8,0,-1024,0,6,0,-1024,0,128,0,-8,0,128,0,
        6,0,8,0,-8,0,6,0,6,0,-8,0,8,0,6,0,
        -8,8,0,8,-8,8,0,8,6,0,8,0,-1024,0,6,0,
        -1024,0,-1024,0,-1024,262,-1024,0,-1024,262,-1024,-1024,-1024,265,264,261,
        1,-1024,265,-1024,261,1,264,-1024,-1024,263,1,-1024,0,263,1,0,
        -1024,0,0,264,1,16,0,1,10,0,-1024,16,40960,1,-1024,264,
        1,10,0,270,1,264,1,-1024,0,-1024,0,270,1,-1024,0,-1024,
        0,0,1,0,1,-1024,0,-1024,0,40960,1,-1024,0,-1024,0,-1024,
        0,-1024,0,-1024,-1024,0,0,-1024,0,-1024,-1024,112,112,-1024,257,-1024,
        0,-1024,257,256,1,-1024,0,-1024,256,1,0,1,-1024,-1024,0,0,
        1,0,1,-1024,0,-1024,259,0,1,-1024,259,-1024,-1024,-1024,258,1,
        -1024,258,1,-1024,0,-1024,0,-1024,0,1,-1024,-1024,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,-1,0,-1,-2048,0,-2048,0,0,-1,-2048,0,-2048,0,-1,-2048,
        -2048,0,0,-1,0,-1,-2048,0,-1,0,0,-1,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-2048,0,-1,0,-2048,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,-1,0,-1,-1,-1,0,-1,-1,0,-1,0,-2048,0,-1,0,
        -2048,0,-2048,0,-2048,-1,-2048,0,-2048,-1,-2048,-2048,-2048,-1,-1,-1,
        -1,-2048,-1,-2048,-1,-1,-1,-2048,-2048,-1,-1,-2048,0,-1,-1,0,
        -2048,-1,-1,-1,-1,-1,0,-1,-1,0,-2048,-1,-1,-1,-2048,-1,
        -1,-1,0,-1,-1,-1,-1,-2048,0,-2048,0,-1,-1,-2048,0,-2048,
        0,0,-1,0,-1,-2048,0,-2048,0,-1,-1,-2048,0,-2048,0,-2048,
        0,-2048,0,-2048,-2048,0,-1,-2048,-1,-2048,-2048,-1,-1,-2048,-1,-2048,
        0,-2048,-1,-1,-1,-2048,0,-2048,-1,-1,0,-1,-2048,-2048,0,0,
        -1,0,-1,-2048,0,-2048,-1,0,-1,-2048,-1,-2048,-2048,-2048,-1,-1,
        -2048,-1,-1,-2048,0,-2048,0,-2048,0,-1,-2048,-2048,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_hall",d.p,origin,mask,237);
#endif
        return kernel_480L_hall(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    a[(n-d.p[0])&65535] = d.s[0];
    b[(n-d.p[2])&65535] = d.s[1];
    const int tapA1 = a[(n-d.p[5])&65535];
    a[(n-d.p[8])&65535] = fast422::mac18(d.s[0], d.p[4], 256, d.s[5]);
    const int tapB1 = b[(n-d.p[7])&65535];
    const int acc2 = fast422::mac18(tapB1, d.p[12], 128, fast422::mac18(d.s[2], d.p[6], 256, 0));
    b[(n-d.p[13])&65535] = acc2;
    const int tapA2 = a[(n-d.p[11])&65535];
    const int acc3 = fast422::mac18(tapA2, d.p[15], 128, fast422::mac18(tapA1, d.p[10], 256, 0));
    a[(n-d.p[18])&65535] = acc3;
    const int tapB2 = b[(n-d.p[17])&65535];
    b[(n-d.p[20])&65535] = fast422::mac18(acc2, d.p[16], 256, tapB1);
    const int tapA3 = a[(n-d.p[23])&65535];
    a[(n-d.p[26])&65535] = fast422::mac18(acc3, d.p[22], 256, tapA2);
    const int sum_8 = fast422::mac18(tapA3, -128, 256, 0);
    const int sum_9 = fast422::mac18(a[(n-d.p[31])&65535], 6, 16, sum_8);
    const int acc6 = fast422::mac18(a[(n-d.p[35])&65535], 8, 16, sum_9);
    const int sum_11 = fast422::mac18(a[(n-d.p[39])&65535], -8, 16, acc6);
    const int sum_12 = fast422::mac18(a[(n-d.p[43])&65535], 6, 16, sum_11);
    const int acc7 = fast422::mac18(a[(n-d.p[47])&65535], -8, 16, sum_12);
    const int sum_14 = fast422::mac18(a[(n-d.p[51])&65535], 6, 16, acc7);
    const int acc8 = fast422::mac18(a[(n-d.p[55])&65535], d.p[56], 16, sum_14);
    const int sum_16 = fast422::mac18(b[(n-d.p[53])&65535], 128, 256, 0);
    const int sum_17 = fast422::mac18(b[(n-d.p[59])&65535], -8, 16, sum_16);
    const int acc9 = fast422::mac18(b[(n-d.p[61])&65535], 6, 16, sum_17);
    const int sum_19 = fast422::mac18(b[(n-d.p[65])&65535], -8, 16, acc9);
    const int sum_20 = fast422::mac18(b[(n-d.p[69])&65535], 6, 16, sum_19);
    const int acc10 = fast422::mac18(b[(n-d.p[73])&65535], 8, 16, sum_20);
    const int sum_22 = fast422::mac18(b[(n-d.p[77])&65535], -8, 16, acc10);
    const int acc11 = fast422::mac18(acc8, 8, 16, fast422::mac18(acc8, 8, 16, sum_22));
    const int sum_25 = fast422::mac18(b[(n-d.p[86])&65535], 6, 16, acc11);
    const int sum_26 = fast422::mac18(b[(n-d.p[89])&65535], d.p[92], 16, sum_25);
    const int acc12 = fast422::mac18(b[(n-d.p[93])&65535], d.p[96], 16, sum_26);
    const int acc13 = fast422::mac18(b[(n-d.p[97])&65535], d.p[100], 16, acc12);
    const int sum_29 = fast422::mac18(b[(n-262)&65535], d.p[106], 256, 0);
    const int acc14 = fast422::mac18(acc13, d.p[108], 256, sum_29);
    const int tapB15 = b[(n-d.p[25])&65535];
    const int tapB16 = b[(n-d.p[29])&65535];
    const int tapB17 = b[(n-d.p[33])&65535];
    const int tapB18 = b[(n-d.p[37])&65535];
    const int tapB19 = b[(n-d.p[41])&65535];
    const int tapB20 = b[(n-d.p[45])&65535];
    const int tapB21 = b[(n-d.p[49])&65535];
    const int tapB22 = b[(n-265)&65535];
    b[(n-261)&65535] = acc14;
    const int sum_32 = fast422::mac18(tapB15, 6, 16, fast422::mac18(tapB2, -128, 256, 0));
    const int sum_34 = fast422::mac18(tapB17, -8, 16, fast422::mac18(tapB16, 8, 16, sum_32));
    const int acc16 = fast422::mac18(tapB19, -8, 16, fast422::mac18(tapB18, 6, 16, sum_34));
    const int acc17 = fast422::mac18(tapB21, d.p[52], 16, fast422::mac18(tapB20, 6, 16, acc16));
    const int sum_39 = fast422::mac18(a[(n-d.p[57])&65535], 128, 256, 0);
    const int sum_40 = fast422::mac18(a[(n-d.p[63])&65535], 8, 16, sum_39);
    const int acc18 = fast422::mac18(a[(n-d.p[67])&65535], 6, 16, sum_40);
    const int sum_42 = fast422::mac18(a[(n-d.p[71])&65535], -8, 16, acc18);
    const int sum_43 = fast422::mac18(a[(n-d.p[75])&65535], 6, 16, sum_42);
    const int acc19 = fast422::mac18(a[(n-d.p[79])&65535], 8, 16, sum_43);
    const int sum_45 = fast422::mac18(a[(n-d.p[82])&65535], -8, 16, acc19);
    const int acc20 = fast422::mac18(acc17, 8, 16, fast422::mac18(acc17, 8, 16, sum_45));
    const int sum_48 = fast422::mac18(a[(n-d.p[91])&65535], 6, 16, acc20);
    const int sum_49 = fast422::mac18(a[(n-d.p[95])&65535], d.p[98], 16, sum_48);
    const int acc21 = fast422::mac18(a[(n-d.p[99])&65535], d.p[102], 16, sum_49);
    const int acc22 = fast422::mac18(a[(n-d.p[103])&65535], d.p[104], 16, acc21);
    const int sum_52 = fast422::mac18(a[(n-262)&65535], d.p[107], 256, 0);
    const int acc23 = fast422::mac18(acc22, d.p[113], 256, sum_52);
    const int tapA23 = a[(n-264)&65535];
    const int tapA24 = a[(n-265)&65535];
    a[(n-261)&65535] = acc23;
    const int acc24 = fast422::mac18(acc14, d.p[120], 256, fast422::mac18(tapB22, d.p[115], 256, 0));
    const int tapB23 = b[(n-264)&65535];
    b[(n-263)&65535] = acc24;
    a[(n-263)&65535] = fast422::mac18(acc23, d.p[123], 256, fast422::mac18(tapA24, d.p[119], 256, 0));
    const int tapB24 = b[(n-d.p[124])&65535];
    const int tapB25 = b[(n-d.p[127])&65535];
    b[(n-264)&65535] = acc24;
    const int sum_58 = fast422::mac18(tapB24, d.p[128], 256, tapB25);
    b[(n-d.p[134])&65535] = sum_58;
    b[(n-40960)&65535] = fast422::mac18(sum_58, d.p[138], 256, tapB24);
    const int tapA25 = a[(n-d.p[137])&65535];
    a[(n-264)&65535] = fast422::mac18(L, 16, 16, 0);
    const int acc27 = fast422::mac18(tapA25, d.p[142], 128, fast422::mac18(L, 10, 16, 0));
    a[(n-270)&65535] = acc27;
    const int tapB26 = b[(n-d.p[146])&65535];
    b[(n-264)&65535] = fast422::mac18(R, 16, 16, 0);
    const int acc29 = fast422::mac18(tapB26, d.p[153], 128, fast422::mac18(R, 10, 16, 0));
    const int tapB27 = b[(n-d.p[154])&65535];
    b[(n-270)&65535] = acc29;
    const int tapA26 = a[(n-d.p[152])&65535];
    const int sum_68 = fast422::mac18(acc27, d.p[151], 256, tapA25);
    const int acc30 = fast422::mac18(tapA26, d.p[157], 128, sum_68);
    const int tapA27 = a[(n-d.p[158])&65535];
    a[(n-d.p[161])&65535] = acc30;
    const int tapB28 = b[(n-d.p[160])&65535];
    b[(n-d.p[163])&65535] = fast422::mac18(acc29, d.p[159], 256, tapB26);
    const int tapA28 = a[(n-d.p[166])&65535];
    a[(n-40960)&65535] = fast422::mac18(acc30, d.p[165], 256, tapA26);
    const int sum_72 = fast422::mac18(tapB28, d.p[167], 256, 0);
    const int sum_73 = fast422::mac18(b[(n-d.p[168])&65535], d.p[171], 16, sum_72);
    const int acc33 = fast422::mac18(b[(n-d.p[172])&65535], d.p[175], 16, sum_73);
    const int sum_75 = fast422::mac18(b[(n-d.p[176])&65535], d.p[179], 16, acc33);
    const int sum_78 = fast422::mac18(sum_75, 112, 128, fast422::mac18(tapA27, d.p[185], 256, 0));
    const int acc35 = fast422::mac18(sum_78, d.p[189], 256, 0);
    const int acc36 = fast422::mac18(b[(n-257)&65535], d.p[191], 16, acc35);
    const int tapB33 = b[(n-d.p[192])&65535];
    b[(n-256)&65535] = acc36;
    const int sum_81 = fast422::mac18(tapA28, d.p[173], 256, 0);
    const int sum_82 = fast422::mac18(a[(n-d.p[174])&65535], d.p[177], 16, sum_81);
    const int acc37 = fast422::mac18(a[(n-d.p[178])&65535], d.p[180], 16, sum_82);
    const int sum_84 = fast422::mac18(a[(n-d.p[181])&65535], d.p[183], 16, acc37);
    const int sum_87 = fast422::mac18(sum_84, 112, 128, fast422::mac18(tapB27, d.p[186], 256, 0));
    const int acc39 = fast422::mac18(sum_87, d.p[193], 256, 0);
    const int acc40 = fast422::mac18(a[(n-257)&65535], d.p[197], 16, acc39);
    const int tapA33 = a[(n-d.p[198])&65535];
    a[(n-256)&65535] = acc40;
    const int acc41 = fast422::mac18(tapB33, d.p[199], 128, acc36);
    b[(n-d.p[202])&65535] = acc41;
    const int acc42 = fast422::mac18(tapA33, d.p[204], 128, acc40);
    a[(n-d.p[207])&65535] = acc42;
    const int tapB34 = b[(n-d.p[206])&65535];
    b[(n-d.p[209])&65535] = fast422::mac18(acc41, d.p[205], 256, tapB33);
    const int tapA34 = a[(n-d.p[212])&65535];
    a[(n-d.p[215])&65535] = fast422::mac18(acc42, d.p[211], 256, tapA33);
    const int sum_94 = fast422::mac18(tapB34, d.p[213], 256, 0);
    const int acc45 = fast422::mac18(b[(n-259)&65535], d.p[219], 256, sum_94);
    b[(n-258)&65535] = acc45;
    const int sum_96 = fast422::mac18(tapA34, d.p[217], 256, 0);
    const int acc46 = fast422::mac18(a[(n-259)&65535], d.p[220], 256, sum_96);
    a[(n-258)&65535] = acc46;
    const int tapB36 = b[(n-d.p[228])&65535];
    const int sum_98 = fast422::mac18(tapB34, d.p[221], 256, 0);
    const int sum_99 = fast422::mac18(acc45, d.p[227], 256, sum_98);
    const int acc47 = fast422::mac18(tapB36, d.p[231], 128, sum_99);
    b[(n-d.p[232])&65535] = acc47;
    const int sum_101 = fast422::mac18(tapA34, d.p[224], 256, 0);
    const int acc48 = fast422::mac18(acc46, d.p[229], 256, sum_101);
    const int tapA36 = a[(n-d.p[230])&65535];
    const int acc49 = fast422::mac18(tapA36, d.p[234], 128, acc48);
    const int acc50 = fast422::mac18(acc47, d.p[235], 256, tapB36);
    const int tapB37 = b[(n-d.p[236])&65535];
    const Stereo out{d.s[3], d.s[4]};
    d.s[0] = acc49;
    d.s[1] = acc50;
    d.s[2] = tapB37;
    d.s[3] = tapA23;
    d.s[4] = tapB23;
    d.s[5] = tapA36;
    return out;
}
