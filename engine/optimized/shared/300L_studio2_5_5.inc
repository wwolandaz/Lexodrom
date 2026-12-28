bool check_300L_studio2_5_5(const int* p){
    alignas(64) static constexpr int origin[]={
        0,0,0,0,5000,1,255,0,5000,1,255,0,0,0,-255,1,
        -255,1,0,0,0,1,0,1,0,1,0,1,0,0,6929,1,
        255,0,6929,1,255,0,0,0,-255,1,-255,1,0,0,0,1,
        0,1,0,1,0,1,0,0,6928,1,0,0,6928,1,0,0,
        0,0,0,1,0,1,2000,1,0,1,2000,1,0,1,0,0,
        0,1,0,1,0,1,0,1,6928,6928,3000,1,255,1,3000,1,
        255,1,0,0,0,1,0,1,0,0,127000,1,0,0,127000,1,
        0,0,0,0,0,1,0,1,0,1,0,1,0,1,0,1,
        0,0,0,1,0,1,0,1,0,1,6929,6929,1000,1,255,1,
        1000,1,255,1,0,0,0,1,0,1,0,0,6950,1,0,0,
        6950,1,0,0,0,0,0,1,0,1,0,0,0,0,0,0,
        5965,1,0,0,5965,1,0,0,0,0,0,1,0,1,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,1,0,1,0,0,0,0,0,0,0,1,0,
        0,0,1,0,1,0,0,0,1,0,0,1,0,0,0,1,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,0,0,-1,-1,-1,-1,-1,-1,-1,-1,0,0,-1,-1,
        -1,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,0,-1,-1,
        -1,-1,-1,-1,-1,-1,0,0,-1,-1,-1,-1,0,0,0,-1,
        0,-1,0,-1,0,-1,0,0,-1,-1,0,-1,-1,-1,0,-1,
        0,0,0,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,0,0,
        0,-1,0,-1,0,-1,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,0,0,0,-1,0,-1,0,0,-1,-1,0,-1,-1,-1,
        0,-1,0,0,0,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,
        0,0,0,-1,0,-1,0,-1,0,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,0,0,0,-1,0,-1,0,0,-1,-1,0,-1,
        -1,-1,0,-1,0,0,0,-1,0,-1,-1,-1,0,0,0,0,
        -1,-1,0,-1,-1,-1,0,-1,0,0,0,-1,0,-1,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,-1,0,0,0,
        0,0,0,0,-1,0,-1,0,0,0,0,0,0,0,-1,0,
        0,0,-1,0,-1,0,0,0,-1,0,0,-1,0,0,0,-1,
        -1,-1,0,-1,-1,-1,0,0,0,0,0,0,0,0,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio2_5_5(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio2_5_5(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    const int tapA1 = a[(n-p[2])&262143];
    a[(n-5000)&262143] = s[4];
    const int tapB1 = b[(n-p[3])&262143];
    b[(n-5000)&262143] = s[8];
    const int acc1 = Dsp::mac20(tapA1, 255, 256, 0);
    const int sum_3 = Dsp::mac20(a[(n-p[18])&262143], p[20], 256, acc1);
    const int acc3 = Dsp::mac20(Dsp::mac20(a[(n-p[12])&262143], -255, 256, acc1), p[24], 256, sum_3);
    const int tapA4 = a[(n-p[28])&262143];
    a[(n-6929)&262143] = acc3;
    const int acc4 = Dsp::mac20(tapB1, 255, 256, 0);
    const int acc5 = Dsp::mac20(b[(n-p[13])&262143], -255, 256, acc4);
    const int sum_7 = Dsp::mac20(b[(n-p[19])&262143], p[22], 256, acc4);
    const int tapB4 = b[(n-p[29])&262143];
    b[(n-6929)&262143] = Dsp::mac20(acc5, p[26], 256, sum_7);
    const int acc7 = Dsp::mac20(tapA4, 255, 256, 0);
    const int acc8 = Dsp::mac20(a[(n-p[38])&262143], -255, 256, acc7);
    const int sum_11 = Dsp::mac20(a[(n-p[44])&262143], p[46], 256, acc7);
    const int tapA7 = a[(n-p[54])&262143];
    a[(n-6928)&262143] = Dsp::mac20(acc8, p[50], 256, sum_11);
    const int acc10 = Dsp::mac20(tapB4, 255, 256, 0);
    const int acc11 = Dsp::mac20(b[(n-p[39])&262143], -255, 256, acc10);
    const int sum_15 = Dsp::mac20(b[(n-p[45])&262143], p[48], 256, acc10);
    const int tapB7 = b[(n-p[55])&262143];
    b[(n-6928)&262143] = Dsp::mac20(acc11, p[52], 256, sum_15);
    const int tapA8 = a[(n-p[64])&262143];
    const int acc13 = Dsp::mac20(tapA8, p[66], 128, Dsp::mac20(tapA7, p[58], 256, 0));
    a[(n-2000)&262143] = acc13;
    const int tapB8 = b[(n-p[65])&262143];
    const int acc14 = Dsp::mac20(tapB8, p[68], 128, Dsp::mac20(tapB7, p[62], 256, 0));
    b[(n-2000)&262143] = acc14;
    const int tapA9 = a[(n-p[78])&262143];
    const int acc15 = Dsp::mac20(tapA9, p[80], 128, Dsp::mac20(acc13, p[72], 256, tapA8));
    const int tapA10 = a[(n-6928)&262143];
    a[(n-3000)&262143] = acc15;
    const int tapB9 = b[(n-p[79])&262143];
    const int acc16 = Dsp::mac20(tapB9, p[82], 128, Dsp::mac20(acc14, p[76], 256, tapB8));
    const int tapB10 = b[(n-6928)&262143];
    b[(n-3000)&262143] = acc16;
    const int acc17 = Dsp::mac20(tapA10, 255, 256, Dsp::mac20(acc15, p[84], 256, tapA9));
    const int tapA12 = a[(n-p[104])&262143];
    a[(n-127000)&262143] = Dsp::mac20(a[(n-p[98])&262143], p[100], 256, acc17);
    const int acc19 = Dsp::mac20(tapB10, 255, 256, Dsp::mac20(acc16, p[86], 256, tapB9));
    const int tapB12 = b[(n-p[105])&262143];
    b[(n-127000)&262143] = Dsp::mac20(b[(n-p[99])&262143], p[102], 256, acc19);
    const int tapA13 = a[(n-p[114])&262143];
    const int acc21 = Dsp::mac20(tapA13, p[116], 128, Dsp::mac20(tapA12, p[108], 256, 0));
    a[(n-0)&262143] = acc21;
    const int tapB13 = b[(n-p[115])&262143];
    const int acc22 = Dsp::mac20(tapB13, p[118], 128, Dsp::mac20(tapB12, p[112], 256, 0));
    b[(n-0)&262143] = acc22;
    const int tapA14 = a[(n-p[128])&262143];
    const int acc23 = Dsp::mac20(tapA14, p[130], 128, Dsp::mac20(acc21, p[122], 256, tapA13));
    const int tapA15 = a[(n-6929)&262143];
    a[(n-1000)&262143] = acc23;
    const int tapB14 = b[(n-p[129])&262143];
    const int acc24 = Dsp::mac20(tapB14, p[132], 128, Dsp::mac20(acc22, p[126], 256, tapB13));
    const int tapB15 = b[(n-6929)&262143];
    b[(n-1000)&262143] = acc24;
    const int acc25 = Dsp::mac20(tapA15, 255, 256, Dsp::mac20(acc23, p[134], 256, tapA14));
    const int tapA17 = a[(n-p[154])&262143];
    a[(n-6950)&262143] = Dsp::mac20(a[(n-p[148])&262143], p[150], 256, acc25);
    const int acc27 = Dsp::mac20(tapB15, 255, 256, Dsp::mac20(acc24, p[136], 256, tapB14));
    const int tapB17 = b[(n-p[155])&262143];
    b[(n-6950)&262143] = Dsp::mac20(b[(n-p[149])&262143], p[152], 256, acc27);
    const int tapA18 = a[(n-p[164])&262143];
    const int tapA19 = a[(n-p[174])&262143];
    a[(n-5965)&262143] = s[9];
    const int tapB18 = b[(n-p[165])&262143];
    const int tapB19 = b[(n-p[175])&262143];
    b[(n-5965)&262143] = s[10];
    const int acc31 = Dsp::mac20(tapA18, p[166], 256, Dsp::mac20(tapA17, p[158], 256, 0));
    const int acc32 = Dsp::mac20(tapB18, p[168], 256, Dsp::mac20(tapB17, p[162], 256, 0));
    const int acc33 = Dsp::mac20(tapA19, p[178], 256, 0);
    const int acc34 = Dsp::mac20(tapB19, p[182], 256, 0);
    const int acc35 = Dsp::mac20(a[(n-p[184])&262143], p[186], 256, acc33);
    const int acc36 = Dsp::mac20(b[(n-p[185])&262143], p[188], 256, acc34);
    const int scaled5 = s[11];
    const int acc37 = Dsp::mac20(L, p[237], 256, p[238] ? L : 0);
    const int acc38 = Dsp::mac20(acc36, p[239], 256, p[240] ? acc36 : 0);
    const int acc39 = Dsp::mac20(acc35, p[241], 256, p[242] ? acc35 : 0);
    const int acc40 = Dsp::mac20(scaled5, p[243], 256, acc38);
    const int acc41 = Dsp::mac20(acc37, p[245], 256, acc39);
    const int acc42 = Dsp::mac20(acc32, p[247], 256, p[248] ? acc32 : 0);
    const int acc43 = Dsp::mac20(acc31, p[249], 256, p[250] ? acc31 : 0);
    const int acc44 = Dsp::mac20(s[12], p[253], 256, acc42);
    const int acc45 = Dsp::mac20(R, p[255], 256, p[256] ? R : 0);
    const int acc47 = Dsp::mac20(acc40, p[259], 256, acc37);
    const int acc48 = Dsp::mac20(acc45, p[263], 256, acc43);
    const int acc50 = Dsp::mac20(acc44, p[270], 256, acc45);
    const int scaled6 = s[12];
    const Stereo out{Dsp::mac20(acc37, p[257], 256, acc40), Dsp::mac20(acc45, p[266], 256, acc44)};
    const int nextState11 = s[13];
    const int nextState12 = s[14];
    s[0] = acc45;
    s[1] = acc50;
    s[2] = acc50;
    s[3] = acc44;
    s[4] = acc50;
    s[5] = scaled6;
    s[6] = scaled6;
    s[7] = acc45;
    s[8] = scaled6;
    s[9] = acc47;
    s[10] = scaled5;
    s[11] = nextState11;
    s[12] = nextState12;
    s[13] = acc41;
    s[14] = acc48;
    return out;
}
