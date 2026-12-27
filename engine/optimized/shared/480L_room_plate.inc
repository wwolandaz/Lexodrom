Stereo kernel_480L_room_plate(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_room_plate(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        0,1,6,0,-128,0,8,0,6,0,-8,0,8,0,6,0,
        -8,0,-8,0,6,0,6,0,-8,0,6,0,-1024,132,-1024,132,
        -1024,-1024,-1024,131,1,-1024,131,1,-1024,0,-1024,0,-1024,0,1,-1024,
        -1024,0,0,1,-1024,0,128,0,-8,0,128,0,6,0,-8,0,
        -8,0,6,0,6,0,-8,0,8,0,6,0,-8,0,8,0,
        6,0,1,-8,0,0,0,6,0,-1024,0,-1024,0,-1024,136,-1024,
        0,1,0,136,-1024,-1024,-1024,137,134,135,1,-1024,137,-1024,135,1,
        134,-1024,-1024,133,1,-1024,0,133,1,139,-1024,0,-1024,0,1,10,
        0,-1024,16,40960,1,-1024,136,1,10,0,0,1,136,1,-1024,0,
        -1024,0,0,1,-1024,0,-1024,0,0,1,-1024,0,-1024,250,1,-1024,
        -1024,0,250,1,138,1,-1024,0,-1024,0,40960,1,-1024,0,-1024,0,
        -1024,0,-1024,0,-1024,-1024,0,0,-1024,-1024,-1024,112,112,-1024,129,-1024,
        0,-1024,129,128,1,-1024,0,-1024,128,1,0,1,-1024,-1024,0,0,
        1,0,1,-1024,0,-1024,0,0,1,-1024,0,-1024,0,1,-1024,-1024,
        0,0,1,0,1,-1024,0,-128,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,-1,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-2048,-1,-2048,-1,
        -2048,-2048,-2048,-1,-1,-2048,-1,-1,-2048,0,-2048,0,-2048,0,-1,-2048,
        -2048,0,0,-1,-2048,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,-1,0,
        -1,0,-1,-1,0,-1,0,-1,0,-2048,0,-2048,0,-2048,-1,-2048,
        0,-1,-1,-1,-2048,-2048,-2048,-1,-1,-1,-1,-2048,-1,-2048,-1,-1,
        -1,-2048,-2048,-1,-1,-2048,0,-1,-1,-1,-2048,-1,-2048,0,-1,-1,
        0,-2048,-1,-1,-1,-2048,-1,-1,-1,0,0,-1,-1,-1,-2048,0,
        -2048,0,0,-1,-2048,0,-2048,0,0,-1,-2048,0,-2048,-1,-1,-2048,
        -2048,0,-1,-1,-1,-1,-2048,0,-2048,0,-1,-1,-2048,0,-2048,0,
        -2048,0,-2048,0,-2048,-2048,0,-1,-2048,-2048,-2048,-1,-1,-2048,-1,-2048,
        0,-2048,-1,-1,-1,-2048,0,-2048,-1,-1,0,-1,-2048,-2048,0,0,
        -1,0,-1,-2048,0,-2048,0,0,-1,-2048,0,-2048,0,-1,-2048,-2048,
        0,0,-1,0,-1,-2048,0,-1,0,0,0,0,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_room_plate",d.p,origin,mask,233);
#endif
        return kernel_480L_room_plate(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    if((1))a[(n-d.p[0])&65535]=d.s[0];
    const int v0=b[(n-(132))&65535];
    const int v1=b[(n-d.p[23])&65535];
    const int v2=fast422::mac18(v1,d.p[28],(256),(0));
    const int v3=fast422::mac18(v0,d.p[32],(256),v2);
    const int v4=b[(n-d.p[3])&65535];
    const int v5=b[(n-d.p[7])&65535];
    const int v6=b[(n-d.p[11])&65535];
    const int v7=b[(n-d.p[15])&65535];
    const int v8=b[(n-d.p[19])&65535];
    if((1))b[(n-(131))&65535]=v3;
    const int v9=a[(n-(132))&65535];
    const int v10=a[(n-d.p[27])&65535];
    const int v11=fast422::mac18(v10,d.p[30],(256),(0));
    const int v12=fast422::mac18(v9,d.p[33],(256),v11);
    const int v13=a[(n-d.p[5])&65535];
    const int v14=a[(n-d.p[9])&65535];
    const int v15=a[(n-d.p[13])&65535];
    const int v16=a[(n-d.p[17])&65535];
    const int v17=a[(n-d.p[21])&65535];
    const int v18=a[(n-d.p[25])&65535];
    if((1))a[(n-(131))&65535]=v12;
    const int v19=b[(n-d.p[41])&65535];
    const int v20=fast422::mac18(v1,d.p[34],(256),(0));
    const int v21=fast422::mac18(v3,d.p[40],(256),v20);
    const int v22=fast422::mac18(v19,d.p[44],(128),v21);
    if((1))b[(n-d.p[45])&65535]=v22;
    const int v23=a[(n-d.p[43])&65535];
    const int v24=fast422::mac18(v10,d.p[37],(256),(0));
    const int v25=fast422::mac18(v12,d.p[42],(256),v24);
    const int v26=fast422::mac18(v23,d.p[47],(128),v25);
    if((1))a[(n-d.p[50])&65535]=v26;
    const int v27=fast422::mac18(v22,d.p[48],(256),v19);
    const int v28=b[(n-d.p[49])&65535];
    const int v29=b[(n-d.p[55])&65535];
    const int v30=b[(n-d.p[57])&65535];
    const int v31=b[(n-d.p[61])&65535];
    const int v32=b[(n-d.p[65])&65535];
    const int v33=b[(n-d.p[69])&65535];
    const int v34=b[(n-d.p[73])&65535];
    const int v35=b[(n-d.p[77])&65535];
    if((1))b[(n-d.p[81])&65535]=v27;
    const int v36=fast422::mac18(v26,d.p[52],(256),v23);
    const int v37=a[(n-d.p[53])&65535];
    const int v38=a[(n-d.p[59])&65535];
    const int v39=a[(n-d.p[63])&65535];
    const int v40=a[(n-d.p[67])&65535];
    const int v41=a[(n-d.p[71])&65535];
    const int v42=a[(n-d.p[75])&65535];
    const int v43=a[(n-d.p[79])&65535];
    const int v44=a[(n-d.p[84])&65535];
    const int v45=a[(n-d.p[88])&65535];
    const int v46=a[(n-d.p[92])&65535];
    if((1))a[(n-d.p[96])&65535]=v36;
    const int v47=b[(n-d.p[90])&65535];
    const int v48=b[(n-d.p[86])&65535];
    const int v49=fast422::mac18(d.s[1],(-128),(256),(0));
    const int v50=fast422::mac18(v13,(6),(16),v49);
    const int v51=fast422::mac18(v14,(8),(16),v50);
    const int v52=fast422::mac18(v15,(-8),(16),v51);
    const int v53=fast422::mac18(v16,(6),(16),v52);
    const int v54=fast422::mac18(v17,(-8),(16),v53);
    const int v55=fast422::mac18(v18,(6),(16),v54);
    const int v56=fast422::mac18(v28,(128),(256),v55);
    const int v57=fast422::mac18(v29,(-8),(16),v56);
    const int v58=fast422::mac18(v30,(6),(16),v57);
    const int v59=fast422::mac18(v31,(-8),(16),v58);
    const int v60=fast422::mac18(v32,(6),(16),v59);
    const int v61=fast422::mac18(v33,(8),(16),v60);
    const int v62=fast422::mac18(v34,(-8),(16),v61);
    const int v63=fast422::mac18(v35,(6),(16),v62);
    const int v64=fast422::mac18(v27,(0),(16),v63);
    const int v65=fast422::mac18(v48,d.p[89],(16),v64);
    const int v66=fast422::mac18(v47,d.p[93],(16),v65);
    const int v67=b[(n-(136))&65535];
    const int v68=fast422::mac18(v67,d.p[100],(256),(0));
    const int v69=fast422::mac18(v66,d.p[102],(256),v68);
    const int v70=b[(n-(137))&65535];
    if((1))b[(n-(135))&65535]=v69;
    const int v71=fast422::mac18(d.s[3],(6),(16),d.s[2]);
    const int v72=fast422::mac18(v4,(8),(16),v71);
    const int v73=fast422::mac18(v5,(-8),(16),v72);
    const int v74=fast422::mac18(v6,(6),(16),v73);
    const int v75=fast422::mac18(v7,(-8),(16),v74);
    const int v76=fast422::mac18(v8,(6),(16),v75);
    const int v77=fast422::mac18(v37,(128),(256),v76);
    const int v78=fast422::mac18(v38,(-8),(16),v77);
    const int v79=fast422::mac18(v39,(6),(16),v78);
    const int v80=fast422::mac18(v40,(-8),(16),v79);
    const int v81=fast422::mac18(v41,(6),(16),v80);
    const int v82=fast422::mac18(v42,(8),(16),v81);
    const int v83=fast422::mac18(v43,(-8),(16),v82);
    const int v84=fast422::mac18(v44,(6),(16),v83);
    const int v85=fast422::mac18(v45,d.p[91],(16),v84);
    const int v86=fast422::mac18(v46,d.p[95],(16),v85);
    const int v87=fast422::mac18(v36,(0),(16),v86);
    const int v88=a[(n-(136))&65535];
    const int v89=fast422::mac18(v88,d.p[101],(256),(0));
    const int v90=fast422::mac18(v87,d.p[107],(256),v89);
    const int v91=a[(n-(134))&65535];
    const int v92=a[(n-(137))&65535];
    if((1))a[(n-(135))&65535]=v90;
    const int v93=fast422::mac18(v70,d.p[109],(256),(0));
    const int v94=fast422::mac18(v69,d.p[114],(256),v93);
    const int v95=b[(n-(134))&65535];
    if((1))b[(n-(133))&65535]=v94;
    const int v96=fast422::mac18(v92,d.p[113],(256),(0));
    const int v97=fast422::mac18(v90,d.p[117],(256),v96);
    if((1))a[(n-(133))&65535]=v97;
    const int v98=b[(n-d.p[118])&65535];
    const int v99=b[(n-(139))&65535];
    const int v100=fast422::mac18(v98,d.p[122],(256),v99);
    const int v101=fast422::mac18(v94,(0),(16),v100);
    if((1))b[(n-d.p[125])&65535]=v101;
    const int v102=fast422::mac18(v101,d.p[129],(256),v98);
    if((1))b[(n-(40960))&65535]=v102;
    const int v103=fast422::mac18(L,d.p[124],(16),(0));
    const int v104=a[(n-d.p[128])&65535];
    if((1))a[(n-(136))&65535]=v103;
    const int v105=fast422::mac18(L,(10),(16),(0));
    const int v106=fast422::mac18(v104,d.p[133],(128),v105);
    if((1))a[(n-d.p[138])&65535]=v106;
    const int v107=fast422::mac18(R,(16),(16),(0));
    const int v108=b[(n-d.p[137])&65535];
    if((1))b[(n-(136))&65535]=v107;
    const int v109=fast422::mac18(R,(10),(16),(0));
    const int v110=fast422::mac18(v108,d.p[144],(128),v109);
    const int v111=b[(n-d.p[145])&65535];
    if((1))b[(n-d.p[146])&65535]=v110;
    const int v112=a[(n-d.p[143])&65535];
    const int v113=fast422::mac18(v106,d.p[142],(256),v104);
    const int v114=fast422::mac18(v112,d.p[148],(128),v113);
    const int v115=a[(n-d.p[149])&65535];
    if((1))a[(n-d.p[152])&65535]=v114;
    const int v116=b[(n-d.p[151])&65535];
    const int v117=fast422::mac18(v110,d.p[150],(256),v108);
    const int v118=fast422::mac18(v116,d.p[156],(128),v117);
    if((1))b[(n-(250))&65535]=v118;
    const int v119=a[(n-d.p[155])&65535];
    const int v120=fast422::mac18(v114,d.p[154],(256),v112);
    const int v121=fast422::mac18(v119,d.p[159],(128),v120);
    if((1))a[(n-(250))&65535]=v121;
    const int v122=fast422::mac18(v118,d.p[160],(256),v116);
    const int v123=b[(n-d.p[161])&65535];
    if((1))b[(n-(138))&65535]=v122;
    const int v124=fast422::mac18(v121,d.p[166],(256),v119);
    const int v125=a[(n-d.p[167])&65535];
    if((1))a[(n-(40960))&65535]=v124;
    const int v126=b[(n-(129))&65535];
    const int v127=b[(n-d.p[177])&65535];
    const int v128=b[(n-d.p[173])&65535];
    const int v129=b[(n-d.p[169])&65535];
    const int v130=fast422::mac18(v123,d.p[168],(256),(0));
    const int v131=fast422::mac18(v129,d.p[172],(16),v130);
    const int v132=fast422::mac18(v128,d.p[176],(16),v131);
    const int v133=fast422::mac18(v127,d.p[180],(16),v132);
    const int v134=fast422::mac18(v122,(0),(16),v133);
    const int v135=fast422::mac18(v115,d.p[185],(256),(0));
    const int v136=fast422::mac18(v134,(112),(128),v135);
    const int v137=fast422::mac18(v136,d.p[189],(256),(0));
    const int v138=fast422::mac18(v126,d.p[191],(16),v137);
    const int v139=b[(n-d.p[192])&65535];
    if((1))b[(n-(128))&65535]=v138;
    const int v140=a[(n-(129))&65535];
    const int v141=a[(n-d.p[182])&65535];
    const int v142=a[(n-d.p[179])&65535];
    const int v143=a[(n-d.p[175])&65535];
    const int v144=fast422::mac18(v125,d.p[174],(256),(0));
    const int v145=fast422::mac18(v143,d.p[178],(16),v144);
    const int v146=fast422::mac18(v142,d.p[181],(16),v145);
    const int v147=fast422::mac18(v141,d.p[184],(256),v146);
    const int v148=fast422::mac18(v111,d.p[186],(256),(0));
    const int v149=fast422::mac18(v147,(112),(128),v148);
    const int v150=fast422::mac18(v149,d.p[193],(256),(0));
    const int v151=fast422::mac18(v140,d.p[197],(16),v150);
    const int v152=a[(n-d.p[198])&65535];
    if((1))a[(n-(128))&65535]=v151;
    const int v153=fast422::mac18(v139,d.p[199],(128),v138);
    if((1))b[(n-d.p[202])&65535]=v153;
    const int v154=fast422::mac18(v152,d.p[204],(128),v151);
    if((1))a[(n-d.p[207])&65535]=v154;
    const int v155=fast422::mac18(v153,d.p[205],(256),v139);
    const int v156=b[(n-d.p[206])&65535];
    if((1))b[(n-d.p[209])&65535]=v155;
    const int v157=fast422::mac18(v154,d.p[211],(256),v152);
    const int v158=a[(n-d.p[212])&65535];
    if((1))a[(n-d.p[215])&65535]=v157;
    const int v159=b[(n-d.p[214])&65535];
    const int v160=fast422::mac18(v156,d.p[213],(256),(0));
    const int v161=fast422::mac18(v159,d.p[219],(128),v160);
    if((1))b[(n-d.p[220])&65535]=v161;
    const int v162=a[(n-d.p[218])&65535];
    const int v163=fast422::mac18(v158,d.p[217],(256),(0));
    const int v164=fast422::mac18(v162,d.p[222],(128),v163);
    if((1))a[(n-d.p[225])&65535]=v164;
    const int v165=fast422::mac18(v161,d.p[223],(256),v159);
    const int v166=b[(n-d.p[224])&65535];
    if((1))b[(n-d.p[227])&65535]=v165;
    const int v167=fast422::mac18(v164,d.p[229],(256),v162);
    const int v168=a[(n-d.p[230])&65535];
    const int v169=fast422::mac18(v166,(-128),(256),(0));
    const int v170=b[(n-d.p[232])&65535];
    const Stereo out{d.s[4],d.s[5]};
    const int t0=v167;
    const int t1=v168;
    const int t2=v169;
    const int t3=v170;
    const int t4=v91;
    const int t5=v95;
    d.s[0]=t0;
    d.s[1]=t1;
    d.s[2]=t2;
    d.s[3]=t3;
    d.s[4]=t4;
    d.s[5]=t5;
    return out;
}
