Stereo kernel_480L_random_hall(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_random_hall(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        -1024,0,-1024,-1024,267,-1024,0,-1024,266,1,-1024,0,-1024,266,1,0,
        1,-1024,-1024,0,0,1,0,1,-1024,0,-1024,0,0,1,-1024,0,
        -1024,0,8,0,-1024,0,8,0,6,0,-1024,0,8,0,6,0,
        -1024,0,-1024,0,6,0,8,0,-1024,0,6,0,-1024,0,-1024,0,
        6,0,-1024,0,-1024,0,-1024,0,6,0,-1024,0,8,0,8,0,
        6,0,8,8,0,8,8,8,0,8,6,0,8,0,-1024,0,
        6,0,-1024,262,-1024,0,-1024,262,-1024,-1024,-1024,264,-1024,261,1,-1024,
        -1024,261,1,-1024,264,-1024,-1024,0,0,-1024,-1024,263,1,263,1,0,
        1,-1024,0,-1024,0,45760,1,-1024,40960,1,-1024,0,270,1,40960,1,
        -1024,0,-1024,0,270,1,-1024,-1024,0,1,0,1,-1024,-1024,0,45760,
        1,-1024,0,-1024,0,-1024,257,-1024,0,-1024,-1024,257,-1024,0,-1024,256,
        1,-1024,0,-1024,256,1,0,1,-1024,-1024,0,0,1,0,1,-1024,
        0,-1024,0,0,1,-1024,0,-1024,0,0,-1024,0,-1024,0,1,0,
        0,1,-1024,0,1,-1024,0,0,1,0,-1024,0,-1024,0,0,0,
        0,1,-1024,0,0,-1024,0,0,1,259,-1024,259,-1024,0,0,0,
        -1024,0,0,-1024,-1024,-1024,258,1,-1024,0,-1024,258,1,-1024,266,0,
    };
    alignas(64) static constexpr int mask[]={
        -2048,0,-2048,-2048,-1,-2048,0,-2048,-1,-1,-2048,0,-2048,-1,-1,0,
        -1,-2048,-2048,0,0,-1,0,-1,-2048,0,-2048,0,0,-1,-2048,0,
        -2048,0,-1,0,-2048,0,-1,0,-1,0,-2048,0,-1,0,-1,0,
        -2048,0,-2048,0,-1,0,-1,0,-2048,0,-1,0,-2048,0,-2048,0,
        -1,0,-2048,0,-2048,0,-2048,0,-1,0,-2048,0,-1,0,-1,0,
        -1,0,-1,-1,0,-1,-1,-1,0,-1,-1,0,-1,0,-2048,0,
        -1,0,-2048,-1,-2048,0,-2048,-1,-2048,-2048,-2048,-1,-2048,-1,-1,-2048,
        -2048,-1,-1,-2048,-1,-2048,-2048,0,0,-2048,-2048,-1,-1,-1,-1,0,
        -1,-2048,0,-2048,0,-1,-1,-2048,-1,-1,-2048,0,-1,-1,-1,-1,
        -2048,0,-2048,0,-1,-1,-2048,-2048,0,-1,0,-1,-2048,-2048,0,-1,
        -1,-2048,0,-2048,0,-2048,-1,-2048,0,-2048,-2048,-1,-2048,0,-2048,-1,
        -1,-2048,0,-2048,-1,-1,0,-1,-2048,-2048,0,0,-1,0,-1,-2048,
        0,-2048,0,0,-1,-2048,0,-2048,0,0,-2048,0,-2048,0,-1,0,
        0,-1,-2048,0,-1,-2048,0,0,-1,0,-2048,0,-2048,0,0,0,
        0,-1,-2048,0,0,-2048,0,0,-1,-1,-2048,-1,-2048,0,0,0,
        -2048,0,0,-2048,-2048,-2048,-1,-1,-2048,0,-2048,-1,-1,-2048,-1,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_random_hall",d.p,origin,mask,255);
#endif
        return kernel_480L_random_hall(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    const int v0=fast422::mac18(d.s[3],d.p[2],(16),(0));
    const int v1=fast422::mac18(d.s[2],d.p[5],(16),v0);
    const int v2=b[(n-d.p[6])&65535];
    if((1))b[(n-(266))&65535]=v1;
    const int v3=a[(n-d.p[1])&65535];
    const int v4=fast422::mac18(d.s[1],d.p[0],(16),d.s[0]);
    const int v5=fast422::mac18(v3,d.p[3],(16),v4);
    const int v6=a[(n-(267))&65535];
    const int v7=fast422::mac18(v6,d.p[7],(16),(0));
    const int v8=fast422::mac18(v5,d.p[10],(16),v7);
    const int v9=a[(n-d.p[11])&65535];
    if((1))a[(n-(266))&65535]=v8;
    const int v10=fast422::mac18(v2,d.p[12],(128),v1);
    if((1))b[(n-d.p[15])&65535]=v10;
    const int v11=fast422::mac18(v9,d.p[17],(128),v8);
    if((1))a[(n-d.p[20])&65535]=v11;
    const int v12=fast422::mac18(v10,d.p[18],(256),v2);
    const int v13=b[(n-d.p[19])&65535];
    if((1))b[(n-d.p[22])&65535]=v12;
    const int v14=fast422::mac18(v11,d.p[24],(256),v9);
    const int v15=a[(n-d.p[25])&65535];
    if((1))a[(n-d.p[28])&65535]=v14;
    const int v16=b[(n-d.p[95])&65535];
    const int v17=b[(n-d.p[91])&65535];
    const int v18=b[(n-d.p[88])&65535];
    const int v19=a[(n-d.p[59])&65535];
    const int v20=a[(n-d.p[55])&65535];
    const int v21=a[(n-d.p[53])&65535];
    const int v22=a[(n-d.p[49])&65535];
    const int v23=a[(n-d.p[43])&65535];
    const int v24=a[(n-d.p[37])&65535];
    const int v25=a[(n-d.p[31])&65535];
    const int v26=fast422::mac18(v15,d.p[30],(256),(0));
    const int v27=fast422::mac18(v25,d.p[36],(256),v26);
    const int v28=fast422::mac18(v24,d.p[42],(256),v27);
    const int v29=fast422::mac18(v23,d.p[48],(256),v28);
    const int v30=fast422::mac18(v22,(6),(16),v29);
    const int v31=fast422::mac18(v21,(8),(16),v30);
    const int v32=fast422::mac18(v20,(6),(16),v31);
    const int v33=fast422::mac18(v19,d.p[60],(16),v32);
    const int v34=b[(n-d.p[79])&65535];
    const int v35=b[(n-d.p[75])&65535];
    const int v36=b[(n-d.p[69])&65535];
    const int v37=b[(n-d.p[65])&65535];
    const int v38=b[(n-d.p[63])&65535];
    const int v39=b[(n-d.p[57])&65535];
    const int v40=b[(n-d.p[51])&65535];
    const int v41=fast422::mac18(v40,d.p[56],(256),(0));
    const int v42=fast422::mac18(v39,d.p[62],(256),v41);
    const int v43=fast422::mac18(v38,(6),(16),v42);
    const int v44=fast422::mac18(v37,d.p[68],(256),v43);
    const int v45=fast422::mac18(v36,d.p[74],(256),v44);
    const int v46=fast422::mac18(v35,(8),(16),v45);
    const int v47=fast422::mac18(v34,(8),(16),v46);
    const int v48=fast422::mac18(v33,(8),(16),v47);
    const int v49=fast422::mac18(v33,(8),(16),v48);
    const int v50=fast422::mac18(v18,(6),(16),v49);
    const int v51=fast422::mac18(v17,d.p[94],(16),v50);
    const int v52=fast422::mac18(v16,d.p[98],(16),v51);
    const int v53=b[(n-(262))&65535];
    const int v54=fast422::mac18(v53,d.p[104],(256),(0));
    const int v55=fast422::mac18(v52,d.p[106],(256),v54);
    const int v56=b[(n-d.p[27])&65535];
    const int v57=b[(n-d.p[33])&65535];
    const int v58=b[(n-d.p[35])&65535];
    const int v59=b[(n-d.p[39])&65535];
    const int v60=b[(n-d.p[41])&65535];
    const int v61=b[(n-d.p[45])&65535];
    const int v62=b[(n-d.p[47])&65535];
    if((1))b[(n-(261))&65535]=v55;
    const int v63=a[(n-d.p[101])&65535];
    const int v64=a[(n-d.p[97])&65535];
    const int v65=a[(n-d.p[93])&65535];
    const int v66=fast422::mac18(v13,d.p[26],(256),(0));
    const int v67=fast422::mac18(v56,d.p[32],(256),v66);
    const int v68=fast422::mac18(v57,(8),(16),v67);
    const int v69=fast422::mac18(v58,(8),(16),v68);
    const int v70=fast422::mac18(v59,(6),(16),v69);
    const int v71=fast422::mac18(v60,(8),(16),v70);
    const int v72=fast422::mac18(v61,(6),(16),v71);
    const int v73=fast422::mac18(v62,d.p[50],(16),v72);
    const int v74=a[(n-d.p[84])&65535];
    const int v75=a[(n-d.p[81])&65535];
    const int v76=a[(n-d.p[77])&65535];
    const int v77=a[(n-d.p[73])&65535];
    const int v78=a[(n-d.p[71])&65535];
    const int v79=a[(n-d.p[67])&65535];
    const int v80=a[(n-d.p[61])&65535];
    const int v81=fast422::mac18(v80,d.p[66],(256),(0));
    const int v82=fast422::mac18(v79,d.p[70],(256),v81);
    const int v83=fast422::mac18(v78,(6),(16),v82);
    const int v84=fast422::mac18(v77,(8),(16),v83);
    const int v85=fast422::mac18(v76,(6),(16),v84);
    const int v86=fast422::mac18(v75,(8),(16),v85);
    const int v87=fast422::mac18(v74,(8),(16),v86);
    const int v88=fast422::mac18(v73,(8),(16),v87);
    const int v89=fast422::mac18(v73,(8),(16),v88);
    const int v90=fast422::mac18(v65,(6),(16),v89);
    const int v91=fast422::mac18(v64,d.p[100],(16),v90);
    const int v92=fast422::mac18(v63,d.p[102],(16),v91);
    const int v93=a[(n-(262))&65535];
    const int v94=fast422::mac18(v93,d.p[105],(256),(0));
    const int v95=fast422::mac18(v92,d.p[111],(256),v94);
    const int v96=a[(n-(264))&65535];
    if((1))a[(n-(261))&65535]=v95;
    const int v97=fast422::mac18(v52,d.p[108],(16),v55);
    const int v98=fast422::mac18(d.s[6],d.p[115],(256),(0));
    const int v99=fast422::mac18(v97,d.p[118],(256),v98);
    const int v100=b[(n-(264))&65535];
    const int v101=b[(n-d.p[119])&65535];
    const int v102=b[(n-d.p[120])&65535];
    if((1))b[(n-(263))&65535]=v99;
    const int v103=fast422::mac18(v92,d.p[112],(16),v95);
    const int v104=fast422::mac18(d.s[7],d.p[117],(256),(0));
    const int v105=fast422::mac18(v103,d.p[121],(256),v104);
    if((1))a[(n-(263))&65535]=v105;
    const int v106=fast422::mac18(v101,d.p[122],(128),v102);
    if((1))b[(n-d.p[127])&65535]=v106;
    const int v107=fast422::mac18(v106,d.p[131],(256),v101);
    if((1))b[(n-(45760))&65535]=v107;
    const int v108=fast422::mac18(L,d.p[129],(256),(0));
    const int v109=a[(n-d.p[130])&65535];
    const int v110=a[(n-d.p[132])&65535];
    if((1))a[(n-(40960))&65535]=v108;
    const int v111=fast422::mac18(v109,d.p[135],(128),v108);
    if((1))a[(n-(270))&65535]=v111;
    const int v112=fast422::mac18(R,d.p[138],(256),(0));
    const int v113=b[(n-d.p[139])&65535];
    if((1))b[(n-(40960))&65535]=v112;
    const int v114=fast422::mac18(v113,d.p[146],(128),v112);
    const int v115=b[(n-d.p[147])&65535];
    if((1))b[(n-(270))&65535]=v114;
    const int v116=a[(n-d.p[145])&65535];
    const int v117=fast422::mac18(v111,d.p[144],(256),v109);
    const int v118=fast422::mac18(v116,d.p[150],(128),v117);
    if((1))a[(n-d.p[152])&65535]=v118;
    const int v119=fast422::mac18(v114,d.p[151],(256),v113);
    if((1))b[(n-d.p[154])&65535]=v119;
    const int v120=fast422::mac18(v118,d.p[156],(256),v116);
    if((1))a[(n-(45760))&65535]=v120;
    const int v121=b[(n-d.p[162])&65535];
    const int v122=b[(n-d.p[158])&65535];
    const int v123=fast422::mac18(v110,d.p[157],(256),(0));
    const int v124=fast422::mac18(v122,d.p[161],(16),v123);
    const int v125=fast422::mac18(v121,d.p[165],(16),v124);
    const int v126=b[(n-(257))&65535];
    const int v127=fast422::mac18(v126,d.p[169],(16),(0));
    const int v128=fast422::mac18(v125,d.p[172],(16),v127);
    const int v129=b[(n-d.p[173])&65535];
    if((1))b[(n-(256))&65535]=v128;
    const int v130=a[(n-d.p[168])&65535];
    const int v131=a[(n-d.p[164])&65535];
    const int v132=fast422::mac18(v115,d.p[163],(256),(0));
    const int v133=fast422::mac18(v131,d.p[167],(16),v132);
    const int v134=fast422::mac18(v130,d.p[170],(16),v133);
    const int v135=a[(n-(257))&65535];
    const int v136=fast422::mac18(v135,d.p[174],(16),(0));
    const int v137=fast422::mac18(v134,d.p[177],(16),v136);
    const int v138=a[(n-d.p[178])&65535];
    if((1))a[(n-(256))&65535]=v137;
    const int v139=fast422::mac18(v129,d.p[179],(128),v128);
    if((1))b[(n-d.p[182])&65535]=v139;
    const int v140=fast422::mac18(v138,d.p[184],(128),v137);
    if((1))a[(n-d.p[187])&65535]=v140;
    const int v141=fast422::mac18(v139,d.p[185],(256),v129);
    const int v142=b[(n-d.p[186])&65535];
    if((1))b[(n-d.p[189])&65535]=v141;
    const int v143=fast422::mac18(v140,d.p[191],(256),v138);
    const int v144=a[(n-d.p[192])&65535];
    if((1))a[(n-d.p[195])&65535]=v143;
    const int v145=b[(n-d.p[194])&65535];
    const int v146=fast422::mac18(v142,d.p[193],(256),(0));
    const int v147=fast422::mac18(v145,d.p[197],(16),v146);
    const int v148=b[(n-d.p[198])&65535];
    const int v149=b[(n-d.p[201])&65535];
    if((1))b[(n-d.p[205])&65535]=v147;
    const int v150=fast422::mac18(v148,d.p[204],(128),v149);
    if((1))b[(n-d.p[208])&65535]=v150;
    const int v151=a[(n-d.p[200])&65535];
    const int v152=fast422::mac18(v144,d.p[199],(256),(0));
    const int v153=fast422::mac18(v151,d.p[202],(16),v152);
    const int v154=a[(n-d.p[203])&65535];
    const int v155=a[(n-d.p[207])&65535];
    if((1))a[(n-d.p[211])&65535]=v153;
    const int v156=fast422::mac18(v154,d.p[210],(128),v155);
    if((1))a[(n-d.p[215])&65535]=v156;
    const int v157=fast422::mac18(v150,d.p[213],(256),v148);
    const int v158=b[(n-d.p[214])&65535];
    const int v159=b[(n-d.p[217])&65535];
    if(d.p[222])b[(n-d.p[221])&65535]=v157;
    const int v160=fast422::mac18(v158,d.p[220],(128),v159);
    if((1))b[(n-d.p[224])&65535]=v160;
    const int v161=fast422::mac18(v156,d.p[218],(256),v154);
    const int v162=a[(n-d.p[219])&65535];
    const int v163=a[(n-d.p[223])&65535];
    if(d.p[228])a[(n-d.p[227])&65535]=v161;
    const int v164=fast422::mac18(v162,d.p[226],(128),v163);
    if((1))a[(n-d.p[231])&65535]=v164;
    const int v165=fast422::mac18(v160,d.p[229],(256),v158);
    const int v166=b[(n-d.p[230])&65535];
    const int v167=b[(n-(259))&65535];
    if(d.p[238])b[(n-d.p[237])&65535]=v165;
    const int v168=fast422::mac18(v164,d.p[234],(256),v162);
    const int v169=a[(n-(259))&65535];
    const int v170=a[(n-d.p[239])&65535];
    if(d.p[242])a[(n-d.p[241])&65535]=v168;
    const int v171=fast422::mac18(v166,d.p[236],(256),(0));
    const int v172=fast422::mac18(v167,d.p[243],(256),v171);
    if((1))b[(n-(258))&65535]=v172;
    const int v173=fast422::mac18(v169,d.p[240],(256),(0));
    const int v174=fast422::mac18(v170,d.p[244],(256),v173);
    if((1))a[(n-(258))&65535]=v174;
    const int v175=fast422::mac18(v166,d.p[245],(256),(0));
    const int v176=fast422::mac18(v172,d.p[248],(16),v175);
    const int v177=b[(n-d.p[249])&65535];
    const int v178=fast422::mac18(v170,d.p[250],(256),(0));
    const int v179=fast422::mac18(v177,d.p[253],(16),v176);
    const int v180=b[(n-(266))&65535];
    const Stereo out{d.s[4],d.s[5]};
    const int t0=v178;
    const int t1=v174;
    const int t2=v179;
    const int t3=v180;
    const int t4=v96;
    const int t5=v100;
    const int t6=R;
    const int t7=L;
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
