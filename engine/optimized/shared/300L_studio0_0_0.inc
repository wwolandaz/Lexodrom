bool check_300L_studio0_0_0(const int* p){
    alignas(64) static constexpr int origin[]={
        0,0,0,1,0,1,0,0,0,0,1,0,0,1,0,0,
        58000,1,0,1,58000,1,0,1,11,11,0,0,125000,1,0,1,
        125000,1,0,1,100,1,0,1,100,1,0,1,0,0,0,1,
        0,1,700,1,0,1,700,1,0,1,0,0,0,0,15,15,
        0,0,60000,1,0,1,60000,1,0,1,0,0,0,0,7,0,
        7,0,0,0,0,0,6,1,64,1,6,1,64,1,2000,1,
        -128,1,2000,1,-128,1,0,0,0,0,0,0,0,0,0,1,
        0,1,0,1,0,1,0,0,0,0,0,0,22001,0,1,22001,
        0,1,22000,1,22000,1,22001,1,0,1,22001,1,0,1,0,0,
        22000,0,1,22000,0,1,0,0,0,0,22000,1,0,1,22000,1,
        0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,1,
        0,1,9,0,9,0,0,0,0,0,5,0,5,0,0,0,
        0,0,4,1,64,1,4,1,64,1,12000,1,-128,1,12000,1,
        -128,1,9,9,0,0,0,0,0,1,0,1,0,1,0,1,
        0,0,8,1,0,0,8,1,0,0,0,0,0,1,0,1,
        0,0,8,0,1,0,8,0,0,6,0,1,0,8,0,6,
        0,6,0,8,0,0,6,0,0,0,0,0,0,0,1,0,
        0,6,0,1,0,0,6,0,1,0,8,0,0,6,0,1,
        0,8,0,8,0,8,0,8,0,6,0,6,8,8,8,8,
        0,0,0,0,0,0,0,0,0,0,0,0,0,1,0,1,
        0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,0,
        11,11,0,1,0,1,58000,0,58000,0,10,1,10,1,0,0,
        0,0,60000,255,1,60000,255,1,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,0,-1,-1,-1,-1,0,0,0,-1,-1,0,-1,-1,0,0,
        -1,-1,0,-1,-1,-1,0,-1,-1,-1,0,0,-1,-1,0,-1,
        -1,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,0,0,0,-1,
        0,-1,-1,-1,0,-1,-1,-1,0,-1,0,-1,0,-1,-1,-1,
        0,0,-1,-1,0,-1,-1,-1,0,-1,0,0,0,0,-1,0,
        -1,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,0,0,0,0,-1,0,0,-1,0,-1,
        0,-1,-1,-1,-1,-1,0,0,0,0,0,0,-1,0,-1,-1,
        0,-1,-1,-1,-1,-1,-1,-1,0,-1,-1,-1,0,-1,0,0,
        -1,0,-1,-1,0,-1,0,0,0,0,-1,-1,0,-1,-1,-1,
        0,-1,0,0,0,0,-1,0,0,-1,0,0,0,0,-1,-1,
        -1,-1,-1,0,-1,0,0,0,0,0,-1,0,-1,0,0,0,
        0,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,0,-1,-1,0,-1,-1,-1,0,-1,0,0,0,-1,0,-1,
        0,0,-1,0,-1,0,-1,0,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,0,-1,0,-1,0,0,0,-1,0,-1,0,
        0,-1,0,-1,0,0,-1,0,-1,0,-1,0,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,-1,-1,-1,-1,
        0,0,0,0,0,0,0,0,-1,0,0,-1,-1,-1,-1,-1,
        0,0,0,0,0,0,0,0,0,-1,0,-1,0,0,0,0,
        -1,-1,0,-1,0,-1,-1,0,-1,0,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,0,0,0,0,0,0,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio0_0_0(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio0_0_0(d.p))std::abort();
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
    const int v6=Dsp::mac20(v2,p[18],256,(1)?s[7]:0);
    const int v7=(1)?v1:a[(n-(58000))&262143];
    const int v8=a[(n-p[26])&262143];
    if((1))a[(n-(125000))&262143]=v6;
    const int v9=Dsp::mac20(v5,p[22],256,(1)?s[8]:0);
    const int v10=(1)?v4:b[(n-(58000))&262143];
    const int v11=b[(n-p[27])&262143];
    if((1))b[(n-(125000))&262143]=v9;
    const int v12=Dsp::mac20(v7,(11),16,0);
    const int v13=Dsp::mac20(v8,p[30],128,(1)?v12:0);
    if((1))a[(n-(100))&262143]=v13;
    const int v14=Dsp::mac20(v10,(11),16,0);
    const int v15=Dsp::mac20(v11,p[34],128,(1)?v14:0);
    if((1))b[(n-(100))&262143]=v15;
    const int v16=a[(n-p[44])&262143];
    const int v17=Dsp::mac20(v13,p[38],256,(1)?v8:0);
    const int v18=Dsp::mac20(v16,p[46],128,(1)?v17:0);
    if((1))a[(n-(700))&262143]=v18;
    const int v19=b[(n-p[45])&262143];
    const int v20=Dsp::mac20(v15,p[42],256,(1)?v11:0);
    const int v21=Dsp::mac20(v19,p[48],128,(1)?v20:0);
    if((1))b[(n-(700))&262143]=v21;
    const int v22=Dsp::mac20(v18,p[52],256,(1)?v16:0);
    const int v23=a[(n-p[58])&262143];
    const int v24=Dsp::mac20(v23,(0),16,0);
    const int v25=(15)?Dsp::mac20(v22,(15),16,v24):v24;
    const int v26=a[(n-p[64])&262143];
    if((1))a[(n-(60000))&262143]=v25;
    const int v27=Dsp::mac20(v21,p[56],256,(1)?v19:0);
    const int v28=b[(n-p[60])&262143];
    const int v29=Dsp::mac20(v28,(0),16,0);
    const int v30=(15)?Dsp::mac20(v27,(15),16,v29):v29;
    const int v31=b[(n-p[65])&262143];
    if((1))b[(n-(60000))&262143]=v30;
    const int v32=a[(n-p[74])&262143];
    const int v33=Dsp::mac20(v26,p[68],256,(1)?s[9]:0);
    const int v34=p[75]?Dsp::mac20(v32,p[75],16,v33):v33;
    const int v35=a[(n-(7))&262143];
    const int v36=Dsp::mac20(v35,p[79],16,0);
    const int v37=p[82]?Dsp::mac20(v34,p[82],16,v36):v36;
    const int v38=a[(n-p[84])&262143];
    if((1))a[(n-(6))&262143]=v37;
    const int v39=b[(n-p[76])&262143];
    const int v40=Dsp::mac20(v31,p[72],256,(1)?s[0]:0);
    const int v41=p[77]?Dsp::mac20(v39,p[77],16,v40):v40;
    const int v42=b[(n-(7))&262143];
    const int v43=Dsp::mac20(v42,p[81],16,0);
    const int v44=p[83]?Dsp::mac20(v41,p[83],16,v43):v43;
    const int v45=b[(n-p[85])&262143];
    if((1))b[(n-(6))&262143]=v44;
    const int v46=(1)?v37:a[(n-(6))&262143];
    const int v47=Dsp::mac20(v38,(64),128,(1)?v46:0);
    if((1))a[(n-(2000))&262143]=v47;
    const int v48=(1)?v44:b[(n-(6))&262143];
    const int v49=Dsp::mac20(v45,(64),128,(1)?v48:0);
    if((1))b[(n-(2000))&262143]=v49;
    const int v50=Dsp::mac20(v47,(-128),256,(1)?v38:0);
    const int v51=a[(n-p[102])&262143];
    const int v52=a[(n-p[104])&262143];
    if((1))a[(n-p[110])&262143]=v50;
    const int v53=Dsp::mac20(v49,(-128),256,(1)?v45:0);
    const int v54=b[(n-p[103])&262143];
    const int v55=b[(n-p[107])&262143];
    if((1))b[(n-p[112])&262143]=v53;
    const int v56=a[(n-p[118])&262143];
    const int v57=Dsp::mac20(v51,p[105],256,(0)?v51:0);
    const int v58=Dsp::mac20(v52,(0),256,(1)?v57:0);
    const int v59=p[119]?Dsp::mac20(v56,p[119],16,v58):v58;
    const int v60=a[(n-p[122])&262143];
    const int v61=a[(n-(22001))&262143];
    if((1))a[(n-(22000))&262143]=v59;
    const int v62=b[(n-p[120])&262143];
    const int v63=Dsp::mac20(v54,p[108],256,(0)?v54:0);
    const int v64=Dsp::mac20(v55,(0),256,(1)?v63:0);
    const int v65=p[121]?Dsp::mac20(v62,p[121],16,v64):v64;
    const int v66=b[(n-p[123])&262143];
    const int v67=b[(n-(22001))&262143];
    if((1))b[(n-(22000))&262143]=v65;
    const int v68=Dsp::mac20(v60,p[125],128,(1)?v61:0);
    if((1))a[(n-(22001))&262143]=v68;
    const int v69=Dsp::mac20(v66,p[128],128,(1)?v67:0);
    if((1))b[(n-(22001))&262143]=v69;
    const int v70=Dsp::mac20(v68,p[136],256,(1)?v60:0);
    const int v71=Dsp::mac20(v69,p[140],256,(1)?v66:0);
    // The two moving all-pass sections can land on the same address.
    // Keep the fixed inputs as they were before either store. Publish
    // the first return before the second tap reads it: at zero spacing
    // the cascade uses this frame's output, not a second copy of its input.
    const int v72=a[(n-(22000))&262143];
    if(p[151])a[(n-p[150])&262143]=v70;
    const int v73=b[(n-(22000))&262143];
    if(p[153])b[(n-p[152])&262143]=v71;
    const int v74=a[(n-p[142])&262143];
    const int v75=Dsp::mac20(v74,p[145],128,(1)?v72:0);
    if((1))a[(n-(22000))&262143]=v75;
    const int v76=b[(n-p[143])&262143];
    const int v77=Dsp::mac20(v76,p[148],128,(1)?v73:0);
    if((1))b[(n-(22000))&262143]=v77;
    const int v78=Dsp::mac20(v75,p[156],256,(1)?v74:0);
    const int v79=a[(n-p[162])&262143];
    const int v80=a[(n-p[164])&262143];
    if(p[171])a[(n-p[170])&262143]=v78;
    const int v81=Dsp::mac20(v77,p[160],256,(1)?v76:0);
    const int v82=b[(n-p[163])&262143];
    const int v83=b[(n-p[167])&262143];
    if(p[173])b[(n-p[172])&262143]=v81;
    const int v84=a[(n-p[182])&262143];
    const int v85=a[(n-(9))&262143];
    const int v86=Dsp::mac20(v79,p[165],256,(0)?v79:0);
    const int v87=Dsp::mac20(v80,(0),256,(1)?v86:0);
    const int v88=p[179]?Dsp::mac20(v85,p[179],16,v87):v87;
    const int v89=p[183]?Dsp::mac20(v84,p[183],16,v88):v88;
    const int v90=a[(n-(5))&262143];
    const int v91=Dsp::mac20(v90,p[187],16,0);
    const int v92=p[190]?Dsp::mac20(v89,p[190],16,v91):v91;
    const int v93=a[(n-p[192])&262143];
    if((1))a[(n-(4))&262143]=v92;
    const int v94=b[(n-p[184])&262143];
    const int v95=b[(n-(9))&262143];
    const int v96=Dsp::mac20(v82,p[168],256,(0)?v82:0);
    const int v97=Dsp::mac20(v83,(0),256,(1)?v96:0);
    const int v98=p[181]?Dsp::mac20(v95,p[181],16,v97):v97;
    const int v99=p[185]?Dsp::mac20(v94,p[185],16,v98):v98;
    const int v100=b[(n-(5))&262143];
    const int v101=Dsp::mac20(v100,p[189],16,0);
    const int v102=p[191]?Dsp::mac20(v99,p[191],16,v101):v101;
    const int v103=b[(n-p[193])&262143];
    if((1))b[(n-(4))&262143]=v102;
    const int v104=(1)?v92:a[(n-(4))&262143];
    const int v105=Dsp::mac20(v93,(64),128,(1)?v104:0);
    if((1))a[(n-(12000))&262143]=v105;
    const int v106=(1)?v102:b[(n-(4))&262143];
    const int v107=Dsp::mac20(v103,(64),128,(1)?v106:0);
    if((1))b[(n-(12000))&262143]=v107;
    const int v108=Dsp::mac20(v105,(-128),256,(1)?v93:0);
    const int v109=a[(n-(9))&262143];
    if((1))a[(n-p[216])&262143]=v108;
    const int v110=Dsp::mac20(v107,(-128),256,(1)?v103:0);
    const int v111=b[(n-(9))&262143];
    if((1))b[(n-p[218])&262143]=v110;
    const int v112=Dsp::mac20(v109,p[212],256,(0)?v108:0);
    const int v113=Dsp::mac20(v80,p[220],256,(1)?v112:0);
    const int v114=a[(n-p[224])&262143];
    if((1))a[(n-(8))&262143]=v113;
    const int v115=Dsp::mac20(v111,p[214],256,(0)?v110:0);
    const int v116=Dsp::mac20(v83,p[222],256,(1)?v115:0);
    const int v117=b[(n-p[225])&262143];
    if((1))b[(n-(8))&262143]=v116;
    const int v118=a[(n-(11))&262143];
    const int v119=a[(n-p[304])&262143];
    const int v120=b[(n-p[256])&262143];
    const int v121=b[(n-p[252])&262143];
    const int v122=b[(n-p[248])&262143];
    const int v123=b[(n-p[245])&262143];
    const int v124=b[(n-p[241])&262143];
    const int v125=b[(n-p[235])&262143];
    const int v126=(1)?v116:b[(n-(8))&262143];
    const int v127=Dsp::mac20(v117,p[232],256,(0)?v126:0);
    const int v128=Dsp::mac20(v125,p[238],256,(1)?v127:0);
    const int v129=(8)?Dsp::mac20(v124,(8),16,v128):v128;
    const int v130=(8)?Dsp::mac20(v123,(8),16,v129):v129;
    const int v131=(6)?Dsp::mac20(v122,(6),16,v130):v130;
    const int v132=(8)?Dsp::mac20(v121,(8),16,v131):v131;
    const int v133=(6)?Dsp::mac20(v120,(6),16,v132):v132;
    const int v134=a[(n-p[296])&262143];
    const int v135=a[(n-p[292])&262143];
    const int v136=a[(n-p[288])&262143];
    const int v137=a[(n-p[284])&262143];
    const int v138=a[(n-p[281])&262143];
    const int v139=a[(n-p[277])&262143];
    const int v140=a[(n-p[271])&262143];
    const int v141=a[(n-p[265])&262143];
    const int v142=a[(n-p[261])&262143];
    const int v143=a[(n-p[258])&262143];
    const int v144=a[(n-p[254])&262143];
    const int v145=a[(n-p[247])&262143];
    const int v146=a[(n-p[240])&262143];
    const int v147=a[(n-p[234])&262143];
    const int v148=(1)?v113:a[(n-(8))&262143];
    const int v149=Dsp::mac20(v114,p[228],256,(0)?v148:0);
    const int v150=Dsp::mac20(v147,p[236],256,(1)?v149:0);
    const int v151=Dsp::mac20(v146,p[243],256,(1)?v150:0);
    const int v152=Dsp::mac20(v145,p[250],256,(1)?v151:0);
    const int v153=(6)?Dsp::mac20(v144,(6),16,v152):v152;
    const int v154=(8)?Dsp::mac20(v143,(8),16,v153):v153;
    const int v155=(6)?Dsp::mac20(v142,(6),16,v154):v154;
    const int v156=Dsp::mac20(v141,p[267],256,(0)?v155:0);
    const int v157=Dsp::mac20(v140,p[274],256,(1)?v156:0);
    const int v158=(6)?Dsp::mac20(v139,(6),16,v157):v157;
    const int v159=(8)?Dsp::mac20(v138,(8),16,v158):v158;
    const int v160=(6)?Dsp::mac20(v137,(6),16,v159):v159;
    const int v161=(8)?Dsp::mac20(v136,(8),16,v160):v160;
    const int v162=(8)?Dsp::mac20(v135,(8),16,v161):v161;
    const int v163=(6)?Dsp::mac20(v134,(6),16,v162):v162;
    const int v164=(8)?Dsp::mac20(v133,(8),16,v163):v163;
    const int v165=(8)?Dsp::mac20(v133,(8),16,v164):v164;
    const int v166=p[305]?Dsp::mac20(v119,p[305],16,v165):v165;
    const int v167=a[(n-p[324])&262143];
    const int v168=a[(n-p[320])&262143];
    const int v169=Dsp::mac20(v168,p[321],16,0);
    const int v170=p[325]?Dsp::mac20(v167,p[325],16,v169):v169;
    const int v171=Dsp::mac20(v166,p[328],128,(1)?v170:0);
    const int v172=Dsp::mac20(v171,p[332],256,p[333]?v171:0);
    const int v173=Dsp::mac20(v118,p[338],256,(1)?v172:0);
    const int v174=a[(n-p[308])&262143];
    const int v175=a[(n-p[310])&262143];
    const int v176=a[(n-(58000))&262143];
    if((1))a[(n-(10))&262143]=v173;
    const int v177=b[(n-(11))&262143];
    const int v178=b[(n-p[306])&262143];
    const int v179=b[(n-p[298])&262143];
    const int v180=b[(n-p[294])&262143];
    const int v181=b[(n-p[290])&262143];
    const int v182=b[(n-p[283])&262143];
    const int v183=b[(n-p[276])&262143];
    const int v184=b[(n-p[272])&262143];
    const int v185=b[(n-p[266])&262143];
    const int v186=b[(n-p[260])&262143];
    const int v187=Dsp::mac20(v186,p[263],256,(0)?v133:0);
    const int v188=Dsp::mac20(v185,p[269],256,(1)?v187:0);
    const int v189=(6)?Dsp::mac20(v184,(6),16,v188):v188;
    const int v190=Dsp::mac20(v183,p[279],256,(1)?v189:0);
    const int v191=Dsp::mac20(v182,p[286],256,(1)?v190:0);
    const int v192=(8)?Dsp::mac20(v181,(8),16,v191):v191;
    const int v193=(8)?Dsp::mac20(v180,(8),16,v192):v192;
    const int v194=(6)?Dsp::mac20(v179,(6),16,v193):v193;
    const int v195=(8)?Dsp::mac20(v155,(8),16,v194):v194;
    const int v196=(8)?Dsp::mac20(v155,(8),16,v195):v195;
    const int v197=p[307]?Dsp::mac20(v178,p[307],16,v196):v196;
    const int v198=b[(n-p[326])&262143];
    const int v199=b[(n-p[322])&262143];
    const int v200=Dsp::mac20(v199,p[323],16,0);
    const int v201=p[327]?Dsp::mac20(v198,p[327],16,v200):v200;
    const int v202=Dsp::mac20(v197,p[330],128,(1)?v201:0);
    const int v203=Dsp::mac20(v202,p[334],256,p[335]?v202:0);
    const int v204=Dsp::mac20(v177,p[340],256,(1)?v203:0);
    const int v205=b[(n-p[309])&262143];
    const int v206=b[(n-p[313])&262143];
    const int v207=b[(n-(58000))&262143];
    if((1))b[(n-(10))&262143]=v204;
    const int v208=Dsp::mac20(v174,p[311],256,(0)?v174:0);
    const int v209=Dsp::mac20(v205,p[314],256,(0)?v205:0);
    const int v210=Dsp::mac20(v175,(0),256,(1)?v208:0);
    const int v211=Dsp::mac20(v206,(0),256,(1)?v209:0);
    const int v212=p[343]?Dsp::mac20(v171,p[343],16,v173):v173;
    const int v213=p[345]?Dsp::mac20(v202,p[345],16,v204):v204;
    const int v214=Dsp::mac20(v176,(0),256,(0)?v176:0);
    const int v215=Dsp::mac20(v207,(0),256,(0)?v207:0);
    const int v216=a[(n-(60000))&262143];
    const int v217=Dsp::mac20(v212,(255),256,(1)?v214:0);
    const int v218=b[(n-(60000))&262143];
    const int v219=Dsp::mac20(v213,(255),256,(1)?v215:0);
    out[0]=s[5];out[1]=s[2];
    const int next0=v210;
    const int next1=v212;
    const int next2=v217;
    const int next3=v212;
    const int next4=v213;
    const int next5=v219;
    const int next6=v213;
    const int next7=v216;
    const int next8=v218;
    const int next9=v211;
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
    return {out[0],out[1],out[2],out[3]};
}
