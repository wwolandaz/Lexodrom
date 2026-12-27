Stereo kernel_480L_concert(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_concert(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        0,1,0,-1024,260,-1024,0,1,0,1,0,1,-1024,-1024,260,0,
        0,1,-1024,-1024,0,259,1,-1024,260,-1024,-1024,0,259,1,15,264,
        -1024,260,-1024,0,-1024,15,264,-1024,0,-1024,263,1,1251,-1024,0,270,
        1,263,1,-1024,0,0,270,1,-1024,-1024,0,-1024,0,-1024,-1024,0,
        -1024,0,-1024,0,-1024,0,-1024,0,-1024,262,-1024,0,-1024,0,-1024,-1024,
        262,-1024,257,-1024,261,1,-1024,-1024,257,261,1,-1024,-1024,-1024,16,0,
        12,256,1,40000,1,16,0,12,256,1,641,40000,1,270,-1024,589,
        270,1,270,-1024,1250,-1024,270,1,-1024,-1024,1100,641,1,-1024,0,-1024,
        0,589,1,-1024,1250,1,-1024,0,0,1,0,-1024,0,-1024,1100,1,
        0,0,1,-1024,0,1,-1024,0,0,1,0,-1024,0,-1024,0,1,
        0,0,1,-1024,0,1,-1024,0,0,1,0,-1024,0,-1024,0,1,
        0,0,1,-1024,0,1,-1024,0,0,1,0,-1024,0,-1024,0,1,
        0,0,1,-128,0,1,-1024,0,0,-64,-128,0,1,-1024,0,-64,
        0,-1024,0,1,-1024,0,0,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,-1,0,-2048,-1,-2048,0,-1,0,-1,0,-1,-2048,-2048,-1,-1,
        0,-1,-2048,-2048,-1,-1,-1,-2048,-1,-2048,-2048,0,-1,-1,-1,-1,
        -2048,-1,-2048,0,-2048,-1,-1,-2048,0,-2048,-1,-1,-1,-2048,0,-1,
        -1,-1,-1,-2048,0,0,-1,-1,-2048,-2048,0,-2048,0,-2048,-2048,0,
        -2048,0,-2048,0,-2048,0,-2048,0,-2048,-1,-2048,0,-2048,0,-2048,-2048,
        -1,-2048,-1,-2048,-1,-1,-2048,-2048,-1,-1,-1,-2048,-2048,-2048,-1,0,
        -1,-1,-1,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-1,-2048,-1,
        -1,-1,-1,-2048,-1,-2048,-1,-1,-2048,-2048,-1,-1,-1,-2048,0,-2048,
        0,-1,-1,-2048,-1,-1,-2048,0,0,-1,0,-2048,0,-2048,-1,-1,
        0,0,-1,-2048,0,-1,-2048,0,0,-1,0,-2048,0,-2048,0,-1,
        0,0,-1,-2048,0,-1,-2048,0,0,-1,0,-2048,0,-2048,0,-1,
        0,0,-1,-2048,0,-1,-2048,0,-1,-1,0,-2048,0,-2048,0,-1,
        0,-1,-1,-1,0,-1,-2048,0,0,-1,-1,0,-1,-2048,0,-1,
        0,-2048,0,-1,-2048,0,0,0,0,0,0,0,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_concert",d.p,origin,mask,214);
#endif
        return kernel_480L_concert(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    if((1))a[(n-d.p[0])&65535]=d.s[0];
    const int v0=b[(n-d.p[2])&65535];
    if((1))b[(n-d.p[6])&65535]=d.s[1];
    const int v1=fast422::mac18(d.s[0],d.p[3],(256),d.s[5]);
    const int v2=a[(n-(260))&65535];
    if((1))a[(n-d.p[8])&65535]=v1;
    const int v3=fast422::mac18(d.s[2],d.p[5],(128),v0);
    if((1))b[(n-d.p[10])&65535]=v3;
    const int v4=fast422::mac18(v3,d.p[13],(256),d.s[2]);
    const int v5=b[(n-(260))&65535];
    if((1))b[(n-d.p[16])&65535]=v4;
    const int v6=fast422::mac18(v2,d.p[12],(256),(0));
    const int v7=fast422::mac18(v1,(0),(16),v6);
    const int v8=fast422::mac18(d.s[7],d.p[19],(256),v7);
    if((1))a[(n-(259))&65535]=v8;
    const int v9=fast422::mac18(v5,d.p[18],(256),(0));
    const int v10=fast422::mac18(v4,(0),(16),v9);
    const int v11=fast422::mac18(d.s[6],d.p[25],(256),v10);
    if((1))b[(n-(259))&65535]=v11;
    const int v12=a[(n-d.p[27])&65535];
    const int v13=a[(n-(260))&65535];
    const int v14=fast422::mac18(d.s[7],d.p[23],(256),(0));
    const int v15=fast422::mac18(v13,d.p[26],(16),v14);
    const int v16=fast422::mac18(v12,(15),(16),v15);
    const int v17=a[(n-(264))&65535];
    const int v18=fast422::mac18(v17,d.p[36],(256),(0));
    const int v19=fast422::mac18(v16,d.p[39],(256),v18);
    const int v20=a[(n-d.p[40])&65535];
    if((1))a[(n-(263))&65535]=v19;
    const int v21=a[(n-(1251))&65535];
    if((1))a[(n-(270))&65535]=v19;
    const int v22=b[(n-d.p[35])&65535];
    const int v23=b[(n-(260))&65535];
    const int v24=fast422::mac18(d.s[6],d.p[32],(256),(0));
    const int v25=fast422::mac18(v23,d.p[34],(16),v24);
    const int v26=fast422::mac18(v22,(15),(16),v25);
    const int v27=b[(n-(264))&65535];
    const int v28=fast422::mac18(v27,d.p[41],(256),(0));
    const int v29=fast422::mac18(v26,d.p[45],(256),v28);
    const int v30=b[(n-d.p[46])&65535];
    if((1))b[(n-(263))&65535]=v29;
    const int v31=b[(n-d.p[53])&65535];
    if((1))b[(n-(270))&65535]=v29;
    const int v32=a[(n-d.p[69])&65535];
    const int v33=a[(n-d.p[67])&65535];
    const int v34=a[(n-d.p[63])&65535];
    const int v35=a[(n-d.p[60])&65535];
    const int v36=a[(n-d.p[52])&65535];
    const int v37=fast422::mac18(v21,d.p[51],(256),(0));
    const int v38=fast422::mac18(v36,d.p[56],(256),v37);
    const int v39=fast422::mac18(v30,d.p[59],(256),v38);
    const int v40=fast422::mac18(v35,d.p[62],(256),v39);
    const int v41=fast422::mac18(v34,d.p[66],(16),v40);
    const int v42=fast422::mac18(v33,d.p[68],(16),v41);
    const int v43=fast422::mac18(v32,d.p[72],(16),v42);
    const int v44=a[(n-(262))&65535];
    const int v45=fast422::mac18(v44,d.p[78],(256),(0));
    const int v46=fast422::mac18(v43,d.p[81],(256),v45);
    const int v47=a[(n-(257))&65535];
    if((1))a[(n-(261))&65535]=v46;
    const int v48=b[(n-d.p[77])&65535];
    const int v49=b[(n-d.p[75])&65535];
    const int v50=b[(n-d.p[71])&65535];
    const int v51=b[(n-d.p[65])&65535];
    const int v52=b[(n-d.p[58])&65535];
    const int v53=fast422::mac18(v31,d.p[57],(256),(0));
    const int v54=fast422::mac18(v52,d.p[61],(256),v53);
    const int v55=fast422::mac18(v20,d.p[64],(256),v54);
    const int v56=fast422::mac18(v51,d.p[70],(256),v55);
    const int v57=fast422::mac18(v50,d.p[74],(16),v56);
    const int v58=fast422::mac18(v49,d.p[76],(16),v57);
    const int v59=fast422::mac18(v48,d.p[79],(16),v58);
    const int v60=b[(n-(262))&65535];
    const int v61=fast422::mac18(v60,d.p[83],(256),(0));
    const int v62=fast422::mac18(v59,d.p[87],(256),v61);
    const int v63=b[(n-(257))&65535];
    if((1))b[(n-(261))&65535]=v62;
    const int v64=fast422::mac18(L,(16),(16),(0));
    const int v65=a[(n-d.p[95])&65535];
    if((1))a[(n-(256))&65535]=v64;
    const int v66=fast422::mac18(L,(12),(16),(0));
    if((1))a[(n-(40000))&65535]=v66;
    const int v67=fast422::mac18(R,(16),(16),(0));
    const int v68=b[(n-d.p[102])&65535];
    if((1))b[(n-(256))&65535]=v67;
    const int v69=fast422::mac18(R,(12),(16),(0));
    if((1))b[(n-(40000))&65535]=v69;
    const int v70=a[(n-(641))&65535];
    const int v71=a[(n-(270))&65535];
    const int v72=fast422::mac18(v70,d.p[110],(128),v71);
    if((1))a[(n-(270))&65535]=v72;
    const int v73=b[(n-(589))&65535];
    const int v74=b[(n-(270))&65535];
    const int v75=fast422::mac18(v73,d.p[117],(128),v74);
    if((1))b[(n-(270))&65535]=v75;
    const int v76=a[(n-(1250))&65535];
    const int v77=fast422::mac18(v72,d.p[115],(256),v70);
    const int v78=fast422::mac18(v76,d.p[120],(128),v77);
    if((1))a[(n-(641))&65535]=v78;
    const int v79=b[(n-(1100))&65535];
    const int v80=fast422::mac18(v75,d.p[121],(256),v73);
    const int v81=fast422::mac18(v79,d.p[127],(128),v80);
    if((1))b[(n-(589))&65535]=v81;
    const int v82=fast422::mac18(v78,d.p[125],(256),v76);
    const int v83=a[(n-d.p[126])&65535];
    const int v84=a[(n-d.p[128])&65535];
    if((1))a[(n-(1250))&65535]=v82;
    const int v85=fast422::mac18(v83,d.p[131],(128),v84);
    if((1))a[(n-d.p[136])&65535]=v85;
    const int v86=fast422::mac18(v81,d.p[134],(256),v79);
    const int v87=b[(n-d.p[135])&65535];
    const int v88=b[(n-d.p[138])&65535];
    if((1))b[(n-(1100))&65535]=v86;
    const int v89=fast422::mac18(v87,d.p[141],(128),v88);
    if((1))b[(n-d.p[145])&65535]=v89;
    const int v90=fast422::mac18(v85,d.p[139],(256),v83);
    const int v91=a[(n-d.p[140])&65535];
    const int v92=a[(n-d.p[144])&65535];
    if((1))a[(n-d.p[148])&65535]=v90;
    const int v93=fast422::mac18(v91,d.p[147],(128),v92);
    if((1))a[(n-d.p[152])&65535]=v93;
    const int v94=fast422::mac18(v89,d.p[150],(256),v87);
    const int v95=b[(n-d.p[151])&65535];
    const int v96=b[(n-d.p[154])&65535];
    if((1))b[(n-d.p[158])&65535]=v94;
    const int v97=fast422::mac18(v95,d.p[157],(128),v96);
    if((1))b[(n-d.p[161])&65535]=v97;
    const int v98=fast422::mac18(v93,d.p[155],(256),v91);
    const int v99=a[(n-d.p[156])&65535];
    const int v100=a[(n-d.p[160])&65535];
    if((1))a[(n-d.p[164])&65535]=v98;
    const int v101=fast422::mac18(v99,d.p[163],(128),v100);
    if((1))a[(n-d.p[168])&65535]=v101;
    const int v102=fast422::mac18(v97,d.p[166],(256),v95);
    const int v103=b[(n-d.p[167])&65535];
    const int v104=b[(n-d.p[170])&65535];
    if((1))b[(n-d.p[174])&65535]=v102;
    const int v105=fast422::mac18(v103,d.p[173],(128),v104);
    if((1))b[(n-d.p[177])&65535]=v105;
    const int v106=fast422::mac18(v101,d.p[171],(256),v99);
    const int v107=a[(n-d.p[172])&65535];
    const int v108=a[(n-d.p[176])&65535];
    if((1))a[(n-d.p[180])&65535]=v106;
    const int v109=fast422::mac18(v107,d.p[179],(128),v108);
    if((1))a[(n-(0))&65535]=v109;
    const int v110=fast422::mac18(v105,d.p[182],(256),v103);
    const int v111=b[(n-d.p[183])&65535];
    const int v112=b[(n-d.p[186])&65535];
    if((1))b[(n-d.p[190])&65535]=v110;
    const int v113=fast422::mac18(v111,d.p[189],(128),v112);
    if((1))b[(n-(0))&65535]=v113;
    const int v114=fast422::mac18(v109,d.p[187],(256),v107);
    const int v115=a[(n-d.p[188])&65535];
    const int v116=a[(n-d.p[192])&65535];
    if((1))a[(n-d.p[196])&65535]=v114;
    const int v117=fast422::mac18(v113,d.p[198],(256),v111);
    const int v118=b[(n-d.p[199])&65535];
    const int v119=b[(n-d.p[200])&65535];
    if((1))b[(n-d.p[203])&65535]=v117;
    const int v120=fast422::mac18(v115,(-128),(256),v116);
    const int v121=fast422::mac18(v115,(-64),(128),v120);
    const int v122=fast422::mac18(v121,d.p[205],(256),v115);
    const int v123=a[(n-d.p[206])&65535];
    const int v124=a[(n-d.p[208])&65535];
    if((1))a[(n-d.p[210])&65535]=v122;
    const int v125=fast422::mac18(v47,d.p[86],(256),(0));
    const int v126=fast422::mac18(v46,d.p[91],(256),v125);
    const int v127=fast422::mac18(v63,d.p[92],(256),(0));
    const int v128=fast422::mac18(v62,d.p[93],(256),v127);
    const int v129=fast422::mac18(v118,(-128),(256),v119);
    const int v130=fast422::mac18(v118,(-64),(128),v129);
    const int v131=fast422::mac18(v123,d.p[209],(128),v124);
    const int v132=fast422::mac18(v130,d.p[212],(256),v118);
    const int v133=b[(n-d.p[213])&65535];
    const Stereo out{d.s[3],d.s[4]};
    const int t0=v131;
    const int t1=v132;
    const int t2=v133;
    const int t3=v126;
    const int t4=v128;
    const int t5=v123;
    const int t6=v65;
    const int t7=v68;
    d.s[0]=t0;
    d.s[1]=t1;
    d.s[2]=t2;
    d.s[3]=t3;
    d.s[4]=t4;
    d.s[5]=t5;
    d.s[6]=t6;
    d.s[7]=t7;
    return out;
}
