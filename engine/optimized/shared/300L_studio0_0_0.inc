bool check_300L_studio0_0_0(const int* p){
    alignas(64) static constexpr int origin[]={
        0,0,0,1,0,1,0,0,0,0,1,0,0,1,0,0,
        58000,1,0,1,58000,1,0,1,11,11,0,0,125000,1,0,1,
        125000,1,0,1,100,1,0,1,100,1,0,1,0,0,0,1,
        0,1,700,1,0,1,700,1,0,1,0,0,0,0,15,15,
        0,0,60000,1,0,1,60000,1,0,1,0,0,0,0,7,0,
        7,0,0,0,0,0,6,1,64,1,6,1,64,1,2000,1,
        -128,1,2000,1,-128,1,0,0,0,0,0,0,0,0,0,1,
        0,1,0,1,0,1,0,0,0,0,0,0,22001,0,1,22001,
        0,1,22000,1,22000,1,22001,1,0,1,22001,1,0,1,0,0,
        22000,0,1,22000,0,1,0,0,0,0,22000,1,0,1,22000,1,
        0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        0,1,9,0,9,0,0,0,0,0,5,0,5,0,0,0,
        0,0,4,1,64,1,4,1,64,1,12000,1,-128,1,12000,1,
        -128,1,9,9,0,0,0,0,0,1,0,1,0,1,0,1,
        0,0,8,1,0,0,8,1,0,0,0,0,0,1,0,1,
        0,0,8,0,1,0,8,0,0,6,0,1,0,8,0,6,
        0,6,0,8,0,0,6,0,0,0,0,0,0,0,1,0,
        0,6,0,1,0,0,6,0,1,0,8,0,0,6,0,1,
        0,8,0,8,0,8,0,8,0,6,0,6,8,8,8,8,
        0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,
        0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,
        11,11,0,1,0,1,58000,0,58000,0,10,1,10,1,0,0,
        0,0,60000,255,1,60000,255,1,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,0,-1,-1,-1,-1,0,0,0,-1,-1,0,-1,-1,0,0,
        -1,-1,0,-1,-1,-1,0,-1,-1,-1,0,0,-1,-1,0,-1,
        -1,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,0,0,0,-1,
        0,-1,-1,-1,0,-1,-1,-1,0,-1,0,-1,0,-1,-1,-1,
        0,0,-1,-1,0,-1,-1,-1,0,-1,0,0,0,0,-1,0,
        -1,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,0,0,0,0,-1,0,0,-1,0,-1,
        0,-1,-1,-1,-1,-1,0,0,0,0,0,0,-1,0,-1,-1,
        0,-1,-1,-1,-1,-1,-1,-1,0,-1,-1,-1,0,-1,0,0,
        -1,0,-1,-1,0,-1,0,0,0,0,-1,-1,0,-1,-1,-1,
        0,-1,0,0,0,0,-1,0,0,-1,0,0,0,0,-1,-1,
        -1,-1,-1,0,-1,0,0,0,0,0,-1,0,-1,0,0,0,
        0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,0,-1,-1,0,-1,-1,-1,0,-1,0,0,0,-1,0,-1,
        0,0,-1,0,-1,0,-1,0,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,0,-1,0,-1,0,0,0,-1,0,-1,0,
        0,-1,0,-1,0,0,-1,0,-1,0,-1,0,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,-1,-1,-1,-1,
        0,0,0,0,0,0,0,0,-1,0,0,-1,-1,-1,-1,-1,
        0,0,0,0,0,0,0,0,0,-1,0,-1,0,0,0,0,
        -1,-1,0,-1,0,-1,-1,0,-1,0,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,0,0,0,0,0,0,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio0_0_0(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio0_0_0(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    const int sum_1 = std::clamp(R, -524288, 524287);
    const int tapA1 = a[(n-p[14])&262143];
    a[(n-58000)&262143] = sum_1;
    const int sum_3 = std::clamp(L, -524288, 524287);
    const int tapB1 = b[(n-p[15])&262143];
    b[(n-58000)&262143] = sum_3;
    const int tapA2 = a[(n-p[26])&262143];
    a[(n-125000)&262143] = Dsp::mac20(tapA1, p[18], 256, s[7]);
    const int tapB2 = b[(n-p[27])&262143];
    b[(n-125000)&262143] = Dsp::mac20(tapB1, p[22], 256, s[8]);
    const int acc5 = Dsp::mac20(tapA2, p[30], 128, Dsp::mac20(sum_1, 11, 16, 0));
    a[(n-100)&262143] = acc5;
    const int acc6 = Dsp::mac20(tapB2, p[34], 128, Dsp::mac20(sum_3, 11, 16, 0));
    b[(n-100)&262143] = acc6;
    const int tapA3 = a[(n-p[44])&262143];
    const int acc7 = Dsp::mac20(tapA3, p[46], 128, Dsp::mac20(acc5, p[38], 256, tapA2));
    a[(n-700)&262143] = acc7;
    const int tapB3 = b[(n-p[45])&262143];
    const int acc8 = Dsp::mac20(tapB3, p[48], 128, Dsp::mac20(acc6, p[42], 256, tapB2));
    b[(n-700)&262143] = acc8;
    const int tapA5 = a[(n-p[64])&262143];
    a[(n-60000)&262143] = Dsp::mac20(Dsp::mac20(acc7, p[52], 256, tapA3), 15, 16, 0);
    const int tapB5 = b[(n-p[65])&262143];
    b[(n-60000)&262143] = Dsp::mac20(Dsp::mac20(acc8, p[56], 256, tapB3), 15, 16, 0);
    const int sum_21 = Dsp::mac20(tapA5, p[68], 256, s[9]);
    const int acc13 = p[75] ? Dsp::mac20(a[(n-p[74])&262143], p[75], 16, sum_21) : sum_21;
    const int sum_23 = Dsp::mac20(a[(n-7)&262143], p[79], 16, 0);
    const int acc14 = p[82] ? Dsp::mac20(acc13, p[82], 16, sum_23) : sum_23;
    const int tapA8 = a[(n-p[84])&262143];
    a[(n-6)&262143] = acc14;
    const int sum_25 = Dsp::mac20(tapB5, p[72], 256, s[0]);
    const int acc15 = p[77] ? Dsp::mac20(b[(n-p[76])&262143], p[77], 16, sum_25) : sum_25;
    const int sum_27 = Dsp::mac20(b[(n-7)&262143], p[81], 16, 0);
    const int acc16 = p[83] ? Dsp::mac20(acc15, p[83], 16, sum_27) : sum_27;
    const int tapB8 = b[(n-p[85])&262143];
    b[(n-6)&262143] = acc16;
    const int acc17 = Dsp::mac20(tapA8, 64, 128, acc14);
    a[(n-2000)&262143] = acc17;
    const int acc18 = Dsp::mac20(tapB8, 64, 128, acc16);
    b[(n-2000)&262143] = acc18;
    const int tapA9 = a[(n-p[102])&262143];
    a[(n-p[110])&262143] = Dsp::mac20(acc17, -128, 256, tapA8);
    const int tapB9 = b[(n-p[103])&262143];
    b[(n-p[112])&262143] = Dsp::mac20(acc18, -128, 256, tapB8);
    const int sum_33 = Dsp::mac20(tapA9, p[105], 256, 0);
    const int tapA12 = a[(n-p[122])&262143];
    const int tapA13 = a[(n-22001)&262143];
    a[(n-22000)&262143] = (p[119] ? Dsp::mac20(a[(n-p[118])&262143], p[119], 16, sum_33) : sum_33);
    const int sum_36 = Dsp::mac20(tapB9, p[108], 256, 0);
    const int tapB12 = b[(n-p[123])&262143];
    const int tapB13 = b[(n-22001)&262143];
    b[(n-22000)&262143] = (p[121] ? Dsp::mac20(b[(n-p[120])&262143], p[121], 16, sum_36) : sum_36);
    const int acc25 = Dsp::mac20(tapA12, p[125], 128, tapA13);
    a[(n-22001)&262143] = acc25;
    const int acc26 = Dsp::mac20(tapB12, p[128], 128, tapB13);
    b[(n-22001)&262143] = acc26;
    const int acc28 = Dsp::mac20(acc26, p[140], 256, tapB12);
    const int tapA14 = a[(n-22000)&262143];
    if (p[151]) a[(n-p[150])&262143] = Dsp::mac20(acc25, p[136], 256, tapA12);
    const int tapB14 = b[(n-22000)&262143];
    if (p[153]) b[(n-p[152])&262143] = acc28;
    const int tapA15 = a[(n-p[142])&262143];
    const int acc29 = Dsp::mac20(tapA15, p[145], 128, tapA14);
    a[(n-22000)&262143] = acc29;
    const int tapB15 = b[(n-p[143])&262143];
    const int acc30 = Dsp::mac20(tapB15, p[148], 128, tapB14);
    b[(n-22000)&262143] = acc30;
    const int tapA16 = a[(n-p[162])&262143];
    const int tapA17 = a[(n-p[164])&262143];
    if (p[171]) a[(n-p[170])&262143] = Dsp::mac20(acc29, p[156], 256, tapA15);
    const int tapB16 = b[(n-p[163])&262143];
    const int tapB17 = b[(n-p[167])&262143];
    if (p[173]) b[(n-p[172])&262143] = Dsp::mac20(acc30, p[160], 256, tapB15);
    const int sum_47 = Dsp::mac20(tapA16, p[165], 256, 0);
    const int sum_49 = p[179] ? Dsp::mac20(a[(n-9)&262143], p[179], 16, sum_47) : sum_47;
    const int acc34 = p[183] ? Dsp::mac20(a[(n-p[182])&262143], p[183], 16, sum_49) : sum_49;
    const int sum_51 = Dsp::mac20(a[(n-5)&262143], p[187], 16, 0);
    const int acc35 = p[190] ? Dsp::mac20(acc34, p[190], 16, sum_51) : sum_51;
    const int tapA21 = a[(n-p[192])&262143];
    a[(n-4)&262143] = acc35;
    const int sum_53 = Dsp::mac20(tapB16, p[168], 256, 0);
    const int sum_55 = p[181] ? Dsp::mac20(b[(n-9)&262143], p[181], 16, sum_53) : sum_53;
    const int acc37 = p[185] ? Dsp::mac20(b[(n-p[184])&262143], p[185], 16, sum_55) : sum_55;
    const int sum_57 = Dsp::mac20(b[(n-5)&262143], p[189], 16, 0);
    const int acc38 = p[191] ? Dsp::mac20(acc37, p[191], 16, sum_57) : sum_57;
    const int tapB21 = b[(n-p[193])&262143];
    b[(n-4)&262143] = acc38;
    const int acc39 = Dsp::mac20(tapA21, 64, 128, acc35);
    a[(n-12000)&262143] = acc39;
    const int acc40 = Dsp::mac20(tapB21, 64, 128, acc38);
    b[(n-12000)&262143] = acc40;
    const int tapA22 = a[(n-9)&262143];
    a[(n-p[216])&262143] = Dsp::mac20(acc39, -128, 256, tapA21);
    const int tapB22 = b[(n-9)&262143];
    b[(n-p[218])&262143] = Dsp::mac20(acc40, -128, 256, tapB21);
    const int tapA23 = a[(n-p[224])&262143];
    a[(n-8)&262143] = Dsp::mac20(tapA17, p[220], 256, Dsp::mac20(tapA22, p[212], 256, 0));
    const int tapB23 = b[(n-p[225])&262143];
    b[(n-8)&262143] = Dsp::mac20(tapB17, p[222], 256, Dsp::mac20(tapB22, p[214], 256, 0));
    const int sum_67 = Dsp::mac20(tapB23, p[232], 256, 0);
    const int acc45 = Dsp::mac20(b[(n-p[235])&262143], p[238], 256, sum_67);
    const int sum_69 = Dsp::mac20(b[(n-p[241])&262143], 8, 16, acc45);
    const int sum_70 = Dsp::mac20(b[(n-p[245])&262143], 8, 16, sum_69);
    const int acc46 = Dsp::mac20(b[(n-p[248])&262143], 6, 16, sum_70);
    const int sum_72 = Dsp::mac20(b[(n-p[252])&262143], 8, 16, acc46);
    const int acc47 = Dsp::mac20(b[(n-p[256])&262143], 6, 16, sum_72);
    const int sum_74 = Dsp::mac20(tapA23, p[228], 256, 0);
    const int acc48 = Dsp::mac20(a[(n-p[234])&262143], p[236], 256, sum_74);
    const int sum_76 = Dsp::mac20(a[(n-p[240])&262143], p[243], 256, acc48);
    const int acc49 = Dsp::mac20(a[(n-p[247])&262143], p[250], 256, sum_76);
    const int sum_78 = Dsp::mac20(a[(n-p[254])&262143], 6, 16, acc49);
    const int sum_79 = Dsp::mac20(a[(n-p[258])&262143], 8, 16, sum_78);
    const int acc50 = Dsp::mac20(a[(n-p[261])&262143], 6, 16, sum_79);
    const int sum_81 = Dsp::mac20(a[(n-p[265])&262143], p[267], 256, 0);
    const int acc51 = Dsp::mac20(a[(n-p[271])&262143], p[274], 256, sum_81);
    const int sum_83 = Dsp::mac20(a[(n-p[277])&262143], 6, 16, acc51);
    const int sum_84 = Dsp::mac20(a[(n-p[281])&262143], 8, 16, sum_83);
    const int acc52 = Dsp::mac20(a[(n-p[284])&262143], 6, 16, sum_84);
    const int sum_86 = Dsp::mac20(a[(n-p[288])&262143], 8, 16, acc52);
    const int sum_87 = Dsp::mac20(a[(n-p[292])&262143], 8, 16, sum_86);
    const int sum_89 = Dsp::mac20(acc47, 8, 16, Dsp::mac20(a[(n-p[296])&262143], 6, 16, sum_87));
    const int sum_90 = Dsp::mac20(acc47, 8, 16, sum_89);
    const int acc54 = p[305] ? Dsp::mac20(a[(n-p[304])&262143], p[305], 16, sum_90) : sum_90;
    const int sum_92 = Dsp::mac20(a[(n-p[320])&262143], p[321], 16, 0);
    const int sum_93 = p[325] ? Dsp::mac20(a[(n-p[324])&262143], p[325], 16, sum_92) : sum_92;
    const int acc55 = Dsp::mac20(acc54, p[328], 128, sum_93);
    const int sum_95 = Dsp::mac20(acc55, p[332], 256, p[333] ? acc55 : 0);
    const int acc56 = Dsp::mac20(a[(n-11)&262143], p[338], 256, sum_95);
    const int tapA42 = a[(n-p[308])&262143];
    a[(n-10)&262143] = acc56;
    const int sum_97 = Dsp::mac20(b[(n-p[260])&262143], p[263], 256, 0);
    const int acc57 = Dsp::mac20(b[(n-p[266])&262143], p[269], 256, sum_97);
    const int sum_99 = Dsp::mac20(b[(n-p[272])&262143], 6, 16, acc57);
    const int acc58 = Dsp::mac20(b[(n-p[276])&262143], p[279], 256, sum_99);
    const int sum_101 = Dsp::mac20(b[(n-p[283])&262143], p[286], 256, acc58);
    const int acc59 = Dsp::mac20(b[(n-p[290])&262143], 8, 16, sum_101);
    const int sum_103 = Dsp::mac20(b[(n-p[294])&262143], 8, 16, acc59);
    const int acc60 = Dsp::mac20(acc50, 8, 16, Dsp::mac20(b[(n-p[298])&262143], 6, 16, sum_103));
    const int sum_106 = Dsp::mac20(acc50, 8, 16, acc60);
    const int acc61 = p[307] ? Dsp::mac20(b[(n-p[306])&262143], p[307], 16, sum_106) : sum_106;
    const int sum_108 = Dsp::mac20(b[(n-p[322])&262143], p[323], 16, 0);
    const int sum_109 = p[327] ? Dsp::mac20(b[(n-p[326])&262143], p[327], 16, sum_108) : sum_108;
    const int acc62 = Dsp::mac20(acc61, p[330], 128, sum_109);
    const int sum_111 = Dsp::mac20(acc62, p[334], 256, p[335] ? acc62 : 0);
    const int acc63 = Dsp::mac20(b[(n-11)&262143], p[340], 256, sum_111);
    const int tapB42 = b[(n-p[309])&262143];
    b[(n-10)&262143] = acc63;
    const int acc64 = Dsp::mac20(tapA42, p[311], 256, 0);
    const int acc65 = Dsp::mac20(tapB42, p[314], 256, 0);
    const int acc68 = p[343] ? Dsp::mac20(acc55, p[343], 16, acc56) : acc56;
    const int acc69 = p[345] ? Dsp::mac20(acc62, p[345], 16, acc63) : acc63;
    const int tapA45 = a[(n-60000)&262143];
    const int acc72 = Dsp::mac20(acc68, 255, 256, 0);
    const int tapB45 = b[(n-60000)&262143];
    const int acc73 = Dsp::mac20(acc69, 255, 256, 0);
    const Stereo out{s[5], s[2]};
    s[0] = acc64;
    s[1] = acc68;
    s[2] = acc72;
    s[3] = acc68;
    s[4] = acc69;
    s[5] = acc73;
    s[6] = acc69;
    s[7] = tapA45;
    s[8] = tapB45;
    s[9] = acc65;
    return out;
}
