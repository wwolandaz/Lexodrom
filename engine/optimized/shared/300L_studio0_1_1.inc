bool check_300L_studio0_1_1(const int* p){
    alignas(64) static constexpr int origin[]={
        0,0,0,1,0,1,0,0,0,1,0,1,0,0,75000,1,
        128,0,75000,1,128,0,0,0,70000,1,0,1,70000,1,0,1,
        73000,1,0,1,73000,1,0,1,0,0,0,1,0,1,74000,1,
        0,1,74000,1,0,1,0,0,0,0,0,0,0,0,1560,1,
        0,0,1560,1,0,0,0,0,0,1,0,1,0,0,0,1,
        0,1,0,0,0,1,0,1,0,4,0,5,0,5,0,4,
        0,3,0,5,0,4,0,4,0,2,0,4,0,2,0,2,
        0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,1,
        0,1,0,0,0,1,0,1,0,4,0,5,0,4,0,4,
        0,3,0,3,0,3,0,4,0,3,0,3,15,0,3,15,
        0,15,0,15,0,0,11,0,0,9,0,11,0,7,0,9,
        0,5,0,7,0,4,0,5,0,3,0,4,0,3,0,3,
        14,1,0,0,3,60000,1,0,14,1,0,0,60000,1,0,0,
        12,0,0,9,0,12,0,7,0,9,0,6,0,7,0,5,
        0,6,0,4,0,5,0,3,0,4,0,3,0,3,15,0,
        3,0,15,0,14,0,1,0,14,0,1,0,0,0,0,10,
        1,0,0,0,0,1,10,1,0,0,1,0,0,0,10,0,
        0,255,1,10,0,255,1,0,255,0,0,0,255,0,0,0,
        1,0,0,1,255,1,18,9,255,1,7,18,9,0,7,17,
        1,0,0,23140,1,0,17,1,0,0,23140,1,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,0,-1,-1,-1,-1,0,0,-1,-1,-1,-1,0,0,-1,-1,
        -1,-1,-1,-1,-1,-1,0,0,-1,-1,0,-1,-1,-1,0,-1,
        -1,-1,0,-1,-1,-1,0,-1,0,0,0,-1,0,-1,-1,-1,
        0,-1,-1,-1,0,-1,0,-1,0,-1,0,0,0,0,-1,-1,
        0,-1,-1,-1,0,-1,0,0,0,-1,0,-1,0,0,0,-1,
        0,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,0,0,-1,0,-1,0,0,0,-1,0,-1,0,0,0,-1,
        0,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,-1,0,-1,-1,
        0,-1,0,-1,0,0,-1,0,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        -1,-1,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,-1,0,0,
        -1,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,-1,0,
        -1,-1,-1,-1,-1,0,-1,0,-1,0,-1,0,0,-1,0,-1,
        -1,0,0,-1,-1,-1,-1,-1,0,-1,-1,-1,-1,0,-1,-1,
        -1,-1,-1,-1,0,-1,-1,0,-1,-1,0,0,-1,-1,0,-1,
        -1,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio0_1_1(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio0_1_1(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    const int tapA1 = a[(n-p[12])&262143];
    a[(n-75000)&262143] = std::clamp(R, -524288, 524287);
    const int tapB1 = b[(n-p[13])&262143];
    b[(n-75000)&262143] = std::clamp(L, -524288, 524287);
    const int acc3 = Dsp::mac20(tapA1, 128, 256, 0);
    const int tapA2 = a[(n-p[22])&262143];
    a[(n-70000)&262143] = acc3;
    const int acc4 = Dsp::mac20(tapB1, 128, 256, 0);
    const int tapB2 = b[(n-p[23])&262143];
    b[(n-70000)&262143] = acc4;
    const int acc5 = Dsp::mac20(tapA2, p[26], 128, acc3);
    a[(n-73000)&262143] = acc5;
    const int acc6 = Dsp::mac20(tapB2, p[30], 128, acc4);
    b[(n-73000)&262143] = acc6;
    const int tapA3 = a[(n-p[40])&262143];
    const int acc7 = Dsp::mac20(tapA3, p[42], 128, Dsp::mac20(acc5, p[34], 256, tapA2));
    a[(n-74000)&262143] = acc7;
    const int tapB3 = b[(n-p[41])&262143];
    const int acc8 = Dsp::mac20(tapB3, p[44], 128, Dsp::mac20(acc6, p[38], 256, tapB2));
    b[(n-74000)&262143] = acc8;
    const int tapA5 = a[(n-p[60])&262143];
    a[(n-1560)&262143] = (p[58] ? Dsp::mac20(Dsp::mac20(acc7, p[48], 256, tapA3), p[58], 16, 0) : 0);
    const int tapB5 = b[(n-p[61])&262143];
    b[(n-1560)&262143] = (p[59] ? Dsp::mac20(Dsp::mac20(acc8, p[52], 256, tapB3), p[59], 16, 0) : 0);
    const int acc13 = Dsp::mac20(b[(n-p[71])&262143], p[74], 256, Dsp::mac20(tapB5, p[68], 256, 0));
    const int sum_21 = Dsp::mac20(b[(n-p[77])&262143], p[80], 256, acc13);
    const int acc14 = Dsp::mac20(b[(n-p[83])&262143], p[86], 256, sum_21);
    const int sum_23 = Dsp::mac20(b[(n-p[90])&262143], 5, 16, acc14);
    const int sum_24 = Dsp::mac20(b[(n-p[94])&262143], 4, 16, sum_23);
    const int acc15 = Dsp::mac20(b[(n-p[98])&262143], 5, 16, sum_24);
    const int sum_26 = Dsp::mac20(b[(n-p[102])&262143], 4, 16, acc15);
    const int sum_27 = Dsp::mac20(b[(n-p[106])&262143], 4, 16, sum_26);
    const int acc17 = Dsp::mac20(a[(n-p[70])&262143], p[72], 256, Dsp::mac20(tapA5, p[64], 256, 0));
    const int sum_31 = Dsp::mac20(a[(n-p[76])&262143], p[78], 256, acc17);
    const int acc18 = Dsp::mac20(a[(n-p[82])&262143], p[84], 256, sum_31);
    const int sum_33 = Dsp::mac20(a[(n-p[88])&262143], 4, 16, acc18);
    const int sum_34 = Dsp::mac20(a[(n-p[92])&262143], 5, 16, sum_33);
    const int acc19 = Dsp::mac20(a[(n-p[96])&262143], 3, 16, sum_34);
    const int sum_36 = Dsp::mac20(a[(n-p[100])&262143], 4, 16, acc19);
    const int sum_37 = Dsp::mac20(a[(n-p[104])&262143], 2, 16, sum_36);
    const int acc20 = Dsp::mac20(a[(n-p[108])&262143], 2, 16, sum_37);
    const int sum_39 = Dsp::mac20(a[(n-p[112])&262143], p[114], 256, 0);
    const int acc21 = Dsp::mac20(a[(n-p[118])&262143], p[120], 256, sum_39);
    const int sum_41 = Dsp::mac20(a[(n-p[124])&262143], p[126], 256, acc21);
    const int acc22 = Dsp::mac20(a[(n-p[130])&262143], p[132], 256, sum_41);
    const int sum_43 = Dsp::mac20(a[(n-p[136])&262143], 4, 16, acc22);
    const int sum_44 = Dsp::mac20(a[(n-p[140])&262143], 4, 16, sum_43);
    const int acc23 = Dsp::mac20(a[(n-p[144])&262143], 3, 16, sum_44);
    const int sum_46 = Dsp::mac20(a[(n-p[148])&262143], 3, 16, acc23);
    const int sum_47 = Dsp::mac20(a[(n-p[152])&262143], 3, 16, sum_46);
    const int acc24 = Dsp::mac20(Dsp::mac20(b[(n-p[110])&262143], 2, 16, sum_27), 15, 16, sum_47);
    const int sum_49 = Dsp::mac20(a[(n-15)&262143], p[160], 16, 0);
    const int acc25 = p[162] ? Dsp::mac20(acc24, p[162], 16, sum_49) : sum_49;
    const int tapA25 = a[(n-p[165])&262143];
    const int tapA26 = a[(n-p[168])&262143];
    const int tapA27 = a[(n-p[172])&262143];
    const int tapA28 = a[(n-p[176])&262143];
    const int tapA29 = a[(n-p[180])&262143];
    const int tapA30 = a[(n-p[184])&262143];
    const int tapA31 = a[(n-p[188])&262143];
    a[(n-14)&262143] = acc25;
    a[(n-60000)&262143] = acc25;
    const int sum_51 = Dsp::mac20(b[(n-p[113])&262143], p[116], 256, 0);
    const int acc26 = Dsp::mac20(b[(n-p[119])&262143], p[122], 256, sum_51);
    const int sum_53 = Dsp::mac20(b[(n-p[125])&262143], p[128], 256, acc26);
    const int acc27 = Dsp::mac20(b[(n-p[131])&262143], p[134], 256, sum_53);
    const int sum_55 = Dsp::mac20(b[(n-p[138])&262143], 5, 16, acc27);
    const int sum_56 = Dsp::mac20(b[(n-p[142])&262143], 4, 16, sum_55);
    const int acc28 = Dsp::mac20(b[(n-p[146])&262143], 3, 16, sum_56);
    const int sum_58 = Dsp::mac20(b[(n-p[150])&262143], 4, 16, acc28);
    const int sum_59 = Dsp::mac20(b[(n-p[154])&262143], 3, 16, sum_58);
    const int acc30 = Dsp::mac20(acc20, 15, 16, Dsp::mac20(b[(n-p[157])&262143], 3, 16, sum_59));
    const int sum_62 = Dsp::mac20(b[(n-15)&262143], p[164], 16, 0);
    const int acc31 = p[167] ? Dsp::mac20(acc30, p[167], 16, sum_62) : sum_62;
    const int tapB26 = b[(n-p[170])&262143];
    const int tapB27 = b[(n-p[174])&262143];
    const int tapB28 = b[(n-p[178])&262143];
    const int tapB29 = b[(n-p[182])&262143];
    const int tapB30 = b[(n-p[186])&262143];
    const int tapB31 = b[(n-p[190])&262143];
    const int tapB32 = b[(n-p[195])&262143];
    b[(n-14)&262143] = acc31;
    b[(n-60000)&262143] = acc31;
    const int acc32 = Dsp::mac20(tapA27, 7, 16, Dsp::mac20(tapA26, 9, 16, Dsp::mac20(tapA25, 11, 16, 0)));
    const int sum_68 = Dsp::mac20(tapA29, 4, 16, Dsp::mac20(tapA28, 5, 16, acc32));
    const int sum_70 = Dsp::mac20(tapA31, 3, 16, Dsp::mac20(tapA30, 3, 16, sum_68));
    const int sum_73 = Dsp::mac20(tapB27, 9, 16, Dsp::mac20(tapB26, 11, 16, 0));
    const int sum_75 = Dsp::mac20(tapB29, 5, 16, Dsp::mac20(tapB28, 7, 16, sum_73));
    const int acc36 = Dsp::mac20(tapB31, 3, 16, Dsp::mac20(tapB30, 4, 16, sum_75));
    const int sum_80 = Dsp::mac20(a[(n-p[207])&262143], 12, 16, 0);
    const int sum_81 = Dsp::mac20(a[(n-p[210])&262143], 9, 16, sum_80);
    const int acc38 = Dsp::mac20(a[(n-p[214])&262143], 7, 16, sum_81);
    const int sum_83 = Dsp::mac20(a[(n-p[218])&262143], 6, 16, acc38);
    const int sum_84 = Dsp::mac20(a[(n-p[222])&262143], 5, 16, sum_83);
    const int acc39 = Dsp::mac20(a[(n-p[226])&262143], 4, 16, sum_84);
    const int sum_86 = Dsp::mac20(a[(n-p[230])&262143], 3, 16, acc39);
    const int sum_87 = Dsp::mac20(a[(n-p[234])&262143], 3, 16, sum_86);
    const int acc40 = Dsp::mac20(Dsp::mac20(tapB32, 3, 16, acc36), 15, 16, sum_87);
    const int tapA41 = a[(n-p[247])&262143];
    a[(n-10)&262143] = Dsp::mac20(acc40, p[245], 256, a[(n-14)&262143]);
    const int sum_91 = Dsp::mac20(b[(n-p[212])&262143], 12, 16, 0);
    const int sum_92 = Dsp::mac20(b[(n-p[216])&262143], 9, 16, sum_91);
    const int acc43 = Dsp::mac20(b[(n-p[220])&262143], 7, 16, sum_92);
    const int sum_94 = Dsp::mac20(b[(n-p[224])&262143], 6, 16, acc43);
    const int sum_95 = Dsp::mac20(b[(n-p[228])&262143], 5, 16, sum_94);
    const int acc44 = Dsp::mac20(b[(n-p[232])&262143], 4, 16, sum_95);
    const int sum_97 = Dsp::mac20(b[(n-p[236])&262143], 3, 16, acc44);
    const int acc45 = Dsp::mac20(sum_70, 15, 16, Dsp::mac20(b[(n-p[239])&262143], 3, 16, sum_97));
    const int tapB42 = b[(n-p[254])&262143];
    b[(n-10)&262143] = Dsp::mac20(acc45, p[249], 256, b[(n-14)&262143]);
    const int sum_102 = Dsp::mac20(tapB42, p[258], 256, 0);
    const int acc50 = Dsp::mac20(sum_102, 255, 256, Dsp::mac20(a[(n-p[276])&262143], 255, 256, 0));
    const int acc51 = Dsp::mac20(acc50, 7, 16, Dsp::mac20(a[(n-18)&262143], 9, 16, 0));
    const int tapA47 = a[(n-10)&262143];
    a[(n-17)&262143] = acc51;
    a[(n-23140)&262143] = acc51;
    const int sum_109 = Dsp::mac20(tapA41, p[252], 256, 0);
    const int acc54 = Dsp::mac20(sum_109, 255, 256, Dsp::mac20(b[(n-p[282])&262143], 255, 256, 0));
    const int acc55 = Dsp::mac20(acc54, 7, 16, Dsp::mac20(b[(n-18)&262143], 9, 16, 0));
    const int tapB48 = b[(n-10)&262143];
    b[(n-17)&262143] = acc55;
    b[(n-23140)&262143] = acc55;
    const Stereo out{Dsp::mac20(tapB48, 255, 256, 0), Dsp::mac20(tapA47, 255, 256, 0)};
    s[0] = sum_109;
    s[1] = acc51;
    s[2] = acc51;
    s[3] = sum_102;
    s[4] = acc55;
    s[5] = acc55;
    s[6] = sum_109;
    return out;
}
