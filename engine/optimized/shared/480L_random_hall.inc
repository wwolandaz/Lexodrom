Stereo kernel_480L_random_hall(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_random_hall(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        -1024,0,-1024,-1024,267,-1024,0,-1024,266,1,-1024,0,-1024,266,1,0,
        1,-1024,-1024,0,0,1,0,1,-1024,0,-1024,0,0,1,-1024,0,
        -1024,0,8,0,-1024,0,8,0,6,0,-1024,0,8,0,6,0,
        -1024,0,-1024,0,6,0,8,0,-1024,0,6,0,-1024,0,-1024,0,
        6,0,-1024,0,-1024,0,-1024,0,6,0,-1024,0,8,0,8,0,
        6,0,8,8,0,8,8,8,0,8,6,0,8,0,-1024,0,
        6,0,-1024,262,-1024,0,-1024,262,-1024,-1024,-1024,264,-1024,261,1,-1024,
        -1024,261,1,-1024,264,-1024,-1024,0,0,-1024,-1024,263,1,263,1,0,
        1,-1024,0,-1024,0,45760,1,-1024,40960,1,-1024,0,270,1,40960,1,
        -1024,0,-1024,0,270,1,-1024,-1024,0,1,0,1,-1024,-1024,0,45760,
        1,-1024,0,-1024,0,-1024,257,-1024,0,-1024,-1024,257,-1024,0,-1024,256,
        1,-1024,0,-1024,256,1,0,1,-1024,-1024,0,0,1,0,1,-1024,
        0,-1024,0,0,1,-1024,0,-1024,0,0,-1024,0,-1024,0,1,0,
        0,1,-1024,0,1,-1024,0,0,1,0,-1024,0,-1024,0,0,0,
        0,1,-1024,0,0,-1024,0,0,1,259,-1024,259,-1024,0,0,0,
        -1024,0,0,-1024,-1024,-1024,258,1,-1024,0,-1024,258,1,-1024,266,0,
    };
    alignas(64) static constexpr int mask[]={
        -2048,0,-2048,-2048,-1,-2048,0,-2048,-1,-1,-2048,0,-2048,-1,-1,0,
        -1,-2048,-2048,0,0,-1,0,-1,-2048,0,-2048,0,0,-1,-2048,0,
        -2048,0,-1,0,-2048,0,-1,0,-1,0,-2048,0,-1,0,-1,0,
        -2048,0,-2048,0,-1,0,-1,0,-2048,0,-1,0,-2048,0,-2048,0,
        -1,0,-2048,0,-2048,0,-2048,0,-1,0,-2048,0,-1,0,-1,0,
        -1,0,-1,-1,0,-1,-1,-1,0,-1,-1,0,-1,0,-2048,0,
        -1,0,-2048,-1,-2048,0,-2048,-1,-2048,-2048,-2048,-1,-2048,-1,-1,-2048,
        -2048,-1,-1,-2048,-1,-2048,-2048,0,0,-2048,-2048,-1,-1,-1,-1,0,
        -1,-2048,0,-2048,0,-1,-1,-2048,-1,-1,-2048,0,-1,-1,-1,-1,
        -2048,0,-2048,0,-1,-1,-2048,-2048,0,-1,0,-1,-2048,-2048,0,-1,
        -1,-2048,0,-2048,0,-2048,-1,-2048,0,-2048,-2048,-1,-2048,0,-2048,-1,
        -1,-2048,0,-2048,-1,-1,0,-1,-2048,-2048,0,0,-1,0,-1,-2048,
        0,-2048,0,0,-1,-2048,0,-2048,0,0,-2048,0,-2048,0,-1,0,
        0,-1,-2048,0,-1,-2048,0,0,-1,0,-2048,0,-2048,0,0,0,
        0,-1,-2048,0,0,-2048,0,0,-1,-1,-2048,-1,-2048,0,0,0,
        -2048,0,0,-2048,-2048,-2048,-1,-1,-2048,0,-2048,-1,-1,-2048,-1,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_random_hall",d.p,origin,mask,255);
#endif
        return kernel_480L_random_hall(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    const int acc1 = fast422::mac18(d.s[2], d.p[5], 16, fast422::mac18(d.s[3], d.p[2], 16, 0));
    const int tapB1 = b[(n-d.p[6])&65535];
    b[(n-266)&65535] = acc1;
    const int sum_3 = fast422::mac18(d.s[1], d.p[0], 16, d.s[0]);
    const int acc2 = fast422::mac18(a[(n-d.p[1])&65535], d.p[3], 16, sum_3);
    const int sum_5 = fast422::mac18(a[(n-267)&65535], d.p[7], 16, 0);
    const int acc3 = fast422::mac18(acc2, d.p[10], 16, sum_5);
    const int tapA3 = a[(n-d.p[11])&65535];
    a[(n-266)&65535] = acc3;
    const int acc4 = fast422::mac18(tapB1, d.p[12], 128, acc1);
    b[(n-d.p[15])&65535] = acc4;
    const int acc5 = fast422::mac18(tapA3, d.p[17], 128, acc3);
    a[(n-d.p[20])&65535] = acc5;
    const int tapB2 = b[(n-d.p[19])&65535];
    b[(n-d.p[22])&65535] = fast422::mac18(acc4, d.p[18], 256, tapB1);
    const int tapA4 = a[(n-d.p[25])&65535];
    a[(n-d.p[28])&65535] = fast422::mac18(acc5, d.p[24], 256, tapA3);
    const int sum_11 = fast422::mac18(tapA4, d.p[30], 256, 0);
    const int sum_12 = fast422::mac18(a[(n-d.p[31])&65535], d.p[36], 256, sum_11);
    const int acc8 = fast422::mac18(a[(n-d.p[37])&65535], d.p[42], 256, sum_12);
    const int sum_14 = fast422::mac18(a[(n-d.p[43])&65535], d.p[48], 256, acc8);
    const int sum_15 = fast422::mac18(a[(n-d.p[49])&65535], 6, 16, sum_14);
    const int acc9 = fast422::mac18(a[(n-d.p[53])&65535], 8, 16, sum_15);
    const int sum_17 = fast422::mac18(a[(n-d.p[55])&65535], 6, 16, acc9);
    const int acc10 = fast422::mac18(a[(n-d.p[59])&65535], d.p[60], 16, sum_17);
    const int sum_19 = fast422::mac18(b[(n-d.p[51])&65535], d.p[56], 256, 0);
    const int sum_20 = fast422::mac18(b[(n-d.p[57])&65535], d.p[62], 256, sum_19);
    const int acc11 = fast422::mac18(b[(n-d.p[63])&65535], 6, 16, sum_20);
    const int sum_22 = fast422::mac18(b[(n-d.p[65])&65535], d.p[68], 256, acc11);
    const int sum_23 = fast422::mac18(b[(n-d.p[69])&65535], d.p[74], 256, sum_22);
    const int acc12 = fast422::mac18(b[(n-d.p[75])&65535], 8, 16, sum_23);
    const int sum_25 = fast422::mac18(b[(n-d.p[79])&65535], 8, 16, acc12);
    const int acc13 = fast422::mac18(acc10, 8, 16, fast422::mac18(acc10, 8, 16, sum_25));
    const int sum_28 = fast422::mac18(b[(n-d.p[88])&65535], 6, 16, acc13);
    const int sum_29 = fast422::mac18(b[(n-d.p[91])&65535], d.p[94], 16, sum_28);
    const int acc14 = fast422::mac18(b[(n-d.p[95])&65535], d.p[98], 16, sum_29);
    const int sum_31 = fast422::mac18(b[(n-262)&65535], d.p[104], 256, 0);
    const int acc15 = fast422::mac18(acc14, d.p[106], 256, sum_31);
    const int tapB14 = b[(n-d.p[27])&65535];
    const int tapB15 = b[(n-d.p[33])&65535];
    const int tapB16 = b[(n-d.p[35])&65535];
    const int tapB17 = b[(n-d.p[39])&65535];
    const int tapB18 = b[(n-d.p[41])&65535];
    const int tapB19 = b[(n-d.p[45])&65535];
    const int tapB20 = b[(n-d.p[47])&65535];
    b[(n-261)&65535] = acc15;
    const int sum_34 = fast422::mac18(tapB14, d.p[32], 256, fast422::mac18(tapB2, d.p[26], 256, 0));
    const int sum_36 = fast422::mac18(tapB16, 8, 16, fast422::mac18(tapB15, 8, 16, sum_34));
    const int acc17 = fast422::mac18(tapB18, 8, 16, fast422::mac18(tapB17, 6, 16, sum_36));
    const int acc18 = fast422::mac18(tapB20, d.p[50], 16, fast422::mac18(tapB19, 6, 16, acc17));
    const int sum_41 = fast422::mac18(a[(n-d.p[61])&65535], d.p[66], 256, 0);
    const int sum_42 = fast422::mac18(a[(n-d.p[67])&65535], d.p[70], 256, sum_41);
    const int acc19 = fast422::mac18(a[(n-d.p[71])&65535], 6, 16, sum_42);
    const int sum_44 = fast422::mac18(a[(n-d.p[73])&65535], 8, 16, acc19);
    const int sum_45 = fast422::mac18(a[(n-d.p[77])&65535], 6, 16, sum_44);
    const int acc20 = fast422::mac18(a[(n-d.p[81])&65535], 8, 16, sum_45);
    const int sum_47 = fast422::mac18(a[(n-d.p[84])&65535], 8, 16, acc20);
    const int acc21 = fast422::mac18(acc18, 8, 16, fast422::mac18(acc18, 8, 16, sum_47));
    const int sum_50 = fast422::mac18(a[(n-d.p[93])&65535], 6, 16, acc21);
    const int sum_51 = fast422::mac18(a[(n-d.p[97])&65535], d.p[100], 16, sum_50);
    const int acc22 = fast422::mac18(a[(n-d.p[101])&65535], d.p[102], 16, sum_51);
    const int sum_53 = fast422::mac18(a[(n-262)&65535], d.p[105], 256, 0);
    const int acc23 = fast422::mac18(acc22, d.p[111], 256, sum_53);
    const int tapA23 = a[(n-264)&65535];
    a[(n-261)&65535] = acc23;
    const int sum_56 = fast422::mac18(d.s[6], d.p[115], 256, 0);
    const int tapB21 = b[(n-264)&65535];
    const int tapB22 = b[(n-d.p[119])&65535];
    const int tapB23 = b[(n-d.p[120])&65535];
    b[(n-263)&65535] = fast422::mac18(fast422::mac18(acc14, d.p[108], 16, acc15), d.p[118], 256, sum_56);
    const int acc26 = fast422::mac18(acc22, d.p[112], 16, acc23);
    const int sum_59 = fast422::mac18(d.s[7], d.p[117], 256, 0);
    a[(n-263)&65535] = fast422::mac18(acc26, d.p[121], 256, sum_59);
    const int acc27 = fast422::mac18(tapB22, d.p[122], 128, tapB23);
    b[(n-d.p[127])&65535] = acc27;
    b[(n-45760)&65535] = fast422::mac18(acc27, d.p[131], 256, tapB22);
    const int acc28 = fast422::mac18(L, d.p[129], 256, 0);
    const int tapA24 = a[(n-d.p[130])&65535];
    const int tapA25 = a[(n-d.p[132])&65535];
    a[(n-40960)&65535] = acc28;
    const int acc29 = fast422::mac18(tapA24, d.p[135], 128, acc28);
    a[(n-270)&65535] = acc29;
    const int acc30 = fast422::mac18(R, d.p[138], 256, 0);
    const int tapB24 = b[(n-d.p[139])&65535];
    b[(n-40960)&65535] = acc30;
    const int acc31 = fast422::mac18(tapB24, d.p[146], 128, acc30);
    const int tapB25 = b[(n-d.p[147])&65535];
    b[(n-270)&65535] = acc31;
    const int tapA26 = a[(n-d.p[145])&65535];
    const int sum_67 = fast422::mac18(acc29, d.p[144], 256, tapA24);
    const int acc32 = fast422::mac18(tapA26, d.p[150], 128, sum_67);
    a[(n-d.p[152])&65535] = acc32;
    b[(n-d.p[154])&65535] = fast422::mac18(acc31, d.p[151], 256, tapB24);
    a[(n-45760)&65535] = fast422::mac18(acc32, d.p[156], 256, tapA26);
    const int sum_71 = fast422::mac18(tapA25, d.p[157], 256, 0);
    const int sum_72 = fast422::mac18(b[(n-d.p[158])&65535], d.p[161], 16, sum_71);
    const int acc33 = fast422::mac18(b[(n-d.p[162])&65535], d.p[165], 16, sum_72);
    const int sum_74 = fast422::mac18(b[(n-257)&65535], d.p[169], 16, 0);
    const int acc34 = fast422::mac18(acc33, d.p[172], 16, sum_74);
    const int tapB29 = b[(n-d.p[173])&65535];
    b[(n-256)&65535] = acc34;
    const int sum_76 = fast422::mac18(tapB25, d.p[163], 256, 0);
    const int sum_77 = fast422::mac18(a[(n-d.p[164])&65535], d.p[167], 16, sum_76);
    const int acc35 = fast422::mac18(a[(n-d.p[168])&65535], d.p[170], 16, sum_77);
    const int sum_79 = fast422::mac18(a[(n-257)&65535], d.p[174], 16, 0);
    const int acc36 = fast422::mac18(acc35, d.p[177], 16, sum_79);
    const int tapA30 = a[(n-d.p[178])&65535];
    a[(n-256)&65535] = acc36;
    const int acc37 = fast422::mac18(tapB29, d.p[179], 128, acc34);
    b[(n-d.p[182])&65535] = acc37;
    const int acc38 = fast422::mac18(tapA30, d.p[184], 128, acc36);
    a[(n-d.p[187])&65535] = acc38;
    const int tapB30 = b[(n-d.p[186])&65535];
    b[(n-d.p[189])&65535] = fast422::mac18(acc37, d.p[185], 256, tapB29);
    const int tapA31 = a[(n-d.p[192])&65535];
    a[(n-d.p[195])&65535] = fast422::mac18(acc38, d.p[191], 256, tapA30);
    const int sum_85 = fast422::mac18(tapB30, d.p[193], 256, 0);
    const int tapB32 = b[(n-d.p[198])&65535];
    const int tapB33 = b[(n-d.p[201])&65535];
    b[(n-d.p[205])&65535] = fast422::mac18(b[(n-d.p[194])&65535], d.p[197], 16, sum_85);
    const int acc42 = fast422::mac18(tapB32, d.p[204], 128, tapB33);
    b[(n-d.p[208])&65535] = acc42;
    const int sum_88 = fast422::mac18(tapA31, d.p[199], 256, 0);
    const int tapA33 = a[(n-d.p[203])&65535];
    const int tapA34 = a[(n-d.p[207])&65535];
    a[(n-d.p[211])&65535] = fast422::mac18(a[(n-d.p[200])&65535], d.p[202], 16, sum_88);
    const int acc44 = fast422::mac18(tapA33, d.p[210], 128, tapA34);
    a[(n-d.p[215])&65535] = acc44;
    const int tapB34 = b[(n-d.p[214])&65535];
    const int tapB35 = b[(n-d.p[217])&65535];
    if (d.p[222]) b[(n-d.p[221])&65535] = fast422::mac18(acc42, d.p[213], 256, tapB32);
    const int acc46 = fast422::mac18(tapB34, d.p[220], 128, tapB35);
    b[(n-d.p[224])&65535] = acc46;
    const int tapA35 = a[(n-d.p[219])&65535];
    const int tapA36 = a[(n-d.p[223])&65535];
    if (d.p[228]) a[(n-d.p[227])&65535] = fast422::mac18(acc44, d.p[218], 256, tapA33);
    const int acc48 = fast422::mac18(tapA35, d.p[226], 128, tapA36);
    a[(n-d.p[231])&65535] = acc48;
    const int tapB36 = b[(n-d.p[230])&65535];
    const int tapB37 = b[(n-259)&65535];
    if (d.p[238]) b[(n-d.p[237])&65535] = fast422::mac18(acc46, d.p[229], 256, tapB34);
    const int tapA37 = a[(n-259)&65535];
    const int tapA38 = a[(n-d.p[239])&65535];
    if (d.p[242]) a[(n-d.p[241])&65535] = fast422::mac18(acc48, d.p[234], 256, tapA35);
    const int sum_97 = fast422::mac18(tapB36, d.p[236], 256, 0);
    const int acc51 = fast422::mac18(tapB37, d.p[243], 256, sum_97);
    b[(n-258)&65535] = acc51;
    const int sum_99 = fast422::mac18(tapA37, d.p[240], 256, 0);
    const int acc52 = fast422::mac18(tapA38, d.p[244], 256, sum_99);
    a[(n-258)&65535] = acc52;
    const int acc53 = fast422::mac18(acc51, d.p[248], 16, fast422::mac18(tapB36, d.p[245], 256, 0));
    const int acc54 = fast422::mac18(tapA38, d.p[250], 256, 0);
    const int acc55 = fast422::mac18(b[(n-d.p[249])&65535], d.p[253], 16, acc53);
    const int tapB39 = b[(n-266)&65535];
    const Stereo out{d.s[4], d.s[5]};
    d.s[0] = acc54;
    d.s[1] = acc52;
    d.s[2] = acc55;
    d.s[3] = tapB39;
    d.s[4] = tapA23;
    d.s[5] = tapB21;
    d.s[6] = R;
    d.s[7] = L;
    return out;
}
