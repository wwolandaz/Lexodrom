Stereo kernel_480L_hall(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_hall(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        0,1,0,1,-1024,0,-1024,0,0,1,-1024,0,-1024,0,1,-1024,
        -1024,0,0,1,0,1,-1024,0,-128,0,0,1,6,0,-128,0,
        8,0,6,0,-8,0,8,0,6,0,-8,0,-8,0,6,0,
        6,0,-8,0,-1024,0,6,0,-1024,0,128,0,-8,0,128,0,
        6,0,8,0,-8,0,6,0,6,0,-8,0,8,0,6,0,
        -8,8,0,8,-8,8,0,8,6,0,8,0,-1024,0,6,0,
        -1024,0,-1024,0,-1024,262,-1024,0,-1024,262,-1024,-1024,-1024,265,264,261,
        1,-1024,265,-1024,261,1,264,-1024,-1024,263,1,-1024,0,263,1,0,
        -1024,0,0,264,1,16,0,1,10,0,-1024,16,40960,1,-1024,264,
        1,10,0,270,1,264,1,-1024,0,-1024,0,270,1,-1024,0,-1024,
        0,0,1,0,1,-1024,0,-1024,0,40960,1,-1024,0,-1024,0,-1024,
        0,-1024,0,-1024,-1024,0,0,-1024,0,-1024,-1024,112,112,-1024,257,-1024,
        0,-1024,257,256,1,-1024,0,-1024,256,1,0,1,-1024,-1024,0,0,
        1,0,1,-1024,0,-1024,259,0,1,-1024,259,-1024,-1024,-1024,258,1,
        -1024,258,1,-1024,0,-1024,0,-1024,0,1,-1024,-1024,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,-1,0,-1,-2048,0,-2048,0,0,-1,-2048,0,-2048,0,-1,-2048,
        -2048,0,0,-1,0,-1,-2048,0,-1,0,0,-1,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-2048,0,-1,0,-2048,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,-1,0,-1,-1,-1,0,-1,-1,0,-1,0,-2048,0,-1,0,
        -2048,0,-2048,0,-2048,-1,-2048,0,-2048,-1,-2048,-2048,-2048,-1,-1,-1,
        -1,-2048,-1,-2048,-1,-1,-1,-2048,-2048,-1,-1,-2048,0,-1,-1,0,
        -2048,-1,-1,-1,-1,-1,0,-1,-1,0,-2048,-1,-1,-1,-2048,-1,
        -1,-1,0,-1,-1,-1,-1,-2048,0,-2048,0,-1,-1,-2048,0,-2048,
        0,0,-1,0,-1,-2048,0,-2048,0,-1,-1,-2048,0,-2048,0,-2048,
        0,-2048,0,-2048,-2048,0,-1,-2048,-1,-2048,-2048,-1,-1,-2048,-1,-2048,
        0,-2048,-1,-1,-1,-2048,0,-2048,-1,-1,0,-1,-2048,-2048,0,0,
        -1,0,-1,-2048,0,-2048,-1,0,-1,-2048,-1,-2048,-2048,-2048,-1,-1,
        -2048,-1,-1,-2048,0,-2048,0,-2048,0,-1,-2048,-2048,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_hall",d.p,origin,mask,237);
#endif
        return kernel_480L_hall(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    if((1))a[(n-d.p[0])&65535]=d.s[0];
    if((1))b[(n-d.p[2])&65535]=d.s[1];
    const int v0=fast422::mac18(d.s[0],d.p[4],(256),d.s[5]);
    const int v1=a[(n-d.p[5])&65535];
    if((1))a[(n-d.p[8])&65535]=v0;
    const int v2=b[(n-d.p[7])&65535];
    const int v3=fast422::mac18(d.s[2],d.p[6],(256),(0));
    const int v4=fast422::mac18(v2,d.p[12],(128),v3);
    if((1))b[(n-d.p[13])&65535]=v4;
    const int v5=a[(n-d.p[11])&65535];
    const int v6=fast422::mac18(v1,d.p[10],(256),(0));
    const int v7=fast422::mac18(v5,d.p[15],(128),v6);
    if((1))a[(n-d.p[18])&65535]=v7;
    const int v8=fast422::mac18(v4,d.p[16],(256),v2);
    const int v9=b[(n-d.p[17])&65535];
    if((1))b[(n-d.p[20])&65535]=v8;
    const int v10=fast422::mac18(v7,d.p[22],(256),v5);
    const int v11=a[(n-d.p[23])&65535];
    if((1))a[(n-d.p[26])&65535]=v10;
    const int v12=b[(n-d.p[97])&65535];
    const int v13=b[(n-d.p[93])&65535];
    const int v14=b[(n-d.p[89])&65535];
    const int v15=b[(n-d.p[86])&65535];
    const int v16=a[(n-d.p[55])&65535];
    const int v17=a[(n-d.p[51])&65535];
    const int v18=a[(n-d.p[47])&65535];
    const int v19=a[(n-d.p[43])&65535];
    const int v20=a[(n-d.p[39])&65535];
    const int v21=a[(n-d.p[35])&65535];
    const int v22=a[(n-d.p[31])&65535];
    const int v23=fast422::mac18(v11,(-128),(256),(0));
    const int v24=fast422::mac18(v22,(6),(16),v23);
    const int v25=fast422::mac18(v21,(8),(16),v24);
    const int v26=fast422::mac18(v20,(-8),(16),v25);
    const int v27=fast422::mac18(v19,(6),(16),v26);
    const int v28=fast422::mac18(v18,(-8),(16),v27);
    const int v29=fast422::mac18(v17,(6),(16),v28);
    const int v30=fast422::mac18(v16,d.p[56],(16),v29);
    const int v31=b[(n-d.p[77])&65535];
    const int v32=b[(n-d.p[73])&65535];
    const int v33=b[(n-d.p[69])&65535];
    const int v34=b[(n-d.p[65])&65535];
    const int v35=b[(n-d.p[61])&65535];
    const int v36=b[(n-d.p[59])&65535];
    const int v37=b[(n-d.p[53])&65535];
    const int v38=fast422::mac18(v37,(128),(256),(0));
    const int v39=fast422::mac18(v36,(-8),(16),v38);
    const int v40=fast422::mac18(v35,(6),(16),v39);
    const int v41=fast422::mac18(v34,(-8),(16),v40);
    const int v42=fast422::mac18(v33,(6),(16),v41);
    const int v43=fast422::mac18(v32,(8),(16),v42);
    const int v44=fast422::mac18(v31,(-8),(16),v43);
    const int v45=fast422::mac18(v30,(8),(16),v44);
    const int v46=fast422::mac18(v30,(8),(16),v45);
    const int v47=fast422::mac18(v15,(6),(16),v46);
    const int v48=fast422::mac18(v14,d.p[92],(16),v47);
    const int v49=fast422::mac18(v13,d.p[96],(16),v48);
    const int v50=fast422::mac18(v12,d.p[100],(16),v49);
    const int v51=b[(n-(262))&65535];
    const int v52=fast422::mac18(v51,d.p[106],(256),(0));
    const int v53=fast422::mac18(v50,d.p[108],(256),v52);
    const int v54=b[(n-d.p[25])&65535];
    const int v55=b[(n-d.p[29])&65535];
    const int v56=b[(n-d.p[33])&65535];
    const int v57=b[(n-d.p[37])&65535];
    const int v58=b[(n-d.p[41])&65535];
    const int v59=b[(n-d.p[45])&65535];
    const int v60=b[(n-d.p[49])&65535];
    const int v61=b[(n-(265))&65535];
    if((1))b[(n-(261))&65535]=v53;
    const int v62=a[(n-d.p[103])&65535];
    const int v63=a[(n-d.p[99])&65535];
    const int v64=a[(n-d.p[95])&65535];
    const int v65=a[(n-d.p[91])&65535];
    const int v66=fast422::mac18(v9,(-128),(256),(0));
    const int v67=fast422::mac18(v54,(6),(16),v66);
    const int v68=fast422::mac18(v55,(8),(16),v67);
    const int v69=fast422::mac18(v56,(-8),(16),v68);
    const int v70=fast422::mac18(v57,(6),(16),v69);
    const int v71=fast422::mac18(v58,(-8),(16),v70);
    const int v72=fast422::mac18(v59,(6),(16),v71);
    const int v73=fast422::mac18(v60,d.p[52],(16),v72);
    const int v74=a[(n-d.p[82])&65535];
    const int v75=a[(n-d.p[79])&65535];
    const int v76=a[(n-d.p[75])&65535];
    const int v77=a[(n-d.p[71])&65535];
    const int v78=a[(n-d.p[67])&65535];
    const int v79=a[(n-d.p[63])&65535];
    const int v80=a[(n-d.p[57])&65535];
    const int v81=fast422::mac18(v80,(128),(256),(0));
    const int v82=fast422::mac18(v79,(8),(16),v81);
    const int v83=fast422::mac18(v78,(6),(16),v82);
    const int v84=fast422::mac18(v77,(-8),(16),v83);
    const int v85=fast422::mac18(v76,(6),(16),v84);
    const int v86=fast422::mac18(v75,(8),(16),v85);
    const int v87=fast422::mac18(v74,(-8),(16),v86);
    const int v88=fast422::mac18(v73,(8),(16),v87);
    const int v89=fast422::mac18(v73,(8),(16),v88);
    const int v90=fast422::mac18(v65,(6),(16),v89);
    const int v91=fast422::mac18(v64,d.p[98],(16),v90);
    const int v92=fast422::mac18(v63,d.p[102],(16),v91);
    const int v93=fast422::mac18(v62,d.p[104],(16),v92);
    const int v94=a[(n-(262))&65535];
    const int v95=fast422::mac18(v94,d.p[107],(256),(0));
    const int v96=fast422::mac18(v93,d.p[113],(256),v95);
    const int v97=a[(n-(264))&65535];
    const int v98=a[(n-(265))&65535];
    if((1))a[(n-(261))&65535]=v96;
    const int v99=fast422::mac18(v61,d.p[115],(256),(0));
    const int v100=fast422::mac18(v53,d.p[120],(256),v99);
    const int v101=b[(n-(264))&65535];
    if((1))b[(n-(263))&65535]=v100;
    const int v102=fast422::mac18(v98,d.p[119],(256),(0));
    const int v103=fast422::mac18(v96,d.p[123],(256),v102);
    if((1))a[(n-(263))&65535]=v103;
    const int v104=b[(n-d.p[124])&65535];
    const int v105=b[(n-d.p[127])&65535];
    if((1))b[(n-(264))&65535]=v100;
    const int v106=fast422::mac18(v104,d.p[128],(256),v105);
    const int v107=fast422::mac18(v100,(0),(16),v106);
    const int v108=fast422::mac18(v100,(0),(16),v107);
    if((1))b[(n-d.p[134])&65535]=v108;
    const int v109=fast422::mac18(v108,d.p[138],(256),v104);
    if((1))b[(n-(40960))&65535]=v109;
    const int v110=fast422::mac18(L,(16),(16),(0));
    const int v111=a[(n-d.p[137])&65535];
    if((1))a[(n-(264))&65535]=v110;
    const int v112=fast422::mac18(L,(10),(16),(0));
    const int v113=fast422::mac18(v111,d.p[142],(128),v112);
    if((1))a[(n-(270))&65535]=v113;
    const int v114=fast422::mac18(R,(16),(16),(0));
    const int v115=b[(n-d.p[146])&65535];
    if((1))b[(n-(264))&65535]=v114;
    const int v116=fast422::mac18(R,(10),(16),(0));
    const int v117=fast422::mac18(v115,d.p[153],(128),v116);
    const int v118=b[(n-d.p[154])&65535];
    if((1))b[(n-(270))&65535]=v117;
    const int v119=a[(n-d.p[152])&65535];
    const int v120=fast422::mac18(v113,d.p[151],(256),v111);
    const int v121=fast422::mac18(v119,d.p[157],(128),v120);
    const int v122=a[(n-d.p[158])&65535];
    if((1))a[(n-d.p[161])&65535]=v121;
    const int v123=fast422::mac18(v117,d.p[159],(256),v115);
    const int v124=b[(n-d.p[160])&65535];
    if((1))b[(n-d.p[163])&65535]=v123;
    const int v125=fast422::mac18(v121,d.p[165],(256),v119);
    const int v126=a[(n-d.p[166])&65535];
    if((1))a[(n-(40960))&65535]=v125;
    const int v127=b[(n-(257))&65535];
    const int v128=b[(n-d.p[176])&65535];
    const int v129=b[(n-d.p[172])&65535];
    const int v130=b[(n-d.p[168])&65535];
    const int v131=fast422::mac18(v124,d.p[167],(256),(0));
    const int v132=fast422::mac18(v130,d.p[171],(16),v131);
    const int v133=fast422::mac18(v129,d.p[175],(16),v132);
    const int v134=fast422::mac18(v128,d.p[179],(16),v133);
    const int v135=fast422::mac18(v123,(0),(16),v134);
    const int v136=fast422::mac18(v122,d.p[185],(256),(0));
    const int v137=fast422::mac18(v135,(112),(128),v136);
    const int v138=fast422::mac18(v137,d.p[189],(256),(0));
    const int v139=fast422::mac18(v127,d.p[191],(16),v138);
    const int v140=b[(n-d.p[192])&65535];
    if((1))b[(n-(256))&65535]=v139;
    const int v141=a[(n-(257))&65535];
    const int v142=a[(n-d.p[181])&65535];
    const int v143=a[(n-d.p[178])&65535];
    const int v144=a[(n-d.p[174])&65535];
    const int v145=fast422::mac18(v126,d.p[173],(256),(0));
    const int v146=fast422::mac18(v144,d.p[177],(16),v145);
    const int v147=fast422::mac18(v143,d.p[180],(16),v146);
    const int v148=fast422::mac18(v142,d.p[183],(16),v147);
    const int v149=fast422::mac18(v125,(0),(16),v148);
    const int v150=fast422::mac18(v118,d.p[186],(256),(0));
    const int v151=fast422::mac18(v149,(112),(128),v150);
    const int v152=fast422::mac18(v151,d.p[193],(256),(0));
    const int v153=fast422::mac18(v141,d.p[197],(16),v152);
    const int v154=a[(n-d.p[198])&65535];
    if((1))a[(n-(256))&65535]=v153;
    const int v155=fast422::mac18(v140,d.p[199],(128),v139);
    if((1))b[(n-d.p[202])&65535]=v155;
    const int v156=fast422::mac18(v154,d.p[204],(128),v153);
    if((1))a[(n-d.p[207])&65535]=v156;
    const int v157=fast422::mac18(v155,d.p[205],(256),v140);
    const int v158=b[(n-d.p[206])&65535];
    if((1))b[(n-d.p[209])&65535]=v157;
    const int v159=fast422::mac18(v156,d.p[211],(256),v154);
    const int v160=a[(n-d.p[212])&65535];
    if((1))a[(n-d.p[215])&65535]=v159;
    const int v161=b[(n-(259))&65535];
    const int v162=fast422::mac18(v158,d.p[213],(256),(0));
    const int v163=fast422::mac18(v161,d.p[219],(256),v162);
    if((1))b[(n-(258))&65535]=v163;
    const int v164=a[(n-(259))&65535];
    const int v165=fast422::mac18(v160,d.p[217],(256),(0));
    const int v166=fast422::mac18(v164,d.p[220],(256),v165);
    if((1))a[(n-(258))&65535]=v166;
    const int v167=b[(n-d.p[228])&65535];
    const int v168=fast422::mac18(v158,d.p[221],(256),(0));
    const int v169=fast422::mac18(v163,d.p[227],(256),v168);
    const int v170=fast422::mac18(v167,d.p[231],(128),v169);
    if((1))b[(n-d.p[232])&65535]=v170;
    const int v171=fast422::mac18(v160,d.p[224],(256),(0));
    const int v172=fast422::mac18(v166,d.p[229],(256),v171);
    const int v173=a[(n-d.p[230])&65535];
    const int v174=fast422::mac18(v173,d.p[234],(128),v172);
    const int v175=fast422::mac18(v170,d.p[235],(256),v167);
    const int v176=b[(n-d.p[236])&65535];
    const Stereo out{d.s[3],d.s[4]};
    const int t0=v174;
    const int t1=v175;
    const int t2=v176;
    const int t3=v97;
    const int t4=v101;
    const int t5=v173;
    d.s[0]=t0;
    d.s[1]=t1;
    d.s[2]=t2;
    d.s[3]=t3;
    d.s[4]=t4;
    d.s[5]=t5;
    return out;
}
