bool check_300L_studio2_6_5(const int* p){
    alignas(64) static constexpr int origin[]={
        7,0,7,0,0,5000,1,255,0,0,1,0,-255,1,0,1,
        0,1,0,0,0,1,0,1,0,1,0,1,0,1,0,0,
        0,6929,1,255,0,0,0,0,0,-255,1,49152,1,0,1,0,
        3,0,1,0,1,0,1,0,0,0,0,1,0,1,0,0,
        0,6928,1,0,0,2,1,0,0,0,0,1,0,1,2000,1,
        0,1,0,1,0,1,0,0,0,0,1,0,0,0,0,1,
        0,1,0,1,6928,11,3000,1,255,1,0,1,0,1,0,0,
        0,0,1,0,1,0,0,0,127000,1,0,0,0,0,10,1,
        0,1,0,1,0,1,0,1,0,1,0,1,0,0,0,0,
        0,0,1,0,0,1,0,1,0,1,0,1,6929,0,1,0,
        1,1000,1,255,1,0,0,0,0,0,1,0,1,0,1,0,
        6950,1,0,0,0,1,0,1,0,0,0,1,0,1,-128,0,
        0,0,8,0,0,-8,0,0,-8,5965,1,0,0,0,6,0,
        0,8,0,1,0,-8,0,0,6,0,0,-8,0,0,6,0,
        0,8,0,0,-8,0,0,8,0,0,0,0,8,0,0,6,
        0,0,-8,0,0,6,0,0,-8,0,0,8,0,0,-8,0,
        0,6,0,0,-8,0,0,6,0,0,-8,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,
        0,0,0,0,0,0,1,0,0,0,1,0,1,0,0,0,
        1,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,-1,0,0,-1,-1,-1,-1,0,-1,0,-1,-1,0,-1,
        0,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,
        0,-1,-1,-1,-1,0,0,0,0,-1,-1,-1,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,0,0,0,-1,0,-1,0,0,
        0,-1,-1,0,-1,-1,-1,0,0,0,0,-1,0,-1,-1,-1,
        0,-1,0,-1,0,-1,0,0,0,0,-1,0,0,0,0,-1,
        0,-1,0,-1,-1,-1,-1,-1,-1,-1,0,-1,0,-1,0,0,
        0,0,-1,0,-1,0,0,0,-1,-1,0,-1,0,0,-1,-1,
        0,-1,0,-1,0,-1,0,-1,-1,-1,0,-1,0,0,0,0,
        0,0,-1,0,0,-1,0,-1,0,-1,0,-1,-1,0,-1,0,
        -1,-1,-1,-1,-1,0,0,0,0,0,-1,0,-1,0,-1,0,
        -1,-1,0,-1,0,-1,0,-1,0,0,0,-1,0,-1,-1,-1,
        -1,0,-1,0,0,-1,0,0,-1,-1,-1,0,-1,0,-1,0,
        0,-1,0,-1,0,-1,0,0,-1,0,0,-1,0,0,-1,0,
        0,-1,0,0,-1,0,0,-1,0,-1,0,0,-1,0,0,-1,
        0,0,-1,0,0,-1,0,0,-1,0,0,-1,0,0,-1,0,
        0,-1,0,0,-1,0,0,-1,0,0,-1,0,0,0,0,0,
        0,0,0,0,-1,0,0,0,0,0,0,0,-1,0,-1,0,
        0,0,0,0,0,0,-1,0,0,0,-1,0,-1,0,0,0,
        -1,0,0,-1,0,0,0,-1,-1,-1,0,-1,-1,-1,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio2_6_5(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio2_6_5(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    const int tapB1 = b[(n-p[3])&262143];
    b[(n-5000)&262143] = s[8];
    const int tapA1 = a[(n-p[4])&262143];
    const int sum_2 = Dsp::mac20(s[9], 7, 16, Dsp::mac20(s[4], 7, 16, 0));
    const int acc1 = Dsp::mac20(tapA1, p[9], 128, sum_2);
    a[(n-p[14])&262143] = acc1;
    const int tapA2 = a[(n-p[19])&262143];
    const int acc2 = Dsp::mac20(tapA2, p[22], 128, Dsp::mac20(acc1, p[16], 256, tapA1));
    a[(n-p[26])&262143] = acc2;
    const int acc3 = Dsp::mac20(tapB1, 255, 256, 0);
    const int acc4 = Dsp::mac20(b[(n-p[11])&262143], -255, 256, acc3);
    const int sum_8 = Dsp::mac20(b[(n-p[18])&262143], p[20], 256, acc3);
    const int tapB4 = b[(n-p[30])&262143];
    b[(n-6929)&262143] = Dsp::mac20(acc4, p[24], 256, sum_8);
    const int tapA3 = a[(n-p[31])&262143];
    const int tapA4 = a[(n-p[37])&262143];
    const int tapA5 = a[(n-p[40])&262143];
    a[(n-49152)&262143] = Dsp::mac20(acc2, p[28], 256, tapA2);
    const int sum_11 = Dsp::mac20(tapA3, p[32], 16, 0);
    const int sum_12 = p[38] ? Dsp::mac20(tapA4, p[38], 16, sum_11) : sum_11;
    const int acc7 = Dsp::mac20(tapA5, p[45], 128, sum_12);
    const int tapA6 = a[(n-3)&262143];
    a[(n-p[51])&262143] = acc7;
    const int acc8 = Dsp::mac20(acc7, p[53], 256, tapA5);
    const int tapA7 = a[(n-p[56])&262143];
    a[(n-p[60])&262143] = acc8;
    const int acc9 = Dsp::mac20(tapB4, 255, 256, 0);
    const int acc10 = Dsp::mac20(b[(n-p[39])&262143], -255, 256, acc9);
    const int sum_17 = Dsp::mac20(b[(n-p[47])&262143], p[49], 256, acc9);
    const int tapB7 = b[(n-p[63])&262143];
    b[(n-6928)&262143] = Dsp::mac20(acc10, p[58], 256, sum_17);
    const int sum_19 = Dsp::mac20(tapA7, p[57], 16, p[55] ? acc8 : 0);
    const int acc12 = p[62] ? Dsp::mac20(tapA6, p[62], 16, sum_19) : sum_19;
    a[(n-2)&262143] = acc12;
    const int tapB8 = b[(n-p[72])&262143];
    const int acc13 = Dsp::mac20(tapB8, p[74], 128, Dsp::mac20(tapB7, p[67], 256, 0));
    b[(n-2000)&262143] = acc13;
    const int tapA8 = a[(n-p[73])&262143];
    const int sum_23 = Dsp::mac20(tapA7, p[64], 16, 0);
    const int sum_24 = p[71] ? Dsp::mac20(acc12, p[71], 16, sum_23) : sum_23;
    const int acc14 = Dsp::mac20(tapA8, p[76], 128, sum_24);
    a[(n-p[82])&262143] = acc14;
    const int tapA9 = a[(n-p[87])&262143];
    const int tapA10 = a[(n-p[91])&262143];
    const int tapA11 = a[(n-p[93])&262143];
    a[(n-p[96])&262143] = Dsp::mac20(acc14, p[84], 256, tapA8);
    const int tapB9 = b[(n-p[86])&262143];
    const int acc16 = Dsp::mac20(tapB9, p[89], 128, Dsp::mac20(acc13, p[80], 256, tapB8));
    const int tapB10 = b[(n-6928)&262143];
    b[(n-3000)&262143] = acc16;
    const int sum_29 = Dsp::mac20(tapA9, p[88], 16, 0);
    const int sum_30 = p[92] ? Dsp::mac20(tapA10, p[92], 16, sum_29) : sum_29;
    const int acc17 = Dsp::mac20(tapA11, p[98], 128, sum_30);
    const int tapA12 = a[(n-11)&262143];
    a[(n-p[106])&262143] = acc17;
    const int tapA13 = a[(n-p[111])&262143];
    a[(n-p[115])&262143] = Dsp::mac20(acc17, p[108], 256, tapA11);
    const int acc19 = Dsp::mac20(tapB10, 255, 256, Dsp::mac20(acc16, p[94], 256, tapB9));
    const int tapB12 = b[(n-p[118])&262143];
    b[(n-127000)&262143] = Dsp::mac20(b[(n-p[110])&262143], p[113], 256, acc19);
    const int sum_37 = Dsp::mac20(tapA12, p[117], 16, 0);
    const int acc22 = p[119] ? Dsp::mac20(Dsp::mac20(tapA13, p[112], 16, 0), p[119], 16, sum_37) : sum_37;
    const int tapA14 = a[(n-p[124])&262143];
    a[(n-10)&262143] = acc22;
    const int acc23 = Dsp::mac20(tapA14, p[128], 128, acc22);
    a[(n-p[132])&262143] = acc23;
    const int tapB13 = b[(n-p[125])&262143];
    const int acc24 = Dsp::mac20(tapB13, p[130], 128, Dsp::mac20(tapB12, p[122], 256, 0));
    b[(n-0)&262143] = acc24;
    const int acc25 = Dsp::mac20(acc23, p[134], 256, tapA14);
    const int tapA15 = a[(n-p[140])&262143];
    const int tapA16 = a[(n-p[143])&262143];
    const int tapA17 = a[(n-p[147])&262143];
    a[(n-p[148])&262143] = acc25;
    a[(n-p[154])&262143] = acc25;
    const int sum_43 = Dsp::mac20(tapA15, p[141], 16, 0);
    const int sum_44 = p[144] ? Dsp::mac20(tapA16, p[144], 16, sum_43) : sum_43;
    const int acc26 = Dsp::mac20(tapA17, p[150], 128, sum_44);
    a[(n-p[157])&262143] = acc26;
    const int tapB14 = b[(n-p[142])&262143];
    const int acc27 = Dsp::mac20(tapB14, p[145], 128, Dsp::mac20(acc24, p[138], 256, tapB13));
    const int tapB15 = b[(n-6929)&262143];
    b[(n-1000)&262143] = acc27;
    const int tapA18 = a[(n-p[165])&262143];
    const int tapA19 = a[(n-p[168])&262143];
    a[(n-p[171])&262143] = Dsp::mac20(acc26, p[159], 256, tapA17);
    const int acc29 = Dsp::mac20(tapB15, 255, 256, Dsp::mac20(acc27, p[152], 256, tapB14));
    const int tapB17 = b[(n-p[175])&262143];
    b[(n-6950)&262143] = Dsp::mac20(b[(n-p[167])&262143], p[169], 256, acc29);
    const int acc31 = Dsp::mac20(tapA19, p[173], 128, Dsp::mac20(tapA18, p[166], 16, 0));
    a[(n-p[180])&262143] = acc31;
    const int tapA20 = a[(n-p[185])&262143];
    a[(n-p[188])&262143] = Dsp::mac20(acc31, p[182], 256, tapA19);
    const int tapB18 = b[(n-p[184])&262143];
    const int tapB19 = b[(n-p[198])&262143];
    b[(n-5965)&262143] = s[10];
    const int acc33 = Dsp::mac20(tapB18, p[186], 256, Dsp::mac20(tapB17, p[178], 256, 0));
    const int acc35 = Dsp::mac20(a[(n-p[193])&262143], 8, 16, Dsp::mac20(tapA20, -128, 256, 0));
    const int acc36 = Dsp::mac20(a[(n-p[196])&262143], -8, 16, acc35);
    const int acc37 = Dsp::mac20(a[(n-p[199])&262143], -8, 16, acc36);
    const int acc38 = Dsp::mac20(tapB19, p[203], 256, 0);
    const int acc39 = Dsp::mac20(a[(n-p[205])&262143], 6, 16, acc37);
    const int acc40 = Dsp::mac20(a[(n-p[208])&262143], 8, 16, acc39);
    const int acc41 = Dsp::mac20(b[(n-p[207])&262143], p[210], 256, acc38);
    const int acc42 = Dsp::mac20(a[(n-p[212])&262143], -8, 16, acc40);
    const int acc43 = Dsp::mac20(a[(n-p[215])&262143], 6, 16, acc42);
    const int acc44 = Dsp::mac20(a[(n-p[218])&262143], -8, 16, acc43);
    const int acc45 = Dsp::mac20(a[(n-p[221])&262143], 6, 16, acc44);
    const int acc46 = Dsp::mac20(a[(n-p[224])&262143], 8, 16, acc45);
    const int acc47 = Dsp::mac20(a[(n-p[227])&262143], -8, 16, acc46);
    const int sum_71 = Dsp::mac20(a[(n-p[230])&262143], 8, 16, 0);
    const int acc49 = Dsp::mac20(a[(n-p[235])&262143], 8, 16, sum_71);
    const int acc50 = Dsp::mac20(a[(n-p[238])&262143], 6, 16, acc49);
    const int acc51 = Dsp::mac20(a[(n-p[241])&262143], -8, 16, acc50);
    const int acc52 = Dsp::mac20(a[(n-p[244])&262143], 6, 16, acc51);
    const int acc53 = Dsp::mac20(a[(n-p[247])&262143], -8, 16, acc52);
    const int acc54 = Dsp::mac20(a[(n-p[250])&262143], 8, 16, acc53);
    const int acc55 = Dsp::mac20(a[(n-p[253])&262143], -8, 16, acc54);
    const int acc56 = Dsp::mac20(a[(n-p[256])&262143], 6, 16, acc55);
    const int acc57 = Dsp::mac20(a[(n-p[259])&262143], -8, 16, acc56);
    const int acc58 = Dsp::mac20(a[(n-p[262])&262143], 6, 16, acc57);
    const int acc59 = Dsp::mac20(a[(n-p[265])&262143], -8, 16, acc58);
    const int scaled3 = s[11];
    const int acc60 = Dsp::mac20(L, p[277], 256, p[278] ? L : 0);
    const int acc61 = Dsp::mac20(acc41, p[279], 256, p[280] ? acc41 : 0);
    const int acc62 = Dsp::mac20(acc59, p[281], 256, p[282] ? acc59 : 0);
    const int acc63 = Dsp::mac20(scaled3, p[283], 256, acc61);
    const int acc64 = Dsp::mac20(acc60, p[285], 256, acc62);
    const int acc65 = Dsp::mac20(acc33, p[287], 256, p[288] ? acc33 : 0);
    const int acc66 = Dsp::mac20(acc47, p[289], 256, p[290] ? acc47 : 0);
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
    s[4] = acc70;
    s[5] = scaled4;
    s[6] = scaled4;
    s[7] = acc68;
    s[8] = scaled4;
    s[9] = acc73;
    s[10] = scaled3;
    s[11] = nextState11;
    s[12] = nextState12;
    s[13] = acc64;
    s[14] = acc71;
    return out;
}
