Stereo kernel_480L_ambience(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_ambience(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        0,-1024,0,1,11,0,0,17,1,9,0,0,1,1,7,0,
        0,0,5,11,0,0,0,-9,0,4,0,7,3,0,0,0,
        3,0,5,0,4,0,192,0,3,0,9,0,3,0,7,0,
        6,0,192,0,5,0,9,4,0,15,0,3,7,0,15,0,
        6,0,3,0,0,0,361,1,5,0,4,0,0,3,0,-1024,
        20,3,9,0,7,0,-1024,361,1,1561,0,19,-1024,0,1,9,
        0,19,1,7,0,0,1,1561,-1024,0,-1024,0,1,0,18,1,
        -1024,0,1,0,1,-1024,0,-1024,0,0,-1024,1561,1,0,1,-1024,
        -1024,0,5,1561,1,-1024,0,-1024,4,1,5,128,-1024,0,4,1,
        0,0,16,1560,1,0,0,128,60535,1,16,1560,1,-1024,0,0,
        0,60535,1,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,
        0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,
        0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,
        0,-1024,0,-1024,-1024,0,15,0,3,15,-1024,0,-1024,3,0,-1024,
        361,4,-1024,0,1,15,17,0,14,1,-1024,1,1,-1024,361,0,
    };
    alignas(64) static constexpr int mask[]={
        0,-2048,0,-1,-1,0,-1,-1,-1,-1,0,-1,-1,-1,-1,0,
        -1,0,-1,-1,0,-1,0,-1,0,-1,0,-1,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,-1,0,-1,0,-1,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,-1,-1,0,-1,0,0,-1,0,-2048,
        -1,-1,-1,0,-1,0,-2048,-1,-1,-1,-1,-1,-2048,0,-1,-1,
        -1,-1,-1,-1,0,0,-1,-1,-2048,0,-2048,0,-1,-1,-1,-1,
        -2048,0,-1,0,-1,-2048,0,-2048,-1,0,-2048,-1,-1,0,-1,-2048,
        -2048,0,-1,-1,-1,-2048,0,-2048,-1,-1,-1,-1,-2048,-1,-1,-1,
        -1,0,-1,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-2048,0,-1,
        0,-1,-1,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,
        0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,
        0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,
        0,-2048,0,-2048,-2048,0,-1,0,-1,-1,-2048,0,-2048,-1,0,-2048,
        -1,-1,-2048,0,-1,-1,-1,-1,-1,-1,-2048,-1,-1,-2048,-1,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_ambience",d.p,origin,mask,239);
#endif
        return kernel_480L_ambience(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    if((1))b[(n-d.p[2])&65535]=d.s[1];
    if((1))b[(n-(17))&65535]=d.s[1];
    const int v0=fast422::mac18(d.s[2],d.p[1],(16),d.s[1]);
    const int v1=fast422::mac18(d.s[1],(0),(16),v0);
    if((1))b[(n-(1))&65535]=v1;
    const int v2=a[(n-d.p[63])&65535];
    const int v3=b[(n-d.p[41])&65535];
    const int v4=b[(n-d.p[37])&65535];
    const int v5=b[(n-d.p[35])&65535];
    const int v6=b[(n-d.p[31])&65535];
    const int v7=b[(n-d.p[24])&65535];
    const int v8=b[(n-d.p[20])&65535];
    const int v9=b[(n-d.p[17])&65535];
    const int v10=fast422::mac18(d.s[1],(0),(16),v1);
    const int v11=fast422::mac18(d.s[1],(0),(16),v10);
    const int v12=fast422::mac18(v9,(11),(16),v11);
    const int v13=fast422::mac18(v8,(-9),(16),v12);
    const int v14=fast422::mac18(v7,(7),(16),v13);
    const int v15=fast422::mac18(v7,(0),(16),v14);
    const int v16=fast422::mac18(v6,(5),(16),v15);
    const int v17=fast422::mac18(v5,(4),(16),v16);
    const int v18=fast422::mac18(v4,(3),(16),v17);
    const int v19=fast422::mac18(v3,(3),(16),v18);
    const int v20=a[(n-d.p[56])&65535];
    const int v21=a[(n-d.p[53])&65535];
    const int v22=a[(n-d.p[49])&65535];
    const int v23=a[(n-d.p[47])&65535];
    const int v24=a[(n-d.p[43])&65535];
    const int v25=a[(n-d.p[39])&65535];
    const int v26=a[(n-d.p[33])&65535];
    const int v27=fast422::mac18(v26,(192),(256),(0));
    const int v28=fast422::mac18(v25,(9),(16),v27);
    const int v29=fast422::mac18(v24,(7),(16),v28);
    const int v30=fast422::mac18(v23,(6),(16),v29);
    const int v31=fast422::mac18(v22,(5),(16),v30);
    const int v32=fast422::mac18(v21,(4),(16),v31);
    const int v33=fast422::mac18(v20,(3),(16),v32);
    const int v34=fast422::mac18(v19,(15),(16),v33);
    const int v35=fast422::mac18(v2,(3),(16),v34);
    const int v36=a[(n-d.p[0])&65535];
    const int v37=a[(n-d.p[5])&65535];
    const int v38=a[(n-d.p[10])&65535];
    const int v39=a[(n-d.p[15])&65535];
    const int v40=a[(n-d.p[22])&65535];
    const int v41=a[(n-d.p[26])&65535];
    const int v42=a[(n-d.p[29])&65535];
    const int v43=a[(n-d.p[67])&65535];
    if((1))a[(n-(361))&65535]=v35;
    const int v44=b[(n-d.p[78])&65535];
    const int v45=b[(n-d.p[75])&65535];
    const int v46=b[(n-d.p[73])&65535];
    const int v47=b[(n-d.p[69])&65535];
    const int v48=b[(n-d.p[65])&65535];
    const int v49=b[(n-d.p[61])&65535];
    const int v50=b[(n-d.p[58])&65535];
    const int v51=fast422::mac18(v36,(11),(16),(0));
    const int v52=fast422::mac18(v37,(9),(16),v51);
    const int v53=fast422::mac18(v38,(7),(16),v52);
    const int v54=fast422::mac18(v39,(5),(16),v53);
    const int v55=fast422::mac18(v39,(0),(16),v54);
    const int v56=fast422::mac18(v40,(4),(16),v55);
    const int v57=fast422::mac18(v41,(3),(16),v56);
    const int v58=fast422::mac18(v42,(3),(16),v57);
    const int v59=b[(n-d.p[51])&65535];
    const int v60=b[(n-d.p[45])&65535];
    const int v61=fast422::mac18(v60,(192),(256),(0));
    const int v62=fast422::mac18(v59,(9),(16),v61);
    const int v63=fast422::mac18(v58,(15),(16),v62);
    const int v64=fast422::mac18(v50,(7),(16),v63);
    const int v65=fast422::mac18(v49,(6),(16),v64);
    const int v66=fast422::mac18(v48,(0),(16),v65);
    const int v67=fast422::mac18(v47,(5),(16),v66);
    const int v68=fast422::mac18(v46,(4),(16),v67);
    const int v69=fast422::mac18(v45,(3),(16),v68);
    const int v70=fast422::mac18(v44,(3),(16),v69);
    const int v71=b[(n-d.p[83])&65535];
    if((1))b[(n-(361))&65535]=v70;
    const int v72=a[(n-d.p[76])&65535];
    const int v73=fast422::mac18(v48,d.p[79],(256),v72);
    const int v74=a[(n-(20))&65535];
    const int v75=fast422::mac18(v74,(9),(16),(0));
    const int v76=fast422::mac18(v73,(7),(16),v75);
    const int v77=a[(n-d.p[85])&65535];
    const int v78=a[(n-(1561))&65535];
    if((1))a[(n-d.p[93])&65535]=v76;
    if((1))a[(n-(19))&65535]=v76;
    const int v79=fast422::mac18(v77,d.p[92],(256),v78);
    const int v80=fast422::mac18(v76,(0),(16),v79);
    if((1))a[(n-d.p[101])&65535]=v80;
    const int v81=fast422::mac18(v43,d.p[86],(256),v71);
    const int v82=fast422::mac18(v70,(0),(16),v81);
    const int v83=b[(n-(19))&65535];
    const int v84=fast422::mac18(v83,(9),(16),(0));
    const int v85=fast422::mac18(v82,(7),(16),v84);
    const int v86=b[(n-d.p[100])&65535];
    const int v87=b[(n-(1561))&65535];
    if((1))b[(n-d.p[107])&65535]=v85;
    if((1))b[(n-(18))&65535]=v85;
    const int v88=fast422::mac18(v86,d.p[106],(256),v87);
    const int v89=fast422::mac18(v85,(0),(16),v88);
    if((1))b[(n-d.p[113])&65535]=v89;
    const int v90=a[(n-d.p[105])&65535];
    const int v91=fast422::mac18(v80,d.p[104],(256),v77);
    const int v92=fast422::mac18(v90,d.p[112],(128),v91);
    if((1))a[(n-d.p[115])&65535]=v92;
    const int v93=fast422::mac18(v92,d.p[119],(256),v90);
    const int v94=fast422::mac18(v92,(0),(16),v93);
    const int v95=a[(n-d.p[121])&65535];
    if((1))a[(n-(1561))&65535]=v94;
    const int v96=b[(n-d.p[118])&65535];
    const int v97=fast422::mac18(v89,d.p[117],(256),v86);
    const int v98=fast422::mac18(v96,d.p[122],(128),v97);
    if((1))b[(n-d.p[125])&65535]=v98;
    const int v99=fast422::mac18(v98,d.p[128],(256),v96);
    const int v100=b[(n-d.p[129])&65535];
    if((1))b[(n-(1561))&65535]=v99;
    const int v101=fast422::mac18(v95,d.p[127],(256),(0));
    const int v102=fast422::mac18(d.s[0],d.p[133],(256),v101);
    const int v103=a[(n-(5))&65535];
    const int v104=a[(n-d.p[134])&65535];
    if((1))a[(n-(4))&65535]=v102;
    const int v105=fast422::mac18(v100,d.p[135],(256),(0));
    const int v106=fast422::mac18(v1,d.p[140],(256),v105);
    const int v107=b[(n-(5))&65535];
    if((1))b[(n-(4))&65535]=v106;
    const int v108=fast422::mac18(v104,(128),(256),(0));
    const int v109=fast422::mac18(v102,(0),(16),v108);
    const int v110=fast422::mac18(v102,(0),(16),v109);
    if((1))a[(n-(1560))&65535]=v110;
    const int v111=fast422::mac18(L,(16),(16),(0));
    const int v112=fast422::mac18(v110,(0),(16),v111);
    const int v113=a[(n-d.p[150])&65535];
    if((1))a[(n-(60535))&65535]=v112;
    const int v114=b[(n-d.p[145])&65535];
    const int v115=fast422::mac18(v114,(128),(256),(0));
    if((1))b[(n-(1560))&65535]=v115;
    const int v116=fast422::mac18(R,(16),(16),(0));
    const int v117=fast422::mac18(v115,(0),(16),v116);
    const int v118=b[(n-d.p[160])&65535];
    if((1))b[(n-(60535))&65535]=v117;
    const int v119=a[(n-d.p[215])&65535];
    const int v120=b[(n-d.p[190])&65535];
    const int v121=b[(n-d.p[186])&65535];
    const int v122=b[(n-d.p[182])&65535];
    const int v123=b[(n-d.p[178])&65535];
    const int v124=b[(n-d.p[174])&65535];
    const int v125=b[(n-d.p[170])&65535];
    const int v126=b[(n-d.p[166])&65535];
    const int v127=fast422::mac18(v118,d.p[165],(256),(0));
    const int v128=fast422::mac18(v126,d.p[169],(256),v127);
    const int v129=fast422::mac18(v125,d.p[173],(256),v128);
    const int v130=fast422::mac18(v124,d.p[177],(256),v129);
    const int v131=fast422::mac18(v123,d.p[181],(256),v130);
    const int v132=fast422::mac18(v122,d.p[185],(256),v131);
    const int v133=fast422::mac18(v121,d.p[189],(256),v132);
    const int v134=fast422::mac18(v120,d.p[193],(256),v133);
    const int v135=a[(n-d.p[208])&65535];
    const int v136=a[(n-d.p[204])&65535];
    const int v137=a[(n-d.p[200])&65535];
    const int v138=a[(n-d.p[196])&65535];
    const int v139=a[(n-d.p[192])&65535];
    const int v140=a[(n-d.p[188])&65535];
    const int v141=fast422::mac18(v140,d.p[191],(256),(0));
    const int v142=fast422::mac18(v139,d.p[195],(256),v141);
    const int v143=fast422::mac18(v138,d.p[199],(256),v142);
    const int v144=fast422::mac18(v137,d.p[203],(256),v143);
    const int v145=fast422::mac18(v136,d.p[207],(256),v144);
    const int v146=fast422::mac18(v135,d.p[211],(256),v145);
    const int v147=fast422::mac18(v134,(15),(16),v146);
    const int v148=fast422::mac18(v119,(3),(16),v147);
    const int v149=a[(n-(15))&65535];
    const int v150=fast422::mac18(v149,d.p[220],(16),(0));
    const int v151=fast422::mac18(v148,d.p[223],(16),v150);
    const int v152=a[(n-d.p[158])&65535];
    const int v153=a[(n-d.p[164])&65535];
    const int v154=a[(n-d.p[168])&65535];
    const int v155=a[(n-d.p[172])&65535];
    const int v156=a[(n-d.p[176])&65535];
    const int v157=a[(n-d.p[180])&65535];
    const int v158=a[(n-d.p[184])&65535];
    const int v159=a[(n-(361))&65535];
    if((1))a[(n-d.p[227])&65535]=v151;
    if((1))a[(n-(14))&65535]=v151;
    const int v160=fast422::mac18(v159,d.p[226],(16),v151);
    const int v161=fast422::mac18(v151,(0),(16),v160);
    if((1))a[(n-(1))&65535]=v161;
    const int v162=fast422::mac18(v113,d.p[157],(256),(0));
    const int v163=fast422::mac18(v152,d.p[163],(256),v162);
    const int v164=fast422::mac18(v153,d.p[167],(256),v163);
    const int v165=fast422::mac18(v154,d.p[171],(256),v164);
    const int v166=fast422::mac18(v155,d.p[175],(256),v165);
    const int v167=fast422::mac18(v156,d.p[179],(256),v166);
    const int v168=fast422::mac18(v157,d.p[183],(256),v167);
    const int v169=fast422::mac18(v158,d.p[187],(256),v168);
    const int v170=b[(n-d.p[194])&65535];
    const int v171=fast422::mac18(v170,d.p[197],(256),(0));
    const int v172=b[(n-d.p[198])&65535];
    const int v173=fast422::mac18(v172,d.p[201],(256),v171);
    const int v174=b[(n-d.p[202])&65535];
    const int v175=fast422::mac18(v174,d.p[205],(256),v173);
    const int v176=b[(n-d.p[206])&65535];
    const int v177=fast422::mac18(v176,d.p[209],(256),v175);
    const int v178=b[(n-d.p[210])&65535];
    const int v179=fast422::mac18(v178,d.p[212],(256),v177);
    const int v180=b[(n-d.p[213])&65535];
    const int v181=fast422::mac18(v180,d.p[218],(256),v179);
    const int v182=b[(n-d.p[219])&65535];
    const int v183=fast422::mac18(v182,(3),(16),v181);
    const int v184=b[(n-d.p[222])&65535];
    const int v185=fast422::mac18(v184,(4),(16),v183);
    const int v186=fast422::mac18(v169,(15),(16),v185);
    const int v187=b[(n-(17))&65535];
    const int v188=fast422::mac18(v187,d.p[234],(16),(0));
    const int v189=fast422::mac18(v186,d.p[237],(16),v188);
    const int v190=b[(n-(361))&65535];
    const Stereo out{d.s[3],d.s[4]};
    const int t0=v161;
    const int t1=v189;
    const int t2=v190;
    const int t3=v103;
    const int t4=v107;
    d.s[0]=t0;
    d.s[1]=t1;
    d.s[2]=t2;
    d.s[3]=t3;
    d.s[4]=t4;
    return out;
}
