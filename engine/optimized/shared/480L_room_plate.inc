Stereo kernel_480L_room_plate(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_room_plate(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        0,1,6,0,-128,0,8,0,6,0,-8,0,8,0,6,0,
        -8,0,-8,0,6,0,6,0,-8,0,6,0,-1024,132,-1024,132,
        -1024,-1024,-1024,131,1,-1024,131,1,-1024,0,-1024,0,-1024,0,1,-1024,
        -1024,0,0,1,-1024,0,128,0,-8,0,128,0,6,0,-8,0,
        -8,0,6,0,6,0,-8,0,8,0,6,0,-8,0,8,0,
        6,0,1,-8,0,0,0,6,0,-1024,0,-1024,0,-1024,136,-1024,
        0,1,0,136,-1024,-1024,-1024,137,134,135,1,-1024,137,-1024,135,1,
        134,-1024,-1024,133,1,-1024,0,133,1,139,-1024,0,-1024,0,1,10,
        0,-1024,16,40960,1,-1024,136,1,10,0,0,1,136,1,-1024,0,
        -1024,0,0,1,-1024,0,-1024,0,0,1,-1024,0,-1024,250,1,-1024,
        -1024,0,250,1,138,1,-1024,0,-1024,0,40960,1,-1024,0,-1024,0,
        -1024,0,-1024,0,-1024,-1024,0,0,-1024,-1024,-1024,112,112,-1024,129,-1024,
        0,-1024,129,128,1,-1024,0,-1024,128,1,0,1,-1024,-1024,0,0,
        1,0,1,-1024,0,-1024,0,0,1,-1024,0,-1024,0,1,-1024,-1024,
        0,0,1,0,1,-1024,0,-128,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,-1,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-2048,-1,-2048,-1,
        -2048,-2048,-2048,-1,-1,-2048,-1,-1,-2048,0,-2048,0,-2048,0,-1,-2048,
        -2048,0,0,-1,-2048,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,-1,0,-1,0,-1,0,-2048,0,-2048,0,-2048,-1,-2048,
        0,-1,-1,-1,-2048,-2048,-2048,-1,-1,-1,-1,-2048,-1,-2048,-1,-1,
        -1,-2048,-2048,-1,-1,-2048,0,-1,-1,-1,-2048,-1,-2048,0,-1,-1,
        0,-2048,-1,-1,-1,-2048,-1,-1,-1,0,0,-1,-1,-1,-2048,0,
        -2048,0,0,-1,-2048,0,-2048,0,0,-1,-2048,0,-2048,-1,-1,-2048,
        -2048,0,-1,-1,-1,-1,-2048,0,-2048,0,-1,-1,-2048,0,-2048,0,
        -2048,0,-2048,0,-2048,-2048,0,-1,-2048,-2048,-2048,-1,-1,-2048,-1,-2048,
        0,-2048,-1,-1,-1,-2048,0,-2048,-1,-1,0,-1,-2048,-2048,0,0,
        -1,0,-1,-2048,0,-2048,0,0,-1,-2048,0,-2048,0,-1,-2048,-2048,
        0,0,-1,0,-1,-2048,0,-1,0,0,0,0,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_room_plate",d.p,origin,mask,233);
#endif
        return kernel_480L_room_plate(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    a[(n-d.p[0])&65535] = d.s[0];
    const int tapB2 = b[(n-d.p[23])&65535];
    const int sum_1 = fast422::mac18(tapB2, d.p[28], 256, 0);
    const int acc1 = fast422::mac18(b[(n-132)&65535], d.p[32], 256, sum_1);
    const int tapB3 = b[(n-d.p[3])&65535];
    const int tapB4 = b[(n-d.p[7])&65535];
    const int tapB5 = b[(n-d.p[11])&65535];
    const int tapB6 = b[(n-d.p[15])&65535];
    const int tapB7 = b[(n-d.p[19])&65535];
    b[(n-131)&65535] = acc1;
    const int tapA2 = a[(n-d.p[27])&65535];
    const int sum_3 = fast422::mac18(tapA2, d.p[30], 256, 0);
    const int acc2 = fast422::mac18(a[(n-132)&65535], d.p[33], 256, sum_3);
    const int tapA3 = a[(n-d.p[5])&65535];
    const int tapA4 = a[(n-d.p[9])&65535];
    const int tapA5 = a[(n-d.p[13])&65535];
    const int tapA6 = a[(n-d.p[17])&65535];
    const int tapA7 = a[(n-d.p[21])&65535];
    const int tapA8 = a[(n-d.p[25])&65535];
    a[(n-131)&65535] = acc2;
    const int tapB8 = b[(n-d.p[41])&65535];
    const int sum_6 = fast422::mac18(acc1, d.p[40], 256, fast422::mac18(tapB2, d.p[34], 256, 0));
    const int acc3 = fast422::mac18(tapB8, d.p[44], 128, sum_6);
    b[(n-d.p[45])&65535] = acc3;
    const int tapA9 = a[(n-d.p[43])&65535];
    const int sum_9 = fast422::mac18(acc2, d.p[42], 256, fast422::mac18(tapA2, d.p[37], 256, 0));
    const int acc4 = fast422::mac18(tapA9, d.p[47], 128, sum_9);
    a[(n-d.p[50])&65535] = acc4;
    const int tapB9 = b[(n-d.p[49])&65535];
    const int tapB10 = b[(n-d.p[55])&65535];
    const int tapB11 = b[(n-d.p[57])&65535];
    const int tapB12 = b[(n-d.p[61])&65535];
    const int tapB13 = b[(n-d.p[65])&65535];
    const int tapB14 = b[(n-d.p[69])&65535];
    const int tapB15 = b[(n-d.p[73])&65535];
    const int tapB16 = b[(n-d.p[77])&65535];
    b[(n-d.p[81])&65535] = fast422::mac18(acc3, d.p[48], 256, tapB8);
    const int tapA10 = a[(n-d.p[53])&65535];
    const int tapA11 = a[(n-d.p[59])&65535];
    const int tapA12 = a[(n-d.p[63])&65535];
    const int tapA13 = a[(n-d.p[67])&65535];
    const int tapA14 = a[(n-d.p[71])&65535];
    const int tapA15 = a[(n-d.p[75])&65535];
    const int tapA16 = a[(n-d.p[79])&65535];
    const int tapA17 = a[(n-d.p[84])&65535];
    const int tapA18 = a[(n-d.p[88])&65535];
    const int tapA19 = a[(n-d.p[92])&65535];
    a[(n-d.p[96])&65535] = fast422::mac18(acc4, d.p[52], 256, tapA9);
    const int sum_14 = fast422::mac18(tapA3, 6, 16, fast422::mac18(d.s[1], -128, 256, 0));
    const int sum_16 = fast422::mac18(tapA5, -8, 16, fast422::mac18(tapA4, 8, 16, sum_14));
    const int acc8 = fast422::mac18(tapA7, -8, 16, fast422::mac18(tapA6, 6, 16, sum_16));
    const int sum_20 = fast422::mac18(tapB9, 128, 256, fast422::mac18(tapA8, 6, 16, acc8));
    const int sum_22 = fast422::mac18(tapB11, 6, 16, fast422::mac18(tapB10, -8, 16, sum_20));
    const int acc10 = fast422::mac18(tapB13, 6, 16, fast422::mac18(tapB12, -8, 16, sum_22));
    const int sum_26 = fast422::mac18(tapB15, -8, 16, fast422::mac18(tapB14, 8, 16, acc10));
    const int acc11 = fast422::mac18(tapB16, 6, 16, sum_26);
    const int sum_29 = fast422::mac18(b[(n-d.p[86])&65535], d.p[89], 16, acc11);
    const int acc12 = fast422::mac18(b[(n-d.p[90])&65535], d.p[93], 16, sum_29);
    const int sum_31 = fast422::mac18(b[(n-136)&65535], d.p[100], 256, 0);
    const int acc13 = fast422::mac18(acc12, d.p[102], 256, sum_31);
    const int tapB20 = b[(n-137)&65535];
    b[(n-135)&65535] = acc13;
    const int sum_34 = fast422::mac18(tapB3, 8, 16, fast422::mac18(d.s[3], 6, 16, d.s[2]));
    const int sum_36 = fast422::mac18(tapB5, 6, 16, fast422::mac18(tapB4, -8, 16, sum_34));
    const int acc15 = fast422::mac18(tapB7, 6, 16, fast422::mac18(tapB6, -8, 16, sum_36));
    const int sum_40 = fast422::mac18(tapA11, -8, 16, fast422::mac18(tapA10, 128, 256, acc15));
    const int sum_42 = fast422::mac18(tapA13, -8, 16, fast422::mac18(tapA12, 6, 16, sum_40));
    const int acc17 = fast422::mac18(tapA15, 8, 16, fast422::mac18(tapA14, 6, 16, sum_42));
    const int sum_46 = fast422::mac18(tapA17, 6, 16, fast422::mac18(tapA16, -8, 16, acc17));
    const int sum_48 = fast422::mac18(tapA19, d.p[95], 16, fast422::mac18(tapA18, d.p[91], 16, sum_46));
    const int sum_50 = fast422::mac18(a[(n-136)&65535], d.p[101], 256, 0);
    const int acc20 = fast422::mac18(sum_48, d.p[107], 256, sum_50);
    const int tapA21 = a[(n-134)&65535];
    const int tapA22 = a[(n-137)&65535];
    a[(n-135)&65535] = acc20;
    const int tapB21 = b[(n-134)&65535];
    b[(n-133)&65535] = fast422::mac18(acc13, d.p[114], 256, fast422::mac18(tapB20, d.p[109], 256, 0));
    a[(n-133)&65535] = fast422::mac18(acc20, d.p[117], 256, fast422::mac18(tapA22, d.p[113], 256, 0));
    const int tapB22 = b[(n-d.p[118])&65535];
    const int sum_56 = fast422::mac18(tapB22, d.p[122], 256, b[(n-139)&65535]);
    b[(n-d.p[125])&65535] = sum_56;
    b[(n-40960)&65535] = fast422::mac18(sum_56, d.p[129], 256, tapB22);
    const int tapA23 = a[(n-d.p[128])&65535];
    a[(n-136)&65535] = fast422::mac18(L, d.p[124], 16, 0);
    const int acc24 = fast422::mac18(tapA23, d.p[133], 128, fast422::mac18(L, 10, 16, 0));
    a[(n-d.p[138])&65535] = acc24;
    const int tapB24 = b[(n-d.p[137])&65535];
    b[(n-136)&65535] = fast422::mac18(R, 16, 16, 0);
    const int acc26 = fast422::mac18(tapB24, d.p[144], 128, fast422::mac18(R, 10, 16, 0));
    const int tapB25 = b[(n-d.p[145])&65535];
    b[(n-d.p[146])&65535] = acc26;
    const int tapA24 = a[(n-d.p[143])&65535];
    const int sum_65 = fast422::mac18(acc24, d.p[142], 256, tapA23);
    const int acc27 = fast422::mac18(tapA24, d.p[148], 128, sum_65);
    const int tapA25 = a[(n-d.p[149])&65535];
    a[(n-d.p[152])&65535] = acc27;
    const int tapB26 = b[(n-d.p[151])&65535];
    const int sum_67 = fast422::mac18(acc26, d.p[150], 256, tapB24);
    const int acc28 = fast422::mac18(tapB26, d.p[156], 128, sum_67);
    b[(n-250)&65535] = acc28;
    const int tapA26 = a[(n-d.p[155])&65535];
    const int sum_69 = fast422::mac18(acc27, d.p[154], 256, tapA24);
    const int acc29 = fast422::mac18(tapA26, d.p[159], 128, sum_69);
    a[(n-250)&65535] = acc29;
    const int tapB27 = b[(n-d.p[161])&65535];
    b[(n-138)&65535] = fast422::mac18(acc28, d.p[160], 256, tapB26);
    const int tapA27 = a[(n-d.p[167])&65535];
    a[(n-40960)&65535] = fast422::mac18(acc29, d.p[166], 256, tapA26);
    const int sum_73 = fast422::mac18(tapB27, d.p[168], 256, 0);
    const int sum_74 = fast422::mac18(b[(n-d.p[169])&65535], d.p[172], 16, sum_73);
    const int acc32 = fast422::mac18(b[(n-d.p[173])&65535], d.p[176], 16, sum_74);
    const int sum_76 = fast422::mac18(b[(n-d.p[177])&65535], d.p[180], 16, acc32);
    const int sum_79 = fast422::mac18(sum_76, 112, 128, fast422::mac18(tapA25, d.p[185], 256, 0));
    const int acc34 = fast422::mac18(sum_79, d.p[189], 256, 0);
    const int acc35 = fast422::mac18(b[(n-129)&65535], d.p[191], 16, acc34);
    const int tapB32 = b[(n-d.p[192])&65535];
    b[(n-128)&65535] = acc35;
    const int sum_82 = fast422::mac18(tapA27, d.p[174], 256, 0);
    const int sum_83 = fast422::mac18(a[(n-d.p[175])&65535], d.p[178], 16, sum_82);
    const int acc36 = fast422::mac18(a[(n-d.p[179])&65535], d.p[181], 16, sum_83);
    const int acc37 = fast422::mac18(a[(n-d.p[182])&65535], d.p[184], 256, acc36);
    const int sum_87 = fast422::mac18(acc37, 112, 128, fast422::mac18(tapB25, d.p[186], 256, 0));
    const int acc38 = fast422::mac18(sum_87, d.p[193], 256, 0);
    const int acc39 = fast422::mac18(a[(n-129)&65535], d.p[197], 16, acc38);
    const int tapA32 = a[(n-d.p[198])&65535];
    a[(n-128)&65535] = acc39;
    const int acc40 = fast422::mac18(tapB32, d.p[199], 128, acc35);
    b[(n-d.p[202])&65535] = acc40;
    const int acc41 = fast422::mac18(tapA32, d.p[204], 128, acc39);
    a[(n-d.p[207])&65535] = acc41;
    const int tapB33 = b[(n-d.p[206])&65535];
    b[(n-d.p[209])&65535] = fast422::mac18(acc40, d.p[205], 256, tapB32);
    const int tapA33 = a[(n-d.p[212])&65535];
    a[(n-d.p[215])&65535] = fast422::mac18(acc41, d.p[211], 256, tapA32);
    const int tapB34 = b[(n-d.p[214])&65535];
    const int sum_94 = fast422::mac18(tapB33, d.p[213], 256, 0);
    const int acc44 = fast422::mac18(tapB34, d.p[219], 128, sum_94);
    b[(n-d.p[220])&65535] = acc44;
    const int tapA34 = a[(n-d.p[218])&65535];
    const int sum_96 = fast422::mac18(tapA33, d.p[217], 256, 0);
    const int acc45 = fast422::mac18(tapA34, d.p[222], 128, sum_96);
    a[(n-d.p[225])&65535] = acc45;
    const int tapB35 = b[(n-d.p[224])&65535];
    b[(n-d.p[227])&65535] = fast422::mac18(acc44, d.p[223], 256, tapB34);
    const int acc47 = fast422::mac18(acc45, d.p[229], 256, tapA34);
    const int tapA35 = a[(n-d.p[230])&65535];
    const int acc48 = fast422::mac18(tapB35, -128, 256, 0);
    const int tapB36 = b[(n-d.p[232])&65535];
    const Stereo out{d.s[4], d.s[5]};
    d.s[0] = acc47;
    d.s[1] = tapA35;
    d.s[2] = acc48;
    d.s[3] = tapB36;
    d.s[4] = tapA21;
    d.s[5] = tapB21;
    return out;
}
