Stereo kernel_480L_plate(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_plate(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        64,-1024,0,0,1,-1024,0,-128,0,0,1,64,-1024,0,0,1,
        -1024,0,-128,0,0,1,64,128,0,0,1,8,0,-128,0,-6,
        0,0,1,6,0,-128,0,-8,0,8,0,6,0,6,0,6,
        0,-8,0,-1024,0,6,0,-8,-6,0,0,0,8,0,8,0,
        6,0,6,0,-1024,0,8,0,8,-6,0,8,6,2975,8,0,
        6,0,-8,0,-1024,6,0,0,-8,0,8,6,0,8,0,6,
        0,-1024,0,8,0,-1024,262,-6,0,6,0,-1024,-1024,0,-1024,0,
        -1024,266,-1024,262,261,1,-1024,-1024,-1024,266,265,-1024,-1024,264,1,265,
        -1024,264,1,16,10,0,265,1,16,-1024,10,0,270,1,265,1,
        -1024,0,-1024,0,270,1,-1024,-1024,0,0,1,-1024,0,-1024,0,0,
        1,-1024,-1024,0,0,1,-1024,-1024,40960,1,0,1,-1024,-1024,40960,1,
        -1024,-1024,257,-1024,0,256,1,-1024,257,-1024,0,-1024,0,-1024,0,256,
        1,-1024,0,64,0,1,-1024,0,-128,0,0,1,64,-1024,259,0,
        1,-128,0,-1024,0,1,-1024,259,-1024,258,1,-1024,-1024,0,-1024,0,
        -1024,258,1,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-2048,0,0,-1,-2048,0,-1,0,0,-1,-1,-2048,0,0,-1,
        -2048,0,-1,0,0,-1,-1,-1,0,0,-1,-1,0,-1,0,-1,
        0,0,-1,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-2048,0,-1,0,-1,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-2048,0,-1,0,-1,-1,0,-1,-1,-1,-1,0,
        -1,0,-1,0,-2048,-1,0,-1,-1,0,-1,-1,0,-1,0,-1,
        0,-2048,0,-1,0,-2048,-1,-1,0,-1,0,-2048,-2048,0,-2048,0,
        -2048,-1,-2048,-1,-1,-1,-2048,-2048,-2048,-1,-1,-2048,-2048,-1,-1,-1,
        -2048,-1,-1,-1,-1,0,-1,-1,-1,-2048,-1,0,-1,-1,-1,-1,
        -2048,0,-2048,0,-1,-1,-2048,-2048,0,0,-1,-2048,0,-2048,0,0,
        -1,-2048,-2048,0,0,-1,-2048,-2048,-1,-1,0,-1,-2048,-2048,-1,-1,
        -2048,-2048,-1,-2048,0,-1,-1,-2048,-1,-2048,0,-2048,0,-2048,0,-1,
        -1,-2048,0,-1,0,-1,-2048,0,-1,0,0,-1,-1,-2048,-1,0,
        -1,-1,0,-2048,0,-1,-2048,-1,-2048,-1,-1,-2048,-2048,0,-2048,0,
        -2048,-1,-1,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_plate",d.p,origin,mask,227);
#endif
        return kernel_480L_plate(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    
    const int v0=fast422::mac18(d.s[1],(64),(128),d.s[0]);
    if((1))a[(n-d.p[3])&65535]=v0;
    const int v1=fast422::mac18(v0,(-128),(256),d.s[6]);
    const int v2=a[(n-d.p[8])&65535];
    if((1))a[(n-d.p[9])&65535]=v1;
    const int v3=b[(n-d.p[6])&65535];
    const int v4=b[(n-d.p[2])&65535];
    const int v5=fast422::mac18(d.s[3],d.p[1],(256),d.s[2]);
    const int v6=fast422::mac18(v4,d.p[5],(16),v5);
    const int v7=fast422::mac18(v3,(64),(128),v6);
    if((1))b[(n-d.p[14])&65535]=v7;
    const int v8=fast422::mac18(v7,(-128),(256),v3);
    const int v9=b[(n-d.p[19])&65535];
    if((1))b[(n-d.p[20])&65535]=v8;
    const int v10=a[(n-d.p[17])&65535];
    const int v11=a[(n-d.p[13])&65535];
    const int v12=fast422::mac18(v2,d.p[12],(256),(0));
    const int v13=fast422::mac18(v11,d.p[16],(16),v12);
    const int v14=fast422::mac18(v10,(64),(128),v13);
    if((1))a[(n-d.p[25])&65535]=v14;
    const int v15=fast422::mac18(v14,(-128),(256),v10);
    const int v16=a[(n-d.p[30])&65535];
    if((1))a[(n-d.p[33])&65535]=v15;
    const int v17=b[(n-d.p[98])&65535];
    const int v18=b[(n-d.p[94])&65535];
    const int v19=a[(n-d.p[65])&65535];
    const int v20=a[(n-d.p[61])&65535];
    const int v21=a[(n-d.p[57])&65535];
    const int v22=a[(n-d.p[54])&65535];
    const int v23=a[(n-d.p[50])&65535];
    const int v24=a[(n-d.p[46])&65535];
    const int v25=a[(n-d.p[42])&65535];
    const int v26=a[(n-d.p[38])&65535];
    const int v27=fast422::mac18(v16,(-128),(256),(0));
    const int v28=fast422::mac18(v26,(8),(16),v27);
    const int v29=fast422::mac18(v25,(6),(16),v28);
    const int v30=fast422::mac18(v24,(-8),(16),v29);
    const int v31=fast422::mac18(v23,(6),(16),v30);
    const int v32=fast422::mac18(v22,(-6),(16),v31);
    const int v33=fast422::mac18(v21,(8),(16),v32);
    const int v34=fast422::mac18(v20,(6),(16),v33);
    const int v35=fast422::mac18(v19,d.p[68],(16),v34);
    const int v36=b[(n-d.p[48])&65535];
    const int v37=b[(n-d.p[44])&65535];
    const int v38=b[(n-d.p[40])&65535];
    const int v39=b[(n-d.p[36])&65535];
    const int v40=b[(n-d.p[32])&65535];
    const int v41=b[(n-d.p[28])&65535];
    const int v42=b[(n-d.p[24])&65535];
    const int v43=fast422::mac18(v9,(128),(256),(0));
    const int v44=fast422::mac18(v42,(8),(16),v43);
    const int v45=fast422::mac18(v41,(-6),(16),v44);
    const int v46=fast422::mac18(v40,(6),(16),v45);
    const int v47=fast422::mac18(v39,(-8),(16),v46);
    const int v48=fast422::mac18(v38,(6),(16),v47);
    const int v49=fast422::mac18(v37,(6),(16),v48);
    const int v50=fast422::mac18(v36,d.p[51],(16),v49);
    const int v51=b[(n-d.p[81])&65535];
    const int v52=b[(n-(2975))&65535];
    const int v53=b[(n-d.p[74])&65535];
    const int v54=b[(n-d.p[71])&65535];
    const int v55=b[(n-d.p[67])&65535];
    const int v56=b[(n-d.p[63])&65535];
    const int v57=b[(n-d.p[59])&65535];
    const int v58=b[(n-d.p[52])&65535];
    const int v59=fast422::mac18(v58,(-8),(16),(0));
    const int v60=fast422::mac18(v50,(0),(16),v59);
    const int v61=fast422::mac18(v57,(8),(16),v60);
    const int v62=fast422::mac18(v56,(6),(16),v61);
    const int v63=fast422::mac18(v55,(8),(16),v62);
    const int v64=fast422::mac18(v54,(-6),(16),v63);
    const int v65=fast422::mac18(v53,(6),(16),v64);
    const int v66=fast422::mac18(v52,(6),(16),v65);
    const int v67=fast422::mac18(v51,d.p[84],(16),v66);
    const int v68=fast422::mac18(v50,(0),(16),v67);
    const int v69=fast422::mac18(v35,(8),(16),v68);
    const int v70=fast422::mac18(v35,(8),(16),v69);
    const int v71=fast422::mac18(v18,d.p[97],(16),v70);
    const int v72=fast422::mac18(v17,d.p[101],(16),v71);
    const int v73=b[(n-(262))&65535];
    const int v74=fast422::mac18(v73,d.p[107],(256),(0));
    const int v75=fast422::mac18(v72,d.p[112],(256),v74);
    const int v76=b[(n-(266))&65535];
    if((1))b[(n-(261))&65535]=v75;
    const int v77=fast422::mac18(v76,d.p[119],(256),(0));
    const int v78=fast422::mac18(v75,d.p[123],(256),v77);
    if((1))b[(n-(264))&65535]=v78;
    const int v79=a[(n-d.p[111])&65535];
    const int v80=a[(n-d.p[109])&65535];
    const int v81=a[(n-d.p[106])&65535];
    const int v82=a[(n-d.p[104])&65535];
    const int v83=a[(n-d.p[100])&65535];
    const int v84=a[(n-d.p[96])&65535];
    const int v85=a[(n-d.p[92])&65535];
    const int v86=a[(n-d.p[89])&65535];
    const int v87=a[(n-d.p[86])&65535];
    const int v88=a[(n-d.p[83])&65535];
    const int v89=a[(n-d.p[79])&65535];
    const int v90=a[(n-d.p[69])&65535];
    const int v91=fast422::mac18(v90,(8),(16),(0));
    const int v92=fast422::mac18(v50,(8),(16),v91);
    const int v93=fast422::mac18(v50,(8),(16),v92);
    const int v94=fast422::mac18(v89,(-8),(16),v93);
    const int v95=fast422::mac18(v88,(6),(16),v94);
    const int v96=fast422::mac18(v87,(-8),(16),v95);
    const int v97=fast422::mac18(v86,(6),(16),v96);
    const int v98=fast422::mac18(v85,(6),(16),v97);
    const int v99=fast422::mac18(v84,(8),(16),v98);
    const int v100=fast422::mac18(v83,(-6),(16),v99);
    const int v101=fast422::mac18(v82,(6),(16),v100);
    const int v102=fast422::mac18(v81,d.p[108],(16),v101);
    const int v103=fast422::mac18(v80,d.p[110],(16),v102);
    const int v104=fast422::mac18(v79,d.p[114],(16),v103);
    const int v105=a[(n-(262))&65535];
    const int v106=fast422::mac18(v105,d.p[118],(16),(0));
    const int v107=fast422::mac18(v104,d.p[120],(16),v106);
    const int v108=a[(n-(266))&65535];
    const int v109=fast422::mac18(v108,d.p[124],(256),(0));
    const int v110=fast422::mac18(v107,d.p[128],(256),v109);
    const int v111=a[(n-(265))&65535];
    if((1))a[(n-(264))&65535]=v110;
    const int v112=fast422::mac18(L,(16),(16),(0));
    const int v113=a[(n-d.p[133])&65535];
    if((1))a[(n-(265))&65535]=v112;
    const int v114=fast422::mac18(L,(10),(16),(0));
    const int v115=fast422::mac18(v113,d.p[137],(128),v114);
    if((1))a[(n-(270))&65535]=v115;
    const int v116=fast422::mac18(R,(16),(16),(0));
    const int v117=b[(n-(265))&65535];
    const int v118=b[(n-d.p[139])&65535];
    if((1))b[(n-(265))&65535]=v116;
    const int v119=fast422::mac18(R,(10),(16),(0));
    const int v120=fast422::mac18(v118,d.p[146],(128),v119);
    const int v121=b[(n-d.p[147])&65535];
    if((1))b[(n-(270))&65535]=v120;
    const int v122=a[(n-d.p[145])&65535];
    const int v123=fast422::mac18(v115,d.p[144],(256),v113);
    const int v124=fast422::mac18(v122,d.p[150],(128),v123);
    if((1))a[(n-d.p[153])&65535]=v124;
    const int v125=b[(n-d.p[152])&65535];
    const int v126=fast422::mac18(v120,d.p[151],(256),v118);
    const int v127=fast422::mac18(v125,d.p[157],(128),v126);
    if((1))b[(n-d.p[159])&65535]=v127;
    const int v128=a[(n-d.p[156])&65535];
    const int v129=fast422::mac18(v124,d.p[155],(256),v122);
    const int v130=fast422::mac18(v128,d.p[161],(128),v129);
    const int v131=a[(n-d.p[158])&65535];
    if((1))a[(n-d.p[164])&65535]=v130;
    const int v132=fast422::mac18(v130,d.p[166],(256),v128);
    if((1))a[(n-(40960))&65535]=v132;
    const int v133=b[(n-d.p[163])&65535];
    const int v134=fast422::mac18(v127,d.p[162],(256),v125);
    const int v135=fast422::mac18(v133,d.p[167],(128),v134);
    if((1))b[(n-d.p[170])&65535]=v135;
    const int v136=fast422::mac18(v135,d.p[173],(256),v133);
    if((1))b[(n-(40960))&65535]=v136;
    const int v137=a[(n-(257))&65535];
    const int v138=fast422::mac18(v121,d.p[172],(256),(0));
    const int v139=fast422::mac18(v138,d.p[177],(256),(0));
    const int v140=fast422::mac18(v137,d.p[179],(16),v139);
    const int v141=a[(n-d.p[180])&65535];
    if((1))a[(n-(256))&65535]=v140;
    const int v142=b[(n-(257))&65535];
    const int v143=fast422::mac18(v131,d.p[176],(256),(0));
    const int v144=fast422::mac18(v143,d.p[183],(256),(0));
    const int v145=fast422::mac18(v142,d.p[187],(16),v144);
    const int v146=b[(n-d.p[188])&65535];
    if((1))b[(n-(256))&65535]=v145;
    const int v147=a[(n-d.p[190])&65535];
    const int v148=a[(n-d.p[186])&65535];
    const int v149=fast422::mac18(v141,d.p[185],(256),v140);
    const int v150=fast422::mac18(v148,d.p[189],(16),v149);
    const int v151=fast422::mac18(v147,(64),(128),v150);
    if((1))a[(n-d.p[196])&65535]=v151;
    const int v152=fast422::mac18(v151,(-128),(256),v147);
    const int v153=a[(n-d.p[201])&65535];
    if((1))a[(n-d.p[202])&65535]=v152;
    const int v154=b[(n-d.p[199])&65535];
    const int v155=b[(n-d.p[194])&65535];
    const int v156=fast422::mac18(v146,d.p[193],(256),v145);
    const int v157=fast422::mac18(v155,d.p[198],(256),v156);
    const int v158=fast422::mac18(v154,(64),(128),v157);
    if((1))b[(n-d.p[207])&65535]=v158;
    const int v159=fast422::mac18(v158,(-128),(256),v154);
    const int v160=b[(n-d.p[210])&65535];
    if((1))b[(n-d.p[212])&65535]=v159;
    const int v161=a[(n-(259))&65535];
    const int v162=fast422::mac18(v153,d.p[205],(256),(0));
    const int v163=fast422::mac18(v161,d.p[211],(256),v162);
    if((1))a[(n-(258))&65535]=v163;
    const int v164=b[(n-(259))&65535];
    const int v165=fast422::mac18(v160,d.p[214],(256),(0));
    const int v166=fast422::mac18(v164,d.p[219],(256),v165);
    if((1))b[(n-(258))&65535]=v166;
    const int v167=fast422::mac18(v153,d.p[216],(256),(0));
    const int v168=fast422::mac18(v163,d.p[220],(256),v167);
    const int v169=a[(n-d.p[221])&65535];
    const int v170=fast422::mac18(v169,d.p[222],(16),v168);
    const int v171=a[(n-d.p[223])&65535];
    const int v172=fast422::mac18(v160,d.p[224],(256),(0));
    const Stereo out{d.s[4],d.s[5]};
    const int t0=v170;
    const int t1=v171;
    const int t2=v172;
    const int t3=v166;
    const int t4=v111;
    const int t5=v117;
    const int t6=v171;
    d.s[0]=t0;
    d.s[1]=t1;
    d.s[2]=t2;
    d.s[3]=t3;
    d.s[4]=t4;
    d.s[5]=t5;
    d.s[6]=t6;
    return out;
}
