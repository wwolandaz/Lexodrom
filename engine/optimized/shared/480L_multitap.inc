Stereo kernel_480L_multitap(Dsp &d,uint32_t n,int L,int R);
Stereo fast_480L_multitap(Dsp &d,uint32_t n,int L,int R){
    alignas(64) static constexpr int origin[]={
        0,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,
        -1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,
        -1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,
        -1024,0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,65004,65004,-1024,0,
        -1024,-1024,0,-1024,65003,1,-1024,-1024,65003,1,16,-1024,-1024,39000,1,-1024,
        65005,-1024,-1024,-1024,0,65005,65004,1,-1024,39000,1,255,65007,0,-1024,-1024,
        -1024,65004,1,65006,1,255,65007,255,64059,-1024,-1024,-1024,65006,1,64000,1,
        255,64041,-1024,64248,-1024,-1024,64000,1,64060,1,-1024,64191,-1024,64752,64060,-1024,
        64041,1,-1024,64060,1,64249,1,-1024,64606,-1024,0,64249,-1024,64191,1,-1024,
        0,64249,1,65535,1,-1024,0,-1024,0,-1024,0,-1024,0,0,1,-1024,
        0,-1024,0,-1024,0,-1024,0,-1024,0,-1024,0,0,0,0,0,0,
    };
    alignas(64) static constexpr int mask[]={
        0,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,
        -2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,
        -2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,
        -2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,-1,-1,-2048,0,
        -2048,-2048,0,-2048,-1,-1,-2048,-2048,-1,-1,-1,-2048,-2048,-1,-1,-2048,
        -1,-2048,-2048,-2048,-1,-1,-1,-1,-2048,-1,-1,-1,-1,-1,-2048,-2048,
        -2048,-1,-1,-1,-1,-1,-1,-1,-1,-2048,-2048,-2048,-1,-1,-1,-1,
        -1,-1,-2048,-1,-2048,-2048,-1,-1,-1,-1,-2048,-1,-2048,-1,-1,-2048,
        -1,-1,-2048,-1,-1,-1,-1,-2048,-1,-2048,0,-1,-2048,-1,-1,-2048,
        0,-1,-1,-1,-1,-2048,0,-2048,0,-2048,0,-2048,0,-1,-1,-2048,
        0,-2048,0,-2048,0,-2048,0,-2048,0,-2048,0,0,0,0,0,0,
    };
    if(!fast422::matches(d.p,origin,mask)) [[unlikely]] {
#ifdef TRACE_ROUTES
        fast422::miss("480L_multitap",d.p,origin,mask,171);
#endif
        return kernel_480L_multitap(d,n,L,R);
    }
    int* __restrict a=d.a.data(); int* __restrict b=d.b.data();
    // This product crosses the frame boundary. Its five low gain bits
    // were latched one frame earlier than the three high bits.
    const unsigned magnitude=unsigned(d.p[0]<0?-d.p[0]:d.p[0]);
    const unsigned low=n?unsigned(d.s[6]):(magnitude&31);
    const int gain=(d.p[0]>0?1:-1)*int((magnitude&224)|low);
    d.s[6] = int(magnitude&31);
    const int v14 = fast422::mac18(d.s[1], d.p[2], 256, d.s[0]);
    const int v15 = fast422::mac18(a[(n-d.p[3])&65535], d.p[6], 256, v14);
    const int v16 = fast422::mac18(a[(n-d.p[7])&65535], d.p[10], 256, v15);
    const int v17 = fast422::mac18(a[(n-d.p[11])&65535], d.p[14], 256, v16);
    const int v18 = fast422::mac18(a[(n-d.p[15])&65535], d.p[18], 256, v17);
    const int v19 = fast422::mac18(a[(n-d.p[19])&65535], d.p[22], 256, v18);
    const int v20 = fast422::mac18(a[(n-d.p[23])&65535], d.p[26], 256, v19);
    const int v21 = fast422::mac18(a[(n-d.p[27])&65535], d.p[30], 256, v20);
    const int v22 = fast422::mac18(a[(n-d.p[31])&65535], d.p[34], 256, v21);
    const int v23 = fast422::mac18(a[(n-d.p[35])&65535], d.p[38], 256, v22);
    const int v24 = fast422::mac18(a[(n-d.p[39])&65535], d.p[42], 256, v23);
    const int v25 = fast422::mac18(a[(n-d.p[43])&65535], d.p[46], 256, v24);
    const int v26 = fast422::mac18(a[(n-d.p[47])&65535], d.p[50], 256, v25);
    const int v27 = fast422::mac18(a[(n-d.p[51])&65535], d.p[54], 256, v26);
    const int v28 = fast422::mac18(a[(n-d.p[55])&65535], d.p[58], 256, v27);
    const int v30 = fast422::mac18(a[(n-d.p[59])&65535], d.p[64], 256, 0);
    const int v32 = a[(n-65004)&65535];
    a[(n-65003)&65535] = fast422::mac18(v28, d.p[67], 256, v30);
    const int v49 = fast422::mac18(d.s[3], gain, 256, d.s[2]);
    const int v50 = fast422::mac18(b[(n-d.p[1])&65535], d.p[4], 256, v49);
    const int v51 = fast422::mac18(b[(n-d.p[5])&65535], d.p[8], 256, v50);
    const int v52 = fast422::mac18(b[(n-d.p[9])&65535], d.p[12], 256, v51);
    const int v53 = fast422::mac18(b[(n-d.p[13])&65535], d.p[16], 256, v52);
    const int v54 = fast422::mac18(b[(n-d.p[17])&65535], d.p[20], 256, v53);
    const int v55 = fast422::mac18(b[(n-d.p[21])&65535], d.p[24], 256, v54);
    const int v56 = fast422::mac18(b[(n-d.p[25])&65535], d.p[28], 256, v55);
    const int v57 = fast422::mac18(b[(n-d.p[29])&65535], d.p[32], 256, v56);
    const int v58 = fast422::mac18(b[(n-d.p[33])&65535], d.p[36], 256, v57);
    const int v59 = fast422::mac18(b[(n-d.p[37])&65535], d.p[40], 256, v58);
    const int v60 = fast422::mac18(b[(n-d.p[41])&65535], d.p[44], 256, v59);
    const int v61 = fast422::mac18(b[(n-d.p[45])&65535], d.p[48], 256, v60);
    const int v62 = fast422::mac18(b[(n-d.p[49])&65535], d.p[52], 256, v61);
    const int v63 = fast422::mac18(b[(n-d.p[53])&65535], d.p[56], 256, v62);
    const int v64 = fast422::mac18(b[(n-d.p[57])&65535], d.p[62], 256, v63);
    const int v65 = fast422::mac18(b[(n-d.p[63])&65535], d.p[65], 256, v64);
    const int v67 = fast422::mac18(b[(n-d.p[66])&65535], d.p[70], 256, 0);
    const int v69 = b[(n-65004)&65535];
    b[(n-65003)&65535] = fast422::mac18(v65, d.p[71], 256, v67);
    a[(n-39000)&65535] = fast422::mac18(L, 16, 16, 0);
    const int v72 = fast422::mac18(R, d.p[79], 256, fast422::mac18(L, d.p[75], 256, 0));
    const int v74 = fast422::mac18(a[(n-65005)&65535], d.p[82], 16, 0);
    const int v75 = fast422::mac18(v72, d.p[83], 16, v74);
    a[(n-65004)&65535] = v75;
    const int v77 = b[(n-65005)&65535];
    b[(n-39000)&65535] = Dsp::clip18(R);
    const int v79 = fast422::mac18(R, d.p[81], 256, fast422::mac18(L, d.p[76], 256, 0));
    const int v82 = fast422::mac18(v79, d.p[95], 16, fast422::mac18(v77, d.p[88], 16, 0));
    b[(n-65004)&65535] = v82;
    const int v83 = fast422::mac18(v72, 255, 256, v75);
    const int v85 = fast422::mac18(a[(n-65007)&65535], d.p[94], 16, 0);
    const int v86 = fast422::mac18(v83, d.p[96], 16, v85);
    a[(n-65006)&65535] = v86;
    const int v87 = fast422::mac18(v79, 255, 256, v82);
    const int v89 = fast422::mac18(b[(n-65007)&65535], d.p[105], 16, 0);
    const int v90 = fast422::mac18(v87, d.p[106], 16, v89);
    b[(n-65006)&65535] = v90;
    const int v91 = a[(n-64059)&65535];
    const int v93 = fast422::mac18(v91, d.p[107], 128, fast422::mac18(v83, 255, 256, v86));
    a[(n-64000)&65535] = v93;
    const int v94 = b[(n-64041)&65535];
    const int v96 = fast422::mac18(v94, d.p[116], 128, fast422::mac18(v87, 255, 256, v90));
    b[(n-64000)&65535] = v96;
    const int v97 = a[(n-64248)&65535];
    const int v99 = fast422::mac18(v97, d.p[117], 128, fast422::mac18(v93, d.p[114], 256, v91));
    a[(n-64060)&65535] = v99;
    const int v101 = b[(n-64191)&65535];
    const int v102 = b[(n-64060)&65535];
    b[(n-64041)&65535] = fast422::mac18(v96, d.p[122], 256, v94);
    const int v103 = fast422::mac18(v101, d.p[127], 128, v102);
    b[(n-64060)&65535] = v103;
    const int v104 = a[(n-64752)&65535];
    const int v105 = fast422::mac18(v99, d.p[124], 256, v97);
    const int v106 = fast422::mac18(v104, d.p[130], 128, v105);
    a[(n-64249)&65535] = v106;
    const int v108 = b[(n-64606)&65535];
    const int v109 = b[(n-64249)&65535];
    b[(n-64191)&65535] = fast422::mac18(v103, d.p[135], 256, v101);
    const int v110 = fast422::mac18(v108, d.p[140], 128, v109);
    b[(n-64249)&65535] = v110;
    const int v112 = fast422::mac18(v106, d.p[137], 256, v104);
    const int v114 = a[(n-d.p[144])&65535];
    a[(n-65535)&65535] = fast422::mac18(a[(n-d.p[138])&65535], d.p[143], 256, v112);
    const int v116 = fast422::mac18(v110, d.p[149], 256, v108);
    const int v118 = b[(n-d.p[154])&65535];
    b[(n-0)&65535] = fast422::mac18(b[(n-d.p[150])&65535], d.p[153], 256, v116);
    const int v119 = fast422::mac18(v114, d.p[151], 256, 0);
    const int v121 = fast422::mac18(a[(n-d.p[152])&65535], d.p[155], 256, v119);
    const int v123 = fast422::mac18(v118, d.p[159], 256, 0);
    const int v125 = fast422::mac18(a[(n-d.p[156])&65535], d.p[161], 256, v121);
    const int v127 = fast422::mac18(b[(n-d.p[160])&65535], d.p[163], 256, v123);
    const int v129 = fast422::mac18(a[(n-d.p[162])&65535], d.p[165], 256, v125);
    const int v131 = fast422::mac18(b[(n-d.p[164])&65535], d.p[167], 256, v127);
    const int v132 = b[(n-d.p[168])&65535];
    const int v133 = fast422::mac18(a[(n-d.p[166])&65535], d.p[169], 256, v129);
    const int v134 = a[(n-d.p[170])&65535];
    const Stereo out{d.s[4],d.s[5]};
    d.s[0] = v133;
    d.s[1] = v134;
    d.s[2] = v131;
    d.s[3] = v132;
    d.s[4] = v32;
    d.s[5] = v69;
    return out;
}
