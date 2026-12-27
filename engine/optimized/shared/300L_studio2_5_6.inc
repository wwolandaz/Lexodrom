bool check_300L_studio2_5_6(const int* p){
    alignas(64) static constexpr int origin[]={
        0,7,0,7,5000,1,255,0,0,0,0,1,-255,1,0,0,
        1,0,1,0,1,0,0,1,0,1,0,0,1,0,1,6929,
        1,255,0,0,0,0,0,0,-255,1,0,0,49152,1,0,1,
        0,1,3,0,1,0,1,0,1,0,0,0,0,0,1,0,
        6928,1,0,0,0,0,2,1,0,0,1,0,0,1,2000,1,
        0,1,0,0,1,0,1,0,1,0,0,0,0,0,1,0,
        6928,0,1,0,1,3000,1,255,1,11,0,0,1,0,1,0,
        1,0,0,0,0,1,0,127000,1,0,0,0,0,0,0,1,
        10,1,0,1,0,1,0,1,0,1,0,1,0,0,0,0,
        1,0,0,0,0,1,0,1,0,1,6929,0,1,1000,1,255,
        1,0,1,0,1,0,0,0,0,1,0,0,0,1,0,1,
        6950,1,0,0,0,0,1,0,1,0,1,0,0,0,1,-128,
        0,0,0,8,0,0,-8,5965,1,0,0,0,-8,0,0,6,
        0,1,0,8,0,0,-8,0,0,6,0,0,-8,0,0,6,
        0,0,8,0,0,-8,0,0,8,0,0,0,0,8,0,0,
        6,0,0,-8,0,0,6,0,0,-8,0,0,8,0,0,-8,
        0,0,6,0,0,-8,0,0,6,0,0,-8,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,0,
        0,0,0,0,0,0,1,0,0,0,1,0,1,0,0,0,
        1,0,0,1,0,0,0,1,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,0,-1,-1,-1,-1,-1,0,0,0,-1,-1,-1,0,0,
        -1,0,-1,0,-1,0,0,-1,0,-1,0,0,-1,0,-1,-1,
        -1,-1,-1,0,0,0,0,0,-1,-1,0,0,-1,-1,0,-1,
        0,-1,-1,0,-1,0,-1,0,-1,0,0,0,0,0,-1,0,
        -1,-1,0,-1,0,0,-1,-1,0,0,-1,0,0,-1,-1,-1,
        0,-1,0,0,-1,0,-1,0,-1,0,0,0,0,0,-1,0,
        -1,0,-1,0,-1,-1,-1,-1,-1,-1,0,0,-1,0,-1,0,
        -1,0,0,0,0,-1,0,-1,-1,0,-1,0,0,0,0,-1,
        -1,-1,0,-1,-1,-1,0,-1,0,-1,0,-1,0,0,0,0,
        -1,0,0,0,0,-1,0,-1,0,-1,-1,0,-1,-1,-1,-1,
        -1,0,-1,0,-1,0,0,0,0,-1,0,0,0,-1,0,-1,
        -1,-1,0,-1,0,0,-1,0,-1,0,-1,0,-1,0,-1,-1,
        -1,0,0,-1,0,0,-1,-1,-1,0,-1,0,-1,0,0,-1,
        0,-1,0,-1,0,0,-1,0,0,-1,0,0,-1,0,0,-1,
        0,0,-1,0,0,-1,0,0,-1,0,-1,0,0,-1,0,0,
        -1,0,0,-1,0,0,-1,0,0,-1,0,0,-1,0,0,-1,
        0,0,-1,0,0,-1,0,0,-1,0,0,-1,0,0,0,0,
        0,0,0,0,-1,0,0,0,0,0,0,0,-1,0,-1,0,
        0,0,0,0,0,0,-1,0,0,0,-1,0,-1,0,0,0,
        -1,0,0,-1,0,0,0,-1,-1,-1,0,-1,-1,-1,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio2_5_6(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio2_5_6(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    int out[4]{};
    const int v0=(0)?Dsp::mac20(s[4],(0),16,0):s[4];
    const int v1=a[(n-p[2])&262143];
    if((1))a[(n-(5000))&262143]=v0;
    const int v2=b[(n-p[8])&262143];
    const int v3=Dsp::mac20(s[8],(7),16,0);
    const int v4=(7)?Dsp::mac20(s[9],(7),16,v3):v3;
    const int v5=Dsp::mac20(v2,p[10],128,(1)?v4:0);
    if((1))b[(n-p[15])&262143]=v5;
    const int v6=b[(n-p[21])&262143];
    const int v7=Dsp::mac20(v5,p[17],256,(1)?v2:0);
    const int v8=Dsp::mac20(v6,p[22],128,(1)?v7:0);
    if((1))b[(n-p[27])&262143]=v8;
    const int v9=a[(n-p[9])&262143];
    const int v10=(1)?v0:a[(n-(5000))&262143];
    const int v11=Dsp::mac20(v1,(255),256,(0)?v10:0);
    const int v12=Dsp::mac20(v9,(-255),256,(1)?v11:0);
    const int v13=a[(n-p[14])&262143];
    const int v14=Dsp::mac20(v13,p[19],256,(1)?v11:0);
    const int v15=Dsp::mac20(v12,p[24],256,(1)?v14:0);
    const int v16=a[(n-p[26])&262143];
    if((1))a[(n-(6929))&262143]=v15;
    const int v17=Dsp::mac20(v8,p[29],256,(1)?v6:0);
    const int v18=b[(n-p[35])&262143];
    const int v19=b[(n-p[38])&262143];
    const int v20=b[(n-p[42])&262143];
    if((1))b[(n-(49152))&262143]=v17;
    const int v21=Dsp::mac20(v18,p[36],16,0);
    const int v22=p[39]?Dsp::mac20(v19,p[39],16,v21):v21;
    const int v23=Dsp::mac20(v20,p[46],128,(1)?v22:0);
    const int v24=b[(n-(3))&262143];
    if((1))b[(n-p[51])&262143]=v23;
    const int v25=Dsp::mac20(v23,p[53],256,(1)?v20:0);
    const int v26=b[(n-p[58])&262143];
    if((1))b[(n-p[61])&262143]=v25;
    const int v27=a[(n-p[37])&262143];
    const int v28=(1)?v15:a[(n-(6929))&262143];
    const int v29=Dsp::mac20(v16,(255),256,(0)?v28:0);
    const int v30=Dsp::mac20(v27,(-255),256,(1)?v29:0);
    const int v31=a[(n-p[43])&262143];
    const int v32=Dsp::mac20(v31,p[48],256,(1)?v29:0);
    const int v33=Dsp::mac20(v30,p[55],256,(1)?v32:0);
    const int v34=a[(n-p[60])&262143];
    if((1))a[(n-(6928))&262143]=v33;
    const int v35=Dsp::mac20(v26,p[59],16,(p[57]?v25:0));
    const int v36=p[63]?Dsp::mac20(v24,p[63],16,v35):v35;
    if((1))b[(n-(2))&262143]=v36;
    const int v37=a[(n-p[69])&262143];
    const int v38=(1)?v33:a[(n-(6928))&262143];
    const int v39=Dsp::mac20(v34,p[66],256,(0)?v38:0);
    const int v40=Dsp::mac20(v37,p[73],128,(1)?v39:0);
    if((1))a[(n-(2000))&262143]=v40;
    const int v41=b[(n-p[75])&262143];
    const int v42=(1)?v36:b[(n-(2))&262143];
    const int v43=Dsp::mac20(v26,p[68],16,0);
    const int v44=p[72]?Dsp::mac20(v42,p[72],16,v43):v43;
    const int v45=Dsp::mac20(v41,p[76],128,(1)?v44:0);
    if((1))b[(n-p[83])&262143]=v45;
    const int v46=Dsp::mac20(v45,p[85],256,(1)?v41:0);
    const int v47=b[(n-p[89])&262143];
    const int v48=b[(n-p[91])&262143];
    const int v49=b[(n-p[95])&262143];
    if((1))b[(n-p[97])&262143]=v46;
    const int v50=a[(n-p[82])&262143];
    const int v51=Dsp::mac20(v40,p[80],256,(1)?v37:0);
    const int v52=Dsp::mac20(v50,p[87],128,(1)?v51:0);
    const int v53=a[(n-(6928))&262143];
    if((1))a[(n-(3000))&262143]=v52;
    const int v54=Dsp::mac20(v47,p[90],16,0);
    const int v55=p[92]?Dsp::mac20(v48,p[92],16,v54):v54;
    const int v56=Dsp::mac20(v49,p[99],128,(1)?v55:0);
    const int v57=b[(n-(11))&262143];
    if((1))b[(n-p[107])&262143]=v56;
    const int v58=Dsp::mac20(v56,p[109],256,(1)?v49:0);
    const int v59=b[(n-p[113])&262143];
    if((1))b[(n-p[116])&262143]=v58;
    const int v60=a[(n-p[106])&262143];
    const int v61=Dsp::mac20(v52,p[93],256,(1)?v50:0);
    const int v62=Dsp::mac20(v53,(255),256,(1)?v61:0);
    const int v63=Dsp::mac20(v60,p[111],256,(1)?v62:0);
    const int v64=a[(n-p[115])&262143];
    if((1))a[(n-(127000))&262143]=v63;
    const int v65=Dsp::mac20(v59,p[114],16,0);
    const int v66=Dsp::mac20(v57,p[118],16,0);
    const int v67=p[123]?Dsp::mac20(v65,p[123],16,v66):v66;
    const int v68=b[(n-p[125])&262143];
    if((1))b[(n-(10))&262143]=v67;
    const int v69=a[(n-p[124])&262143];
    const int v70=(1)?v63:a[(n-(127000))&262143];
    const int v71=Dsp::mac20(v64,p[121],256,(0)?v70:0);
    const int v72=Dsp::mac20(v69,p[126],128,(1)?v71:0);
    if((1))a[(n-(0))&262143]=v72;
    const int v73=(1)?v67:b[(n-(10))&262143];
    const int v74=Dsp::mac20(v68,p[130],128,(1)?v73:0);
    if((1))b[(n-p[136])&262143]=v74;
    const int v75=Dsp::mac20(v74,p[138],256,(1)?v68:0);
    const int v76=b[(n-p[141])&262143];
    const int v77=b[(n-p[145])&262143];
    const int v78=b[(n-p[147])&262143];
    if((1))b[(n-p[150])&262143]=v75;
    if((1))b[(n-p[155])&262143]=v75;
    const int v79=a[(n-p[140])&262143];
    const int v80=Dsp::mac20(v72,p[134],256,(1)?v69:0);
    const int v81=Dsp::mac20(v79,p[143],128,(1)?v80:0);
    const int v82=a[(n-(6929))&262143];
    if((1))a[(n-(1000))&262143]=v81;
    const int v83=Dsp::mac20(v76,p[142],16,0);
    const int v84=p[146]?Dsp::mac20(v77,p[146],16,v83):v83;
    const int v85=Dsp::mac20(v78,p[152],128,(1)?v84:0);
    if((1))b[(n-p[161])&262143]=v85;
    const int v86=Dsp::mac20(v85,p[163],256,(1)?v78:0);
    const int v87=b[(n-p[166])&262143];
    const int v88=b[(n-p[170])&262143];
    if((1))b[(n-p[172])&262143]=v86;
    const int v89=a[(n-p[165])&262143];
    const int v90=Dsp::mac20(v81,p[148],256,(1)?v79:0);
    const int v91=Dsp::mac20(v82,(255),256,(1)?v90:0);
    const int v92=Dsp::mac20(v89,p[168],256,(1)?v91:0);
    const int v93=a[(n-p[171])&262143];
    if((1))a[(n-(6950))&262143]=v92;
    const int v94=Dsp::mac20(v87,p[167],16,0);
    const int v95=Dsp::mac20(v88,p[174],128,(1)?v94:0);
    if((1))b[(n-p[181])&262143]=v95;
    const int v96=Dsp::mac20(v95,p[183],256,(1)?v88:0);
    const int v97=b[(n-p[187])&262143];
    if((1))b[(n-p[189])&262143]=v96;
    const int v98=(0)?Dsp::mac20(s[10],(0),16,0):s[10];
    const int v99=(1)?v92:a[(n-(6950))&262143];
    const int v100=a[(n-p[180])&262143];
    const int v101=a[(n-p[196])&262143];
    if((1))a[(n-(5965))&262143]=v98;
    const int v102=Dsp::mac20(v93,p[178],256,(0)?v99:0);
    const int v103=Dsp::mac20(v100,p[185],256,(1)?v102:0);
    const int v104=(1)?v96:b[(n-p[189])&262143];
    const int v105=Dsp::mac20(v97,(-128),256,(0)?v104:0);
    const int v106=b[(n-p[194])&262143];
    const int v107=(8)?Dsp::mac20(v106,(8),16,v105):v105;
    const int v108=b[(n-p[197])&262143];
    const int v109=(-8)?Dsp::mac20(v108,(-8),16,v107):v107;
    const int v110=(1)?v98:a[(n-(5965))&262143];
    const int v111=Dsp::mac20(v101,p[201],256,(0)?v110:0);
    const int v112=b[(n-p[203])&262143];
    const int v113=(-8)?Dsp::mac20(v112,(-8),16,v109):v109;
    const int v114=a[(n-p[205])&262143];
    const int v115=b[(n-p[206])&262143];
    const int v116=(6)?Dsp::mac20(v115,(6),16,v113):v113;
    const int v117=Dsp::mac20(v114,p[208],256,(1)?v111:0);
    const int v118=b[(n-p[210])&262143];
    const int v119=(8)?Dsp::mac20(v118,(8),16,v116):v116;
    const int v120=b[(n-p[213])&262143];
    const int v121=(-8)?Dsp::mac20(v120,(-8),16,v119):v119;
    const int v122=b[(n-p[216])&262143];
    const int v123=(6)?Dsp::mac20(v122,(6),16,v121):v121;
    const int v124=b[(n-p[219])&262143];
    const int v125=(-8)?Dsp::mac20(v124,(-8),16,v123):v123;
    const int v126=b[(n-p[222])&262143];
    const int v127=(6)?Dsp::mac20(v126,(6),16,v125):v125;
    const int v128=b[(n-p[225])&262143];
    const int v129=(8)?Dsp::mac20(v128,(8),16,v127):v127;
    const int v130=b[(n-p[228])&262143];
    const int v131=(-8)?Dsp::mac20(v130,(-8),16,v129):v129;
    const int v132=b[(n-p[231])&262143];
    const int v133=Dsp::mac20(v132,(8),16,0);
    const int v134=(0)?Dsp::mac20(v132,(0),16,v133):v133;
    const int v135=b[(n-p[236])&262143];
    const int v136=(8)?Dsp::mac20(v135,(8),16,v134):v134;
    const int v137=b[(n-p[239])&262143];
    const int v138=(6)?Dsp::mac20(v137,(6),16,v136):v136;
    const int v139=b[(n-p[242])&262143];
    const int v140=(-8)?Dsp::mac20(v139,(-8),16,v138):v138;
    const int v141=b[(n-p[245])&262143];
    const int v142=(6)?Dsp::mac20(v141,(6),16,v140):v140;
    const int v143=b[(n-p[248])&262143];
    const int v144=(-8)?Dsp::mac20(v143,(-8),16,v142):v142;
    const int v145=b[(n-p[251])&262143];
    const int v146=(8)?Dsp::mac20(v145,(8),16,v144):v144;
    const int v147=b[(n-p[254])&262143];
    const int v148=(-8)?Dsp::mac20(v147,(-8),16,v146):v146;
    const int v149=b[(n-p[257])&262143];
    const int v150=(6)?Dsp::mac20(v149,(6),16,v148):v148;
    const int v151=b[(n-p[260])&262143];
    const int v152=(-8)?Dsp::mac20(v151,(-8),16,v150):v150;
    const int v153=b[(n-p[263])&262143];
    const int v154=(6)?Dsp::mac20(v153,(6),16,v152):v152;
    const int v155=b[(n-p[266])&262143];
    const int v156=(-8)?Dsp::mac20(v155,(-8),16,v154):v154;
    const int v157=(0)?Dsp::mac20(s[11],(0),16,0):s[11];
    const int v158=Dsp::mac20(L,p[277],256,p[278]?L:0);
    const int v159=Dsp::mac20(v156,p[279],256,p[280]?v156:0);
    const int v160=Dsp::mac20(v117,p[281],256,p[282]?v117:0);
    const int v161=Dsp::mac20(v157,p[283],256,(1)?v159:0);
    const int v162=Dsp::mac20(v158,p[285],256,(1)?v160:0);
    const int v163=Dsp::mac20(v131,p[287],256,p[288]?v131:0);
    const int v164=Dsp::mac20(v103,p[289],256,p[290]?v103:0);
    const int v165=Dsp::mac20(s[12],p[293],256,(1)?v163:0);
    const int v166=Dsp::mac20(R,p[295],256,p[296]?R:0);
    const int v167=Dsp::mac20(v158,p[297],256,(1)?v161:0);
    const int v168=Dsp::mac20(v161,p[299],256,(1)?v158:0);
    const int v169=Dsp::mac20(v166,p[303],256,(1)?v164:0);
    const int v170=Dsp::mac20(v166,p[306],256,(1)?v165:0);
    const int v171=Dsp::mac20(v165,p[310],256,(1)?v166:0);
    const int v172=(0)?Dsp::mac20(s[12],(0),16,0):s[12];
    const int v173=(0)?Dsp::mac20(v169,(0),16,v171):v171;
    const int v174=(0)?Dsp::mac20(v170,(0),16,v172):v172;
    const int v175=(0)?Dsp::mac20(v169,(0),16,v173):v173;
    const int v176=(0)?Dsp::mac20(v170,(0),16,v174):v174;
    out[0]=v167;out[1]=v170;
    const int next0=v166;
    const int next1=v171;
    const int next2=v175;
    const int next3=v165;
    const int next4=v171;
    const int next5=v172;
    const int next6=v176;
    const int next7=v166;
    const int next8=v157;
    const int next9=v172;
    const int next10=v168;
    const int next11=s[13];
    const int next12=s[14];
    const int next13=v162;
    const int next14=v169;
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
    s[12]=next12;
    s[13]=next13;
    s[14]=next14;
    return {out[0],out[1],out[2],out[3]};
}
