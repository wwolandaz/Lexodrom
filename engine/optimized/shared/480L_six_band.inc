Stereo kernel_480L_six_band(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_six_band(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        -1024,211,1,-1024,204,-1024,310,-1024,211,1,8,203,1,8,0,-1024,
        310,-1024,312,8,203,1,-1024,53,1,8,0,-1024,312,-1024,-1024,53,
        1,-1024,302,-1024,-1024,309,1,-1024,302,-1024,-1024,309,1,8,301,1,
        8,312,-1024,8,301,1,-1024,8,312,-1024,304,-1024,-1024,311,1,-1024,
        304,-1024,53,-1024,311,1,8,303,1,8,51,-1024,53,-1024,55,1,
        8,303,1,-1024,53,8,51,-1024,51,-1024,55,1,-1024,-1024,53,-1024,
        55,-1024,51,-1024,-1024,0,-1024,55,8,112,-1024,8,0,0,-1024,8,
        112,-1024,8,0,0,0,-1024,-1024,-1024,109,0,109,0,0,0,15,
        400,1,-1024,-1024,15,400,1,-1024,101,-1024,-1024,108,1,-1024,101,-1024,
        -1024,108,1,8,100,1,8,111,-1024,8,100,1,-1024,8,111,-1024,
        103,-1024,-1024,110,1,-1024,103,-1024,209,-1024,110,1,8,102,1,8,
        0,-1024,209,-1024,211,8,102,1,-1024,50,1,8,0,-1024,211,-1024,
        -1024,50,1,-1024,201,-1024,-1024,208,1,-1024,201,-1024,-1024,208,1,8,
        200,1,8,211,-1024,8,200,1,-1024,8,211,-1024,203,-1024,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -2048,-1,-1,-2048,-1,-2048,-1,-2048,-1,-1,-1,-1,-1,-1,0,-2048,
        -1,-2048,-1,-1,-1,-1,-2048,-1,-1,-1,0,-2048,-1,-2048,-2048,-1,
        -1,-2048,-1,-2048,-2048,-1,-1,-2048,-1,-2048,-2048,-1,-1,-1,-1,-1,
        -1,-1,-2048,-1,-1,-1,-2048,-1,-1,-2048,-1,-2048,-2048,-1,-1,-2048,
        -1,-2048,-1,-2048,-1,-1,-1,-1,-1,-1,-1,-2048,-1,-2048,-1,-1,
        -1,-1,-1,-2048,-1,-1,-1,-2048,-1,-2048,-1,-1,-2048,-2048,-1,-2048,
        -1,-2048,-1,-2048,-2048,-1,-2048,-1,-1,-1,-2048,-1,0,-1,-2048,-1,
        -1,-2048,-1,0,-1,0,-2048,-2048,-2048,-1,-1,-1,-1,-1,0,-1,
        -1,-1,-2048,-2048,-1,-1,-1,-2048,-1,-2048,-2048,-1,-1,-2048,-1,-2048,
        -2048,-1,-1,-1,-1,-1,-1,-1,-2048,-1,-1,-1,-2048,-1,-1,-2048,
        -1,-2048,-2048,-1,-1,-2048,-1,-2048,-1,-2048,-1,-1,-1,-1,-1,-1,
        0,-2048,-1,-2048,-1,-1,-1,-1,-2048,-1,-1,-1,0,-2048,-1,-2048,
        -2048,-1,-1,-2048,-1,-2048,-2048,-1,-1,-2048,-1,-2048,-2048,-1,-1,-1,
        -1,-1,-1,-1,-2048,-1,-1,-1,-2048,-1,-1,-2048,-1,-2048,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_six_band",d.p,origin,mask,222);
#endif
        return kernel_480L_six_band(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    if((1))a[(n-(211))&65535]=d.s[0];
    const int v0=fast422::mac18(d.s[3],d.p[3],(256),d.s[2]);
    const int v1=b[(n-(204))&65535];
    if((1))b[(n-(211))&65535]=v0;
    const int v2=fast422::mac18(d.s[1],d.p[0],(256),(0));
    const int v3=fast422::mac18(d.s[0],d.p[5],(256),v2);
    const int v4=a[(n-(310))&65535];
    if((1))a[(n-(203))&65535]=v3;
    const int v5=fast422::mac18(v1,d.p[7],(256),(0));
    const int v6=fast422::mac18(v0,d.p[15],(256),v5);
    const int v7=b[(n-(310))&65535];
    if((1))b[(n-(203))&65535]=v6;
    const int v8=fast422::mac18(d.s[0],(8),(16),v3);
    const int v9=fast422::mac18(d.s[0],(8),(16),v8);
    const int v10=a[(n-d.p[14])&65535];
    const int v11=a[(n-(312))&65535];
    if((1))a[(n-(53))&65535]=v9;
    const int v12=fast422::mac18(v0,(8),(16),v6);
    const int v13=fast422::mac18(v0,(8),(16),v12);
    const int v14=b[(n-d.p[26])&65535];
    const int v15=b[(n-(312))&65535];
    if((1))b[(n-(53))&65535]=v13;
    const int v16=fast422::mac18(v10,d.p[17],(16),(0));
    const int v17=fast422::mac18(v11,d.p[22],(16),v16);
    const int v18=fast422::mac18(v4,d.p[29],(256),(0));
    const int v19=fast422::mac18(v17,d.p[33],(256),v18);
    const int v20=a[(n-(302))&65535];
    if((1))a[(n-(309))&65535]=v19;
    const int v21=fast422::mac18(v14,d.p[27],(16),(0));
    const int v22=fast422::mac18(v15,d.p[30],(16),v21);
    const int v23=fast422::mac18(v7,d.p[35],(256),(0));
    const int v24=fast422::mac18(v22,d.p[39],(256),v23);
    const int v25=b[(n-(302))&65535];
    if((1))b[(n-(309))&65535]=v24;
    const int v26=fast422::mac18(v20,d.p[36],(256),(0));
    const int v27=fast422::mac18(v19,d.p[41],(256),v26);
    if((1))a[(n-(301))&65535]=v27;
    const int v28=fast422::mac18(v25,d.p[42],(256),(0));
    const int v29=fast422::mac18(v24,d.p[50],(256),v28);
    if((1))b[(n-(301))&65535]=v29;
    const int v30=fast422::mac18(v19,(8),(16),v27);
    const int v31=fast422::mac18(v19,(8),(16),v30);
    const int v32=a[(n-(312))&65535];
    const int v33=fast422::mac18(v32,d.p[54],(256),(0));
    const int v34=fast422::mac18(v31,d.p[57],(256),v33);
    const int v35=a[(n-(304))&65535];
    if((1))a[(n-(311))&65535]=v34;
    const int v36=fast422::mac18(v24,(8),(16),v29);
    const int v37=fast422::mac18(v24,(8),(16),v36);
    const int v38=b[(n-(312))&65535];
    const int v39=fast422::mac18(v38,d.p[59],(256),(0));
    const int v40=fast422::mac18(v37,d.p[63],(256),v39);
    const int v41=b[(n-(304))&65535];
    if((1))b[(n-(311))&65535]=v40;
    const int v42=fast422::mac18(v35,d.p[60],(256),(0));
    const int v43=fast422::mac18(v34,d.p[65],(256),v42);
    const int v44=a[(n-(53))&65535];
    if((1))a[(n-(303))&65535]=v43;
    const int v45=fast422::mac18(v34,(8),(16),v43);
    const int v46=fast422::mac18(v34,(8),(16),v45);
    const int v47=a[(n-(51))&65535];
    if((1))a[(n-(55))&65535]=v46;
    const int v48=fast422::mac18(v41,d.p[67],(256),(0));
    const int v49=fast422::mac18(v40,d.p[75],(256),v48);
    const int v50=b[(n-(53))&65535];
    if((1))b[(n-(303))&65535]=v49;
    const int v51=fast422::mac18(v40,(8),(16),v49);
    const int v52=fast422::mac18(v40,(8),(16),v51);
    const int v53=b[(n-(51))&65535];
    if((1))b[(n-(55))&65535]=v52;
    const int v54=b[(n-(53))&65535];
    const int v55=fast422::mac18(v53,d.p[89],(16),(0));
    const int v56=fast422::mac18(v52,d.p[93],(16),v55);
    const int v57=fast422::mac18(v54,d.p[97],(16),v56);
    const int v58=a[(n-(53))&65535];
    const int v59=fast422::mac18(v47,d.p[77],(16),(0));
    const int v60=fast422::mac18(v46,d.p[83],(16),v59);
    const int v61=fast422::mac18(v58,d.p[87],(16),v60);
    const int v62=a[(n-(55))&65535];
    const int v63=a[(n-(51))&65535];
    const int v64=fast422::mac18(v63,d.p[92],(16),(0));
    const int v65=fast422::mac18(v44,d.p[95],(16),v64);
    const int v66=fast422::mac18(v62,d.p[99],(16),v65);
    const int v67=fast422::mac18(v61,(0),(16),v66);
    const int v68=fast422::mac18(v57,(8),(16),v67);
    const int v69=fast422::mac18(v57,(8),(16),v68);
    const int v70=a[(n-(112))&65535];
    const int v71=a[(n-d.p[108])&65535];
    const int v72=fast422::mac18(v71,d.p[110],(16),(0));
    const int v73=fast422::mac18(v70,d.p[113],(16),v72);
    const int v74=fast422::mac18(v69,(0),(16),v73);
    const int v75=a[(n-d.p[117])&65535];
    const int v76=fast422::mac18(v75,d.p[120],(256),(0));
    const int v77=fast422::mac18(v74,(0),(16),v76);
    const int v78=fast422::mac18(L,(15),(16),v77);
    const int v79=a[(n-(109))&65535];
    if((1))a[(n-(400))&65535]=v78;
    const int v80=b[(n-d.p[126])&65535];
    const int v81=fast422::mac18(v80,d.p[130],(256),(0));
    const int v82=fast422::mac18(R,(15),(16),v81);
    const int v83=b[(n-(51))&65535];
    const int v84=b[(n-(55))&65535];
    const int v85=b[(n-(112))&65535];
    const int v86=b[(n-d.p[115])&65535];
    const int v87=b[(n-(109))&65535];
    if((1))b[(n-(400))&65535]=v82;
    const int v88=fast422::mac18(v79,d.p[131],(256),(0));
    const int v89=fast422::mac18(v74,d.p[135],(256),v88);
    const int v90=a[(n-(101))&65535];
    if((1))a[(n-(108))&65535]=v89;
    const int v91=fast422::mac18(v83,d.p[100],(16),(0));
    const int v92=fast422::mac18(v50,d.p[102],(16),v91);
    const int v93=fast422::mac18(v84,d.p[106],(16),v92);
    const int v94=fast422::mac18(v57,(0),(16),v93);
    const int v95=fast422::mac18(v61,(8),(16),v94);
    const int v96=fast422::mac18(v61,(8),(16),v95);
    const int v97=fast422::mac18(v86,d.p[118],(16),(0));
    const int v98=fast422::mac18(v85,d.p[119],(16),v97);
    const int v99=fast422::mac18(v96,(0),(16),v98);
    const int v100=fast422::mac18(v96,(0),(16),v99);
    const int v101=fast422::mac18(v87,d.p[137],(256),(0));
    const int v102=fast422::mac18(v100,d.p[141],(256),v101);
    const int v103=b[(n-(101))&65535];
    if((1))b[(n-(108))&65535]=v102;
    const int v104=fast422::mac18(v90,d.p[138],(256),(0));
    const int v105=fast422::mac18(v89,d.p[143],(256),v104);
    if((1))a[(n-(100))&65535]=v105;
    const int v106=fast422::mac18(v103,d.p[144],(256),(0));
    const int v107=fast422::mac18(v102,d.p[152],(256),v106);
    if((1))b[(n-(100))&65535]=v107;
    const int v108=fast422::mac18(v89,(8),(16),v105);
    const int v109=fast422::mac18(v89,(8),(16),v108);
    const int v110=a[(n-(111))&65535];
    const int v111=fast422::mac18(v110,d.p[156],(256),(0));
    const int v112=fast422::mac18(v109,d.p[159],(256),v111);
    const int v113=a[(n-(103))&65535];
    if((1))a[(n-(110))&65535]=v112;
    const int v114=fast422::mac18(v102,(8),(16),v107);
    const int v115=fast422::mac18(v102,(8),(16),v114);
    const int v116=b[(n-(111))&65535];
    const int v117=fast422::mac18(v116,d.p[161],(256),(0));
    const int v118=fast422::mac18(v115,d.p[165],(256),v117);
    const int v119=b[(n-(103))&65535];
    if((1))b[(n-(110))&65535]=v118;
    const int v120=fast422::mac18(v113,d.p[162],(256),(0));
    const int v121=fast422::mac18(v112,d.p[167],(256),v120);
    const int v122=a[(n-(209))&65535];
    if((1))a[(n-(102))&65535]=v121;
    const int v123=fast422::mac18(v119,d.p[169],(256),(0));
    const int v124=fast422::mac18(v118,d.p[177],(256),v123);
    const int v125=b[(n-(209))&65535];
    if((1))b[(n-(102))&65535]=v124;
    const int v126=fast422::mac18(v112,(8),(16),v121);
    const int v127=fast422::mac18(v112,(8),(16),v126);
    const int v128=a[(n-d.p[176])&65535];
    const int v129=a[(n-(211))&65535];
    if((1))a[(n-(50))&65535]=v127;
    const int v130=fast422::mac18(v118,(8),(16),v124);
    const int v131=fast422::mac18(v118,(8),(16),v130);
    const int v132=b[(n-d.p[188])&65535];
    const int v133=b[(n-(211))&65535];
    if((1))b[(n-(50))&65535]=v131;
    const int v134=fast422::mac18(v128,d.p[179],(16),(0));
    const int v135=fast422::mac18(v129,d.p[184],(16),v134);
    const int v136=fast422::mac18(v122,d.p[191],(256),(0));
    const int v137=fast422::mac18(v135,d.p[195],(256),v136);
    const int v138=a[(n-(201))&65535];
    if((1))a[(n-(208))&65535]=v137;
    const int v139=fast422::mac18(v132,d.p[189],(16),(0));
    const int v140=fast422::mac18(v133,d.p[192],(16),v139);
    const int v141=fast422::mac18(v125,d.p[197],(256),(0));
    const int v142=fast422::mac18(v140,d.p[201],(256),v141);
    const int v143=b[(n-(201))&65535];
    if((1))b[(n-(208))&65535]=v142;
    const int v144=fast422::mac18(v138,d.p[198],(256),(0));
    const int v145=fast422::mac18(v137,d.p[203],(256),v144);
    if((1))a[(n-(200))&65535]=v145;
    const int v146=fast422::mac18(v143,d.p[204],(256),(0));
    const int v147=fast422::mac18(v142,d.p[212],(256),v146);
    if((1))b[(n-(200))&65535]=v147;
    const int v148=fast422::mac18(v137,(8),(16),v145);
    const int v149=fast422::mac18(v137,(8),(16),v148);
    const int v150=a[(n-(211))&65535];
    const int v151=fast422::mac18(v142,(8),(16),v147);
    const int v152=fast422::mac18(v150,d.p[216],(256),(0));
    const int v153=fast422::mac18(v142,(8),(16),v151);
    const int v154=b[(n-(211))&65535];
    const int v155=fast422::mac18(v149,d.p[219],(256),v152);
    const int v156=a[(n-(203))&65535];
    const int v157=fast422::mac18(v154,d.p[221],(256),(0));
    const Stereo out{d.s[4],d.s[5]};
    const int t0=v155;
    const int t1=v156;
    const int t2=v157;
    const int t3=v153;
    const int t4=v69;
    const int t5=v96;
    d.s[0]=t0;
    d.s[1]=t1;
    d.s[2]=t2;
    d.s[3]=t3;
    d.s[4]=t4;
    d.s[5]=t5;
    return out;
}
