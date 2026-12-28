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
    a[(n-211)&65535] = d.s[0];
    const int acc1 = fast422::mac18(d.s[3], d.p[3], 256, d.s[2]);
    const int tapB1 = b[(n-204)&65535];
    b[(n-211)&65535] = acc1;
    const int acc2 = fast422::mac18(d.s[0], d.p[5], 256, fast422::mac18(d.s[1], d.p[0], 256, 0));
    const int tapA1 = a[(n-310)&65535];
    a[(n-203)&65535] = acc2;
    const int acc3 = fast422::mac18(acc1, d.p[15], 256, fast422::mac18(tapB1, d.p[7], 256, 0));
    const int tapB2 = b[(n-310)&65535];
    b[(n-203)&65535] = acc3;
    const int tapA2 = a[(n-d.p[14])&65535];
    const int tapA3 = a[(n-312)&65535];
    a[(n-53)&65535] = fast422::mac18(d.s[0], 8, 16, fast422::mac18(d.s[0], 8, 16, acc2));
    const int tapB3 = b[(n-d.p[26])&65535];
    const int tapB4 = b[(n-312)&65535];
    b[(n-53)&65535] = fast422::mac18(acc1, 8, 16, fast422::mac18(acc1, 8, 16, acc3));
    const int acc6 = fast422::mac18(tapA3, d.p[22], 16, fast422::mac18(tapA2, d.p[17], 16, 0));
    const int acc7 = fast422::mac18(acc6, d.p[33], 256, fast422::mac18(tapA1, d.p[29], 256, 0));
    const int tapA4 = a[(n-302)&65535];
    a[(n-309)&65535] = acc7;
    const int acc8 = fast422::mac18(tapB4, d.p[30], 16, fast422::mac18(tapB3, d.p[27], 16, 0));
    const int acc9 = fast422::mac18(acc8, d.p[39], 256, fast422::mac18(tapB2, d.p[35], 256, 0));
    const int tapB5 = b[(n-302)&65535];
    b[(n-309)&65535] = acc9;
    const int acc10 = fast422::mac18(acc7, d.p[41], 256, fast422::mac18(tapA4, d.p[36], 256, 0));
    a[(n-301)&65535] = acc10;
    const int acc11 = fast422::mac18(acc9, d.p[50], 256, fast422::mac18(tapB5, d.p[42], 256, 0));
    b[(n-301)&65535] = acc11;
    const int acc12 = fast422::mac18(acc7, 8, 16, fast422::mac18(acc7, 8, 16, acc10));
    const int sum_24 = fast422::mac18(a[(n-312)&65535], d.p[54], 256, 0);
    const int acc13 = fast422::mac18(acc12, d.p[57], 256, sum_24);
    const int tapA6 = a[(n-304)&65535];
    a[(n-311)&65535] = acc13;
    const int acc14 = fast422::mac18(acc9, 8, 16, fast422::mac18(acc9, 8, 16, acc11));
    const int sum_28 = fast422::mac18(b[(n-312)&65535], d.p[59], 256, 0);
    const int acc15 = fast422::mac18(acc14, d.p[63], 256, sum_28);
    const int tapB7 = b[(n-304)&65535];
    b[(n-311)&65535] = acc15;
    const int acc16 = fast422::mac18(acc13, d.p[65], 256, fast422::mac18(tapA6, d.p[60], 256, 0));
    const int tapA7 = a[(n-53)&65535];
    a[(n-303)&65535] = acc16;
    const int acc17 = fast422::mac18(acc13, 8, 16, fast422::mac18(acc13, 8, 16, acc16));
    const int tapA8 = a[(n-51)&65535];
    a[(n-55)&65535] = acc17;
    const int acc18 = fast422::mac18(acc15, d.p[75], 256, fast422::mac18(tapB7, d.p[67], 256, 0));
    const int tapB8 = b[(n-53)&65535];
    b[(n-303)&65535] = acc18;
    const int acc19 = fast422::mac18(acc15, 8, 16, fast422::mac18(acc15, 8, 16, acc18));
    const int tapB9 = b[(n-51)&65535];
    b[(n-55)&65535] = acc19;
    const int sum_39 = fast422::mac18(acc19, d.p[93], 16, fast422::mac18(tapB9, d.p[89], 16, 0));
    const int acc20 = fast422::mac18(b[(n-53)&65535], d.p[97], 16, sum_39);
    const int sum_42 = fast422::mac18(acc17, d.p[83], 16, fast422::mac18(tapA8, d.p[77], 16, 0));
    const int acc21 = fast422::mac18(a[(n-53)&65535], d.p[87], 16, sum_42);
    const int sum_44 = fast422::mac18(a[(n-51)&65535], d.p[92], 16, 0);
    const int sum_45 = fast422::mac18(tapA7, d.p[95], 16, sum_44);
    const int acc22 = fast422::mac18(a[(n-55)&65535], d.p[99], 16, sum_45);
    const int acc23 = fast422::mac18(acc20, 8, 16, fast422::mac18(acc20, 8, 16, acc22));
    const int sum_50 = fast422::mac18(a[(n-d.p[108])&65535], d.p[110], 16, 0);
    const int sum_51 = fast422::mac18(a[(n-112)&65535], d.p[113], 16, sum_50);
    const int sum_53 = fast422::mac18(a[(n-d.p[117])&65535], d.p[120], 256, 0);
    const int tapA15 = a[(n-109)&65535];
    a[(n-400)&65535] = fast422::mac18(L, 15, 16, sum_53);
    const int sum_56 = fast422::mac18(b[(n-d.p[126])&65535], d.p[130], 256, 0);
    const int tapB12 = b[(n-51)&65535];
    const int tapB13 = b[(n-55)&65535];
    const int tapB14 = b[(n-112)&65535];
    const int tapB15 = b[(n-d.p[115])&65535];
    const int tapB16 = b[(n-109)&65535];
    b[(n-400)&65535] = fast422::mac18(R, 15, 16, sum_56);
    const int acc27 = fast422::mac18(sum_51, d.p[135], 256, fast422::mac18(tapA15, d.p[131], 256, 0));
    const int tapA16 = a[(n-101)&65535];
    a[(n-108)&65535] = acc27;
    const int sum_61 = fast422::mac18(tapB8, d.p[102], 16, fast422::mac18(tapB12, d.p[100], 16, 0));
    const int sum_64 = fast422::mac18(acc21, 8, 16, fast422::mac18(tapB13, d.p[106], 16, sum_61));
    const int acc29 = fast422::mac18(acc21, 8, 16, sum_64);
    const int sum_67 = fast422::mac18(tapB14, d.p[119], 16, fast422::mac18(tapB15, d.p[118], 16, 0));
    const int acc32 = fast422::mac18(sum_67, d.p[141], 256, fast422::mac18(tapB16, d.p[137], 256, 0));
    const int tapB17 = b[(n-101)&65535];
    b[(n-108)&65535] = acc32;
    const int acc33 = fast422::mac18(acc27, d.p[143], 256, fast422::mac18(tapA16, d.p[138], 256, 0));
    a[(n-100)&65535] = acc33;
    const int sum_74 = fast422::mac18(tapB17, d.p[144], 256, 0);
    const int acc34 = fast422::mac18(acc32, d.p[152], 256, sum_74);
    b[(n-100)&65535] = acc34;
    const int acc35 = fast422::mac18(acc27, 8, 16, fast422::mac18(acc27, 8, 16, acc33));
    const int sum_78 = fast422::mac18(a[(n-111)&65535], d.p[156], 256, 0);
    const int acc36 = fast422::mac18(acc35, d.p[159], 256, sum_78);
    const int tapA18 = a[(n-103)&65535];
    a[(n-110)&65535] = acc36;
    const int acc37 = fast422::mac18(acc32, 8, 16, fast422::mac18(acc32, 8, 16, acc34));
    const int sum_82 = fast422::mac18(b[(n-111)&65535], d.p[161], 256, 0);
    const int acc38 = fast422::mac18(acc37, d.p[165], 256, sum_82);
    const int tapB19 = b[(n-103)&65535];
    b[(n-110)&65535] = acc38;
    const int sum_84 = fast422::mac18(tapA18, d.p[162], 256, 0);
    const int acc39 = fast422::mac18(acc36, d.p[167], 256, sum_84);
    const int tapA19 = a[(n-209)&65535];
    a[(n-102)&65535] = acc39;
    const int sum_86 = fast422::mac18(tapB19, d.p[169], 256, 0);
    const int acc40 = fast422::mac18(acc38, d.p[177], 256, sum_86);
    const int tapB20 = b[(n-209)&65535];
    b[(n-102)&65535] = acc40;
    const int tapA20 = a[(n-d.p[176])&65535];
    const int tapA21 = a[(n-211)&65535];
    a[(n-50)&65535] = fast422::mac18(acc36, 8, 16, fast422::mac18(acc36, 8, 16, acc39));
    const int tapB21 = b[(n-d.p[188])&65535];
    const int tapB22 = b[(n-211)&65535];
    b[(n-50)&65535] = fast422::mac18(acc38, 8, 16, fast422::mac18(acc38, 8, 16, acc40));
    const int acc43 = fast422::mac18(tapA21, d.p[184], 16, fast422::mac18(tapA20, d.p[179], 16, 0));
    const int sum_94 = fast422::mac18(tapA19, d.p[191], 256, 0);
    const int acc44 = fast422::mac18(acc43, d.p[195], 256, sum_94);
    const int tapA22 = a[(n-201)&65535];
    a[(n-208)&65535] = acc44;
    const int acc45 = fast422::mac18(tapB22, d.p[192], 16, fast422::mac18(tapB21, d.p[189], 16, 0));
    const int sum_98 = fast422::mac18(tapB20, d.p[197], 256, 0);
    const int acc46 = fast422::mac18(acc45, d.p[201], 256, sum_98);
    const int tapB23 = b[(n-201)&65535];
    b[(n-208)&65535] = acc46;
    const int sum_100 = fast422::mac18(tapA22, d.p[198], 256, 0);
    const int acc47 = fast422::mac18(acc44, d.p[203], 256, sum_100);
    a[(n-200)&65535] = acc47;
    const int sum_102 = fast422::mac18(tapB23, d.p[204], 256, 0);
    const int acc48 = fast422::mac18(acc46, d.p[212], 256, sum_102);
    b[(n-200)&65535] = acc48;
    const int acc49 = fast422::mac18(acc44, 8, 16, fast422::mac18(acc44, 8, 16, acc47));
    const int acc51 = fast422::mac18(a[(n-211)&65535], d.p[216], 256, 0);
    const int acc52 = fast422::mac18(acc46, 8, 16, fast422::mac18(acc46, 8, 16, acc48));
    const int acc53 = fast422::mac18(acc49, d.p[219], 256, acc51);
    const int tapA24 = a[(n-203)&65535];
    const int acc54 = fast422::mac18(b[(n-211)&65535], d.p[221], 256, 0);
    const Stereo out{d.s[4], d.s[5]};
    d.s[0] = acc53;
    d.s[1] = tapA24;
    d.s[2] = acc54;
    d.s[3] = acc52;
    d.s[4] = acc23;
    d.s[5] = acc29;
    return out;
}
