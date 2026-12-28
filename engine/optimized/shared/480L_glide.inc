Stereo kernel_480L_glide(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_glide(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        2001,1,0,0,0,0,-128,-128,-64,-64,-1024,-1024,62976,1,62976,1,
        63234,63234,-1024,-1024,0,0,-1024,-1024,0,0,-1024,-1024,-1024,-1024,16,50001,
        1,63234,16,63233,16,16,50000,1,62977,62977,-1024,63233,-1024,63233,-1024,-1024,
        63232,1,63232,1,-1024,-1024,0,0,0,-1024,0,0,1,2000,1,-1024,
        0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,0,0,0,0,-1,-1,-1,-1,-2048,-2048,-1,-1,-1,-1,
        -1,-1,-2048,-2048,-1,-1,-2048,-2048,0,0,-2048,-2048,-2048,-2048,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-2048,-1,-2048,-1,-2048,-2048,
        -1,-1,-1,-1,-2048,-2048,-1,-1,-1,-2048,-1,-1,-1,-1,-1,-2048,
        -1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_glide",d.p,origin,mask,66);
#endif
        return kernel_480L_glide(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    b[(n-2001)&65535] = d.s[0];
    const int tapA1 = a[(n-d.p[2])&65535];
    const int sum_1 = fast422::mac18(tapA1, -128, 256, a[(n-d.p[4])&65535]);
    a[(n-62976)&65535] = fast422::mac18(fast422::mac18(tapA1, -64, 128, sum_1), d.p[10], 256, tapA1);
    const int tapB1 = b[(n-d.p[3])&65535];
    const int sum_4 = fast422::mac18(tapB1, -128, 256, b[(n-d.p[5])&65535]);
    b[(n-62976)&65535] = fast422::mac18(fast422::mac18(tapB1, -64, 128, sum_4), d.p[11], 256, tapB1);
    const int tapB3 = b[(n-63234)&65535];
    const int tapB4 = b[(n-d.p[25])&65535];
    b[(n-50001)&65535] = fast422::mac18(d.s[3], 16, 16, 0);
    const int tapA3 = a[(n-63234)&65535];
    const int tapA4 = a[(n-d.p[24])&65535];
    a[(n-50000)&65535] = fast422::mac18(L, 16, 16, 0);
    const int sum_9 = fast422::mac18(a[(n-62977)&65535], d.p[42], 256, 0);
    const int acc5 = fast422::mac18(a[(n-63233)&65535], d.p[46], 256, sum_9);
    a[(n-63232)&65535] = acc5;
    const int tapB5 = b[(n-63233)&65535];
    const int sum_11 = fast422::mac18(b[(n-62977)&65535], d.p[44], 256, 0);
    const int acc6 = fast422::mac18(tapB5, d.p[47], 256, sum_11);
    b[(n-63232)&65535] = acc6;
    const int sum_14 = fast422::mac18(acc5, d.p[52], 256, L);
    const int acc8 = fast422::mac18(fast422::mac18(tapB5, 16, 16, 0), d.p[57], 256, sum_14);
    a[(n-0)&65535] = acc8;
    a[(n-2000)&65535] = acc8;
    const int sum_18 = fast422::mac18(acc6, d.p[53], 256, R);
    const int acc11 = fast422::mac18(fast422::mac18(tapA3, 16, 16, 0), d.p[63], 256, sum_18);
    b[(n-0)&65535] = acc11;
    const int acc15 = fast422::mac18(tapA3, d.p[22], 256, fast422::mac18(tapB3, d.p[19], 256, 0));
    const int acc16 = fast422::mac18(tapB3, d.p[23], 256, fast422::mac18(tapA3, d.p[18], 256, 0));
    const int acc19 = fast422::mac18(acc16, d.p[28], 256, fast422::mac18(tapA4, d.p[26], 256, 0));
    const int acc20 = fast422::mac18(acc15, d.p[29], 256, fast422::mac18(tapB4, d.p[27], 256, 0));
    const Stereo out{d.s[1], d.s[2]};
    d.s[0] = acc11;
    d.s[1] = acc19;
    d.s[2] = acc20;
    d.s[3] = R;
    return out;
}
