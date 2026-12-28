Stereo kernel_480L_ambience(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_ambience(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        0,-1024,0,1,11,0,0,17,1,9,0,0,1,1,7,0,
        0,0,5,11,0,0,0,-9,0,4,0,7,3,0,0,0,
        3,0,5,0,4,0,192,0,3,0,9,0,3,0,7,0,
        6,0,192,0,5,0,9,4,0,15,0,3,7,0,15,0,
        6,0,3,0,0,0,361,1,5,0,4,0,0,3,0,-1024,
        20,3,9,0,7,0,-1024,361,1,1561,0,19,-1024,0,1,9,
        0,19,1,7,0,0,1,1561,-1024,0,-1024,0,1,0,18,1,
        -1024,0,1,0,1,-1024,0,-1024,0,0,-1024,1561,1,0,1,-1024,
        -1024,0,5,1561,1,-1024,0,-1024,4,1,5,128,-1024,0,4,1,
        0,0,16,1560,1,0,0,128,60535,1,16,1560,1,-1024,0,0,
        0,60535,1,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,
        0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,
        0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,
        0,-1024,0,-1024,-1024,0,15,0,3,15,-1024,0,-1024,3,0,-1024,
        361,4,-1024,0,1,15,17,0,14,1,-1024,1,1,-1024,361,0,
    };
    alignas(64) static constexpr int mask[]={
        0,-2048,0,-1,-1,0,-1,-1,-1,-1,0,-1,-1,-1,-1,0,
        -1,0,-1,-1,0,-1,0,-1,0,-1,0,-1,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,-1,0,-1,0,-1,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,-1,-1,0,-1,0,0,-1,0,-2048,
        -1,-1,-1,0,-1,0,-2048,-1,-1,-1,-1,-1,-2048,0,-1,-1,
        -1,-1,-1,-1,0,0,-1,-1,-2048,0,-2048,0,-1,-1,-1,-1,
        -2048,0,-1,0,-1,-2048,0,-2048,-1,0,-2048,-1,-1,0,-1,-2048,
        -2048,0,-1,-1,-1,-2048,0,-2048,-1,-1,-1,-1,-2048,-1,-1,-1,
        -1,0,-1,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-2048,0,-1,
        0,-1,-1,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,
        0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,
        0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,
        0,-2048,0,-2048,-2048,0,-1,0,-1,-1,-2048,0,-2048,-1,0,-2048,
        -1,-1,-2048,0,-1,-1,-1,-1,-1,-1,-2048,-1,-1,-2048,-1,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_ambience",d.p,origin,mask,239);
#endif
        return kernel_480L_ambience(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    b[(n-d.p[2])&65535] = d.s[1];
    b[(n-17)&65535] = d.s[1];
    const int sum_1 = fast422::mac18(d.s[2], d.p[1], 16, d.s[1]);
    b[(n-1)&65535] = sum_1;
    const int acc2 = fast422::mac18(b[(n-d.p[17])&65535], 11, 16, sum_1);
    const int sum_6 = fast422::mac18(b[(n-d.p[20])&65535], -9, 16, acc2);
    const int sum_7 = fast422::mac18(b[(n-d.p[24])&65535], 7, 16, sum_6);
    const int sum_9 = fast422::mac18(b[(n-d.p[31])&65535], 5, 16, sum_7);
    const int sum_10 = fast422::mac18(b[(n-d.p[35])&65535], 4, 16, sum_9);
    const int acc4 = fast422::mac18(b[(n-d.p[37])&65535], 3, 16, sum_10);
    const int acc5 = fast422::mac18(b[(n-d.p[41])&65535], 3, 16, acc4);
    const int sum_13 = fast422::mac18(a[(n-d.p[33])&65535], 192, 256, 0);
    const int sum_14 = fast422::mac18(a[(n-d.p[39])&65535], 9, 16, sum_13);
    const int acc6 = fast422::mac18(a[(n-d.p[43])&65535], 7, 16, sum_14);
    const int sum_16 = fast422::mac18(a[(n-d.p[47])&65535], 6, 16, acc6);
    const int sum_17 = fast422::mac18(a[(n-d.p[49])&65535], 5, 16, sum_16);
    const int acc7 = fast422::mac18(a[(n-d.p[53])&65535], 4, 16, sum_17);
    const int sum_19 = fast422::mac18(a[(n-d.p[56])&65535], 3, 16, acc7);
    const int sum_20 = fast422::mac18(acc5, 15, 16, sum_19);
    const int tapA9 = a[(n-d.p[0])&65535];
    const int tapA10 = a[(n-d.p[5])&65535];
    const int tapA11 = a[(n-d.p[10])&65535];
    const int tapA12 = a[(n-d.p[15])&65535];
    const int tapA13 = a[(n-d.p[22])&65535];
    const int tapA14 = a[(n-d.p[26])&65535];
    const int tapA15 = a[(n-d.p[29])&65535];
    const int tapA16 = a[(n-d.p[67])&65535];
    a[(n-361)&65535] = fast422::mac18(a[(n-d.p[63])&65535], 3, 16, sum_20);
    const int tapB12 = b[(n-d.p[65])&65535];
    const int sum_23 = fast422::mac18(tapA10, 9, 16, fast422::mac18(tapA9, 11, 16, 0));
    const int sum_25 = fast422::mac18(tapA12, 5, 16, fast422::mac18(tapA11, 7, 16, sum_23));
    const int sum_28 = fast422::mac18(tapA14, 3, 16, fast422::mac18(tapA13, 4, 16, sum_25));
    const int sum_30 = fast422::mac18(b[(n-d.p[45])&65535], 192, 256, 0);
    const int sum_31 = fast422::mac18(b[(n-d.p[51])&65535], 9, 16, sum_30);
    const int acc12 = fast422::mac18(fast422::mac18(tapA15, 3, 16, sum_28), 15, 16, sum_31);
    const int sum_33 = fast422::mac18(b[(n-d.p[58])&65535], 7, 16, acc12);
    const int sum_34 = fast422::mac18(b[(n-d.p[61])&65535], 6, 16, sum_33);
    const int sum_36 = fast422::mac18(b[(n-d.p[69])&65535], 5, 16, sum_34);
    const int sum_37 = fast422::mac18(b[(n-d.p[73])&65535], 4, 16, sum_36);
    const int acc14 = fast422::mac18(b[(n-d.p[75])&65535], 3, 16, sum_37);
    const int tapB17 = b[(n-d.p[83])&65535];
    b[(n-361)&65535] = fast422::mac18(b[(n-d.p[78])&65535], 3, 16, acc14);
    const int acc16 = fast422::mac18(tapB12, d.p[79], 256, a[(n-d.p[76])&65535]);
    const int acc17 = fast422::mac18(acc16, 7, 16, fast422::mac18(a[(n-20)&65535], 9, 16, 0));
    const int tapA19 = a[(n-d.p[85])&65535];
    const int tapA20 = a[(n-1561)&65535];
    a[(n-d.p[93])&65535] = acc17;
    a[(n-19)&65535] = acc17;
    const int sum_43 = fast422::mac18(tapA19, d.p[92], 256, tapA20);
    a[(n-d.p[101])&65535] = sum_43;
    const int sum_47 = fast422::mac18(b[(n-19)&65535], 9, 16, 0);
    const int acc20 = fast422::mac18(fast422::mac18(tapA16, d.p[86], 256, tapB17), 7, 16, sum_47);
    const int tapB19 = b[(n-d.p[100])&65535];
    const int tapB20 = b[(n-1561)&65535];
    b[(n-d.p[107])&65535] = acc20;
    b[(n-18)&65535] = acc20;
    const int sum_49 = fast422::mac18(tapB19, d.p[106], 256, tapB20);
    b[(n-d.p[113])&65535] = sum_49;
    const int tapA21 = a[(n-d.p[105])&65535];
    const int acc22 = fast422::mac18(tapA21, d.p[112], 128, fast422::mac18(sum_43, d.p[104], 256, tapA19));
    a[(n-d.p[115])&65535] = acc22;
    const int tapA22 = a[(n-d.p[121])&65535];
    a[(n-1561)&65535] = fast422::mac18(acc22, d.p[119], 256, tapA21);
    const int tapB21 = b[(n-d.p[118])&65535];
    const int acc24 = fast422::mac18(tapB21, d.p[122], 128, fast422::mac18(sum_49, d.p[117], 256, tapB19));
    b[(n-d.p[125])&65535] = acc24;
    const int tapB22 = b[(n-d.p[129])&65535];
    b[(n-1561)&65535] = fast422::mac18(acc24, d.p[128], 256, tapB21);
    const int sum_58 = fast422::mac18(tapA22, d.p[127], 256, 0);
    const int tapA23 = a[(n-5)&65535];
    const int tapA24 = a[(n-d.p[134])&65535];
    a[(n-4)&65535] = fast422::mac18(d.s[0], d.p[133], 256, sum_58);
    const int tapB23 = b[(n-5)&65535];
    b[(n-4)&65535] = fast422::mac18(sum_1, d.p[140], 256, fast422::mac18(tapB22, d.p[135], 256, 0));
    a[(n-1560)&65535] = fast422::mac18(tapA24, 128, 256, 0);
    const int tapA25 = a[(n-d.p[150])&65535];
    a[(n-60535)&65535] = fast422::mac18(L, 16, 16, 0);
    b[(n-1560)&65535] = fast422::mac18(b[(n-d.p[145])&65535], 128, 256, 0);
    const int tapB25 = b[(n-d.p[160])&65535];
    b[(n-60535)&65535] = fast422::mac18(R, 16, 16, 0);
    const int sum_70 = fast422::mac18(tapB25, d.p[165], 256, 0);
    const int sum_71 = fast422::mac18(b[(n-d.p[166])&65535], d.p[169], 256, sum_70);
    const int acc32 = fast422::mac18(b[(n-d.p[170])&65535], d.p[173], 256, sum_71);
    const int sum_73 = fast422::mac18(b[(n-d.p[174])&65535], d.p[177], 256, acc32);
    const int sum_74 = fast422::mac18(b[(n-d.p[178])&65535], d.p[181], 256, sum_73);
    const int acc33 = fast422::mac18(b[(n-d.p[182])&65535], d.p[185], 256, sum_74);
    const int sum_76 = fast422::mac18(b[(n-d.p[186])&65535], d.p[189], 256, acc33);
    const int acc34 = fast422::mac18(b[(n-d.p[190])&65535], d.p[193], 256, sum_76);
    const int sum_78 = fast422::mac18(a[(n-d.p[188])&65535], d.p[191], 256, 0);
    const int sum_79 = fast422::mac18(a[(n-d.p[192])&65535], d.p[195], 256, sum_78);
    const int acc35 = fast422::mac18(a[(n-d.p[196])&65535], d.p[199], 256, sum_79);
    const int sum_81 = fast422::mac18(a[(n-d.p[200])&65535], d.p[203], 256, acc35);
    const int sum_82 = fast422::mac18(a[(n-d.p[204])&65535], d.p[207], 256, sum_81);
    const int acc36 = fast422::mac18(a[(n-d.p[208])&65535], d.p[211], 256, sum_82);
    const int sum_84 = fast422::mac18(acc34, 15, 16, acc36);
    const int acc37 = fast422::mac18(a[(n-d.p[215])&65535], 3, 16, sum_84);
    const int sum_86 = fast422::mac18(a[(n-15)&65535], d.p[220], 16, 0);
    const int acc38 = fast422::mac18(acc37, d.p[223], 16, sum_86);
    const int tapA34 = a[(n-d.p[158])&65535];
    const int tapA35 = a[(n-d.p[164])&65535];
    const int tapA36 = a[(n-d.p[168])&65535];
    const int tapA37 = a[(n-d.p[172])&65535];
    const int tapA38 = a[(n-d.p[176])&65535];
    const int tapA39 = a[(n-d.p[180])&65535];
    const int tapA40 = a[(n-d.p[184])&65535];
    const int tapA41 = a[(n-361)&65535];
    a[(n-d.p[227])&65535] = acc38;
    a[(n-14)&65535] = acc38;
    const int sum_88 = fast422::mac18(tapA41, d.p[226], 16, acc38);
    a[(n-1)&65535] = sum_88;
    const int sum_90 = fast422::mac18(tapA25, d.p[157], 256, 0);
    const int sum_91 = fast422::mac18(tapA34, d.p[163], 256, sum_90);
    const int acc40 = fast422::mac18(tapA35, d.p[167], 256, sum_91);
    const int sum_93 = fast422::mac18(tapA36, d.p[171], 256, acc40);
    const int sum_94 = fast422::mac18(tapA37, d.p[175], 256, sum_93);
    const int acc41 = fast422::mac18(tapA38, d.p[179], 256, sum_94);
    const int sum_96 = fast422::mac18(tapA39, d.p[183], 256, acc41);
    const int acc43 = fast422::mac18(b[(n-d.p[194])&65535], d.p[197], 256, 0);
    const int acc44 = fast422::mac18(b[(n-d.p[198])&65535], d.p[201], 256, acc43);
    const int acc45 = fast422::mac18(b[(n-d.p[202])&65535], d.p[205], 256, acc44);
    const int acc46 = fast422::mac18(b[(n-d.p[206])&65535], d.p[209], 256, acc45);
    const int acc47 = fast422::mac18(b[(n-d.p[210])&65535], d.p[212], 256, acc46);
    const int acc48 = fast422::mac18(b[(n-d.p[213])&65535], d.p[218], 256, acc47);
    const int acc49 = fast422::mac18(b[(n-d.p[219])&65535], 3, 16, acc48);
    const int sum_105 = fast422::mac18(b[(n-d.p[222])&65535], 4, 16, acc49);
    const int acc50 = fast422::mac18(fast422::mac18(tapA40, d.p[187], 256, sum_96), 15, 16, sum_105);
    const int sum_107 = fast422::mac18(b[(n-17)&65535], d.p[234], 16, 0);
    const int acc51 = fast422::mac18(acc50, d.p[237], 16, sum_107);
    const int tapB42 = b[(n-361)&65535];
    const Stereo out{d.s[3], d.s[4]};
    d.s[0] = sum_88;
    d.s[1] = acc51;
    d.s[2] = tapB42;
    d.s[3] = tapA23;
    d.s[4] = tapB23;
    return out;
}
