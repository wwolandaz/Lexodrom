bool check_300L_studio1_6_5(const int* p){
    alignas(64) static constexpr int origin[]={
        7,0,7,0,0,5000,1,255,0,0,1,0,-255,1,0,1,
        0,1,0,0,0,1,0,1,0,1,0,1,0,1,0,0,
        0,6929,1,255,0,0,0,0,0,-255,1,49152,1,0,1,0,
        3,0,1,0,1,0,1,0,0,0,0,1,0,1,0,0,
        0,6928,1,0,0,2,1,0,0,0,0,1,0,1,2000,1,
        0,1,0,1,0,1,0,0,0,0,1,0,0,0,0,1,
        0,1,0,1,6928,11,3000,1,255,1,0,1,0,1,0,0,
        0,0,1,0,1,0,0,0,127000,1,0,0,0,0,10,1,
        0,1,0,1,0,1,0,1,0,1,0,1,0,0,0,0,
        0,0,1,0,0,1,0,1,0,1,0,1,6929,0,1,0,
        1,1000,1,255,1,0,0,0,0,0,1,0,1,0,1,0,
        6950,1,0,0,0,1,0,1,0,0,0,1,0,1,-128,0,
        0,0,8,0,0,-8,0,0,-8,5965,1,0,0,0,6,0,
        0,8,0,1,0,-8,0,0,6,0,0,-8,0,0,6,0,
        0,8,0,0,-8,0,0,8,0,0,0,0,8,0,0,6,
        0,0,-8,0,0,6,0,0,-8,0,0,8,0,0,-8,0,
        0,6,0,0,-8,0,0,6,0,0,-8,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        8,8,8,8,128,0,128,0,128,1,128,1,0,0,0,0,
        0,0,0,0,0,1,0,1,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,-1,0,0,-1,-1,-1,-1,0,-1,0,-1,-1,0,-1,
        0,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,0,
        0,-1,-1,-1,-1,0,0,0,0,-1,-1,-1,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,0,0,0,-1,0,-1,0,0,
        0,-1,-1,0,-1,-1,-1,0,0,0,0,-1,0,-1,-1,-1,
        0,-1,0,-1,0,-1,0,0,0,0,-1,0,0,0,0,-1,
        0,-1,0,-1,-1,-1,-1,-1,-1,-1,0,-1,0,-1,0,0,
        0,0,-1,0,-1,0,0,0,-1,-1,0,-1,0,0,-1,-1,
        0,-1,0,-1,0,-1,0,-1,-1,-1,0,-1,0,0,0,0,
        0,0,-1,0,0,-1,0,-1,0,-1,0,-1,-1,0,-1,0,
        -1,-1,-1,-1,-1,0,0,0,0,0,-1,0,-1,0,-1,0,
        -1,-1,0,-1,0,-1,0,-1,0,0,0,-1,0,-1,-1,-1,
        -1,0,-1,0,0,-1,0,0,-1,-1,-1,0,-1,0,-1,0,
        0,-1,0,-1,0,-1,0,0,-1,0,0,-1,0,0,-1,0,
        0,-1,0,0,-1,0,0,-1,0,-1,0,0,-1,0,0,-1,
        0,0,-1,0,0,-1,0,0,-1,0,0,-1,0,0,-1,0,
        0,-1,0,0,-1,0,0,-1,0,0,-1,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,
        0,0,0,0,0,-1,0,-1,-1,-1,-1,-1,-1,-1,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio1_6_5(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio1_6_5(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    int out[4]{};
    const int v0=(0)?Dsp::mac20(s[8],(0),16,0):s[8];
    const int v1=b[(n-p[3])&262143];
    if((1))b[(n-(5000))&262143]=v0;
    const int v2=a[(n-p[4])&262143];
    const int v3=Dsp::mac20(s[4],(7),16,0);
    const int v4=(7)?Dsp::mac20(s[9],(7),16,v3):v3;
    const int v5=Dsp::mac20(v2,p[9],128,(1)?v4:0);
    if((1))a[(n-p[14])&262143]=v5;
    const int v6=a[(n-p[19])&262143];
    const int v7=Dsp::mac20(v5,p[16],256,(1)?v2:0);
    const int v8=Dsp::mac20(v6,p[22],128,(1)?v7:0);
    if((1))a[(n-p[26])&262143]=v8;
    const int v9=b[(n-p[11])&262143];
    const int v10=(1)?v0:b[(n-(5000))&262143];
    const int v11=Dsp::mac20(v1,(255),256,(0)?v10:0);
    const int v12=Dsp::mac20(v9,(-255),256,(1)?v11:0);
    const int v13=b[(n-p[18])&262143];
    const int v14=Dsp::mac20(v13,p[20],256,(1)?v11:0);
    const int v15=Dsp::mac20(v12,p[24],256,(1)?v14:0);
    const int v16=b[(n-p[30])&262143];
    if((1))b[(n-(6929))&262143]=v15;
    const int v17=Dsp::mac20(v8,p[28],256,(1)?v6:0);
    const int v18=a[(n-p[31])&262143];
    const int v19=a[(n-p[37])&262143];
    const int v20=a[(n-p[40])&262143];
    if((1))a[(n-(49152))&262143]=v17;
    const int v21=Dsp::mac20(v18,p[32],16,0);
    const int v22=p[38]?Dsp::mac20(v19,p[38],16,v21):v21;
    const int v23=Dsp::mac20(v20,p[45],128,(1)?v22:0);
    const int v24=a[(n-(3))&262143];
    if((1))a[(n-p[51])&262143]=v23;
    const int v25=Dsp::mac20(v23,p[53],256,(1)?v20:0);
    const int v26=a[(n-p[56])&262143];
    if((1))a[(n-p[60])&262143]=v25;
    const int v27=b[(n-p[39])&262143];
    const int v28=(1)?v15:b[(n-(6929))&262143];
    const int v29=Dsp::mac20(v16,(255),256,(0)?v28:0);
    const int v30=Dsp::mac20(v27,(-255),256,(1)?v29:0);
    const int v31=b[(n-p[47])&262143];
    const int v32=Dsp::mac20(v31,p[49],256,(1)?v29:0);
    const int v33=Dsp::mac20(v30,p[58],256,(1)?v32:0);
    const int v34=b[(n-p[63])&262143];
    if((1))b[(n-(6928))&262143]=v33;
    const int v35=Dsp::mac20(v26,p[57],16,(p[55]?v25:0));
    const int v36=p[62]?Dsp::mac20(v24,p[62],16,v35):v35;
    if((1))a[(n-(2))&262143]=v36;
    const int v37=b[(n-p[72])&262143];
    const int v38=(1)?v33:b[(n-(6928))&262143];
    const int v39=Dsp::mac20(v34,p[67],256,(0)?v38:0);
    const int v40=Dsp::mac20(v37,p[74],128,(1)?v39:0);
    if((1))b[(n-(2000))&262143]=v40;
    const int v41=a[(n-p[73])&262143];
    const int v42=(1)?v36:a[(n-(2))&262143];
    const int v43=Dsp::mac20(v26,p[64],16,0);
    const int v44=p[71]?Dsp::mac20(v42,p[71],16,v43):v43;
    const int v45=Dsp::mac20(v41,p[76],128,(1)?v44:0);
    if((1))a[(n-p[82])&262143]=v45;
    const int v46=Dsp::mac20(v45,p[84],256,(1)?v41:0);
    const int v47=a[(n-p[87])&262143];
    const int v48=a[(n-p[91])&262143];
    const int v49=a[(n-p[93])&262143];
    if((1))a[(n-p[96])&262143]=v46;
    const int v50=b[(n-p[86])&262143];
    const int v51=Dsp::mac20(v40,p[80],256,(1)?v37:0);
    const int v52=Dsp::mac20(v50,p[89],128,(1)?v51:0);
    const int v53=b[(n-(6928))&262143];
    if((1))b[(n-(3000))&262143]=v52;
    const int v54=Dsp::mac20(v47,p[88],16,0);
    const int v55=p[92]?Dsp::mac20(v48,p[92],16,v54):v54;
    const int v56=Dsp::mac20(v49,p[98],128,(1)?v55:0);
    const int v57=a[(n-(11))&262143];
    if((1))a[(n-p[106])&262143]=v56;
    const int v58=Dsp::mac20(v56,p[108],256,(1)?v49:0);
    const int v59=a[(n-p[111])&262143];
    if((1))a[(n-p[115])&262143]=v58;
    const int v60=b[(n-p[110])&262143];
    const int v61=Dsp::mac20(v52,p[94],256,(1)?v50:0);
    const int v62=Dsp::mac20(v53,(255),256,(1)?v61:0);
    const int v63=Dsp::mac20(v60,p[113],256,(1)?v62:0);
    const int v64=b[(n-p[118])&262143];
    if((1))b[(n-(127000))&262143]=v63;
    const int v65=Dsp::mac20(v59,p[112],16,0);
    const int v66=Dsp::mac20(v57,p[117],16,0);
    const int v67=p[119]?Dsp::mac20(v65,p[119],16,v66):v66;
    const int v68=a[(n-p[124])&262143];
    if((1))a[(n-(10))&262143]=v67;
    const int v69=(1)?v67:a[(n-(10))&262143];
    const int v70=Dsp::mac20(v68,p[128],128,(1)?v69:0);
    if((1))a[(n-p[132])&262143]=v70;
    const int v71=b[(n-p[125])&262143];
    const int v72=(1)?v63:b[(n-(127000))&262143];
    const int v73=Dsp::mac20(v64,p[122],256,(0)?v72:0);
    const int v74=Dsp::mac20(v71,p[130],128,(1)?v73:0);
    if((1))b[(n-(0))&262143]=v74;
    const int v75=Dsp::mac20(v70,p[134],256,(1)?v68:0);
    const int v76=a[(n-p[140])&262143];
    const int v77=a[(n-p[143])&262143];
    const int v78=a[(n-p[147])&262143];
    if((1))a[(n-p[148])&262143]=v75;
    if((1))a[(n-p[154])&262143]=v75;
    const int v79=Dsp::mac20(v76,p[141],16,0);
    const int v80=p[144]?Dsp::mac20(v77,p[144],16,v79):v79;
    const int v81=Dsp::mac20(v78,p[150],128,(1)?v80:0);
    if((1))a[(n-p[157])&262143]=v81;
    const int v82=b[(n-p[142])&262143];
    const int v83=Dsp::mac20(v74,p[138],256,(1)?v71:0);
    const int v84=Dsp::mac20(v82,p[145],128,(1)?v83:0);
    const int v85=b[(n-(6929))&262143];
    if((1))b[(n-(1000))&262143]=v84;
    const int v86=Dsp::mac20(v81,p[159],256,(1)?v78:0);
    const int v87=a[(n-p[165])&262143];
    const int v88=a[(n-p[168])&262143];
    if((1))a[(n-p[171])&262143]=v86;
    const int v89=b[(n-p[167])&262143];
    const int v90=Dsp::mac20(v84,p[152],256,(1)?v82:0);
    const int v91=Dsp::mac20(v85,(255),256,(1)?v90:0);
    const int v92=Dsp::mac20(v89,p[169],256,(1)?v91:0);
    const int v93=b[(n-p[175])&262143];
    if((1))b[(n-(6950))&262143]=v92;
    const int v94=Dsp::mac20(v87,p[166],16,0);
    const int v95=Dsp::mac20(v88,p[173],128,(1)?v94:0);
    if((1))a[(n-p[180])&262143]=v95;
    const int v96=Dsp::mac20(v95,p[182],256,(1)?v88:0);
    const int v97=a[(n-p[185])&262143];
    if((1))a[(n-p[188])&262143]=v96;
    const int v98=(0)?Dsp::mac20(s[10],(0),16,0):s[10];
    const int v99=(1)?v92:b[(n-(6950))&262143];
    const int v100=b[(n-p[184])&262143];
    const int v101=b[(n-p[198])&262143];
    if((1))b[(n-(5965))&262143]=v98;
    const int v102=Dsp::mac20(v93,p[178],256,(0)?v99:0);
    const int v103=Dsp::mac20(v100,p[186],256,(1)?v102:0);
    const int v104=(1)?v96:a[(n-p[188])&262143];
    const int v105=Dsp::mac20(v97,(-128),256,(0)?v104:0);
    const int v106=a[(n-p[193])&262143];
    const int v107=(8)?Dsp::mac20(v106,(8),16,v105):v105;
    const int v108=a[(n-p[196])&262143];
    const int v109=(-8)?Dsp::mac20(v108,(-8),16,v107):v107;
    const int v110=a[(n-p[199])&262143];
    const int v111=(-8)?Dsp::mac20(v110,(-8),16,v109):v109;
    const int v112=(1)?v98:b[(n-(5965))&262143];
    const int v113=Dsp::mac20(v101,p[203],256,(0)?v112:0);
    const int v114=a[(n-p[205])&262143];
    const int v115=(6)?Dsp::mac20(v114,(6),16,v111):v111;
    const int v116=b[(n-p[207])&262143];
    const int v117=a[(n-p[208])&262143];
    const int v118=(8)?Dsp::mac20(v117,(8),16,v115):v115;
    const int v119=Dsp::mac20(v116,p[210],256,(1)?v113:0);
    const int v120=a[(n-p[212])&262143];
    const int v121=(-8)?Dsp::mac20(v120,(-8),16,v118):v118;
    const int v122=a[(n-p[215])&262143];
    const int v123=(6)?Dsp::mac20(v122,(6),16,v121):v121;
    const int v124=a[(n-p[218])&262143];
    const int v125=(-8)?Dsp::mac20(v124,(-8),16,v123):v123;
    const int v126=a[(n-p[221])&262143];
    const int v127=(6)?Dsp::mac20(v126,(6),16,v125):v125;
    const int v128=a[(n-p[224])&262143];
    const int v129=(8)?Dsp::mac20(v128,(8),16,v127):v127;
    const int v130=a[(n-p[227])&262143];
    const int v131=(-8)?Dsp::mac20(v130,(-8),16,v129):v129;
    const int v132=a[(n-p[230])&262143];
    const int v133=Dsp::mac20(v132,(8),16,0);
    const int v134=(0)?Dsp::mac20(v132,(0),16,v133):v133;
    const int v135=a[(n-p[235])&262143];
    const int v136=(8)?Dsp::mac20(v135,(8),16,v134):v134;
    const int v137=a[(n-p[238])&262143];
    const int v138=(6)?Dsp::mac20(v137,(6),16,v136):v136;
    const int v139=a[(n-p[241])&262143];
    const int v140=(-8)?Dsp::mac20(v139,(-8),16,v138):v138;
    const int v141=a[(n-p[244])&262143];
    const int v142=(6)?Dsp::mac20(v141,(6),16,v140):v140;
    const int v143=a[(n-p[247])&262143];
    const int v144=(-8)?Dsp::mac20(v143,(-8),16,v142):v142;
    const int v145=a[(n-p[250])&262143];
    const int v146=(8)?Dsp::mac20(v145,(8),16,v144):v144;
    const int v147=a[(n-p[253])&262143];
    const int v148=(-8)?Dsp::mac20(v147,(-8),16,v146):v146;
    const int v149=a[(n-p[256])&262143];
    const int v150=(6)?Dsp::mac20(v149,(6),16,v148):v148;
    const int v151=a[(n-p[259])&262143];
    const int v152=(-8)?Dsp::mac20(v151,(-8),16,v150):v150;
    const int v153=a[(n-p[262])&262143];
    const int v154=(6)?Dsp::mac20(v153,(6),16,v152):v152;
    const int v155=a[(n-p[265])&262143];
    const int v156=(-8)?Dsp::mac20(v155,(-8),16,v154):v154;
    const int v157=Dsp::mac20(L,p[278],256,p[279]?L:0);
    const int v158=Dsp::mac20(R,p[280],256,p[281]?R:0);
    const int v159=Dsp::mac20(R,p[284],256,p[285]?R:0);
    const int v160=Dsp::mac20(L,p[286],256,p[287]?L:0);
    const int v161=(8)?Dsp::mac20(v157,(8),16,v159):v159;
    const int v162=(8)?Dsp::mac20(v158,(8),16,v160):v160;
    const int v163=(8)?Dsp::mac20(v157,(8),16,v161):v161;
    const int v164=(8)?Dsp::mac20(v158,(8),16,v162):v162;
    const int v165=Dsp::mac20(v131,(128),256,(0)?v131:0);
    const int v166=Dsp::mac20(v103,(128),256,(0)?v103:0);
    const int v167=Dsp::mac20(v156,(128),256,(1)?v165:0);
    const int v168=Dsp::mac20(v119,(128),256,(1)?v166:0);
    const int v169=(0)?Dsp::mac20(s[11],(0),16,0):s[11];
    const int v170=(0)?Dsp::mac20(s[0],(0),16,0):s[0];
    const int v171=Dsp::mac20(v163,p[302],256,p[303]?v163:0);
    const int v172=Dsp::mac20(v164,p[304],256,p[305]?v164:0);
    const int v173=Dsp::mac20(v167,p[308],256,(1)?v171:0);
    const int v174=Dsp::mac20(v168,p[310],256,(1)?v172:0);
    const int v175=(0)?Dsp::mac20(v169,(0),16,v173):v173;
    const int v176=(0)?Dsp::mac20(v170,(0),16,v174):v174;
    const int v177=(0)?Dsp::mac20(v173,(0),16,v175):v175;
    const int v178=(0)?Dsp::mac20(v174,(0),16,v176):v176;
    const int v179=(0)?Dsp::mac20(v173,(0),16,v177):v177;
    const int v180=(0)?Dsp::mac20(v174,(0),16,v178):v178;
    out[0]=v170;out[1]=v169;
    const int next0=v173;
    const int next1=v173;
    const int next2=v179;
    const int next3=v167;
    const int next4=v163;
    const int next5=v174;
    const int next6=v180;
    const int next7=v168;
    const int next8=v164;
    const int next9=v163;
    const int next10=v164;
    const int next11=v174;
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
