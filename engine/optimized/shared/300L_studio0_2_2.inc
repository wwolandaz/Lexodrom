bool check_300L_studio0_2_2(const int* p){
    alignas(64) static constexpr int origin[]={
        0,0,0,1,0,1,0,0,0,0,1,0,0,1,0,0,
        58000,1,0,1,58000,1,0,1,0,0,0,1,0,1,125000,1,
        176,0,125000,1,176,0,0,0,0,1,0,1,100,1,0,1,
        100,1,0,1,0,0,0,1,0,1,700,1,0,1,700,1,
        0,1,0,0,0,1,0,1,1500,1,0,1,1500,1,0,1,
        0,0,0,0,15,15,7,0,7,0,60000,1,0,60000,1,0,
        0,0,6,1,0,1,6,1,0,1,0,0,0,0,0,0,
        0,1,6,1,0,1,2000,1,0,1,2000,1,0,1,0,0,
        0,0,0,0,0,0,0,1,0,1,0,1,0,1,0,0,
        0,0,0,0,0,1,0,1,22000,1,0,1,12000,1,0,1,
        0,0,0,0,0,0,0,1,0,1,0,0,1,0,8,0,
        0,0,8,0,0,-6,0,1,0,6,0,-8,12000,1,0,1,
        0,6,0,0,6,0,0,0,0,0,1,0,0,1,0,-8,
        0,8,0,0,0,6,9,0,8,0,1,0,-6,0,0,6,
        8,1,0,0,0,-8,64,1,0,8,0,6,22000,1,-128,1,
        0,-8,0,0,6,0,0,0,0,-6,0,1,0,0,8,0,
        0,6,0,0,0,0,0,0,8,8,0,-8,8,0,6,0,
        0,0,-8,0,0,6,0,0,0,0,6,0,8,0,1,0,
        -6,0,6,0,0,8,9,8,0,1,0,0,0,0,0,8,
        1,0,0,0,0,0,0,0,0,1,0,1,0,0,11,0,
        0,0,1,11,58000,0,0,1,10,1,58000,0,0,10,1,0,
        0,0,255,1,0,255,1,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,0,-1,-1,-1,-1,0,0,0,-1,-1,0,-1,-1,0,0,
        -1,-1,0,-1,-1,-1,0,-1,0,0,0,-1,0,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,0,0,0,-1,0,-1,-1,-1,0,-1,
        -1,-1,0,-1,0,0,0,-1,0,-1,-1,-1,0,-1,-1,-1,
        0,-1,0,0,0,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,
        0,-1,0,-1,-1,-1,-1,0,-1,0,-1,-1,0,-1,-1,0,
        0,0,-1,-1,0,-1,-1,-1,0,-1,0,0,0,0,0,0,
        0,-1,-1,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,0,0,
        0,0,-1,0,0,-1,0,-1,0,-1,-1,-1,-1,-1,0,0,
        0,0,0,0,0,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,
        0,0,0,0,-1,0,0,-1,0,-1,0,-1,-1,0,-1,0,
        0,0,-1,0,0,-1,0,-1,0,-1,0,-1,-1,-1,0,-1,
        0,-1,0,0,-1,0,0,-1,0,0,-1,0,-1,-1,0,-1,
        0,-1,0,-1,0,-1,-1,0,-1,0,-1,0,-1,-1,0,-1,
        -1,-1,0,0,0,-1,-1,-1,0,-1,0,-1,-1,-1,-1,-1,
        0,-1,0,0,-1,0,0,0,0,-1,0,-1,0,0,-1,0,
        0,-1,0,0,0,0,-1,0,-1,-1,0,-1,-1,0,-1,0,
        0,0,-1,0,0,-1,0,0,-1,0,-1,0,-1,-1,-1,0,
        -1,0,-1,0,-1,-1,-1,-1,0,-1,0,0,-1,0,0,-1,
        -1,0,0,0,0,0,0,0,0,-1,0,-1,0,0,-1,0,
        0,0,-1,-1,-1,-1,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,0,-1,-1,0,-1,-1,0,0,0,0,0,0,0,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio0_2_2(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio0_2_2(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    int out[4]{};
    const int v0=Dsp::mac20(R,(0),256,(1)?R:0);
    const int v1=Dsp::mac20(L,(0),256,(1)?v0:0);
    const int v2=a[(n-p[14])&262143];
    if((1))a[(n-(58000))&262143]=v1;
    const int v3=Dsp::mac20(L,(0),256,(1)?L:0);
    const int v4=Dsp::mac20(R,(0),256,(1)?v3:0);
    const int v5=b[(n-p[15])&262143];
    if((1))b[(n-(58000))&262143]=v4;
    const int v6=a[(n-p[24])&262143];
    const int v7=(1)?v1:a[(n-(58000))&262143];
    const int v8=Dsp::mac20(v6,p[26],256,(1)?v7:0);
    if((1))a[(n-(125000))&262143]=v8;
    const int v9=b[(n-p[25])&262143];
    const int v10=(1)?v4:b[(n-(58000))&262143];
    const int v11=Dsp::mac20(v9,p[28],256,(1)?v10:0);
    if((1))b[(n-(125000))&262143]=v11;
    const int v12=a[(n-p[38])&262143];
    const int v13=Dsp::mac20(v2,p[18],256,(1)?v1:0);
    const int v14=(1)?v8:a[(n-(125000))&262143];
    const int v15=Dsp::mac20(v13,(176),256,(0)?v14:0);
    const int v16=Dsp::mac20(v12,p[40],128,(1)?v15:0);
    if((1))a[(n-(100))&262143]=v16;
    const int v17=b[(n-p[39])&262143];
    const int v18=Dsp::mac20(v5,p[22],256,(1)?v4:0);
    const int v19=Dsp::mac20(v18,(176),256,(0)?v18:0);
    const int v20=Dsp::mac20(v17,p[42],128,(1)?v19:0);
    if((1))b[(n-(100))&262143]=v20;
    const int v21=a[(n-p[52])&262143];
    const int v22=Dsp::mac20(v16,p[46],256,(1)?v12:0);
    const int v23=Dsp::mac20(v21,p[54],128,(1)?v22:0);
    if((1))a[(n-(700))&262143]=v23;
    const int v24=b[(n-p[53])&262143];
    const int v25=Dsp::mac20(v20,p[50],256,(1)?v17:0);
    const int v26=Dsp::mac20(v24,p[56],128,(1)?v25:0);
    if((1))b[(n-(700))&262143]=v26;
    const int v27=a[(n-p[66])&262143];
    const int v28=Dsp::mac20(v23,p[60],256,(1)?v21:0);
    const int v29=Dsp::mac20(v27,p[68],128,(1)?v28:0);
    if((1))a[(n-(1500))&262143]=v29;
    const int v30=b[(n-p[67])&262143];
    const int v31=Dsp::mac20(v26,p[64],256,(1)?v24:0);
    const int v32=Dsp::mac20(v30,p[70],128,(1)?v31:0);
    if((1))b[(n-(1500))&262143]=v32;
    const int v33=Dsp::mac20(v29,p[74],256,(1)?v27:0);
    const int v34=a[(n-p[80])&262143];
    const int v35=Dsp::mac20(v34,(0),16,0);
    const int v36=(15)?Dsp::mac20(v33,(15),16,v35):v35;
    const int v37=a[(n-(7))&262143];
    if((1))a[(n-(60000))&262143]=v36;
    const int v38=Dsp::mac20(v32,p[78],256,(1)?v30:0);
    const int v39=b[(n-p[82])&262143];
    const int v40=Dsp::mac20(v39,(0),16,0);
    const int v41=(15)?Dsp::mac20(v38,(15),16,v40):v40;
    const int v42=b[(n-(7))&262143];
    if((1))b[(n-(60000))&262143]=v41;
    const int v43=Dsp::mac20(v37,p[87],16,0);
    const int v44=p[92]?Dsp::mac20(s[7],p[92],16,v43):v43;
    const int v45=a[(n-p[96])&262143];
    if((1))a[(n-(6))&262143]=v44;
    const int v46=Dsp::mac20(v42,p[89],16,0);
    const int v47=p[95]?Dsp::mac20(s[0],p[95],16,v46):v46;
    const int v48=b[(n-p[97])&262143];
    if((1))b[(n-(6))&262143]=v47;
    const int v49=b[(n-p[108])&262143];
    const int v50=(1)?v47:b[(n-(6))&262143];
    const int v51=Dsp::mac20(v48,p[104],256,(1)?v50:0);
    const int v52=p[109]?Dsp::mac20(v49,p[109],16,v51):v51;
    const int v53=b[(n-p[111])&262143];
    if((1))b[(n-(6))&262143]=v52;
    const int v54=a[(n-p[110])&262143];
    const int v55=a[(n-p[106])&262143];
    const int v56=(1)?v44:a[(n-(6))&262143];
    const int v57=Dsp::mac20(v45,p[100],256,(1)?v56:0);
    const int v58=p[107]?Dsp::mac20(v55,p[107],16,v57):v57;
    const int v59=Dsp::mac20(v54,p[112],128,(1)?v58:0);
    if((1))a[(n-(2000))&262143]=v59;
    const int v60=(1)?v52:b[(n-(6))&262143];
    const int v61=Dsp::mac20(v53,p[116],128,(1)?v60:0);
    if((1))b[(n-(2000))&262143]=v61;
    const int v62=Dsp::mac20(v59,p[120],256,(1)?v54:0);
    const int v63=a[(n-p[126])&262143];
    const int v64=a[(n-p[128])&262143];
    if((1))a[(n-p[134])&262143]=v62;
    const int v65=Dsp::mac20(v61,p[124],256,(1)?v53:0);
    const int v66=b[(n-p[127])&262143];
    const int v67=b[(n-p[131])&262143];
    if((1))b[(n-p[136])&262143]=v65;
    const int v68=a[(n-p[146])&262143];
    const int v69=a[(n-p[142])&262143];
    const int v70=Dsp::mac20(v63,p[129],256,(0)?v63:0);
    const int v71=Dsp::mac20(v64,(0),256,(1)?v70:0);
    const int v72=p[143]?Dsp::mac20(v69,p[143],16,v71):v71;
    const int v73=Dsp::mac20(v68,p[148],128,(1)?v72:0);
    if((1))a[(n-(22000))&262143]=v73;
    const int v74=b[(n-p[147])&262143];
    const int v75=b[(n-p[144])&262143];
    const int v76=Dsp::mac20(v66,p[132],256,(0)?v66:0);
    const int v77=Dsp::mac20(v67,(0),256,(1)?v76:0);
    const int v78=p[145]?Dsp::mac20(v75,p[145],16,v77):v77;
    const int v79=Dsp::mac20(v74,p[150],128,(1)?v78:0);
    if((1))b[(n-(12000))&262143]=v79;
    const int v80=Dsp::mac20(v73,p[154],256,(1)?v68:0);
    const int v81=a[(n-p[160])&262143];
    const int v82=a[(n-p[162])&262143];
    if((1))a[(n-p[166])&262143]=v80;
    const int v83=Dsp::mac20(v79,p[158],256,(1)?v74:0);
    if((1))b[(n-p[168])&262143]=v83;
    const int v84=a[(n-p[179])&262143];
    const int v85=a[(n-p[175])&262143];
    const int v86=Dsp::mac20(v81,p[163],256,(0)?v81:0);
    const int v87=Dsp::mac20(v82,(0),256,(1)?v86:0);
    const int v88=p[176]?Dsp::mac20(v85,p[176],16,v87):v87;
    const int v89=Dsp::mac20(v84,p[182],128,(1)?v88:0);
    if((1))a[(n-(12000))&262143]=v89;
    const int v90=Dsp::mac20(v89,p[190],256,(1)?v84:0);
    const int v91=a[(n-p[194])&262143];
    const int v92=a[(n-p[197])&262143];
    if((1))a[(n-p[201])&262143]=v90;
    const int v93=a[(n-(9))&262143];
    const int v94=Dsp::mac20(v92,p[210],256,(0)?v90:0);
    const int v95=Dsp::mac20(v93,p[217],256,(1)?v94:0);
    if((1))a[(n-(8))&262143]=v95;
    const int v96=b[(n-p[227])&262143];
    const int v97=b[(n-p[222])&262143];
    const int v98=Dsp::mac20(v96,(64),128,(1)?v97:0);
    const int v99=b[(n-p[173])&262143];
    const int v100=b[(n-p[177])&262143];
    const int v101=b[(n-p[180])&262143];
    const int v102=b[(n-p[184])&262143];
    const int v103=b[(n-p[186])&262143];
    const int v104=b[(n-p[192])&262143];
    const int v105=b[(n-p[195])&262143];
    const int v106=b[(n-p[206])&262143];
    const int v107=b[(n-p[208])&262143];
    const int v108=b[(n-p[212])&262143];
    const int v109=b[(n-p[215])&262143];
    const int v110=b[(n-p[219])&262143];
    if((1))b[(n-(22000))&262143]=v98;
    const int v111=Dsp::mac20(v98,(-128),256,(1)?v96:0);
    if((1))b[(n-p[250])&262143]=v111;
    const int v112=b[(n-(9))&262143];
    const int v113=b[(n-p[278])&262143];
    const int v114=b[(n-p[271])&262143];
    const int v115=a[(n-p[256])&262143];
    const int v116=a[(n-p[253])&262143];
    const int v117=a[(n-p[248])&262143];
    const int v118=a[(n-p[243])&262143];
    const int v119=a[(n-p[240])&262143];
    const int v120=a[(n-p[234])&262143];
    const int v121=a[(n-p[232])&262143];
    const int v122=a[(n-p[228])&262143];
    const int v123=Dsp::mac20(v122,(-8),16,0);
    const int v124=(8)?Dsp::mac20(v121,(8),16,v123):v123;
    const int v125=(6)?Dsp::mac20(v120,(6),16,v124):v124;
    const int v126=(-8)?Dsp::mac20(v119,(-8),16,v125):v125;
    const int v127=(6)?Dsp::mac20(v118,(6),16,v126):v126;
    const int v128=(-6)?Dsp::mac20(v117,(-6),16,v127):v127;
    const int v129=(8)?Dsp::mac20(v116,(8),16,v128):v128;
    const int v130=(6)?Dsp::mac20(v115,(6),16,v129):v129;
    const int v131=Dsp::mac20(v106,(-8),16,0);
    const int v132=(8)?Dsp::mac20(v107,(8),16,v131):v131;
    const int v133=(6)?Dsp::mac20(v108,(6),16,v132):v132;
    const int v134=(8)?Dsp::mac20(v109,(8),16,v133):v133;
    const int v135=(-6)?Dsp::mac20(v110,(-6),16,v134):v134;
    const int v136=(6)?Dsp::mac20(v97,(6),16,v135):v135;
    const int v137=(0)?Dsp::mac20(v136,(0),16,0):v136;
    const int v138=(8)?Dsp::mac20(v130,(8),16,v137):v137;
    const int v139=(8)?Dsp::mac20(v130,(8),16,v138):v138;
    const int v140=p[272]?Dsp::mac20(v114,p[272],16,v139):v139;
    const int v141=Dsp::mac20(v113,p[291],256,(0)?v140:0);
    const int v142=Dsp::mac20(v112,p[296],256,(1)?v141:0);
    const int v143=b[(n-p[275])&262143];
    if((1))b[(n-(8))&262143]=v142;
    const int v144=a[(n-(11))&262143];
    const int v145=a[(n-p[298])&262143];
    const int v146=Dsp::mac20(v99,(8),16,0);
    const int v147=(8)?Dsp::mac20(v100,(8),16,v146):v146;
    const int v148=(-6)?Dsp::mac20(v101,(-6),16,v147):v147;
    const int v149=(6)?Dsp::mac20(v102,(6),16,v148):v148;
    const int v150=(-8)?Dsp::mac20(v103,(-8),16,v149):v149;
    const int v151=(6)?Dsp::mac20(v104,(6),16,v150):v150;
    const int v152=(6)?Dsp::mac20(v105,(6),16,v151):v151;
    const int v153=a[(n-p[289])&262143];
    const int v154=a[(n-p[287])&262143];
    const int v155=a[(n-p[283])&262143];
    const int v156=a[(n-p[281])&262143];
    const int v157=a[(n-p[276])&262143];
    const int v158=a[(n-p[273])&262143];
    const int v159=a[(n-p[269])&262143];
    const int v160=a[(n-p[266])&262143];
    const int v161=a[(n-p[263])&262143];
    const int v162=Dsp::mac20(v161,(8),16,0);
    const int v163=(-8)?Dsp::mac20(v160,(-8),16,v162):v162;
    const int v164=(6)?Dsp::mac20(v159,(6),16,v163):v163;
    const int v165=(-8)?Dsp::mac20(v158,(-8),16,v164):v164;
    const int v166=(6)?Dsp::mac20(v157,(6),16,v165):v165;
    const int v167=(6)?Dsp::mac20(v156,(6),16,v166):v166;
    const int v168=(8)?Dsp::mac20(v155,(8),16,v167):v167;
    const int v169=(-6)?Dsp::mac20(v154,(-6),16,v168):v168;
    const int v170=(6)?Dsp::mac20(v153,(6),16,v169):v169;
    const int v171=(8)?Dsp::mac20(v152,(8),16,v170):v170;
    const int v172=(8)?Dsp::mac20(v152,(8),16,v171):v171;
    const int v173=p[299]?Dsp::mac20(v145,p[299],16,v172):v172;
    const int v174=a[(n-p[306])&262143];
    const int v175=a[(n-p[301])&262143];
    const int v176=Dsp::mac20(v175,p[302],16,0);
    const int v177=p[307]?Dsp::mac20(v174,p[307],16,v176):v176;
    const int v178=Dsp::mac20(v173,p[312],128,(1)?v177:0);
    const int v179=Dsp::mac20(v178,p[316],256,p[317]?v178:0);
    const int v180=Dsp::mac20(v144,p[321],256,(1)?v179:0);
    const int v181=(1)?v95:a[(n-(8))&262143];
    const int v182=a[(n-(58000))&262143];
    if((1))a[(n-(10))&262143]=v180;
    const int v183=b[(n-(11))&262143];
    const int v184=b[(n-p[310])&262143];
    const int v185=b[(n-p[308])&262143];
    const int v186=Dsp::mac20(v185,p[309],16,0);
    const int v187=p[311]?Dsp::mac20(v184,p[311],16,v186):v186;
    const int v188=Dsp::mac20(v140,p[314],128,(1)?v187:0);
    const int v189=Dsp::mac20(v188,p[319],256,p[320]?v188:0);
    const int v190=Dsp::mac20(v183,p[326],256,(1)?v189:0);
    const int v191=(1)?v142:b[(n-(8))&262143];
    const int v192=b[(n-(58000))&262143];
    if((1))b[(n-(10))&262143]=v190;
    const int v193=Dsp::mac20(v91,p[198],256,(0)?v91:0);
    const int v194=Dsp::mac20(v92,(0),256,(1)?v193:0);
    const int v195=(0)?Dsp::mac20(v194,(0),16,0):v194;
    const int v196=p[226]?Dsp::mac20(v181,p[226],16,v195):v195;
    const int v197=Dsp::mac20(v143,p[279],256,(0)?v143:0);
    const int v198=Dsp::mac20(v113,(0),256,(1)?v197:0);
    const int v199=(0)?Dsp::mac20(v198,(0),16,0):v198;
    const int v200=p[305]?Dsp::mac20(v191,p[305],16,v199):v199;
    const int v201=(0)?Dsp::mac20(v196,(0),16,0):v196;
    const int v202=(1)?v180:a[(n-(10))&262143];
    const int v203=Dsp::mac20(v182,(0),256,(0)?v182:0);
    const int v204=(1)?v190:b[(n-(10))&262143];
    const int v205=Dsp::mac20(v192,(0),256,(0)?v192:0);
    const int v206=Dsp::mac20(v202,(255),256,(1)?v203:0);
    const int v207=Dsp::mac20(v204,(255),256,(1)?v205:0);
    out[0]=s[5];out[1]=s[2];
    const int next0=v201;
    const int next1=v201;
    const int next2=v206;
    const int next3=v202;
    const int next4=v190;
    const int next5=v207;
    const int next6=v204;
    const int next7=v200;
    s[0]=next0;
    s[1]=next1;
    s[2]=next2;
    s[3]=next3;
    s[4]=next4;
    s[5]=next5;
    s[6]=next6;
    s[7]=next7;
    return {out[0],out[1],out[2],out[3]};
}
