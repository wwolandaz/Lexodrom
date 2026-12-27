bool check_300L_studio0_1_1(const int* p){
    alignas(64) static constexpr int origin[]={
        0,0,0,1,0,1,0,0,0,1,0,1,0,0,75000,1,
        128,0,75000,1,128,0,0,0,70000,1,0,1,70000,1,0,1,
        73000,1,0,1,73000,1,0,1,0,0,0,1,0,1,74000,1,
        0,1,74000,1,0,1,0,0,0,0,0,0,0,0,1560,1,
        0,0,1560,1,0,0,0,0,0,1,0,1,0,0,0,1,
        0,1,0,0,0,1,0,1,0,4,0,5,0,5,0,4,
        0,3,0,5,0,4,0,4,0,2,0,4,0,2,0,2,
        0,0,0,0,0,0,0,0,0,1,0,1,0,0,0,1,
        0,1,0,0,0,1,0,1,0,4,0,5,0,4,0,4,
        0,3,0,3,0,3,0,4,0,3,0,3,15,0,3,15,
        0,15,0,15,0,0,11,0,0,9,0,11,0,7,0,9,
        0,5,0,7,0,4,0,5,0,3,0,4,0,3,0,3,
        14,1,0,0,3,60000,1,0,14,1,0,0,60000,1,0,0,
        12,0,0,9,0,12,0,7,0,9,0,6,0,7,0,5,
        0,6,0,4,0,5,0,3,0,4,0,3,0,3,15,0,
        3,0,15,0,14,0,1,0,14,0,1,0,0,0,0,10,
        1,0,0,0,0,1,10,1,0,0,1,0,0,0,10,0,
        0,255,1,10,0,255,1,0,255,0,0,0,255,0,0,0,
        1,0,0,1,255,1,18,9,255,1,7,18,9,0,7,17,
        1,0,0,23140,1,0,17,1,0,0,23140,1,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,0,-1,-1,-1,-1,0,0,-1,-1,-1,-1,0,0,-1,-1,
        -1,-1,-1,-1,-1,-1,0,0,-1,-1,0,-1,-1,-1,0,-1,
        -1,-1,0,-1,-1,-1,0,-1,0,0,0,-1,0,-1,-1,-1,
        0,-1,-1,-1,0,-1,0,-1,0,-1,0,0,0,0,-1,-1,
        0,-1,-1,-1,0,-1,0,0,0,-1,0,-1,0,0,0,-1,
        0,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,0,0,-1,0,-1,0,0,0,-1,0,-1,0,0,0,-1,
        0,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,-1,0,-1,-1,
        0,-1,0,-1,0,0,-1,0,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        -1,-1,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,-1,0,0,
        -1,0,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,
        0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,-1,0,
        -1,-1,-1,-1,-1,0,-1,0,-1,0,-1,0,0,-1,0,-1,
        -1,0,0,-1,-1,-1,-1,-1,0,-1,-1,-1,-1,0,-1,-1,
        -1,-1,-1,-1,0,-1,-1,0,-1,-1,0,0,-1,-1,0,-1,
        -1,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,0,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio0_1_1(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio0_1_1(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    int out[4]{};
    const int v0=Dsp::mac20(R,(0),256,(1)?R:0);
    const int v1=Dsp::mac20(L,(0),256,(1)?v0:0);
    const int v2=a[(n-p[12])&262143];
    if((1))a[(n-(75000))&262143]=v1;
    const int v3=Dsp::mac20(L,(0),256,(1)?L:0);
    const int v4=Dsp::mac20(R,(0),256,(1)?v3:0);
    const int v5=b[(n-p[13])&262143];
    if((1))b[(n-(75000))&262143]=v4;
    const int v6=(1)?v1:a[(n-(75000))&262143];
    const int v7=Dsp::mac20(v2,(128),256,(0)?v6:0);
    const int v8=a[(n-p[22])&262143];
    if((1))a[(n-(70000))&262143]=v7;
    const int v9=(1)?v4:b[(n-(75000))&262143];
    const int v10=Dsp::mac20(v5,(128),256,(0)?v9:0);
    const int v11=b[(n-p[23])&262143];
    if((1))b[(n-(70000))&262143]=v10;
    const int v12=(1)?v7:a[(n-(70000))&262143];
    const int v13=Dsp::mac20(v8,p[26],128,(1)?v12:0);
    if((1))a[(n-(73000))&262143]=v13;
    const int v14=(1)?v10:b[(n-(70000))&262143];
    const int v15=Dsp::mac20(v11,p[30],128,(1)?v14:0);
    if((1))b[(n-(73000))&262143]=v15;
    const int v16=a[(n-p[40])&262143];
    const int v17=Dsp::mac20(v13,p[34],256,(1)?v8:0);
    const int v18=Dsp::mac20(v16,p[42],128,(1)?v17:0);
    if((1))a[(n-(74000))&262143]=v18;
    const int v19=b[(n-p[41])&262143];
    const int v20=Dsp::mac20(v15,p[38],256,(1)?v11:0);
    const int v21=Dsp::mac20(v19,p[44],128,(1)?v20:0);
    if((1))b[(n-(74000))&262143]=v21;
    const int v22=Dsp::mac20(v18,p[48],256,(1)?v16:0);
    const int v23=a[(n-p[54])&262143];
    const int v24=Dsp::mac20(v23,(0),16,0);
    const int v25=p[58]?Dsp::mac20(v22,p[58],16,v24):v24;
    const int v26=a[(n-p[60])&262143];
    if((1))a[(n-(1560))&262143]=v25;
    const int v27=Dsp::mac20(v21,p[52],256,(1)?v19:0);
    const int v28=b[(n-p[56])&262143];
    const int v29=Dsp::mac20(v28,(0),16,0);
    const int v30=p[59]?Dsp::mac20(v27,p[59],16,v29):v29;
    const int v31=b[(n-p[61])&262143];
    if((1))b[(n-(1560))&262143]=v30;
    const int v32=b[(n-p[110])&262143];
    const int v33=b[(n-p[106])&262143];
    const int v34=b[(n-p[102])&262143];
    const int v35=b[(n-p[98])&262143];
    const int v36=b[(n-p[94])&262143];
    const int v37=b[(n-p[90])&262143];
    const int v38=b[(n-p[83])&262143];
    const int v39=b[(n-p[77])&262143];
    const int v40=b[(n-p[71])&262143];
    const int v41=(1)?v30:b[(n-(1560))&262143];
    const int v42=Dsp::mac20(v31,p[68],256,(0)?v41:0);
    const int v43=Dsp::mac20(v40,p[74],256,(1)?v42:0);
    const int v44=Dsp::mac20(v39,p[80],256,(1)?v43:0);
    const int v45=Dsp::mac20(v38,p[86],256,(1)?v44:0);
    const int v46=(5)?Dsp::mac20(v37,(5),16,v45):v45;
    const int v47=(4)?Dsp::mac20(v36,(4),16,v46):v46;
    const int v48=(5)?Dsp::mac20(v35,(5),16,v47):v47;
    const int v49=(4)?Dsp::mac20(v34,(4),16,v48):v48;
    const int v50=(4)?Dsp::mac20(v33,(4),16,v49):v49;
    const int v51=(2)?Dsp::mac20(v32,(2),16,v50):v50;
    const int v52=a[(n-p[152])&262143];
    const int v53=a[(n-p[148])&262143];
    const int v54=a[(n-p[144])&262143];
    const int v55=a[(n-p[140])&262143];
    const int v56=a[(n-p[136])&262143];
    const int v57=a[(n-p[130])&262143];
    const int v58=a[(n-p[124])&262143];
    const int v59=a[(n-p[118])&262143];
    const int v60=a[(n-p[112])&262143];
    const int v61=a[(n-p[108])&262143];
    const int v62=a[(n-p[104])&262143];
    const int v63=a[(n-p[100])&262143];
    const int v64=a[(n-p[96])&262143];
    const int v65=a[(n-p[92])&262143];
    const int v66=a[(n-p[88])&262143];
    const int v67=a[(n-p[82])&262143];
    const int v68=a[(n-p[76])&262143];
    const int v69=a[(n-p[70])&262143];
    const int v70=(1)?v25:a[(n-(1560))&262143];
    const int v71=Dsp::mac20(v26,p[64],256,(0)?v70:0);
    const int v72=Dsp::mac20(v69,p[72],256,(1)?v71:0);
    const int v73=Dsp::mac20(v68,p[78],256,(1)?v72:0);
    const int v74=Dsp::mac20(v67,p[84],256,(1)?v73:0);
    const int v75=(4)?Dsp::mac20(v66,(4),16,v74):v74;
    const int v76=(5)?Dsp::mac20(v65,(5),16,v75):v75;
    const int v77=(3)?Dsp::mac20(v64,(3),16,v76):v76;
    const int v78=(4)?Dsp::mac20(v63,(4),16,v77):v77;
    const int v79=(2)?Dsp::mac20(v62,(2),16,v78):v78;
    const int v80=(2)?Dsp::mac20(v61,(2),16,v79):v79;
    const int v81=Dsp::mac20(v60,p[114],256,(0)?v80:0);
    const int v82=Dsp::mac20(v59,p[120],256,(1)?v81:0);
    const int v83=Dsp::mac20(v58,p[126],256,(1)?v82:0);
    const int v84=Dsp::mac20(v57,p[132],256,(1)?v83:0);
    const int v85=(4)?Dsp::mac20(v56,(4),16,v84):v84;
    const int v86=(4)?Dsp::mac20(v55,(4),16,v85):v85;
    const int v87=(3)?Dsp::mac20(v54,(3),16,v86):v86;
    const int v88=(3)?Dsp::mac20(v53,(3),16,v87):v87;
    const int v89=(3)?Dsp::mac20(v52,(3),16,v88):v88;
    const int v90=(15)?Dsp::mac20(v51,(15),16,v89):v89;
    const int v91=a[(n-(15))&262143];
    const int v92=Dsp::mac20(v91,p[160],16,0);
    const int v93=p[162]?Dsp::mac20(v90,p[162],16,v92):v92;
    const int v94=a[(n-p[165])&262143];
    const int v95=a[(n-p[168])&262143];
    const int v96=a[(n-p[172])&262143];
    const int v97=a[(n-p[176])&262143];
    const int v98=a[(n-p[180])&262143];
    const int v99=a[(n-p[184])&262143];
    const int v100=a[(n-p[188])&262143];
    if((1))a[(n-(14))&262143]=v93;
    const int v101=(1)?v93:a[(n-(14))&262143];
    if((1))a[(n-(60000))&262143]=v93;
    const int v102=b[(n-p[157])&262143];
    const int v103=b[(n-p[154])&262143];
    const int v104=b[(n-p[150])&262143];
    const int v105=b[(n-p[146])&262143];
    const int v106=b[(n-p[142])&262143];
    const int v107=b[(n-p[138])&262143];
    const int v108=b[(n-p[131])&262143];
    const int v109=b[(n-p[125])&262143];
    const int v110=b[(n-p[119])&262143];
    const int v111=b[(n-p[113])&262143];
    const int v112=Dsp::mac20(v111,p[116],256,(0)?v51:0);
    const int v113=Dsp::mac20(v110,p[122],256,(1)?v112:0);
    const int v114=Dsp::mac20(v109,p[128],256,(1)?v113:0);
    const int v115=Dsp::mac20(v108,p[134],256,(1)?v114:0);
    const int v116=(5)?Dsp::mac20(v107,(5),16,v115):v115;
    const int v117=(4)?Dsp::mac20(v106,(4),16,v116):v116;
    const int v118=(3)?Dsp::mac20(v105,(3),16,v117):v117;
    const int v119=(4)?Dsp::mac20(v104,(4),16,v118):v118;
    const int v120=(3)?Dsp::mac20(v103,(3),16,v119):v119;
    const int v121=(3)?Dsp::mac20(v102,(3),16,v120):v120;
    const int v122=(15)?Dsp::mac20(v80,(15),16,v121):v121;
    const int v123=b[(n-(15))&262143];
    const int v124=Dsp::mac20(v123,p[164],16,0);
    const int v125=p[167]?Dsp::mac20(v122,p[167],16,v124):v124;
    const int v126=b[(n-p[170])&262143];
    const int v127=b[(n-p[174])&262143];
    const int v128=b[(n-p[178])&262143];
    const int v129=b[(n-p[182])&262143];
    const int v130=b[(n-p[186])&262143];
    const int v131=b[(n-p[190])&262143];
    const int v132=b[(n-p[195])&262143];
    if((1))b[(n-(14))&262143]=v125;
    const int v133=(1)?v125:b[(n-(14))&262143];
    if((1))b[(n-(60000))&262143]=v125;
    const int v134=Dsp::mac20(v94,(11),16,0);
    const int v135=(9)?Dsp::mac20(v95,(9),16,v134):v134;
    const int v136=(7)?Dsp::mac20(v96,(7),16,v135):v135;
    const int v137=(5)?Dsp::mac20(v97,(5),16,v136):v136;
    const int v138=(4)?Dsp::mac20(v98,(4),16,v137):v137;
    const int v139=(3)?Dsp::mac20(v99,(3),16,v138):v138;
    const int v140=(3)?Dsp::mac20(v100,(3),16,v139):v139;
    const int v141=(0)?Dsp::mac20(v101,(0),16,v140):v140;
    const int v142=Dsp::mac20(v126,(11),16,0);
    const int v143=(9)?Dsp::mac20(v127,(9),16,v142):v142;
    const int v144=(7)?Dsp::mac20(v128,(7),16,v143):v143;
    const int v145=(5)?Dsp::mac20(v129,(5),16,v144):v144;
    const int v146=(4)?Dsp::mac20(v130,(4),16,v145):v145;
    const int v147=(3)?Dsp::mac20(v131,(3),16,v146):v146;
    const int v148=(3)?Dsp::mac20(v132,(3),16,v147):v147;
    const int v149=(0)?Dsp::mac20(v133,(0),16,v148):v148;
    const int v150=a[(n-p[234])&262143];
    const int v151=a[(n-p[230])&262143];
    const int v152=a[(n-p[226])&262143];
    const int v153=a[(n-p[222])&262143];
    const int v154=a[(n-p[218])&262143];
    const int v155=a[(n-p[214])&262143];
    const int v156=a[(n-p[210])&262143];
    const int v157=a[(n-p[207])&262143];
    const int v158=Dsp::mac20(v157,(12),16,0);
    const int v159=(9)?Dsp::mac20(v156,(9),16,v158):v158;
    const int v160=(7)?Dsp::mac20(v155,(7),16,v159):v159;
    const int v161=(6)?Dsp::mac20(v154,(6),16,v160):v160;
    const int v162=(5)?Dsp::mac20(v153,(5),16,v161):v161;
    const int v163=(4)?Dsp::mac20(v152,(4),16,v162):v162;
    const int v164=(3)?Dsp::mac20(v151,(3),16,v163):v163;
    const int v165=(3)?Dsp::mac20(v150,(3),16,v164):v164;
    const int v166=(15)?Dsp::mac20(v149,(15),16,v165):v165;
    const int v167=(0)?Dsp::mac20(v141,(0),16,v166):v166;
    const int v168=a[(n-(14))&262143];
    const int v169=Dsp::mac20(v167,p[245],256,(1)?v168:0);
    const int v170=a[(n-p[247])&262143];
    const int v171=a[(n-p[251])&262143];
    if((1))a[(n-(10))&262143]=v169;
    const int v172=b[(n-p[239])&262143];
    const int v173=b[(n-p[236])&262143];
    const int v174=b[(n-p[232])&262143];
    const int v175=b[(n-p[228])&262143];
    const int v176=b[(n-p[224])&262143];
    const int v177=b[(n-p[220])&262143];
    const int v178=b[(n-p[216])&262143];
    const int v179=b[(n-p[212])&262143];
    const int v180=Dsp::mac20(v179,(12),16,0);
    const int v181=(9)?Dsp::mac20(v178,(9),16,v180):v180;
    const int v182=(7)?Dsp::mac20(v177,(7),16,v181):v181;
    const int v183=(6)?Dsp::mac20(v176,(6),16,v182):v182;
    const int v184=(5)?Dsp::mac20(v175,(5),16,v183):v183;
    const int v185=(4)?Dsp::mac20(v174,(4),16,v184):v184;
    const int v186=(3)?Dsp::mac20(v173,(3),16,v185):v185;
    const int v187=(3)?Dsp::mac20(v172,(3),16,v186):v186;
    const int v188=(15)?Dsp::mac20(v141,(15),16,v187):v187;
    const int v189=(0)?Dsp::mac20(v149,(0),16,v188):v188;
    const int v190=b[(n-(14))&262143];
    const int v191=Dsp::mac20(v189,p[249],256,(1)?v190:0);
    const int v192=b[(n-p[254])&262143];
    const int v193=b[(n-p[257])&262143];
    if((1))b[(n-(10))&262143]=v191;
    const int v194=Dsp::mac20(v192,p[258],256,(0)?v192:0);
    const int v195=Dsp::mac20(v193,(0),256,(1)?v194:0);
    const int v196=a[(n-p[279])&262143];
    const int v197=a[(n-p[276])&262143];
    const int v198=Dsp::mac20(v197,(255),256,(0)?v197:0);
    const int v199=Dsp::mac20(v196,(0),256,(1)?v198:0);
    const int v200=Dsp::mac20(v195,(255),256,(1)?v199:0);
    const int v201=a[(n-(18))&262143];
    const int v202=Dsp::mac20(v201,(9),16,0);
    const int v203=(7)?Dsp::mac20(v200,(7),16,v202):v202;
    const int v204=a[(n-p[264])&262143];
    const int v205=a[(n-(10))&262143];
    if((1))a[(n-(17))&262143]=v203;
    const int v206=(1)?v203:a[(n-(17))&262143];
    if((1))a[(n-(23140))&262143]=v203;
    const int v207=Dsp::mac20(v170,p[252],256,(0)?v170:0);
    const int v208=Dsp::mac20(v171,(0),256,(1)?v207:0);
    const int v209=b[(n-p[283])&262143];
    const int v210=b[(n-p[282])&262143];
    const int v211=Dsp::mac20(v210,(255),256,(0)?v210:0);
    const int v212=Dsp::mac20(v209,(0),256,(1)?v211:0);
    const int v213=Dsp::mac20(v208,(255),256,(1)?v212:0);
    const int v214=b[(n-(18))&262143];
    const int v215=Dsp::mac20(v214,(9),16,0);
    const int v216=(7)?Dsp::mac20(v213,(7),16,v215):v215;
    const int v217=b[(n-p[269])&262143];
    const int v218=b[(n-(10))&262143];
    if((1))b[(n-(17))&262143]=v216;
    const int v219=(1)?v216:b[(n-(17))&262143];
    if((1))b[(n-(23140))&262143]=v216;
    const int v220=Dsp::mac20(v204,(0),256,(0)?v204:0);
    const int v221=Dsp::mac20(v217,(0),256,(0)?v217:0);
    const int v222=Dsp::mac20(v205,(255),256,(1)?v220:0);
    const int v223=Dsp::mac20(v218,(255),256,(1)?v221:0);
    const int v224=(0)?Dsp::mac20(v200,(0),16,v203):v203;
    const int v225=(0)?Dsp::mac20(v206,(0),16,v224):v224;
    const int v226=(0)?Dsp::mac20(v213,(0),16,v216):v216;
    const int v227=(1)?v203:a[(n-(23140))&262143];
    const int v228=(0)?Dsp::mac20(v227,(0),16,v225):v225;
    const int v229=(0)?Dsp::mac20(v219,(0),16,v226):v226;
    const int v230=(0)?Dsp::mac20(v203,(0),16,v228):v228;
    const int v231=(1)?v216:b[(n-(23140))&262143];
    const int v232=(0)?Dsp::mac20(v231,(0),16,v229):v229;
    const int v233=(0)?Dsp::mac20(v203,(0),16,v230):v230;
    const int v234=(0)?Dsp::mac20(v216,(0),16,v232):v232;
    const int v235=(0)?Dsp::mac20(v203,(0),16,v233):v233;
    const int v236=(0)?Dsp::mac20(v216,(0),16,v234):v234;
    const int v237=(0)?Dsp::mac20(v203,(0),16,v235):v235;
    const int v238=(0)?Dsp::mac20(v216,(0),16,v236):v236;
    const int v239=(0)?Dsp::mac20(v203,(0),16,v237):v237;
    const int v240=(0)?Dsp::mac20(v216,(0),16,v238):v238;
    const int v241=(0)?Dsp::mac20(v203,(0),16,v239):v239;
    const int v242=(0)?Dsp::mac20(v216,(0),16,v240):v240;
    const int v243=(0)?Dsp::mac20(v203,(0),16,v241):v241;
    const int v244=(0)?Dsp::mac20(v216,(0),16,v242):v242;
    const int v245=(0)?Dsp::mac20(v203,(0),16,v243):v243;
    const int v246=(0)?Dsp::mac20(v216,(0),16,v244):v244;
    const int v247=(0)?Dsp::mac20(v203,(0),16,v245):v245;
    const int v248=(0)?Dsp::mac20(v216,(0),16,v246):v246;
    out[0]=v223;out[1]=v222;
    const int next0=v208;
    const int next1=v203;
    const int next2=v247;
    const int next3=v195;
    const int next4=v216;
    const int next5=v248;
    const int next6=v208;
    s[0]=next0;
    s[1]=next1;
    s[2]=next2;
    s[3]=next3;
    s[4]=next4;
    s[5]=next5;
    s[6]=next6;
    return {out[0],out[1],out[2],out[3]};
}
