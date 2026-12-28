bool check_300L_studio0_2_2(const int* p){
    alignas(64) static constexpr int origin[]={
        0,0,0,1,0,1,0,0,0,0,1,0,0,1,0,0,
        58000,1,0,1,58000,1,0,1,0,0,0,1,0,1,125000,1,
        176,0,125000,1,176,0,0,0,0,1,0,1,100,1,0,1,
        100,1,0,1,0,0,0,1,0,1,700,1,0,1,700,1,
        0,1,0,0,0,1,0,1,1500,1,0,1,1500,1,0,1,
        0,0,0,0,15,15,7,0,7,0,60000,1,0,60000,1,0,
        0,0,6,1,0,1,6,1,0,1,0,0,0,0,0,0,
        0,1,6,1,0,1,2000,1,0,1,2000,1,0,1,0,0,
        0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,0,
        0,0,0,0,0,1,0,1,22000,1,0,1,12000,1,0,1,
        0,0,0,0,0,0,0,1,0,1,0,0,1,0,8,0,
        0,0,8,0,0,-6,0,1,0,6,0,-8,12000,1,0,1,
        0,6,0,0,6,0,0,0,0,0,1,0,0,1,0,-8,
        0,8,0,0,0,6,9,0,8,0,1,0,-6,0,0,6,
        8,1,0,0,0,-8,64,1,0,8,0,6,22000,1,-128,1,
        0,-8,0,0,6,0,0,0,0,-6,0,1,0,0,8,0,
        0,6,0,0,0,0,0,0,8,8,0,-8,8,0,6,0,
        0,0,-8,0,0,6,0,0,0,0,6,0,8,0,1,0,
        -6,0,6,0,0,8,9,8,0,1,0,0,0,0,0,8,
        1,0,0,0,0,0,0,0,0,1,0,1,0,0,11,0,
        0,0,1,11,58000,0,0,1,10,1,58000,0,0,10,1,0,
        0,0,255,1,0,255,1,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,0,-1,-1,-1,-1,0,0,0,-1,-1,0,-1,-1,0,0,
        -1,-1,0,-1,-1,-1,0,-1,0,0,0,-1,0,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,0,0,0,-1,0,-1,-1,-1,0,-1,
        -1,-1,0,-1,0,0,0,-1,0,-1,-1,-1,0,-1,-1,-1,
        0,-1,0,0,0,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,
        0,-1,0,-1,-1,-1,-1,0,-1,0,-1,-1,0,-1,-1,0,
        0,0,-1,-1,0,-1,-1,-1,0,-1,0,0,0,0,0,0,
        0,-1,-1,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,0,0,
        0,0,-1,0,0,-1,0,-1,0,-1,-1,-1,-1,-1,0,0,
        0,0,0,0,0,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,
        0,0,0,0,-1,0,0,-1,0,-1,0,-1,-1,0,-1,0,
        0,0,-1,0,0,-1,0,-1,0,-1,0,-1,-1,-1,0,-1,
        0,-1,0,0,-1,0,0,-1,0,0,-1,0,-1,-1,0,-1,
        0,-1,0,-1,0,-1,-1,0,-1,0,-1,0,-1,-1,0,-1,
        -1,-1,0,0,0,-1,-1,-1,0,-1,0,-1,-1,-1,-1,-1,
        0,-1,0,0,-1,0,0,0,0,-1,0,-1,0,0,-1,0,
        0,-1,0,0,0,0,-1,0,-1,-1,0,-1,-1,0,-1,0,
        0,0,-1,0,0,-1,0,0,-1,0,-1,0,-1,-1,-1,0,
        -1,0,-1,0,-1,-1,-1,-1,0,-1,0,0,-1,0,0,-1,
        -1,0,0,0,0,0,0,0,0,-1,0,-1,0,0,-1,0,
        0,0,-1,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,0,-1,-1,0,-1,-1,0,0,0,0,0,0,0,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio0_2_2(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio0_2_2(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    const int sum_1 = std::clamp(R, -524288, 524287);
    const int tapA1 = a[(n-p[14])&262143];
    a[(n-58000)&262143] = sum_1;
    const int sum_3 = std::clamp(L, -524288, 524287);
    const int tapB1 = b[(n-p[15])&262143];
    b[(n-58000)&262143] = sum_3;
    a[(n-125000)&262143] = Dsp::mac20(a[(n-p[24])&262143], p[26], 256, sum_1);
    b[(n-125000)&262143] = Dsp::mac20(b[(n-p[25])&262143], p[28], 256, sum_3);
    const int tapA3 = a[(n-p[38])&262143];
    const int sum_8 = Dsp::mac20(Dsp::mac20(tapA1, p[18], 256, sum_1), 176, 256, 0);
    const int acc5 = Dsp::mac20(tapA3, p[40], 128, sum_8);
    a[(n-100)&262143] = acc5;
    const int tapB3 = b[(n-p[39])&262143];
    const int sum_11 = Dsp::mac20(Dsp::mac20(tapB1, p[22], 256, sum_3), 176, 256, 0);
    const int acc7 = Dsp::mac20(tapB3, p[42], 128, sum_11);
    b[(n-100)&262143] = acc7;
    const int tapA4 = a[(n-p[52])&262143];
    const int acc8 = Dsp::mac20(tapA4, p[54], 128, Dsp::mac20(acc5, p[46], 256, tapA3));
    a[(n-700)&262143] = acc8;
    const int tapB4 = b[(n-p[53])&262143];
    const int acc9 = Dsp::mac20(tapB4, p[56], 128, Dsp::mac20(acc7, p[50], 256, tapB3));
    b[(n-700)&262143] = acc9;
    const int tapA5 = a[(n-p[66])&262143];
    const int acc10 = Dsp::mac20(tapA5, p[68], 128, Dsp::mac20(acc8, p[60], 256, tapA4));
    a[(n-1500)&262143] = acc10;
    const int tapB5 = b[(n-p[67])&262143];
    const int acc11 = Dsp::mac20(tapB5, p[70], 128, Dsp::mac20(acc9, p[64], 256, tapB4));
    b[(n-1500)&262143] = acc11;
    const int tapA7 = a[(n-7)&262143];
    a[(n-60000)&262143] = Dsp::mac20(Dsp::mac20(acc10, p[74], 256, tapA5), 15, 16, 0);
    const int tapB7 = b[(n-7)&262143];
    b[(n-60000)&262143] = Dsp::mac20(Dsp::mac20(acc11, p[78], 256, tapB5), 15, 16, 0);
    const int sum_27 = Dsp::mac20(tapA7, p[87], 16, 0);
    const int acc16 = p[92] ? Dsp::mac20(s[7], p[92], 16, sum_27) : sum_27;
    const int tapA8 = a[(n-p[96])&262143];
    a[(n-6)&262143] = acc16;
    const int sum_29 = Dsp::mac20(tapB7, p[89], 16, 0);
    const int acc17 = p[95] ? Dsp::mac20(s[0], p[95], 16, sum_29) : sum_29;
    const int tapB8 = b[(n-p[97])&262143];
    b[(n-6)&262143] = acc17;
    const int sum_31 = Dsp::mac20(tapB8, p[104], 256, acc17);
    const int acc18 = p[109] ? Dsp::mac20(b[(n-p[108])&262143], p[109], 16, sum_31) : sum_31;
    const int tapB10 = b[(n-p[111])&262143];
    b[(n-6)&262143] = acc18;
    const int tapA9 = a[(n-p[110])&262143];
    const int sum_33 = Dsp::mac20(tapA8, p[100], 256, acc16);
    const int acc19 = p[107] ? Dsp::mac20(a[(n-p[106])&262143], p[107], 16, sum_33) : sum_33;
    const int acc20 = Dsp::mac20(tapA9, p[112], 128, acc19);
    a[(n-2000)&262143] = acc20;
    const int acc21 = Dsp::mac20(tapB10, p[116], 128, acc18);
    b[(n-2000)&262143] = acc21;
    const int tapA11 = a[(n-p[126])&262143];
    a[(n-p[134])&262143] = Dsp::mac20(acc20, p[120], 256, tapA9);
    const int tapB11 = b[(n-p[127])&262143];
    b[(n-p[136])&262143] = Dsp::mac20(acc21, p[124], 256, tapB10);
    const int tapA13 = a[(n-p[146])&262143];
    const int sum_39 = Dsp::mac20(tapA11, p[129], 256, 0);
    const int sum_41 = p[143] ? Dsp::mac20(a[(n-p[142])&262143], p[143], 16, sum_39) : sum_39;
    const int acc25 = Dsp::mac20(tapA13, p[148], 128, sum_41);
    a[(n-22000)&262143] = acc25;
    const int tapB13 = b[(n-p[147])&262143];
    const int sum_43 = Dsp::mac20(tapB11, p[132], 256, 0);
    const int sum_45 = p[145] ? Dsp::mac20(b[(n-p[144])&262143], p[145], 16, sum_43) : sum_43;
    const int acc27 = Dsp::mac20(tapB13, p[150], 128, sum_45);
    b[(n-12000)&262143] = acc27;
    const int tapA15 = a[(n-p[160])&262143];
    a[(n-p[166])&262143] = Dsp::mac20(acc25, p[154], 256, tapA13);
    b[(n-p[168])&262143] = Dsp::mac20(acc27, p[158], 256, tapB13);
    const int tapA17 = a[(n-p[179])&262143];
    const int sum_49 = Dsp::mac20(tapA15, p[163], 256, 0);
    const int sum_51 = p[176] ? Dsp::mac20(a[(n-p[175])&262143], p[176], 16, sum_49) : sum_49;
    const int acc30 = Dsp::mac20(tapA17, p[182], 128, sum_51);
    a[(n-12000)&262143] = acc30;
    const int tapA19 = a[(n-p[194])&262143];
    const int tapA20 = a[(n-p[197])&262143];
    a[(n-p[201])&262143] = Dsp::mac20(acc30, p[190], 256, tapA17);
    const int acc32 = Dsp::mac20(a[(n-9)&262143], p[217], 256, Dsp::mac20(tapA20, p[210], 256, 0));
    a[(n-8)&262143] = acc32;
    const int tapB15 = b[(n-p[227])&262143];
    const int tapB16 = b[(n-p[222])&262143];
    const int acc33 = Dsp::mac20(tapB15, 64, 128, tapB16);
    const int tapB17 = b[(n-p[173])&262143];
    const int tapB18 = b[(n-p[177])&262143];
    const int tapB19 = b[(n-p[180])&262143];
    const int tapB20 = b[(n-p[184])&262143];
    const int tapB21 = b[(n-p[186])&262143];
    const int tapB22 = b[(n-p[192])&262143];
    const int tapB23 = b[(n-p[195])&262143];
    const int tapB24 = b[(n-p[206])&262143];
    const int tapB25 = b[(n-p[208])&262143];
    const int tapB26 = b[(n-p[212])&262143];
    const int tapB27 = b[(n-p[215])&262143];
    const int tapB28 = b[(n-p[219])&262143];
    b[(n-22000)&262143] = acc33;
    b[(n-p[250])&262143] = Dsp::mac20(acc33, -128, 256, tapB15);
    const int sum_58 = Dsp::mac20(a[(n-p[228])&262143], -8, 16, 0);
    const int sum_59 = Dsp::mac20(a[(n-p[232])&262143], 8, 16, sum_58);
    const int acc34 = Dsp::mac20(a[(n-p[234])&262143], 6, 16, sum_59);
    const int sum_61 = Dsp::mac20(a[(n-p[240])&262143], -8, 16, acc34);
    const int sum_62 = Dsp::mac20(a[(n-p[243])&262143], 6, 16, sum_61);
    const int acc35 = Dsp::mac20(a[(n-p[248])&262143], -6, 16, sum_62);
    const int sum_64 = Dsp::mac20(a[(n-p[253])&262143], 8, 16, acc35);
    const int acc36 = Dsp::mac20(a[(n-p[256])&262143], 6, 16, sum_64);
    const int sum_67 = Dsp::mac20(tapB25, 8, 16, Dsp::mac20(tapB24, -8, 16, 0));
    const int sum_69 = Dsp::mac20(tapB27, 8, 16, Dsp::mac20(tapB26, 6, 16, sum_67));
    const int acc38 = Dsp::mac20(tapB16, 6, 16, Dsp::mac20(tapB28, -6, 16, sum_69));
    const int sum_73 = Dsp::mac20(acc36, 8, 16, Dsp::mac20(acc36, 8, 16, acc38));
    const int acc39 = p[272] ? Dsp::mac20(b[(n-p[271])&262143], p[272], 16, sum_73) : sum_73;
    const int sum_75 = Dsp::mac20(b[(n-p[278])&262143], p[291], 256, 0);
    const int acc40 = Dsp::mac20(b[(n-9)&262143], p[296], 256, sum_75);
    const int tapB32 = b[(n-p[275])&262143];
    b[(n-8)&262143] = acc40;
    const int sum_78 = Dsp::mac20(tapB18, 8, 16, Dsp::mac20(tapB17, 8, 16, 0));
    const int sum_80 = Dsp::mac20(tapB20, 6, 16, Dsp::mac20(tapB19, -6, 16, sum_78));
    const int acc42 = Dsp::mac20(tapB22, 6, 16, Dsp::mac20(tapB21, -8, 16, sum_80));
    const int acc43 = Dsp::mac20(tapB23, 6, 16, acc42);
    const int sum_84 = Dsp::mac20(a[(n-p[263])&262143], 8, 16, 0);
    const int sum_85 = Dsp::mac20(a[(n-p[266])&262143], -8, 16, sum_84);
    const int acc44 = Dsp::mac20(a[(n-p[269])&262143], 6, 16, sum_85);
    const int sum_87 = Dsp::mac20(a[(n-p[273])&262143], -8, 16, acc44);
    const int sum_88 = Dsp::mac20(a[(n-p[276])&262143], 6, 16, sum_87);
    const int acc45 = Dsp::mac20(a[(n-p[281])&262143], 6, 16, sum_88);
    const int sum_90 = Dsp::mac20(a[(n-p[283])&262143], 8, 16, acc45);
    const int sum_91 = Dsp::mac20(a[(n-p[287])&262143], -6, 16, sum_90);
    const int sum_93 = Dsp::mac20(acc43, 8, 16, Dsp::mac20(a[(n-p[289])&262143], 6, 16, sum_91));
    const int sum_94 = Dsp::mac20(acc43, 8, 16, sum_93);
    const int acc47 = p[299] ? Dsp::mac20(a[(n-p[298])&262143], p[299], 16, sum_94) : sum_94;
    const int sum_96 = Dsp::mac20(a[(n-p[301])&262143], p[302], 16, 0);
    const int sum_97 = p[307] ? Dsp::mac20(a[(n-p[306])&262143], p[307], 16, sum_96) : sum_96;
    const int acc48 = Dsp::mac20(acc47, p[312], 128, sum_97);
    const int sum_99 = Dsp::mac20(acc48, p[316], 256, p[317] ? acc48 : 0);
    const int acc49 = Dsp::mac20(a[(n-11)&262143], p[321], 256, sum_99);
    a[(n-10)&262143] = acc49;
    const int sum_101 = Dsp::mac20(b[(n-p[308])&262143], p[309], 16, 0);
    const int sum_102 = p[311] ? Dsp::mac20(b[(n-p[310])&262143], p[311], 16, sum_101) : sum_101;
    const int acc50 = Dsp::mac20(acc39, p[314], 128, sum_102);
    const int sum_104 = Dsp::mac20(acc50, p[319], 256, p[320] ? acc50 : 0);
    const int acc51 = Dsp::mac20(b[(n-11)&262143], p[326], 256, sum_104);
    b[(n-10)&262143] = acc51;
    const int sum_106 = Dsp::mac20(tapA19, p[198], 256, 0);
    const int acc53 = p[226] ? Dsp::mac20(acc32, p[226], 16, sum_106) : sum_106;
    const int sum_109 = Dsp::mac20(tapB32, p[279], 256, 0);
    const int acc55 = p[305] ? Dsp::mac20(acc40, p[305], 16, sum_109) : sum_109;
    const int acc58 = Dsp::mac20(acc49, 255, 256, 0);
    const int acc59 = Dsp::mac20(acc51, 255, 256, 0);
    const Stereo out{s[5], s[2]};
    s[0] = acc53;
    s[1] = acc53;
    s[2] = acc58;
    s[3] = acc49;
    s[4] = acc51;
    s[5] = acc59;
    s[6] = acc51;
    s[7] = acc55;
    return out;
}
