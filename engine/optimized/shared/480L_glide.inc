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
    if((1))b[(n-(2001))&65535]=d.s[0];
    const int v0=a[(n-d.p[2])&65535];
    const int v1=a[(n-d.p[4])&65535];
    const int v2=fast422::mac18(v0,(-128),(256),v1);
    const int v3=fast422::mac18(v0,(-64),(128),v2);
    const int v4=fast422::mac18(v3,d.p[10],(256),v0);
    if((1))a[(n-(62976))&65535]=v4;
    const int v5=b[(n-d.p[3])&65535];
    const int v6=b[(n-d.p[5])&65535];
    const int v7=fast422::mac18(v5,(-128),(256),v6);
    const int v8=fast422::mac18(v5,(-64),(128),v7);
    const int v9=fast422::mac18(v8,d.p[11],(256),v5);
    if((1))b[(n-(62976))&65535]=v9;
    const int v10=fast422::mac18(d.s[3],(16),(16),(0));
    const int v11=b[(n-(63234))&65535];
    const int v12=b[(n-d.p[25])&65535];
    if((1))b[(n-(50001))&65535]=v10;
    const int v13=fast422::mac18(L,(16),(16),(0));
    const int v14=a[(n-(63234))&65535];
    const int v15=a[(n-d.p[24])&65535];
    const int v16=a[(n-(63234))&65535];
    if((1))a[(n-(50000))&65535]=v13;
    const int v17=a[(n-(63233))&65535];
    const int v18=a[(n-(62977))&65535];
    const int v19=fast422::mac18(v18,d.p[42],(256),(0));
    const int v20=fast422::mac18(v17,d.p[46],(256),v19);
    if((1))a[(n-(63232))&65535]=v20;
    const int v21=b[(n-(63233))&65535];
    const int v22=b[(n-(62977))&65535];
    const int v23=fast422::mac18(v22,d.p[44],(256),(0));
    const int v24=fast422::mac18(v21,d.p[47],(256),v23);
    const int v25=b[(n-(63233))&65535];
    if((1))b[(n-(63232))&65535]=v24;
    const int v26=fast422::mac18(v25,(16),(16),(0));
    const int v27=fast422::mac18(v20,d.p[52],(256),L);
    const int v28=fast422::mac18(v20,(0),(16),v27);
    const int v29=fast422::mac18(v26,d.p[57],(256),v28);
    if((1))a[(n-(0))&65535]=v29;
    if((1))a[(n-(2000))&65535]=v29;
    const int v30=fast422::mac18(v16,(16),(16),(0));
    const int v31=fast422::mac18(v24,d.p[53],(256),R);
    const int v32=fast422::mac18(v24,(0),(16),v31);
    const int v33=fast422::mac18(v24,(0),(16),v32);
    const int v34=fast422::mac18(v24,(0),(16),v33);
    const int v35=fast422::mac18(v30,d.p[63],(256),v34);
    if((1))b[(n-(0))&65535]=v35;
    const int v36=fast422::mac18(v14,d.p[18],(256),(0));
    const int v37=fast422::mac18(v11,d.p[19],(256),(0));
    const int v38=fast422::mac18(v4,(0),(16),v36);
    const int v39=fast422::mac18(v4,(0),(16),v38);
    const int v40=fast422::mac18(v14,d.p[22],(256),v37);
    const int v41=fast422::mac18(v11,d.p[23],(256),v39);
    const int v42=fast422::mac18(v15,d.p[26],(256),(0));
    const int v43=fast422::mac18(v12,d.p[27],(256),(0));
    const int v44=fast422::mac18(v41,d.p[28],(256),v42);
    const int v45=fast422::mac18(v40,d.p[29],(256),v43);
    const Stereo out{d.s[1],d.s[2]};
    const int t0=v35;
    const int t1=v44;
    const int t2=v45;
    const int t3=R;
    d.s[0]=t0;
    d.s[1]=t1;
    d.s[2]=t2;
    d.s[3]=t3;
    return out;
}
