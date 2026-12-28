bool check_300L_studio2_5_6(const int* p){
    alignas(64) static constexpr int origin[]={
        0,7,0,7,5000,1,255,0,0,0,0,1,-255,1,0,0,
        1,0,1,0,1,0,0,1,0,1,0,0,1,0,1,6929,
        1,255,0,0,0,0,0,0,-255,1,0,0,49152,1,0,1,
        0,1,3,0,1,0,1,0,1,0,0,0,0,0,1,0,
        6928,1,0,0,0,0,2,1,0,0,1,0,0,1,2000,1,
        0,1,0,0,1,0,1,0,1,0,0,0,0,0,1,0,
        6928,0,1,0,1,3000,1,255,1,11,0,0,1,0,1,0,
        1,0,0,0,0,1,0,127000,1,0,0,0,0,0,0,1,
        10,1,0,1,0,1,0,1,0,1,0,1,0,0,0,0,
        1,0,0,0,0,1,0,1,0,1,6929,0,1,1000,1,255,
        1,0,1,0,1,0,0,0,0,1,0,0,0,1,0,1,
        6950,1,0,0,0,0,1,0,1,0,1,0,0,0,1,-128,
        0,0,0,8,0,0,-8,5965,1,0,0,0,-8,0,0,6,
        0,1,0,8,0,0,-8,0,0,6,0,0,-8,0,0,6,
        0,0,8,0,0,-8,0,0,8,0,0,0,0,8,0,0,
        6,0,0,-8,0,0,6,0,0,-8,0,0,8,0,0,-8,
        0,0,6,0,0,-8,0,0,6,0,0,-8,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,
        0,0,0,0,0,0,1,0,0,0,1,0,1,0,0,0,
        1,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,0,-1,-1,-1,-1,-1,0,0,0,-1,-1,-1,0,0,
        -1,0,-1,0,-1,0,0,-1,0,-1,0,0,-1,0,-1,-1,
        -1,-1,-1,0,0,0,0,0,-1,-1,0,0,-1,-1,0,-1,
        0,-1,-1,0,-1,0,-1,0,-1,0,0,0,0,0,-1,0,
        -1,-1,0,-1,0,0,-1,-1,0,0,-1,0,0,-1,-1,-1,
        0,-1,0,0,-1,0,-1,0,-1,0,0,0,0,0,-1,0,
        -1,0,-1,0,-1,-1,-1,-1,-1,-1,0,0,-1,0,-1,0,
        -1,0,0,0,0,-1,0,-1,-1,0,-1,0,0,0,0,-1,
        -1,-1,0,-1,-1,-1,0,-1,0,-1,0,-1,0,0,0,0,
        -1,0,0,0,0,-1,0,-1,0,-1,-1,0,-1,-1,-1,-1,
        -1,0,-1,0,-1,0,0,0,0,-1,0,0,0,-1,0,-1,
        -1,-1,0,-1,0,0,-1,0,-1,0,-1,0,-1,0,-1,-1,
        -1,0,0,-1,0,0,-1,-1,-1,0,-1,0,-1,0,0,-1,
        0,-1,0,-1,0,0,-1,0,0,-1,0,0,-1,0,0,-1,
        0,0,-1,0,0,-1,0,0,-1,0,-1,0,0,-1,0,0,
        -1,0,0,-1,0,0,-1,0,0,-1,0,0,-1,0,0,-1,
        0,0,-1,0,0,-1,0,0,-1,0,0,-1,0,0,0,0,
        0,0,0,0,-1,0,0,0,0,0,0,0,-1,0,-1,0,
        0,0,0,0,0,0,-1,0,0,0,-1,0,-1,0,0,0,
        -1,0,0,-1,0,0,0,-1,-1,-1,0,-1,-1,-1,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio2_5_6(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio2_5_6(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    const int tapA1 = a[(n-p[2])&262143];
    a[(n-5000)&262143] = s[4];
    const int tapB1 = b[(n-p[8])&262143];
    const int sum_2 = Dsp::mac20(s[9], 7, 16, Dsp::mac20(s[8], 7, 16, 0));
    const int acc1 = Dsp::mac20(tapB1, p[10], 128, sum_2);
    b[(n-p[15])&262143] = acc1;
    const int tapB2 = b[(n-p[21])&262143];
    const int acc2 = Dsp::mac20(tapB2, p[22], 128, Dsp::mac20(acc1, p[17], 256, tapB1));
    b[(n-p[27])&262143] = acc2;
    const int acc3 = Dsp::mac20(tapA1, 255, 256, 0);
    const int sum_8 = Dsp::mac20(a[(n-p[14])&262143], p[19], 256, acc3);
    const int acc5 = Dsp::mac20(Dsp::mac20(a[(n-p[9])&262143], -255, 256, acc3), p[24], 256, sum_8);
    const int tapA4 = a[(n-p[26])&262143];
    a[(n-6929)&262143] = acc5;
    const int tapB3 = b[(n-p[35])&262143];
    const int tapB4 = b[(n-p[38])&262143];
    const int tapB5 = b[(n-p[42])&262143];
    b[(n-49152)&262143] = Dsp::mac20(acc2, p[29], 256, tapB2);
    const int sum_11 = Dsp::mac20(tapB3, p[36], 16, 0);
    const int sum_12 = p[39] ? Dsp::mac20(tapB4, p[39], 16, sum_11) : sum_11;
    const int acc7 = Dsp::mac20(tapB5, p[46], 128, sum_12);
    const int tapB6 = b[(n-3)&262143];
    b[(n-p[51])&262143] = acc7;
    const int acc8 = Dsp::mac20(acc7, p[53], 256, tapB5);
    const int tapB7 = b[(n-p[58])&262143];
    b[(n-p[61])&262143] = acc8;
    const int acc9 = Dsp::mac20(tapA4, 255, 256, 0);
    const int acc10 = Dsp::mac20(a[(n-p[37])&262143], -255, 256, acc9);
    const int sum_17 = Dsp::mac20(a[(n-p[43])&262143], p[48], 256, acc9);
    const int tapA7 = a[(n-p[60])&262143];
    a[(n-6928)&262143] = Dsp::mac20(acc10, p[55], 256, sum_17);
    const int sum_19 = Dsp::mac20(tapB7, p[59], 16, p[57] ? acc8 : 0);
    const int acc12 = p[63] ? Dsp::mac20(tapB6, p[63], 16, sum_19) : sum_19;
    b[(n-2)&262143] = acc12;
    const int tapA8 = a[(n-p[69])&262143];
    const int acc13 = Dsp::mac20(tapA8, p[73], 128, Dsp::mac20(tapA7, p[66], 256, 0));
    a[(n-2000)&262143] = acc13;
    const int tapB8 = b[(n-p[75])&262143];
    const int sum_23 = Dsp::mac20(tapB7, p[68], 16, 0);
    const int sum_24 = p[72] ? Dsp::mac20(acc12, p[72], 16, sum_23) : sum_23;
    const int acc14 = Dsp::mac20(tapB8, p[76], 128, sum_24);
    b[(n-p[83])&262143] = acc14;
    const int tapB9 = b[(n-p[89])&262143];
    const int tapB10 = b[(n-p[91])&262143];
    const int tapB11 = b[(n-p[95])&262143];
    b[(n-p[97])&262143] = Dsp::mac20(acc14, p[85], 256, tapB8);
    const int tapA9 = a[(n-p[82])&262143];
    const int acc16 = Dsp::mac20(tapA9, p[87], 128, Dsp::mac20(acc13, p[80], 256, tapA8));
    const int tapA10 = a[(n-6928)&262143];
    a[(n-3000)&262143] = acc16;
    const int sum_29 = Dsp::mac20(tapB9, p[90], 16, 0);
    const int sum_30 = p[92] ? Dsp::mac20(tapB10, p[92], 16, sum_29) : sum_29;
    const int acc17 = Dsp::mac20(tapB11, p[99], 128, sum_30);
    const int tapB12 = b[(n-11)&262143];
    b[(n-p[107])&262143] = acc17;
    const int tapB13 = b[(n-p[113])&262143];
    b[(n-p[116])&262143] = Dsp::mac20(acc17, p[109], 256, tapB11);
    const int acc19 = Dsp::mac20(tapA10, 255, 256, Dsp::mac20(acc16, p[93], 256, tapA9));
    const int tapA12 = a[(n-p[115])&262143];
    a[(n-127000)&262143] = Dsp::mac20(a[(n-p[106])&262143], p[111], 256, acc19);
    const int sum_37 = Dsp::mac20(tapB12, p[118], 16, 0);
    const int acc22 = p[123] ? Dsp::mac20(Dsp::mac20(tapB13, p[114], 16, 0), p[123], 16, sum_37) : sum_37;
    const int tapB14 = b[(n-p[125])&262143];
    b[(n-10)&262143] = acc22;
    const int tapA13 = a[(n-p[124])&262143];
    const int acc23 = Dsp::mac20(tapA13, p[126], 128, Dsp::mac20(tapA12, p[121], 256, 0));
    a[(n-0)&262143] = acc23;
    const int acc24 = Dsp::mac20(tapB14, p[130], 128, acc22);
    b[(n-p[136])&262143] = acc24;
    const int acc25 = Dsp::mac20(acc24, p[138], 256, tapB14);
    const int tapB15 = b[(n-p[141])&262143];
    const int tapB16 = b[(n-p[145])&262143];
    const int tapB17 = b[(n-p[147])&262143];
    b[(n-p[150])&262143] = acc25;
    b[(n-p[155])&262143] = acc25;
    const int tapA14 = a[(n-p[140])&262143];
    const int acc26 = Dsp::mac20(tapA14, p[143], 128, Dsp::mac20(acc23, p[134], 256, tapA13));
    const int tapA15 = a[(n-6929)&262143];
    a[(n-1000)&262143] = acc26;
    const int sum_45 = Dsp::mac20(tapB15, p[142], 16, 0);
    const int sum_46 = p[146] ? Dsp::mac20(tapB16, p[146], 16, sum_45) : sum_45;
    const int acc27 = Dsp::mac20(tapB17, p[152], 128, sum_46);
    b[(n-p[161])&262143] = acc27;
    const int tapB18 = b[(n-p[166])&262143];
    const int tapB19 = b[(n-p[170])&262143];
    b[(n-p[172])&262143] = Dsp::mac20(acc27, p[163], 256, tapB17);
    const int acc29 = Dsp::mac20(tapA15, 255, 256, Dsp::mac20(acc26, p[148], 256, tapA14));
    const int tapA17 = a[(n-p[171])&262143];
    a[(n-6950)&262143] = Dsp::mac20(a[(n-p[165])&262143], p[168], 256, acc29);
    const int acc31 = Dsp::mac20(tapB19, p[174], 128, Dsp::mac20(tapB18, p[167], 16, 0));
    b[(n-p[181])&262143] = acc31;
    const int tapB20 = b[(n-p[187])&262143];
    b[(n-p[189])&262143] = Dsp::mac20(acc31, p[183], 256, tapB19);
    const int tapA18 = a[(n-p[180])&262143];
    const int tapA19 = a[(n-p[196])&262143];
    a[(n-5965)&262143] = s[10];
    const int acc33 = Dsp::mac20(tapA18, p[185], 256, Dsp::mac20(tapA17, p[178], 256, 0));
    const int acc35 = Dsp::mac20(b[(n-p[194])&262143], 8, 16, Dsp::mac20(tapB20, -128, 256, 0));
    const int acc36 = Dsp::mac20(b[(n-p[197])&262143], -8, 16, acc35);
    const int acc37 = Dsp::mac20(tapA19, p[201], 256, 0);
    const int acc38 = Dsp::mac20(b[(n-p[203])&262143], -8, 16, acc36);
    const int acc39 = Dsp::mac20(b[(n-p[206])&262143], 6, 16, acc38);
    const int acc40 = Dsp::mac20(a[(n-p[205])&262143], p[208], 256, acc37);
    const int acc41 = Dsp::mac20(b[(n-p[210])&262143], 8, 16, acc39);
    const int acc42 = Dsp::mac20(b[(n-p[213])&262143], -8, 16, acc41);
    const int acc43 = Dsp::mac20(b[(n-p[216])&262143], 6, 16, acc42);
    const int acc44 = Dsp::mac20(b[(n-p[219])&262143], -8, 16, acc43);
    const int acc45 = Dsp::mac20(b[(n-p[222])&262143], 6, 16, acc44);
    const int acc46 = Dsp::mac20(b[(n-p[225])&262143], 8, 16, acc45);
    const int acc47 = Dsp::mac20(b[(n-p[228])&262143], -8, 16, acc46);
    const int sum_71 = Dsp::mac20(b[(n-p[231])&262143], 8, 16, 0);
    const int acc49 = Dsp::mac20(b[(n-p[236])&262143], 8, 16, sum_71);
    const int acc50 = Dsp::mac20(b[(n-p[239])&262143], 6, 16, acc49);
    const int acc51 = Dsp::mac20(b[(n-p[242])&262143], -8, 16, acc50);
    const int acc52 = Dsp::mac20(b[(n-p[245])&262143], 6, 16, acc51);
    const int acc53 = Dsp::mac20(b[(n-p[248])&262143], -8, 16, acc52);
    const int acc54 = Dsp::mac20(b[(n-p[251])&262143], 8, 16, acc53);
    const int acc55 = Dsp::mac20(b[(n-p[254])&262143], -8, 16, acc54);
    const int acc56 = Dsp::mac20(b[(n-p[257])&262143], 6, 16, acc55);
    const int acc57 = Dsp::mac20(b[(n-p[260])&262143], -8, 16, acc56);
    const int acc58 = Dsp::mac20(b[(n-p[263])&262143], 6, 16, acc57);
    const int acc59 = Dsp::mac20(b[(n-p[266])&262143], -8, 16, acc58);
    const int scaled3 = s[11];
    const int acc60 = Dsp::mac20(L, p[277], 256, p[278] ? L : 0);
    const int acc61 = Dsp::mac20(acc59, p[279], 256, p[280] ? acc59 : 0);
    const int acc62 = Dsp::mac20(acc40, p[281], 256, p[282] ? acc40 : 0);
    const int acc63 = Dsp::mac20(scaled3, p[283], 256, acc61);
    const int acc64 = Dsp::mac20(acc60, p[285], 256, acc62);
    const int acc65 = Dsp::mac20(acc47, p[287], 256, p[288] ? acc47 : 0);
    const int acc66 = Dsp::mac20(acc33, p[289], 256, p[290] ? acc33 : 0);
    const int acc67 = Dsp::mac20(s[12], p[293], 256, acc65);
    const int acc68 = Dsp::mac20(R, p[295], 256, p[296] ? R : 0);
    const int acc70 = Dsp::mac20(acc63, p[299], 256, acc60);
    const int acc71 = Dsp::mac20(acc68, p[303], 256, acc66);
    const int acc73 = Dsp::mac20(acc67, p[310], 256, acc68);
    const int scaled4 = s[12];
    const Stereo out{Dsp::mac20(acc60, p[297], 256, acc63), Dsp::mac20(acc68, p[306], 256, acc67)};
    const int nextState11 = s[13];
    const int nextState12 = s[14];
    s[0] = acc68;
    s[1] = acc73;
    s[2] = acc73;
    s[3] = acc67;
    s[4] = acc73;
    s[5] = scaled4;
    s[6] = scaled4;
    s[7] = acc68;
    s[8] = scaled3;
    s[9] = scaled4;
    s[10] = acc70;
    s[11] = nextState11;
    s[12] = nextState12;
    s[13] = acc64;
    s[14] = acc71;
    return out;
}
