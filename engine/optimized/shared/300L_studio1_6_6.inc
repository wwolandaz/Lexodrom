bool check_300L_studio1_6_6(const int* p){
    alignas(64) static constexpr int origin[]={
        7,7,7,7,0,0,0,1,0,1,0,1,0,1,0,1,
        0,1,0,0,0,1,0,1,0,1,0,1,0,1,0,1,
        0,0,0,0,0,0,0,0,0,0,49152,1,0,1,49152,1,
        0,1,3,3,0,1,0,1,0,1,0,1,0,0,0,0,
        0,0,0,1,0,0,1,0,0,0,2,1,0,2,1,0,
        0,0,0,1,0,1,0,1,0,1,0,1,0,1,0,0,
        0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,
        11,11,0,1,0,1,0,1,0,1,0,0,0,0,0,1,
        0,0,1,0,0,0,0,0,10,1,0,1,10,1,0,1,
        0,1,0,1,0,1,0,1,0,0,0,0,0,0,0,0,
        0,0,0,1,0,1,0,1,0,1,0,1,0,1,0,1,
        0,1,0,1,0,1,0,0,0,0,0,0,0,1,0,1,
        0,1,0,1,0,1,0,1,0,1,0,1,0,0,0,1,
        -128,0,0,1,-128,0,0,8,0,8,0,-8,0,-8,0,-8,
        0,-8,0,6,0,6,0,8,0,8,0,-8,0,-8,0,6,
        0,6,0,-8,0,-8,0,6,0,6,0,8,0,8,0,-8,
        0,-8,0,8,0,8,0,0,0,8,0,8,0,6,0,6,
        0,-8,0,-8,0,6,0,6,0,-8,0,-8,0,8,0,8,
        0,-8,0,-8,0,6,0,6,0,-8,0,-8,0,6,0,6,
        0,-8,0,-8,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,8,8,8,8,128,0,128,0,
        128,1,128,1,0,0,0,0,0,0,0,0,0,1,0,1,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,-1,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,0,0,0,0,0,0,0,0,0,-1,-1,0,-1,-1,-1,
        0,-1,-1,-1,0,-1,0,-1,0,-1,0,-1,0,0,0,0,
        0,0,0,-1,0,0,-1,0,0,0,-1,-1,0,-1,-1,0,
        0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,
        0,0,0,0,0,0,0,0,0,-1,0,-1,0,-1,0,-1,
        -1,-1,0,-1,0,-1,0,-1,0,-1,0,0,0,0,0,-1,
        0,0,-1,0,0,0,0,0,-1,-1,0,-1,-1,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,0,0,0,0,0,0,0,
        0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,0,0,0,0,0,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,0,-1,
        -1,-1,0,-1,-1,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,-1,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,0,0,0,0,0,0,0,-1,0,-1,
        -1,-1,-1,-1,-1,-1,0,0,0,0,0,0,0,0,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio1_6_6(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio1_6_6(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    const int tapA1 = a[(n-p[4])&262143];
    const int sum_2 = Dsp::mac20(s[9], 7, 16, Dsp::mac20(s[4], 7, 16, 0));
    const int acc1 = Dsp::mac20(tapA1, p[6], 128, sum_2);
    a[(n-p[10])&262143] = acc1;
    const int tapB1 = b[(n-p[5])&262143];
    const int sum_5 = Dsp::mac20(s[10], 7, 16, Dsp::mac20(s[8], 7, 16, 0));
    const int acc2 = Dsp::mac20(tapB1, p[8], 128, sum_5);
    b[(n-p[14])&262143] = acc2;
    const int tapA2 = a[(n-p[18])&262143];
    const int acc3 = Dsp::mac20(tapA2, p[20], 128, Dsp::mac20(acc1, p[12], 256, tapA1));
    a[(n-p[24])&262143] = acc3;
    const int tapB2 = b[(n-p[19])&262143];
    const int acc4 = Dsp::mac20(tapB2, p[22], 128, Dsp::mac20(acc2, p[16], 256, tapB1));
    b[(n-p[28])&262143] = acc4;
    const int tapA3 = a[(n-p[32])&262143];
    const int tapA4 = a[(n-p[36])&262143];
    const int tapA5 = a[(n-p[40])&262143];
    a[(n-49152)&262143] = Dsp::mac20(acc3, p[26], 256, tapA2);
    const int tapB3 = b[(n-p[34])&262143];
    const int tapB4 = b[(n-p[38])&262143];
    const int tapB5 = b[(n-p[41])&262143];
    b[(n-49152)&262143] = Dsp::mac20(acc4, p[30], 256, tapB2);
    const int sum_13 = Dsp::mac20(tapA3, p[33], 16, 0);
    const int sum_14 = p[37] ? Dsp::mac20(tapA4, p[37], 16, sum_13) : sum_13;
    const int acc7 = Dsp::mac20(tapA5, p[44], 128, sum_14);
    const int tapA6 = a[(n-3)&262143];
    a[(n-p[52])&262143] = acc7;
    const int sum_16 = Dsp::mac20(tapB3, p[35], 16, 0);
    const int sum_17 = p[39] ? Dsp::mac20(tapB4, p[39], 16, sum_16) : sum_16;
    const int acc8 = Dsp::mac20(tapB5, p[48], 128, sum_17);
    const int tapB6 = b[(n-3)&262143];
    b[(n-p[56])&262143] = acc8;
    const int acc9 = Dsp::mac20(acc7, p[54], 256, tapA5);
    const int tapA7 = a[(n-p[61])&262143];
    a[(n-p[66])&262143] = acc9;
    const int acc10 = Dsp::mac20(acc8, p[58], 256, tapB5);
    const int tapB7 = b[(n-p[64])&262143];
    b[(n-p[69])&262143] = acc10;
    const int sum_21 = Dsp::mac20(tapA7, p[62], 16, p[60] ? acc9 : 0);
    const int acc11 = p[68] ? Dsp::mac20(tapA6, p[68], 16, sum_21) : sum_21;
    a[(n-2)&262143] = acc11;
    const int sum_23 = Dsp::mac20(tapB7, p[65], 16, p[63] ? acc10 : 0);
    const int acc12 = p[71] ? Dsp::mac20(tapB6, p[71], 16, sum_23) : sum_23;
    b[(n-2)&262143] = acc12;
    const int tapA8 = a[(n-p[80])&262143];
    const int sum_25 = Dsp::mac20(tapA7, p[72], 16, 0);
    const int sum_26 = p[76] ? Dsp::mac20(acc11, p[76], 16, sum_25) : sum_25;
    const int acc13 = Dsp::mac20(tapA8, p[82], 128, sum_26);
    a[(n-p[86])&262143] = acc13;
    const int tapB8 = b[(n-p[81])&262143];
    const int sum_28 = Dsp::mac20(tapB7, p[73], 16, 0);
    const int sum_29 = p[79] ? Dsp::mac20(acc12, p[79], 16, sum_28) : sum_28;
    const int acc14 = Dsp::mac20(tapB8, p[84], 128, sum_29);
    b[(n-p[90])&262143] = acc14;
    const int tapA9 = a[(n-p[94])&262143];
    const int tapA10 = a[(n-p[98])&262143];
    const int tapA11 = a[(n-p[102])&262143];
    a[(n-p[104])&262143] = Dsp::mac20(acc13, p[88], 256, tapA8);
    const int tapB9 = b[(n-p[96])&262143];
    const int tapB10 = b[(n-p[100])&262143];
    const int tapB11 = b[(n-p[103])&262143];
    b[(n-p[108])&262143] = Dsp::mac20(acc14, p[92], 256, tapB8);
    const int sum_33 = Dsp::mac20(tapA9, p[95], 16, 0);
    const int sum_34 = p[99] ? Dsp::mac20(tapA10, p[99], 16, sum_33) : sum_33;
    const int acc17 = Dsp::mac20(tapA11, p[106], 128, sum_34);
    const int tapA12 = a[(n-11)&262143];
    a[(n-p[114])&262143] = acc17;
    const int sum_36 = Dsp::mac20(tapB9, p[97], 16, 0);
    const int sum_37 = p[101] ? Dsp::mac20(tapB10, p[101], 16, sum_36) : sum_36;
    const int acc18 = Dsp::mac20(tapB11, p[110], 128, sum_37);
    const int tapB12 = b[(n-11)&262143];
    b[(n-p[118])&262143] = acc18;
    const int tapA13 = a[(n-p[122])&262143];
    a[(n-p[126])&262143] = Dsp::mac20(acc17, p[116], 256, tapA11);
    const int tapB13 = b[(n-p[124])&262143];
    b[(n-p[129])&262143] = Dsp::mac20(acc18, p[120], 256, tapB11);
    const int sum_42 = Dsp::mac20(tapA12, p[128], 16, 0);
    const int acc22 = p[132] ? Dsp::mac20(Dsp::mac20(tapA13, p[123], 16, 0), p[132], 16, sum_42) : sum_42;
    const int tapA14 = a[(n-p[134])&262143];
    a[(n-10)&262143] = acc22;
    const int sum_45 = Dsp::mac20(tapB12, p[131], 16, 0);
    const int acc24 = p[133] ? Dsp::mac20(Dsp::mac20(tapB13, p[125], 16, 0), p[133], 16, sum_45) : sum_45;
    const int tapB14 = b[(n-p[135])&262143];
    b[(n-10)&262143] = acc24;
    const int acc25 = Dsp::mac20(tapA14, p[138], 128, acc22);
    a[(n-p[144])&262143] = acc25;
    const int acc26 = Dsp::mac20(tapB14, p[142], 128, acc24);
    b[(n-p[148])&262143] = acc26;
    const int acc27 = Dsp::mac20(acc25, p[146], 256, tapA14);
    const int tapA15 = a[(n-p[152])&262143];
    const int tapA16 = a[(n-p[156])&262143];
    const int tapA17 = a[(n-p[160])&262143];
    a[(n-p[162])&262143] = acc27;
    const int acc28 = Dsp::mac20(acc26, p[150], 256, tapB14);
    const int tapB15 = b[(n-p[154])&262143];
    const int tapB16 = b[(n-p[158])&262143];
    const int tapB17 = b[(n-p[161])&262143];
    b[(n-p[166])&262143] = acc28;
    a[(n-p[170])&262143] = acc27;
    b[(n-p[172])&262143] = acc28;
    const int sum_51 = Dsp::mac20(tapA15, p[153], 16, 0);
    const int sum_52 = p[157] ? Dsp::mac20(tapA16, p[157], 16, sum_51) : sum_51;
    const int acc29 = Dsp::mac20(tapA17, p[164], 128, sum_52);
    a[(n-p[174])&262143] = acc29;
    const int sum_54 = Dsp::mac20(tapB15, p[155], 16, 0);
    const int sum_55 = p[159] ? Dsp::mac20(tapB16, p[159], 16, sum_54) : sum_54;
    const int acc30 = Dsp::mac20(tapB17, p[168], 128, sum_55);
    b[(n-p[178])&262143] = acc30;
    const int tapA18 = a[(n-p[182])&262143];
    const int tapA19 = a[(n-p[186])&262143];
    a[(n-p[188])&262143] = Dsp::mac20(acc29, p[176], 256, tapA17);
    const int tapB18 = b[(n-p[184])&262143];
    const int tapB19 = b[(n-p[187])&262143];
    b[(n-p[192])&262143] = Dsp::mac20(acc30, p[180], 256, tapB17);
    const int acc33 = Dsp::mac20(tapA19, p[190], 128, Dsp::mac20(tapA18, p[183], 16, 0));
    a[(n-p[196])&262143] = acc33;
    const int acc34 = Dsp::mac20(tapB19, p[194], 128, Dsp::mac20(tapB18, p[185], 16, 0));
    b[(n-p[200])&262143] = acc34;
    const int tapA20 = a[(n-p[204])&262143];
    a[(n-p[206])&262143] = Dsp::mac20(acc33, p[198], 256, tapA19);
    const int tapB20 = b[(n-p[205])&262143];
    b[(n-p[210])&262143] = Dsp::mac20(acc34, p[202], 256, tapB19);
    const int acc39 = Dsp::mac20(a[(n-p[214])&262143], 8, 16, Dsp::mac20(tapA20, -128, 256, 0));
    const int acc40 = Dsp::mac20(b[(n-p[216])&262143], 8, 16, Dsp::mac20(tapB20, -128, 256, 0));
    const int acc41 = Dsp::mac20(a[(n-p[218])&262143], -8, 16, acc39);
    const int acc42 = Dsp::mac20(b[(n-p[220])&262143], -8, 16, acc40);
    const int acc43 = Dsp::mac20(a[(n-p[222])&262143], -8, 16, acc41);
    const int acc44 = Dsp::mac20(b[(n-p[224])&262143], -8, 16, acc42);
    const int acc45 = Dsp::mac20(a[(n-p[226])&262143], 6, 16, acc43);
    const int acc46 = Dsp::mac20(b[(n-p[228])&262143], 6, 16, acc44);
    const int acc47 = Dsp::mac20(a[(n-p[230])&262143], 8, 16, acc45);
    const int acc48 = Dsp::mac20(b[(n-p[232])&262143], 8, 16, acc46);
    const int acc49 = Dsp::mac20(a[(n-p[234])&262143], -8, 16, acc47);
    const int acc50 = Dsp::mac20(b[(n-p[236])&262143], -8, 16, acc48);
    const int acc51 = Dsp::mac20(a[(n-p[238])&262143], 6, 16, acc49);
    const int acc52 = Dsp::mac20(b[(n-p[240])&262143], 6, 16, acc50);
    const int acc53 = Dsp::mac20(a[(n-p[242])&262143], -8, 16, acc51);
    const int acc54 = Dsp::mac20(b[(n-p[244])&262143], -8, 16, acc52);
    const int acc55 = Dsp::mac20(a[(n-p[246])&262143], 6, 16, acc53);
    const int acc56 = Dsp::mac20(b[(n-p[248])&262143], 6, 16, acc54);
    const int acc57 = Dsp::mac20(a[(n-p[250])&262143], 8, 16, acc55);
    const int acc58 = Dsp::mac20(b[(n-p[252])&262143], 8, 16, acc56);
    const int acc61 = Dsp::mac20(a[(n-p[258])&262143], 8, 16, 0);
    const int acc62 = Dsp::mac20(b[(n-p[260])&262143], 8, 16, 0);
    const int acc65 = Dsp::mac20(a[(n-p[264])&262143], 8, 16, acc61);
    const int acc66 = Dsp::mac20(b[(n-p[266])&262143], 8, 16, acc62);
    const int acc67 = Dsp::mac20(a[(n-p[268])&262143], 6, 16, acc65);
    const int acc68 = Dsp::mac20(b[(n-p[270])&262143], 6, 16, acc66);
    const int acc69 = Dsp::mac20(a[(n-p[272])&262143], -8, 16, acc67);
    const int acc70 = Dsp::mac20(b[(n-p[274])&262143], -8, 16, acc68);
    const int acc71 = Dsp::mac20(a[(n-p[276])&262143], 6, 16, acc69);
    const int acc72 = Dsp::mac20(b[(n-p[278])&262143], 6, 16, acc70);
    const int acc73 = Dsp::mac20(a[(n-p[280])&262143], -8, 16, acc71);
    const int acc74 = Dsp::mac20(b[(n-p[282])&262143], -8, 16, acc72);
    const int acc75 = Dsp::mac20(a[(n-p[284])&262143], 8, 16, acc73);
    const int acc76 = Dsp::mac20(b[(n-p[286])&262143], 8, 16, acc74);
    const int acc77 = Dsp::mac20(a[(n-p[288])&262143], -8, 16, acc75);
    const int acc78 = Dsp::mac20(b[(n-p[290])&262143], -8, 16, acc76);
    const int acc79 = Dsp::mac20(a[(n-p[292])&262143], 6, 16, acc77);
    const int acc80 = Dsp::mac20(b[(n-p[294])&262143], 6, 16, acc78);
    const int acc81 = Dsp::mac20(a[(n-p[296])&262143], -8, 16, acc79);
    const int acc82 = Dsp::mac20(b[(n-p[298])&262143], -8, 16, acc80);
    const int acc83 = Dsp::mac20(a[(n-p[300])&262143], 6, 16, acc81);
    const int acc84 = Dsp::mac20(b[(n-p[302])&262143], 6, 16, acc82);
    const int acc87 = Dsp::mac20(L, p[318], 256, p[319] ? L : 0);
    const int acc88 = Dsp::mac20(R, p[320], 256, p[321] ? R : 0);
    const int acc91 = Dsp::mac20(acc87, 8, 16, Dsp::mac20(R, p[324], 256, p[325] ? R : 0));
    const int acc92 = Dsp::mac20(acc88, 8, 16, Dsp::mac20(L, p[326], 256, p[327] ? L : 0));
    const int acc93 = Dsp::mac20(acc87, 8, 16, acc91);
    const int acc94 = Dsp::mac20(acc88, 8, 16, acc92);
    const int acc95 = Dsp::mac20(Dsp::mac20(a[(n-p[254])&262143], -8, 16, acc57), 128, 256, 0);
    const int acc96 = Dsp::mac20(Dsp::mac20(b[(n-p[256])&262143], -8, 16, acc58), 128, 256, 0);
    const int acc97 = Dsp::mac20(Dsp::mac20(a[(n-p[304])&262143], -8, 16, acc83), 128, 256, acc95);
    const int acc98 = Dsp::mac20(Dsp::mac20(b[(n-p[306])&262143], -8, 16, acc84), 128, 256, acc96);
    const int acc99 = Dsp::mac20(acc93, p[342], 256, p[343] ? acc93 : 0);
    const int acc100 = Dsp::mac20(acc94, p[344], 256, p[345] ? acc94 : 0);
    const int acc101 = Dsp::mac20(acc97, p[348], 256, acc99);
    const int acc102 = Dsp::mac20(acc98, p[350], 256, acc100);
    const Stereo out{s[0], s[11]};
    s[0] = acc101;
    s[1] = acc101;
    s[2] = acc101;
    s[3] = acc97;
    s[4] = acc93;
    s[5] = acc102;
    s[6] = acc102;
    s[7] = acc98;
    s[8] = acc94;
    s[9] = acc93;
    s[10] = acc94;
    s[11] = acc102;
    return out;
}
