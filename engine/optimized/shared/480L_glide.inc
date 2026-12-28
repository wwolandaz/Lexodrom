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
    const int v0 = a[(n-d.p[2])&65535];
    const int v2 = fast422::mac18(v0, -128, 256, a[(n-d.p[4])&65535]);
    a[(n-62976)&65535] = fast422::mac18(fast422::mac18(v0, -64, 128, v2), d.p[10], 256, v0);
    const int v5 = b[(n-d.p[3])&65535];
    const int v7 = fast422::mac18(v5, -128, 256, b[(n-d.p[5])&65535]);
    b[(n-62976)&65535] = fast422::mac18(fast422::mac18(v5, -64, 128, v7), d.p[11], 256, v5);
    const int v11 = b[(n-63234)&65535];
    const int v12 = b[(n-d.p[25])&65535];
    b[(n-50001)&65535] = fast422::mac18(d.s[3], 16, 16, 0);
    const int v14 = a[(n-63234)&65535];
    const int v15 = a[(n-d.p[24])&65535];
    a[(n-50000)&65535] = fast422::mac18(L, 16, 16, 0);
    const int v19 = fast422::mac18(a[(n-62977)&65535], d.p[42], 256, 0);
    const int v20 = fast422::mac18(a[(n-63233)&65535], d.p[46], 256, v19);
    a[(n-63232)&65535] = v20;
    const int v21 = b[(n-63233)&65535];
    const int v23 = fast422::mac18(b[(n-62977)&65535], d.p[44], 256, 0);
    const int v24 = fast422::mac18(v21, d.p[47], 256, v23);
    b[(n-63232)&65535] = v24;
    const int v27 = fast422::mac18(v20, d.p[52], 256, L);
    const int v29 = fast422::mac18(fast422::mac18(v21, 16, 16, 0), d.p[57], 256, v27);
    a[(n-0)&65535] = v29;
    a[(n-2000)&65535] = v29;
    const int v31 = fast422::mac18(v24, d.p[53], 256, R);
    const int v35 = fast422::mac18(fast422::mac18(v14, 16, 16, 0), d.p[63], 256, v31);
    b[(n-0)&65535] = v35;
    const int v40 = fast422::mac18(v14, d.p[22], 256, fast422::mac18(v11, d.p[19], 256, 0));
    const int v41 = fast422::mac18(v11, d.p[23], 256, fast422::mac18(v14, d.p[18], 256, 0));
    const int v44 = fast422::mac18(v41, d.p[28], 256, fast422::mac18(v15, d.p[26], 256, 0));
    const int v45 = fast422::mac18(v40, d.p[29], 256, fast422::mac18(v12, d.p[27], 256, 0));
    const Stereo out{d.s[1],d.s[2]};
    d.s[0] = v35;
    d.s[1] = v44;
    d.s[2] = v45;
    d.s[3] = R;
    return out;
}
