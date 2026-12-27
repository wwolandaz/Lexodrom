bool check_300L_studio1_6_6(const int* p){
    alignas(64) static constexpr int origin[]={
        7,7,7,7,0,0,0,1,0,1,0,1,0,1,0,1,
        0,1,0,0,0,1,0,1,0,1,0,1,0,1,0,1,
        0,0,0,0,0,0,0,0,0,0,49152,1,0,1,49152,1,
        0,1,3,3,0,1,0,1,0,1,0,1,0,0,0,0,
        0,0,0,1,0,0,1,0,0,0,2,1,0,2,1,0,
        0,0,0,1,0,1,0,1,0,1,0,1,0,1,0,0,
        0,0,0,0,0,0,0,0,0,1,0,1,0,1,0,1,
        11,11,0,1,0,1,0,1,0,1,0,0,0,0,0,1,
        0,0,1,0,0,0,0,0,10,1,0,1,10,1,0,1,
        0,1,0,1,0,1,0,1,0,0,0,0,0,0,0,0,
        0,0,0,1,0,1,0,1,0,1,0,1,0,1,0,1,
        0,1,0,1,0,1,0,0,0,0,0,0,0,1,0,1,
        0,1,0,1,0,1,0,1,0,1,0,1,0,0,0,1,
        -128,0,0,1,-128,0,0,8,0,8,0,-8,0,-8,0,-8,
        0,-8,0,6,0,6,0,8,0,8,0,-8,0,-8,0,6,
        0,6,0,-8,0,-8,0,6,0,6,0,8,0,8,0,-8,
        0,-8,0,8,0,8,0,0,0,8,0,8,0,6,0,6,
        0,-8,0,-8,0,6,0,6,0,-8,0,-8,0,8,0,8,
        0,-8,0,-8,0,6,0,6,0,-8,0,-8,0,6,0,6,
        0,-8,0,-8,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,8,8,8,8,128,0,128,0,
        128,1,128,1,0,0,0,0,0,0,0,0,0,1,0,1,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,-1,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,0,0,0,0,0,0,0,0,0,-1,-1,0,-1,-1,-1,
        0,-1,-1,-1,0,-1,0,-1,0,-1,0,-1,0,0,0,0,
        0,0,0,-1,0,0,-1,0,0,0,-1,-1,0,-1,-1,0,
        0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,
        0,0,0,0,0,0,0,0,0,-1,0,-1,0,-1,0,-1,
        -1,-1,0,-1,0,-1,0,-1,0,-1,0,0,0,0,0,-1,
        0,0,-1,0,0,0,0,0,-1,-1,0,-1,-1,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,0,0,0,0,0,0,0,
        0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,0,0,0,0,0,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,0,-1,
        -1,-1,0,-1,-1,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,-1,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,0,0,0,0,0,0,0,-1,0,-1,
        -1,-1,-1,-1,-1,-1,0,0,0,0,0,0,0,0,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio1_6_6(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio1_6_6(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    int out[4]{};
    const int v0=a[(n-p[4])&262143];
    const int v1=Dsp::mac20(s[4],(7),16,0);
    const int v2=(7)?Dsp::mac20(s[9],(7),16,v1):v1;
    const int v3=Dsp::mac20(v0,p[6],128,(1)?v2:0);
    if((1))a[(n-p[10])&262143]=v3;
    const int v4=b[(n-p[5])&262143];
    const int v5=Dsp::mac20(s[8],(7),16,0);
    const int v6=(7)?Dsp::mac20(s[10],(7),16,v5):v5;
    const int v7=Dsp::mac20(v4,p[8],128,(1)?v6:0);
    if((1))b[(n-p[14])&262143]=v7;
    const int v8=a[(n-p[18])&262143];
    const int v9=Dsp::mac20(v3,p[12],256,(1)?v0:0);
    const int v10=Dsp::mac20(v8,p[20],128,(1)?v9:0);
    if((1))a[(n-p[24])&262143]=v10;
    const int v11=b[(n-p[19])&262143];
    const int v12=Dsp::mac20(v7,p[16],256,(1)?v4:0);
    const int v13=Dsp::mac20(v11,p[22],128,(1)?v12:0);
    if((1))b[(n-p[28])&262143]=v13;
    const int v14=Dsp::mac20(v10,p[26],256,(1)?v8:0);
    const int v15=a[(n-p[32])&262143];
    const int v16=a[(n-p[36])&262143];
    const int v17=a[(n-p[40])&262143];
    if((1))a[(n-(49152))&262143]=v14;
    const int v18=Dsp::mac20(v13,p[30],256,(1)?v11:0);
    const int v19=b[(n-p[34])&262143];
    const int v20=b[(n-p[38])&262143];
    const int v21=b[(n-p[41])&262143];
    if((1))b[(n-(49152))&262143]=v18;
    const int v22=Dsp::mac20(v15,p[33],16,0);
    const int v23=p[37]?Dsp::mac20(v16,p[37],16,v22):v22;
    const int v24=Dsp::mac20(v17,p[44],128,(1)?v23:0);
    const int v25=a[(n-(3))&262143];
    if((1))a[(n-p[52])&262143]=v24;
    const int v26=Dsp::mac20(v19,p[35],16,0);
    const int v27=p[39]?Dsp::mac20(v20,p[39],16,v26):v26;
    const int v28=Dsp::mac20(v21,p[48],128,(1)?v27:0);
    const int v29=b[(n-(3))&262143];
    if((1))b[(n-p[56])&262143]=v28;
    const int v30=Dsp::mac20(v24,p[54],256,(1)?v17:0);
    const int v31=a[(n-p[61])&262143];
    if((1))a[(n-p[66])&262143]=v30;
    const int v32=Dsp::mac20(v28,p[58],256,(1)?v21:0);
    const int v33=b[(n-p[64])&262143];
    if((1))b[(n-p[69])&262143]=v32;
    const int v34=Dsp::mac20(v31,p[62],16,(p[60]?v30:0));
    const int v35=p[68]?Dsp::mac20(v25,p[68],16,v34):v34;
    if((1))a[(n-(2))&262143]=v35;
    const int v36=Dsp::mac20(v33,p[65],16,(p[63]?v32:0));
    const int v37=p[71]?Dsp::mac20(v29,p[71],16,v36):v36;
    if((1))b[(n-(2))&262143]=v37;
    const int v38=a[(n-p[80])&262143];
    const int v39=(1)?v35:a[(n-(2))&262143];
    const int v40=Dsp::mac20(v31,p[72],16,0);
    const int v41=p[76]?Dsp::mac20(v39,p[76],16,v40):v40;
    const int v42=Dsp::mac20(v38,p[82],128,(1)?v41:0);
    if((1))a[(n-p[86])&262143]=v42;
    const int v43=b[(n-p[81])&262143];
    const int v44=(1)?v37:b[(n-(2))&262143];
    const int v45=Dsp::mac20(v33,p[73],16,0);
    const int v46=p[79]?Dsp::mac20(v44,p[79],16,v45):v45;
    const int v47=Dsp::mac20(v43,p[84],128,(1)?v46:0);
    if((1))b[(n-p[90])&262143]=v47;
    const int v48=Dsp::mac20(v42,p[88],256,(1)?v38:0);
    const int v49=a[(n-p[94])&262143];
    const int v50=a[(n-p[98])&262143];
    const int v51=a[(n-p[102])&262143];
    if((1))a[(n-p[104])&262143]=v48;
    const int v52=Dsp::mac20(v47,p[92],256,(1)?v43:0);
    const int v53=b[(n-p[96])&262143];
    const int v54=b[(n-p[100])&262143];
    const int v55=b[(n-p[103])&262143];
    if((1))b[(n-p[108])&262143]=v52;
    const int v56=Dsp::mac20(v49,p[95],16,0);
    const int v57=p[99]?Dsp::mac20(v50,p[99],16,v56):v56;
    const int v58=Dsp::mac20(v51,p[106],128,(1)?v57:0);
    const int v59=a[(n-(11))&262143];
    if((1))a[(n-p[114])&262143]=v58;
    const int v60=Dsp::mac20(v53,p[97],16,0);
    const int v61=p[101]?Dsp::mac20(v54,p[101],16,v60):v60;
    const int v62=Dsp::mac20(v55,p[110],128,(1)?v61:0);
    const int v63=b[(n-(11))&262143];
    if((1))b[(n-p[118])&262143]=v62;
    const int v64=Dsp::mac20(v58,p[116],256,(1)?v51:0);
    const int v65=a[(n-p[122])&262143];
    if((1))a[(n-p[126])&262143]=v64;
    const int v66=Dsp::mac20(v62,p[120],256,(1)?v55:0);
    const int v67=b[(n-p[124])&262143];
    if((1))b[(n-p[129])&262143]=v66;
    const int v68=Dsp::mac20(v65,p[123],16,0);
    const int v69=Dsp::mac20(v59,p[128],16,0);
    const int v70=p[132]?Dsp::mac20(v68,p[132],16,v69):v69;
    const int v71=a[(n-p[134])&262143];
    if((1))a[(n-(10))&262143]=v70;
    const int v72=Dsp::mac20(v67,p[125],16,0);
    const int v73=Dsp::mac20(v63,p[131],16,0);
    const int v74=p[133]?Dsp::mac20(v72,p[133],16,v73):v73;
    const int v75=b[(n-p[135])&262143];
    if((1))b[(n-(10))&262143]=v74;
    const int v76=(1)?v70:a[(n-(10))&262143];
    const int v77=Dsp::mac20(v71,p[138],128,(1)?v76:0);
    if((1))a[(n-p[144])&262143]=v77;
    const int v78=(1)?v74:b[(n-(10))&262143];
    const int v79=Dsp::mac20(v75,p[142],128,(1)?v78:0);
    if((1))b[(n-p[148])&262143]=v79;
    const int v80=Dsp::mac20(v77,p[146],256,(1)?v71:0);
    const int v81=a[(n-p[152])&262143];
    const int v82=a[(n-p[156])&262143];
    const int v83=a[(n-p[160])&262143];
    if((1))a[(n-p[162])&262143]=v80;
    const int v84=Dsp::mac20(v79,p[150],256,(1)?v75:0);
    const int v85=b[(n-p[154])&262143];
    const int v86=b[(n-p[158])&262143];
    const int v87=b[(n-p[161])&262143];
    if((1))b[(n-p[166])&262143]=v84;
    if((1))a[(n-p[170])&262143]=v80;
    if((1))b[(n-p[172])&262143]=v84;
    const int v88=Dsp::mac20(v81,p[153],16,0);
    const int v89=p[157]?Dsp::mac20(v82,p[157],16,v88):v88;
    const int v90=Dsp::mac20(v83,p[164],128,(1)?v89:0);
    if((1))a[(n-p[174])&262143]=v90;
    const int v91=Dsp::mac20(v85,p[155],16,0);
    const int v92=p[159]?Dsp::mac20(v86,p[159],16,v91):v91;
    const int v93=Dsp::mac20(v87,p[168],128,(1)?v92:0);
    if((1))b[(n-p[178])&262143]=v93;
    const int v94=Dsp::mac20(v90,p[176],256,(1)?v83:0);
    const int v95=a[(n-p[182])&262143];
    const int v96=a[(n-p[186])&262143];
    if((1))a[(n-p[188])&262143]=v94;
    const int v97=Dsp::mac20(v93,p[180],256,(1)?v87:0);
    const int v98=b[(n-p[184])&262143];
    const int v99=b[(n-p[187])&262143];
    if((1))b[(n-p[192])&262143]=v97;
    const int v100=Dsp::mac20(v95,p[183],16,0);
    const int v101=Dsp::mac20(v96,p[190],128,(1)?v100:0);
    if((1))a[(n-p[196])&262143]=v101;
    const int v102=Dsp::mac20(v98,p[185],16,0);
    const int v103=Dsp::mac20(v99,p[194],128,(1)?v102:0);
    if((1))b[(n-p[200])&262143]=v103;
    const int v104=Dsp::mac20(v101,p[198],256,(1)?v96:0);
    const int v105=a[(n-p[204])&262143];
    if((1))a[(n-p[206])&262143]=v104;
    const int v106=Dsp::mac20(v103,p[202],256,(1)?v99:0);
    const int v107=b[(n-p[205])&262143];
    if((1))b[(n-p[210])&262143]=v106;
    const int v108=(1)?v104:a[(n-p[206])&262143];
    const int v109=Dsp::mac20(v105,(-128),256,(0)?v108:0);
    const int v110=(1)?v106:b[(n-p[210])&262143];
    const int v111=Dsp::mac20(v107,(-128),256,(0)?v110:0);
    const int v112=a[(n-p[214])&262143];
    const int v113=(8)?Dsp::mac20(v112,(8),16,v109):v109;
    const int v114=b[(n-p[216])&262143];
    const int v115=(8)?Dsp::mac20(v114,(8),16,v111):v111;
    const int v116=a[(n-p[218])&262143];
    const int v117=(-8)?Dsp::mac20(v116,(-8),16,v113):v113;
    const int v118=b[(n-p[220])&262143];
    const int v119=(-8)?Dsp::mac20(v118,(-8),16,v115):v115;
    const int v120=a[(n-p[222])&262143];
    const int v121=(-8)?Dsp::mac20(v120,(-8),16,v117):v117;
    const int v122=b[(n-p[224])&262143];
    const int v123=(-8)?Dsp::mac20(v122,(-8),16,v119):v119;
    const int v124=a[(n-p[226])&262143];
    const int v125=(6)?Dsp::mac20(v124,(6),16,v121):v121;
    const int v126=b[(n-p[228])&262143];
    const int v127=(6)?Dsp::mac20(v126,(6),16,v123):v123;
    const int v128=a[(n-p[230])&262143];
    const int v129=(8)?Dsp::mac20(v128,(8),16,v125):v125;
    const int v130=b[(n-p[232])&262143];
    const int v131=(8)?Dsp::mac20(v130,(8),16,v127):v127;
    const int v132=a[(n-p[234])&262143];
    const int v133=(-8)?Dsp::mac20(v132,(-8),16,v129):v129;
    const int v134=b[(n-p[236])&262143];
    const int v135=(-8)?Dsp::mac20(v134,(-8),16,v131):v131;
    const int v136=a[(n-p[238])&262143];
    const int v137=(6)?Dsp::mac20(v136,(6),16,v133):v133;
    const int v138=b[(n-p[240])&262143];
    const int v139=(6)?Dsp::mac20(v138,(6),16,v135):v135;
    const int v140=a[(n-p[242])&262143];
    const int v141=(-8)?Dsp::mac20(v140,(-8),16,v137):v137;
    const int v142=b[(n-p[244])&262143];
    const int v143=(-8)?Dsp::mac20(v142,(-8),16,v139):v139;
    const int v144=a[(n-p[246])&262143];
    const int v145=(6)?Dsp::mac20(v144,(6),16,v141):v141;
    const int v146=b[(n-p[248])&262143];
    const int v147=(6)?Dsp::mac20(v146,(6),16,v143):v143;
    const int v148=a[(n-p[250])&262143];
    const int v149=(8)?Dsp::mac20(v148,(8),16,v145):v145;
    const int v150=b[(n-p[252])&262143];
    const int v151=(8)?Dsp::mac20(v150,(8),16,v147):v147;
    const int v152=a[(n-p[254])&262143];
    const int v153=(-8)?Dsp::mac20(v152,(-8),16,v149):v149;
    const int v154=b[(n-p[256])&262143];
    const int v155=(-8)?Dsp::mac20(v154,(-8),16,v151):v151;
    const int v156=a[(n-p[258])&262143];
    const int v157=Dsp::mac20(v156,(8),16,0);
    const int v158=b[(n-p[260])&262143];
    const int v159=Dsp::mac20(v158,(8),16,0);
    const int v160=(0)?Dsp::mac20(v156,(0),16,v157):v157;
    const int v161=(0)?Dsp::mac20(v158,(0),16,v159):v159;
    const int v162=a[(n-p[264])&262143];
    const int v163=(8)?Dsp::mac20(v162,(8),16,v160):v160;
    const int v164=b[(n-p[266])&262143];
    const int v165=(8)?Dsp::mac20(v164,(8),16,v161):v161;
    const int v166=a[(n-p[268])&262143];
    const int v167=(6)?Dsp::mac20(v166,(6),16,v163):v163;
    const int v168=b[(n-p[270])&262143];
    const int v169=(6)?Dsp::mac20(v168,(6),16,v165):v165;
    const int v170=a[(n-p[272])&262143];
    const int v171=(-8)?Dsp::mac20(v170,(-8),16,v167):v167;
    const int v172=b[(n-p[274])&262143];
    const int v173=(-8)?Dsp::mac20(v172,(-8),16,v169):v169;
    const int v174=a[(n-p[276])&262143];
    const int v175=(6)?Dsp::mac20(v174,(6),16,v171):v171;
    const int v176=b[(n-p[278])&262143];
    const int v177=(6)?Dsp::mac20(v176,(6),16,v173):v173;
    const int v178=a[(n-p[280])&262143];
    const int v179=(-8)?Dsp::mac20(v178,(-8),16,v175):v175;
    const int v180=b[(n-p[282])&262143];
    const int v181=(-8)?Dsp::mac20(v180,(-8),16,v177):v177;
    const int v182=a[(n-p[284])&262143];
    const int v183=(8)?Dsp::mac20(v182,(8),16,v179):v179;
    const int v184=b[(n-p[286])&262143];
    const int v185=(8)?Dsp::mac20(v184,(8),16,v181):v181;
    const int v186=a[(n-p[288])&262143];
    const int v187=(-8)?Dsp::mac20(v186,(-8),16,v183):v183;
    const int v188=b[(n-p[290])&262143];
    const int v189=(-8)?Dsp::mac20(v188,(-8),16,v185):v185;
    const int v190=a[(n-p[292])&262143];
    const int v191=(6)?Dsp::mac20(v190,(6),16,v187):v187;
    const int v192=b[(n-p[294])&262143];
    const int v193=(6)?Dsp::mac20(v192,(6),16,v189):v189;
    const int v194=a[(n-p[296])&262143];
    const int v195=(-8)?Dsp::mac20(v194,(-8),16,v191):v191;
    const int v196=b[(n-p[298])&262143];
    const int v197=(-8)?Dsp::mac20(v196,(-8),16,v193):v193;
    const int v198=a[(n-p[300])&262143];
    const int v199=(6)?Dsp::mac20(v198,(6),16,v195):v195;
    const int v200=b[(n-p[302])&262143];
    const int v201=(6)?Dsp::mac20(v200,(6),16,v197):v197;
    const int v202=a[(n-p[304])&262143];
    const int v203=(-8)?Dsp::mac20(v202,(-8),16,v199):v199;
    const int v204=b[(n-p[306])&262143];
    const int v205=(-8)?Dsp::mac20(v204,(-8),16,v201):v201;
    const int v206=Dsp::mac20(L,p[318],256,p[319]?L:0);
    const int v207=Dsp::mac20(R,p[320],256,p[321]?R:0);
    const int v208=Dsp::mac20(R,p[324],256,p[325]?R:0);
    const int v209=Dsp::mac20(L,p[326],256,p[327]?L:0);
    const int v210=(8)?Dsp::mac20(v206,(8),16,v208):v208;
    const int v211=(8)?Dsp::mac20(v207,(8),16,v209):v209;
    const int v212=(8)?Dsp::mac20(v206,(8),16,v210):v210;
    const int v213=(8)?Dsp::mac20(v207,(8),16,v211):v211;
    const int v214=Dsp::mac20(v153,(128),256,(0)?v153:0);
    const int v215=Dsp::mac20(v155,(128),256,(0)?v155:0);
    const int v216=Dsp::mac20(v203,(128),256,(1)?v214:0);
    const int v217=Dsp::mac20(v205,(128),256,(1)?v215:0);
    const int v218=(0)?Dsp::mac20(s[11],(0),16,0):s[11];
    const int v219=(0)?Dsp::mac20(s[0],(0),16,0):s[0];
    const int v220=Dsp::mac20(v212,p[342],256,p[343]?v212:0);
    const int v221=Dsp::mac20(v213,p[344],256,p[345]?v213:0);
    const int v222=Dsp::mac20(v216,p[348],256,(1)?v220:0);
    const int v223=Dsp::mac20(v217,p[350],256,(1)?v221:0);
    const int v224=(0)?Dsp::mac20(v218,(0),16,v222):v222;
    const int v225=(0)?Dsp::mac20(v219,(0),16,v223):v223;
    const int v226=(0)?Dsp::mac20(v222,(0),16,v224):v224;
    const int v227=(0)?Dsp::mac20(v223,(0),16,v225):v225;
    const int v228=(0)?Dsp::mac20(v222,(0),16,v226):v226;
    const int v229=(0)?Dsp::mac20(v223,(0),16,v227):v227;
    out[0]=v219;out[1]=v218;
    const int next0=v222;
    const int next1=v222;
    const int next2=v228;
    const int next3=v216;
    const int next4=v212;
    const int next5=v223;
    const int next6=v229;
    const int next7=v217;
    const int next8=v213;
    const int next9=v212;
    const int next10=v213;
    const int next11=v223;
    s[0]=next0;
    s[1]=next1;
    s[2]=next2;
    s[3]=next3;
    s[4]=next4;
    s[5]=next5;
    s[6]=next6;
    s[7]=next7;
    s[8]=next8;
    s[9]=next9;
    s[10]=next10;
    s[11]=next11;
    return {out[0],out[1],out[2],out[3]};
}
