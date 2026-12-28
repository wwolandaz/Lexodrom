Stereo kernel_480L_four_voice(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_four_voice(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        65534,16,65534,16,16,65535,-1024,16,65535,-1024,-1024,0,1,0,-1024,0,
        1,255,0,0,65533,1,255,65535,255,0,65533,1,-1024,255,65535,-1024,
        65533,-1024,65534,1,-1024,65534,-1024,65533,65534,1,-1024,-1024,65534,-1024,-1024,-1024,
        -1024,65483,1,-1024,0,-1024,65483,1,255,-1024,0,255,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,-1,-1,-1,-1,-2048,-1,-1,-2048,-2048,-1,-1,0,-2048,-1,
        -1,-1,0,0,-1,-1,-1,-1,-1,0,-1,-1,-2048,-1,-1,-2048,
        -1,-2048,-1,-1,-2048,-1,-2048,-1,-1,-1,-2048,-2048,-1,-2048,-2048,-2048,
        -2048,-1,-1,-2048,0,-2048,-1,-1,-1,-2048,0,-1,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_four_voice",d.p,origin,mask,60);
#endif
        return kernel_480L_four_voice(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    const int v1 = fast422::mac18(b[(n-65534)&65535], 16, 16, 0);
    const int v3 = fast422::mac18(L, 16, 16, 0);
    const int v4 = fast422::mac18(a[(n-65535)&65535], d.p[6], 256, v3);
    const int v6 = a[(n-65534)&65535];
    a[(n-0)&65535] = fast422::mac18(v1, d.p[9], 256, v4);
    const int v9 = fast422::mac18(R, 16, 16, 0);
    const int v10 = fast422::mac18(b[(n-65535)&65535], d.p[10], 256, v9);
    b[(n-0)&65535] = fast422::mac18(fast422::mac18(v6, 16, 16, 0), d.p[14], 256, v10);
    const int v14 = a[(n-d.p[18])&65535];
    a[(n-65533)&65535] = fast422::mac18(a[(n-d.p[13])&65535], 255, 256, 0);
    const int v17 = b[(n-d.p[25])&65535];
    b[(n-65533)&65535] = fast422::mac18(b[(n-d.p[19])&65535], 255, 256, 0);
    const int v20 = fast422::mac18(a[(n-65535)&65535], d.p[28], 256, 0);
    const int v22 = a[(n-65533)&65535];
    a[(n-65534)&65535] = fast422::mac18(fast422::mac18(v14, 255, 256, 0), d.p[31], 256, v20);
    const int v25 = fast422::mac18(b[(n-65535)&65535], d.p[33], 256, 0);
    const int v27 = b[(n-65533)&65535];
    b[(n-65534)&65535] = fast422::mac18(fast422::mac18(v17, 255, 256, 0), d.p[38], 256, v25);
    const int v29 = fast422::mac18(v27, d.p[43], 256, 0);
    const int v30 = fast422::mac18(b[(n-65534)&65535], d.p[45], 256, v29);
    const int v32 = fast422::mac18(v22, d.p[36], 256, 0);
    const int v33 = fast422::mac18(a[(n-65534)&65535], d.p[42], 256, v32);
    a[(n-65483)&65535] = fast422::mac18(v30, d.p[47], 256, fast422::mac18(v33, d.p[46], 256, 0));
    b[(n-65483)&65535] = fast422::mac18(v33, d.p[53], 256, fast422::mac18(v30, d.p[48], 256, 0));
    const int v38 = fast422::mac18(L, d.p[51], 256, 0);
    const int v40 = fast422::mac18(a[(n-d.p[52])&65535], 255, 256, v38);
    const int v41 = fast422::mac18(R, d.p[57], 256, 0);
    const int v43 = fast422::mac18(b[(n-d.p[58])&65535], 255, 256, v41);
    const Stereo out{d.s[1],d.s[2]};
    const int t1 = d.s[3];
    const int t2 = d.s[0];
    d.s[0] = v43;
    d.s[1] = t1;
    d.s[2] = t2;
    d.s[3] = v40;
    return out;
}
