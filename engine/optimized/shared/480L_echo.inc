Stereo kernel_480L_echo(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_echo(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        15,1,-1024,1026,-1024,16,-1024,-1024,1026,-1024,0,-1024,1025,1,255,0,
        -1024,0,256,1,1025,1,255,0,255,0,512,1,256,1,255,12,
        255,0,768,1,512,1,-1024,14,255,12,12,1,768,1,-1024,16,
        -1024,14,14,1,12,1,-1024,12,-1024,16,16,1,14,1,-1024,14,
        -1024,12,16,1,-1024,16,-1024,14,-1024,12,-1024,16,-1024,14,-1024,12,
        -1024,16,-1024,14,-1024,-1024,16,8,8,19,-1024,8,-1024,8,19,-1024,
        -1024,-1024,16,64059,18,1,-1024,19,1,16,64041,64000,1,18,1,-1024,
        64248,-1024,19,1,64000,1,-1024,-1024,64191,64060,1,64060,-1024,64752,-1024,64041,
        1,64060,1,-1024,-1024,64606,64249,1,64249,-1024,0,-1024,64191,1,16,19,
        1,64249,1,0,0,-1024,0,0,16,19,1,-128,1024,1,0,0,
        0,-64,-128,1024,1,-1024,0,-64,0,-128,10,1,-1024,0,0,-64,
        -128,10,1,-1024,0,-64,0,-128,12,1,-1024,0,0,-64,-128,12,
        1,-1024,10,-64,1024,-1024,12,-1024,11,14,1,1024,-1024,14,-1024,13,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,-2048,-1,-2048,-1,-2048,-2048,-1,-2048,0,-2048,-1,-1,-1,0,
        -2048,0,-1,-1,-1,-1,-1,0,-1,0,-1,-1,-1,-1,-1,-1,
        -1,0,-1,-1,-1,-1,-2048,-1,-1,-1,-1,-1,-1,-1,-2048,-1,
        -2048,-1,-1,-1,-1,-1,-2048,-1,-2048,-1,-1,-1,-1,-1,-2048,-1,
        -2048,-1,-1,-1,-2048,-1,-2048,-1,-2048,-1,-2048,-1,-2048,-1,-2048,-1,
        -2048,-1,-2048,-1,-2048,-2048,-1,-1,-1,-1,-2048,-1,-2048,-1,-1,-2048,
        -2048,-2048,-1,-1,-1,-1,-2048,-1,-1,-1,-1,-1,-1,-1,-1,-2048,
        -1,-2048,-1,-1,-1,-1,-2048,-2048,-1,-1,-1,-1,-2048,-1,-2048,-1,
        -1,-1,-1,-2048,-2048,-1,-1,-1,-1,-2048,0,-2048,-1,-1,-1,-1,
        -1,-1,-1,-1,0,-2048,0,0,-1,-1,-1,-1,-1,-1,-1,0,
        0,-1,-1,-1,-1,-2048,0,-1,0,-1,-1,-1,-2048,0,0,-1,
        -1,-1,-1,-2048,0,-1,0,-1,-1,-1,-2048,0,0,-1,-1,-1,
        -1,-2048,-1,-1,-1,-2048,-1,-2048,-1,-1,-1,-1,-2048,-1,-2048,-1,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_echo",d.p,origin,mask,208);
#endif
        return kernel_480L_echo(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    if((1))b[(n-(15))&65535]=d.s[4];
    const int v0=fast422::mac18(d.s[1],d.p[2],(256),d.s[0]);
    const int v1=a[(n-(1026))&65535];
    const int v2=fast422::mac18(v1,d.p[6],(256),(0));
    const int v3=fast422::mac18(v0,d.p[9],(256),v2);
    const int v4=a[(n-d.p[10])&65535];
    if((1))a[(n-(1025))&65535]=v3;
    const int v5=fast422::mac18(v4,(255),(256),(0));
    const int v6=a[(n-d.p[15])&65535];
    if((1))a[(n-(256))&65535]=v5;
    const int v7=b[(n-(16))&65535];
    const int v8=fast422::mac18(d.s[3],d.p[4],(256),d.s[2]);
    const int v9=fast422::mac18(v7,d.p[7],(256),v8);
    const int v10=b[(n-(1026))&65535];
    const int v11=fast422::mac18(v10,d.p[11],(256),(0));
    const int v12=fast422::mac18(v9,d.p[16],(256),v11);
    const int v13=b[(n-d.p[17])&65535];
    if((1))b[(n-(1025))&65535]=v12;
    const int v14=fast422::mac18(v6,(255),(256),(0));
    const int v15=a[(n-d.p[23])&65535];
    if((1))a[(n-(512))&65535]=v14;
    const int v16=fast422::mac18(v13,(255),(256),(0));
    const int v17=b[(n-d.p[25])&65535];
    if((1))b[(n-(256))&65535]=v16;
    const int v18=fast422::mac18(v15,(255),(256),(0));
    const int v19=a[(n-(12))&65535];
    if((1))a[(n-(768))&65535]=v18;
    const int v20=fast422::mac18(v17,(255),(256),(0));
    const int v21=b[(n-d.p[33])&65535];
    if((1))b[(n-(512))&65535]=v20;
    const int v22=fast422::mac18(v19,d.p[38],(256),(0));
    const int v23=a[(n-(14))&65535];
    if((1))a[(n-(12))&65535]=v22;
    const int v24=fast422::mac18(v21,(255),(256),(0));
    const int v25=b[(n-(12))&65535];
    if((1))b[(n-(768))&65535]=v24;
    const int v26=fast422::mac18(v23,d.p[46],(256),(0));
    const int v27=a[(n-(16))&65535];
    if((1))a[(n-(14))&65535]=v26;
    const int v28=fast422::mac18(v25,d.p[48],(256),(0));
    const int v29=b[(n-(14))&65535];
    if((1))b[(n-(12))&65535]=v28;
    const int v30=fast422::mac18(v27,d.p[54],(256),(0));
    const int v31=a[(n-(12))&65535];
    if((1))a[(n-(16))&65535]=v30;
    const int v32=fast422::mac18(v29,d.p[56],(256),(0));
    const int v33=b[(n-(16))&65535];
    if((1))b[(n-(14))&65535]=v32;
    const int v34=fast422::mac18(v33,d.p[64],(256),(0));
    const int v35=b[(n-(12))&65535];
    if((1))b[(n-(16))&65535]=v34;
    const int v36=fast422::mac18(L,(16),(16),(0));
    const int v37=a[(n-(14))&65535];
    const int v38=a[(n-(16))&65535];
    const int v39=a[(n-(12))&65535];
    const int v40=a[(n-(14))&65535];
    const int v41=a[(n-(16))&65535];
    const int v42=a[(n-(19))&65535];
    const int v43=a[(n-(64059))&65535];
    if((1))a[(n-(18))&65535]=v36;
    if((1))a[(n-(19))&65535]=v36;
    const int v44=fast422::mac18(v43,d.p[102],(128),v36);
    if((1))a[(n-(64000))&65535]=v44;
    const int v45=fast422::mac18(R,(16),(16),(0));
    const int v46=b[(n-(14))&65535];
    const int v47=b[(n-(16))&65535];
    const int v48=b[(n-(12))&65535];
    const int v49=b[(n-(14))&65535];
    const int v50=b[(n-(16))&65535];
    const int v51=b[(n-(19))&65535];
    const int v52=b[(n-(64041))&65535];
    if((1))b[(n-(18))&65535]=v45;
    if((1))b[(n-(19))&65535]=v45;
    const int v53=fast422::mac18(v52,d.p[113],(128),v45);
    if((1))b[(n-(64000))&65535]=v53;
    const int v54=a[(n-(64248))&65535];
    const int v55=fast422::mac18(v44,d.p[111],(256),v43);
    const int v56=fast422::mac18(v54,d.p[118],(128),v55);
    if((1))a[(n-(64060))&65535]=v56;
    const int v57=fast422::mac18(v53,d.p[119],(256),v52);
    const int v58=b[(n-(64191))&65535];
    const int v59=b[(n-(64060))&65535];
    if((1))b[(n-(64041))&65535]=v57;
    const int v60=fast422::mac18(v58,d.p[126],(128),v59);
    if((1))b[(n-(64060))&65535]=v60;
    const int v61=a[(n-(64752))&65535];
    const int v62=fast422::mac18(v56,d.p[124],(256),v54);
    const int v63=fast422::mac18(v61,d.p[131],(128),v62);
    if((1))a[(n-(64249))&65535]=v63;
    const int v64=fast422::mac18(v60,d.p[132],(256),v58);
    const int v65=b[(n-(64606))&65535];
    const int v66=b[(n-(64249))&65535];
    if((1))b[(n-(64191))&65535]=v64;
    const int v67=fast422::mac18(v63,d.p[137],(256),v61);
    const int v68=a[(n-d.p[138])&65535];
    if((1))a[(n-(19))&65535]=v67;
    const int v69=fast422::mac18(v65,d.p[139],(128),v66);
    if((1))b[(n-(64249))&65535]=v69;
    const int v70=fast422::mac18(v69,d.p[149],(256),v65);
    const int v71=b[(n-d.p[150])&65535];
    if((1))b[(n-(19))&65535]=v70;
    const int v72=fast422::mac18(v68,(16),(16),(0));
    const int v73=fast422::mac18(v67,(0),(16),v72);
    const int v74=a[(n-d.p[148])&65535];
    const int v75=a[(n-d.p[151])&65535];
    if((1))a[(n-(1024))&65535]=v73;
    const int v76=fast422::mac18(v71,(16),(16),(0));
    const int v77=fast422::mac18(v70,(0),(16),v76);
    const int v78=b[(n-d.p[159])&65535];
    const int v79=b[(n-d.p[160])&65535];
    if((1))b[(n-(1024))&65535]=v77;
    const int v80=fast422::mac18(v74,(-128),(256),v75);
    const int v81=fast422::mac18(v74,(-64),(128),v80);
    const int v82=fast422::mac18(v81,d.p[165],(256),v74);
    const int v83=a[(n-d.p[166])&65535];
    const int v84=a[(n-d.p[168])&65535];
    if((1))a[(n-(10))&65535]=v82;
    const int v85=fast422::mac18(v78,(-128),(256),v79);
    const int v86=fast422::mac18(v78,(-64),(128),v85);
    const int v87=fast422::mac18(v86,d.p[172],(256),v78);
    const int v88=b[(n-d.p[173])&65535];
    const int v89=b[(n-d.p[174])&65535];
    if((1))b[(n-(10))&65535]=v87;
    const int v90=fast422::mac18(v83,(-128),(256),v84);
    const int v91=fast422::mac18(v83,(-64),(128),v90);
    const int v92=fast422::mac18(v91,d.p[179],(256),v83);
    const int v93=a[(n-d.p[180])&65535];
    const int v94=a[(n-d.p[182])&65535];
    if((1))a[(n-(12))&65535]=v92;
    const int v95=fast422::mac18(v88,(-128),(256),v89);
    const int v96=fast422::mac18(v88,(-64),(128),v95);
    const int v97=fast422::mac18(v96,d.p[186],(256),v88);
    const int v98=b[(n-d.p[187])&65535];
    const int v99=b[(n-d.p[188])&65535];
    if((1))b[(n-(12))&65535]=v97;
    const int v100=fast422::mac18(v93,(-128),(256),v94);
    const int v101=fast422::mac18(v93,(-64),(128),v100);
    const int v102=fast422::mac18(v101,d.p[193],(256),v93);
    const int v103=a[(n-(10))&65535];
    const int v104=a[(n-(1024))&65535];
    const int v105=a[(n-(12))&65535];
    if((1))a[(n-(14))&65535]=v102;
    const int v106=fast422::mac18(v31,d.p[62],(256),(0));
    const int v107=fast422::mac18(v37,d.p[68],(256),v106);
    const int v108=fast422::mac18(v35,d.p[70],(256),(0));
    const int v109=fast422::mac18(v38,d.p[72],(256),v107);
    const int v110=fast422::mac18(v46,d.p[74],(256),v108);
    const int v111=fast422::mac18(v39,d.p[76],(256),(0));
    const int v112=fast422::mac18(v47,d.p[78],(256),v110);
    const int v113=fast422::mac18(v40,d.p[80],(256),v111);
    const int v114=fast422::mac18(v48,d.p[82],(256),(0));
    const int v115=fast422::mac18(v41,d.p[84],(256),v113);
    const int v116=fast422::mac18(v49,d.p[85],(256),v114);
    const int v117=fast422::mac18(v112,(8),(16),v115);
    const int v118=fast422::mac18(v112,(8),(16),v117);
    const int v119=fast422::mac18(v50,d.p[90],(256),v116);
    const int v120=fast422::mac18(v109,(8),(16),v119);
    const int v121=fast422::mac18(v42,d.p[92],(256),(0));
    const int v122=fast422::mac18(v109,(8),(16),v120);
    const int v123=fast422::mac18(v118,d.p[95],(256),v121);
    const int v124=fast422::mac18(v51,d.p[96],(256),(0));
    const int v125=fast422::mac18(v122,d.p[97],(256),v124);
    const int v126=fast422::mac18(v98,(-128),(256),v99);
    const int v127=fast422::mac18(v98,(-64),(128),v126);
    const int v128=fast422::mac18(v103,d.p[197],(256),v104);
    const int v129=fast422::mac18(v127,d.p[199],(256),v98);
    const int v130=b[(n-(11))&65535];
    const int v131=b[(n-(1024))&65535];
    const int v132=fast422::mac18(v105,d.p[204],(256),v128);
    const int v133=a[(n-(14))&65535];
    const int v134=fast422::mac18(v130,d.p[206],(256),v131);
    const int v135=b[(n-(13))&65535];
    const Stereo out{d.s[5],d.s[6]};
    const int t0=v132;
    const int t1=v133;
    const int t2=v134;
    const int t3=v135;
    const int t4=v129;
    const int t5=v123;
    const int t6=v125;
    d.s[0]=t0;
    d.s[1]=t1;
    d.s[2]=t2;
    d.s[3]=t3;
    d.s[4]=t4;
    d.s[5]=t5;
    d.s[6]=t6;
    return out;
}
