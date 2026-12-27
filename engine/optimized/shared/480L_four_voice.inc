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
    const int v0=b[(n-(65534))&65535];
    const int v1=fast422::mac18(v0,(16),(16),(0));
    const int v2=a[(n-(65535))&65535];
    const int v3=fast422::mac18(L,(16),(16),(0));
    const int v4=fast422::mac18(v2,d.p[6],(256),v3);
    const int v5=fast422::mac18(v1,d.p[9],(256),v4);
    const int v6=a[(n-(65534))&65535];
    if((1))a[(n-(0))&65535]=v5;
    const int v7=fast422::mac18(v6,(16),(16),(0));
    const int v8=b[(n-(65535))&65535];
    const int v9=fast422::mac18(R,(16),(16),(0));
    const int v10=fast422::mac18(v8,d.p[10],(256),v9);
    const int v11=fast422::mac18(v7,d.p[14],(256),v10);
    if((1))b[(n-(0))&65535]=v11;
    const int v12=a[(n-d.p[13])&65535];
    const int v13=fast422::mac18(v12,(255),(256),(0));
    const int v14=a[(n-d.p[18])&65535];
    if((1))a[(n-(65533))&65535]=v13;
    const int v15=b[(n-d.p[19])&65535];
    const int v16=fast422::mac18(v15,(255),(256),(0));
    const int v17=b[(n-d.p[25])&65535];
    if((1))b[(n-(65533))&65535]=v16;
    const int v18=fast422::mac18(v14,(255),(256),(0));
    const int v19=a[(n-(65535))&65535];
    const int v20=fast422::mac18(v19,d.p[28],(256),(0));
    const int v21=fast422::mac18(v18,d.p[31],(256),v20);
    const int v22=a[(n-(65533))&65535];
    if((1))a[(n-(65534))&65535]=v21;
    const int v23=fast422::mac18(v17,(255),(256),(0));
    const int v24=b[(n-(65535))&65535];
    const int v25=fast422::mac18(v24,d.p[33],(256),(0));
    const int v26=fast422::mac18(v23,d.p[38],(256),v25);
    const int v27=b[(n-(65533))&65535];
    if((1))b[(n-(65534))&65535]=v26;
    const int v28=b[(n-(65534))&65535];
    const int v29=fast422::mac18(v27,d.p[43],(256),(0));
    const int v30=fast422::mac18(v28,d.p[45],(256),v29);
    const int v31=a[(n-(65534))&65535];
    const int v32=fast422::mac18(v22,d.p[36],(256),(0));
    const int v33=fast422::mac18(v31,d.p[42],(256),v32);
    const int v34=fast422::mac18(v33,d.p[46],(256),(0));
    const int v35=fast422::mac18(v30,d.p[47],(256),v34);
    if((1))a[(n-(65483))&65535]=v35;
    const int v36=fast422::mac18(v30,d.p[48],(256),(0));
    const int v37=fast422::mac18(v33,d.p[53],(256),v36);
    if((1))b[(n-(65483))&65535]=v37;
    const int v38=fast422::mac18(L,d.p[51],(256),(0));
    const int v39=a[(n-d.p[52])&65535];
    const int v40=fast422::mac18(v39,(255),(256),v38);
    const int v41=fast422::mac18(R,d.p[57],(256),(0));
    const int v42=b[(n-d.p[58])&65535];
    const int v43=fast422::mac18(v42,(255),(256),v41);
    const Stereo out{d.s[1],d.s[2]};
    const int t0=v43;
    const int t1=d.s[3];
    const int t2=d.s[0];
    const int t3=v40;
    d.s[0]=t0;
    d.s[1]=t1;
    d.s[2]=t2;
    d.s[3]=t3;
    return out;
}
