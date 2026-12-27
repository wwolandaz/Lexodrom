bool check_300L_studio1_5_5(const int* p){
    alignas(64) static constexpr int origin[]={
        0,0,0,0,5000,1,255,0,5000,1,255,0,0,0,-255,1,
        -255,1,0,0,0,1,0,1,0,1,0,1,0,0,6929,1,
        255,0,6929,1,255,0,0,0,-255,1,-255,1,0,0,0,1,
        0,1,0,1,0,1,0,0,6928,1,0,0,6928,1,0,0,
        0,0,0,1,0,1,2000,1,0,1,2000,1,0,1,0,0,
        0,1,0,1,0,1,0,1,6928,6928,3000,1,255,1,3000,1,
        255,1,0,0,0,1,0,1,0,0,127000,1,0,0,127000,1,
        0,0,0,0,0,1,0,1,0,1,0,1,0,1,0,1,
        0,0,0,1,0,1,0,1,0,1,6929,6929,1000,1,255,1,
        1000,1,255,1,0,0,0,1,0,1,0,0,6950,1,0,0,
        6950,1,0,0,0,0,0,1,0,1,0,0,0,0,0,0,
        5965,1,0,0,5965,1,0,0,0,0,0,1,0,1,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,8,8,8,8,128,0,128,0,
        128,1,128,1,0,0,0,0,0,0,0,0,0,1,0,1,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        -1,-1,0,0,-1,-1,-1,-1,-1,-1,-1,-1,0,0,-1,-1,
        -1,-1,0,0,0,-1,0,-1,0,-1,0,-1,0,0,-1,-1,
        -1,-1,-1,-1,-1,-1,0,0,-1,-1,-1,-1,0,0,0,-1,
        0,-1,0,-1,0,-1,0,0,-1,-1,0,-1,-1,-1,0,-1,
        0,0,0,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,0,0,
        0,-1,0,-1,0,-1,0,-1,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,0,0,0,-1,0,-1,0,0,-1,-1,0,-1,-1,-1,
        0,-1,0,0,0,-1,0,-1,-1,-1,0,-1,-1,-1,0,-1,
        0,0,0,-1,0,-1,0,-1,0,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,0,0,0,-1,0,-1,0,0,-1,-1,0,-1,
        -1,-1,0,-1,0,0,0,-1,0,-1,-1,-1,0,0,0,0,
        -1,-1,0,-1,-1,-1,0,-1,0,0,0,-1,0,-1,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
        0,0,0,0,0,0,0,0,-1,-1,-1,-1,-1,-1,-1,-1,
        -1,-1,-1,-1,-1,-1,0,0,0,0,0,0,0,-1,0,-1,
        -1,-1,-1,-1,-1,-1,0,0,0,0,0,0,0,0,0,0,
    };
    return fast422::matches(p,origin,mask);
}
Stereo fast_300L_studio1_5_5(Dsp &d,uint32_t n,int L,int R){
#ifdef TRACE_ROUTES
    if(!check_300L_studio1_5_5(d.p))std::abort();
#endif
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    auto &s=d.s; const auto &p=d.p;
    int out[4]{};
    const int v0=(0)?Dsp::mac20(s[4],(0),16,0):s[4];
    const int v1=a[(n-p[2])&262143];
    if((1))a[(n-(5000))&262143]=v0;
    const int v2=(0)?Dsp::mac20(s[8],(0),16,0):s[8];
    const int v3=b[(n-p[3])&262143];
    if((1))b[(n-(5000))&262143]=v2;
    const int v4=a[(n-p[12])&262143];
    const int v5=(1)?v0:a[(n-(5000))&262143];
    const int v6=Dsp::mac20(v1,(255),256,(0)?v5:0);
    const int v7=Dsp::mac20(v4,(-255),256,(1)?v6:0);
    const int v8=a[(n-p[18])&262143];
    const int v9=Dsp::mac20(v8,p[20],256,(1)?v6:0);
    const int v10=Dsp::mac20(v7,p[24],256,(1)?v9:0);
    const int v11=a[(n-p[28])&262143];
    if((1))a[(n-(6929))&262143]=v10;
    const int v12=b[(n-p[13])&262143];
    const int v13=(1)?v2:b[(n-(5000))&262143];
    const int v14=Dsp::mac20(v3,(255),256,(0)?v13:0);
    const int v15=Dsp::mac20(v12,(-255),256,(1)?v14:0);
    const int v16=b[(n-p[19])&262143];
    const int v17=Dsp::mac20(v16,p[22],256,(1)?v14:0);
    const int v18=Dsp::mac20(v15,p[26],256,(1)?v17:0);
    const int v19=b[(n-p[29])&262143];
    if((1))b[(n-(6929))&262143]=v18;
    const int v20=a[(n-p[38])&262143];
    const int v21=(1)?v10:a[(n-(6929))&262143];
    const int v22=Dsp::mac20(v11,(255),256,(0)?v21:0);
    const int v23=Dsp::mac20(v20,(-255),256,(1)?v22:0);
    const int v24=a[(n-p[44])&262143];
    const int v25=Dsp::mac20(v24,p[46],256,(1)?v22:0);
    const int v26=Dsp::mac20(v23,p[50],256,(1)?v25:0);
    const int v27=a[(n-p[54])&262143];
    if((1))a[(n-(6928))&262143]=v26;
    const int v28=b[(n-p[39])&262143];
    const int v29=(1)?v18:b[(n-(6929))&262143];
    const int v30=Dsp::mac20(v19,(255),256,(0)?v29:0);
    const int v31=Dsp::mac20(v28,(-255),256,(1)?v30:0);
    const int v32=b[(n-p[45])&262143];
    const int v33=Dsp::mac20(v32,p[48],256,(1)?v30:0);
    const int v34=Dsp::mac20(v31,p[52],256,(1)?v33:0);
    const int v35=b[(n-p[55])&262143];
    if((1))b[(n-(6928))&262143]=v34;
    const int v36=a[(n-p[64])&262143];
    const int v37=(1)?v26:a[(n-(6928))&262143];
    const int v38=Dsp::mac20(v27,p[58],256,(0)?v37:0);
    const int v39=Dsp::mac20(v36,p[66],128,(1)?v38:0);
    if((1))a[(n-(2000))&262143]=v39;
    const int v40=b[(n-p[65])&262143];
    const int v41=(1)?v34:b[(n-(6928))&262143];
    const int v42=Dsp::mac20(v35,p[62],256,(0)?v41:0);
    const int v43=Dsp::mac20(v40,p[68],128,(1)?v42:0);
    if((1))b[(n-(2000))&262143]=v43;
    const int v44=a[(n-p[78])&262143];
    const int v45=Dsp::mac20(v39,p[72],256,(1)?v36:0);
    const int v46=Dsp::mac20(v44,p[80],128,(1)?v45:0);
    const int v47=a[(n-(6928))&262143];
    if((1))a[(n-(3000))&262143]=v46;
    const int v48=b[(n-p[79])&262143];
    const int v49=Dsp::mac20(v43,p[76],256,(1)?v40:0);
    const int v50=Dsp::mac20(v48,p[82],128,(1)?v49:0);
    const int v51=b[(n-(6928))&262143];
    if((1))b[(n-(3000))&262143]=v50;
    const int v52=a[(n-p[98])&262143];
    const int v53=Dsp::mac20(v46,p[84],256,(1)?v44:0);
    const int v54=Dsp::mac20(v47,(255),256,(1)?v53:0);
    const int v55=Dsp::mac20(v52,p[100],256,(1)?v54:0);
    const int v56=a[(n-p[104])&262143];
    if((1))a[(n-(127000))&262143]=v55;
    const int v57=b[(n-p[99])&262143];
    const int v58=Dsp::mac20(v50,p[86],256,(1)?v48:0);
    const int v59=Dsp::mac20(v51,(255),256,(1)?v58:0);
    const int v60=Dsp::mac20(v57,p[102],256,(1)?v59:0);
    const int v61=b[(n-p[105])&262143];
    if((1))b[(n-(127000))&262143]=v60;
    const int v62=a[(n-p[114])&262143];
    const int v63=(1)?v55:a[(n-(127000))&262143];
    const int v64=Dsp::mac20(v56,p[108],256,(0)?v63:0);
    const int v65=Dsp::mac20(v62,p[116],128,(1)?v64:0);
    if((1))a[(n-(0))&262143]=v65;
    const int v66=b[(n-p[115])&262143];
    const int v67=(1)?v60:b[(n-(127000))&262143];
    const int v68=Dsp::mac20(v61,p[112],256,(0)?v67:0);
    const int v69=Dsp::mac20(v66,p[118],128,(1)?v68:0);
    if((1))b[(n-(0))&262143]=v69;
    const int v70=a[(n-p[128])&262143];
    const int v71=Dsp::mac20(v65,p[122],256,(1)?v62:0);
    const int v72=Dsp::mac20(v70,p[130],128,(1)?v71:0);
    const int v73=a[(n-(6929))&262143];
    if((1))a[(n-(1000))&262143]=v72;
    const int v74=b[(n-p[129])&262143];
    const int v75=Dsp::mac20(v69,p[126],256,(1)?v66:0);
    const int v76=Dsp::mac20(v74,p[132],128,(1)?v75:0);
    const int v77=b[(n-(6929))&262143];
    if((1))b[(n-(1000))&262143]=v76;
    const int v78=a[(n-p[148])&262143];
    const int v79=Dsp::mac20(v72,p[134],256,(1)?v70:0);
    const int v80=Dsp::mac20(v73,(255),256,(1)?v79:0);
    const int v81=Dsp::mac20(v78,p[150],256,(1)?v80:0);
    const int v82=a[(n-p[154])&262143];
    if((1))a[(n-(6950))&262143]=v81;
    const int v83=b[(n-p[149])&262143];
    const int v84=Dsp::mac20(v76,p[136],256,(1)?v74:0);
    const int v85=Dsp::mac20(v77,(255),256,(1)?v84:0);
    const int v86=Dsp::mac20(v83,p[152],256,(1)?v85:0);
    const int v87=b[(n-p[155])&262143];
    if((1))b[(n-(6950))&262143]=v86;
    const int v88=(0)?Dsp::mac20(s[9],(0),16,0):s[9];
    const int v89=(1)?v81:a[(n-(6950))&262143];
    const int v90=a[(n-p[164])&262143];
    const int v91=a[(n-p[174])&262143];
    if((1))a[(n-(5965))&262143]=v88;
    const int v92=(0)?Dsp::mac20(s[10],(0),16,0):s[10];
    const int v93=(1)?v86:b[(n-(6950))&262143];
    const int v94=b[(n-p[165])&262143];
    const int v95=b[(n-p[175])&262143];
    if((1))b[(n-(5965))&262143]=v92;
    const int v96=Dsp::mac20(v82,p[158],256,(0)?v89:0);
    const int v97=Dsp::mac20(v87,p[162],256,(0)?v93:0);
    const int v98=Dsp::mac20(v90,p[166],256,(1)?v96:0);
    const int v99=Dsp::mac20(v94,p[168],256,(1)?v97:0);
    const int v100=(1)?v88:a[(n-(5965))&262143];
    const int v101=Dsp::mac20(v91,p[178],256,(0)?v100:0);
    const int v102=(1)?v92:b[(n-(5965))&262143];
    const int v103=Dsp::mac20(v95,p[182],256,(0)?v102:0);
    const int v104=a[(n-p[184])&262143];
    const int v105=b[(n-p[185])&262143];
    const int v106=Dsp::mac20(v104,p[186],256,(1)?v101:0);
    const int v107=Dsp::mac20(v105,p[188],256,(1)?v103:0);
    const int v108=Dsp::mac20(L,p[238],256,p[239]?L:0);
    const int v109=Dsp::mac20(R,p[240],256,p[241]?R:0);
    const int v110=Dsp::mac20(R,p[244],256,p[245]?R:0);
    const int v111=Dsp::mac20(L,p[246],256,p[247]?L:0);
    const int v112=(8)?Dsp::mac20(v108,(8),16,v110):v110;
    const int v113=(8)?Dsp::mac20(v109,(8),16,v111):v111;
    const int v114=(8)?Dsp::mac20(v108,(8),16,v112):v112;
    const int v115=(8)?Dsp::mac20(v109,(8),16,v113):v113;
    const int v116=Dsp::mac20(v98,(128),256,(0)?v98:0);
    const int v117=Dsp::mac20(v99,(128),256,(0)?v99:0);
    const int v118=Dsp::mac20(v106,(128),256,(1)?v116:0);
    const int v119=Dsp::mac20(v107,(128),256,(1)?v117:0);
    const int v120=(0)?Dsp::mac20(s[11],(0),16,0):s[11];
    const int v121=(0)?Dsp::mac20(s[0],(0),16,0):s[0];
    const int v122=Dsp::mac20(v114,p[262],256,p[263]?v114:0);
    const int v123=Dsp::mac20(v115,p[264],256,p[265]?v115:0);
    const int v124=Dsp::mac20(v118,p[268],256,(1)?v122:0);
    const int v125=Dsp::mac20(v119,p[270],256,(1)?v123:0);
    const int v126=(0)?Dsp::mac20(v120,(0),16,v124):v124;
    const int v127=(0)?Dsp::mac20(v121,(0),16,v125):v125;
    const int v128=(0)?Dsp::mac20(v124,(0),16,v126):v126;
    const int v129=(0)?Dsp::mac20(v125,(0),16,v127):v127;
    const int v130=(0)?Dsp::mac20(v124,(0),16,v128):v128;
    const int v131=(0)?Dsp::mac20(v125,(0),16,v129):v129;
    out[0]=v121;out[1]=v120;
    const int next0=v124;
    const int next1=v124;
    const int next2=v130;
    const int next3=v118;
    const int next4=v114;
    const int next5=v125;
    const int next6=v131;
    const int next7=v119;
    const int next8=v115;
    const int next9=v114;
    const int next10=v115;
    const int next11=v125;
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
