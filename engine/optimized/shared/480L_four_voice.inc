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
    const int acc1 = fast422::mac18(b[(n-65534)&65535], 16, 16, 0);
    const int sum_2 = fast422::mac18(L, 16, 16, 0);
    const int sum_3 = fast422::mac18(a[(n-65535)&65535], d.p[6], 256, sum_2);
    const int tapA2 = a[(n-65534)&65535];
    a[(n-0)&65535] = fast422::mac18(acc1, d.p[9], 256, sum_3);
    const int sum_6 = fast422::mac18(R, 16, 16, 0);
    const int sum_7 = fast422::mac18(b[(n-65535)&65535], d.p[10], 256, sum_6);
    b[(n-0)&65535] = fast422::mac18(fast422::mac18(tapA2, 16, 16, 0), d.p[14], 256, sum_7);
    const int tapA4 = a[(n-d.p[18])&65535];
    a[(n-65533)&65535] = fast422::mac18(a[(n-d.p[13])&65535], 255, 256, 0);
    const int tapB4 = b[(n-d.p[25])&65535];
    b[(n-65533)&65535] = fast422::mac18(b[(n-d.p[19])&65535], 255, 256, 0);
    const int sum_12 = fast422::mac18(a[(n-65535)&65535], d.p[28], 256, 0);
    const int tapA6 = a[(n-65533)&65535];
    a[(n-65534)&65535] = fast422::mac18(fast422::mac18(tapA4, 255, 256, 0), d.p[31], 256, sum_12);
    const int sum_15 = fast422::mac18(b[(n-65535)&65535], d.p[33], 256, 0);
    const int tapB6 = b[(n-65533)&65535];
    b[(n-65534)&65535] = fast422::mac18(fast422::mac18(tapB4, 255, 256, 0), d.p[38], 256, sum_15);
    const int sum_17 = fast422::mac18(tapB6, d.p[43], 256, 0);
    const int acc10 = fast422::mac18(b[(n-65534)&65535], d.p[45], 256, sum_17);
    const int sum_19 = fast422::mac18(tapA6, d.p[36], 256, 0);
    const int acc11 = fast422::mac18(a[(n-65534)&65535], d.p[42], 256, sum_19);
    a[(n-65483)&65535] = fast422::mac18(acc10, d.p[47], 256, fast422::mac18(acc11, d.p[46], 256, 0));
    b[(n-65483)&65535] = fast422::mac18(acc11, d.p[53], 256, fast422::mac18(acc10, d.p[48], 256, 0));
    const int acc12 = fast422::mac18(L, d.p[51], 256, 0);
    const int acc13 = fast422::mac18(a[(n-d.p[52])&65535], 255, 256, acc12);
    const int acc14 = fast422::mac18(R, d.p[57], 256, 0);
    const int acc15 = fast422::mac18(b[(n-d.p[58])&65535], 255, 256, acc14);
    const Stereo out{d.s[1], d.s[2]};
    const int nextState1 = d.s[3];
    const int nextState2 = d.s[0];
    d.s[0] = acc15;
    d.s[1] = nextState1;
    d.s[2] = nextState2;
    d.s[3] = acc13;
    return out;
}
