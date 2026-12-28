# 300L/studio0_0_0
# Single machine. Hall and room reverbs.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/300L/
#   300-0.hpp, 300-1.hpp, 300-10.hpp, 300-11.hpp, 300-12.hpp
#   300-13.hpp, 300-14.hpp, 300-15.hpp, 300-16.hpp, 300-17.hpp
#   300-18.hpp, 300-19.hpp, 300-2.hpp, 300-20.hpp, 300-21.hpp
#   300-22.hpp, 300-23.hpp, 300-24.hpp, 300-25.hpp, 300-26.hpp
#   300-27.hpp, 300-28.hpp, 300-29.hpp, 300-3.hpp, 300-4.hpp
#   300-5.hpp, 300-50.hpp, 300-51.hpp, 300-52.hpp, 300-53.hpp
#   300-54.hpp, 300-58.hpp, 300-6.hpp, 300-60.hpp, 300-61.hpp
#   300-62.hpp, 300-63.hpp, 300-7.hpp, 300-8.hpp, 300-9.hpp

acc1 = mac20(L, p[9], 256, mac20(R, p[2], 256, R, p[3]), p[10])
tapA1 = tapA(p[14])
writeA(p[16], acc1, p[17])

acc2 = mac20(R, p[12], 256, mac20(L, p[4], 256, L, p[5]), p[13])
tapB1 = tapB(p[15])
writeB(p[20], acc2, p[21])

acc3 = mac20(tapA1, p[18], 256, s[7], p[19])
returnA1 = readThroughA(p[17], acc1, p[16])
tapA2 = tapA(p[26])
writeA(p[28], acc3, p[29])

acc4 = mac20(tapB1, p[22], 256, s[8], p[23])
returnB1 = readThroughB(p[21], acc2, p[20])
tapB2 = tapB(p[27])
writeB(p[32], acc4, p[33])

acc5 = mac20(tapA2, p[30], 128, mac20(returnA1, p[24], 16, 0), p[31])
writeA(p[36], acc5, p[37])

acc6 = mac20(tapB2, p[34], 128, mac20(returnB1, p[25], 16, 0), p[35])
writeB(p[40], acc6, p[41])

tapA3 = tapA(p[44])
acc7 = mac20(tapA3, p[46], 128, mac20(acc5, p[38], 256, tapA2, p[39]), p[47])
writeA(p[50], acc7, p[51])

tapB3 = tapB(p[45])
acc8 = mac20(tapB3, p[48], 128, mac20(acc6, p[42], 256, tapB2, p[43]), p[49])
writeB(p[54], acc8, p[55])

acc9 = mac20(acc7, p[52], 256, tapA3, p[53])
tapA4 = tapA(p[58])
acc10 = addIfGain(acc9, p[62], mac20(tapA4, p[59], 16, 0))
tapA5 = tapA(p[64])
writeA(p[66], acc10, p[67])

acc11 = mac20(acc8, p[56], 256, tapB3, p[57])
tapB4 = tapB(p[60])
acc12 = addIfGain(acc11, p[63], mac20(tapB4, p[61], 16, 0))
tapB5 = tapB(p[65])
writeB(p[70], acc12, p[71])

tapA6 = tapA(p[74])
acc13 = addIfGain(tapA6, p[75], mac20(tapA5, p[68], 256, s[9], p[69]))
tapA7 = tapA(p[78])
acc14 = addIfGain(acc13, p[82], mac20(tapA7, p[79], 16, 0))
tapA8 = tapA(p[84])
writeA(p[86], acc14, p[87])

tapB6 = tapB(p[76])
acc15 = addIfGain(tapB6, p[77], mac20(tapB5, p[72], 256, s[0], p[73]))
tapB7 = tapB(p[80])
acc16 = addIfGain(acc15, p[83], mac20(tapB7, p[81], 16, 0))
tapB8 = tapB(p[85])
writeB(p[90], acc16, p[91])

returnA2 = readThroughA(p[87], acc14, p[86])
acc17 = mac20(tapA8, p[88], 128, returnA2, p[89])
writeA(p[94], acc17, p[95])

returnB2 = readThroughB(p[91], acc16, p[90])
acc18 = mac20(tapB8, p[92], 128, returnB2, p[93])
writeB(p[98], acc18, p[99])

acc19 = mac20(acc17, p[96], 256, tapA8, p[97])
tapA9 = tapA(p[102])
tapA10 = tapA(p[104])
writeA(p[110], acc19, p[111])

acc20 = mac20(acc18, p[100], 256, tapB8, p[101])
tapB9 = tapB(p[103])
tapB10 = tapB(p[107])
writeB(p[112], acc20, p[113])

tapA11 = tapA(p[118])
acc21 = mac20(tapA10, p[114], 256, mac20(tapA9, p[105], 256, tapA9, p[106]), p[115])
acc22 = addIfGain(tapA11, p[119], acc21)
tapA12 = tapA(p[122])
tapA13 = tapA(p[124])
writeA(p[130], acc22, p[131])

tapB11 = tapB(p[120])
acc23 = mac20(tapB10, p[116], 256, mac20(tapB9, p[108], 256, tapB9, p[109]), p[117])
acc24 = addIfGain(tapB11, p[121], acc23)
tapB12 = tapB(p[123])
tapB13 = tapB(p[127])
writeB(p[132], acc24, p[133])

acc25 = mac20(tapA12, p[125], 128, tapA13, p[126])
writeA(p[134], acc25, p[135])

acc26 = mac20(tapB12, p[128], 128, tapB13, p[129])
writeB(p[138], acc26, p[139])

acc27 = mac20(acc25, p[136], 256, tapA12, p[137])
acc28 = mac20(acc26, p[140], 256, tapB12, p[141])
# The two moving all-pass sections can share an address. Read the fixed inputs
# before either write. The second tap must see the first return at zero spacing.
tapA14 = tapA(p[144])
writeA(p[150], acc27, p[151])

tapB14 = tapB(p[147])
writeB(p[152], acc28, p[153])

tapA15 = tapA(p[142])
acc29 = mac20(tapA15, p[145], 128, tapA14, p[146])
writeA(p[154], acc29, p[155])

tapB15 = tapB(p[143])
acc30 = mac20(tapB15, p[148], 128, tapB14, p[149])
writeB(p[158], acc30, p[159])

acc31 = mac20(acc29, p[156], 256, tapA15, p[157])
tapA16 = tapA(p[162])
tapA17 = tapA(p[164])
writeA(p[170], acc31, p[171])

acc32 = mac20(acc30, p[160], 256, tapB15, p[161])
tapB16 = tapB(p[163])
tapB17 = tapB(p[167])
writeB(p[172], acc32, p[173])

tapA18 = tapA(p[182])
tapA19 = tapA(p[178])
acc33 = mac20(tapA17, p[174], 256, mac20(tapA16, p[165], 256, tapA16, p[166]), p[175])
acc34 = addIfGain(tapA18, p[183], addIfGain(tapA19, p[179], acc33))
tapA20 = tapA(p[186])
acc35 = addIfGain(acc34, p[190], mac20(tapA20, p[187], 16, 0))
tapA21 = tapA(p[192])
writeA(p[194], acc35, p[195])

tapB18 = tapB(p[184])
tapB19 = tapB(p[180])
acc36 = mac20(tapB17, p[176], 256, mac20(tapB16, p[168], 256, tapB16, p[169]), p[177])
acc37 = addIfGain(tapB18, p[185], addIfGain(tapB19, p[181], acc36))
tapB20 = tapB(p[188])
acc38 = addIfGain(acc37, p[191], mac20(tapB20, p[189], 16, 0))
tapB21 = tapB(p[193])
writeB(p[198], acc38, p[199])

returnA3 = readThroughA(p[195], acc35, p[194])
acc39 = mac20(tapA21, p[196], 128, returnA3, p[197])
writeA(p[202], acc39, p[203])

returnB3 = readThroughB(p[199], acc38, p[198])
acc40 = mac20(tapB21, p[200], 128, returnB3, p[201])
writeB(p[206], acc40, p[207])

acc41 = mac20(acc39, p[204], 256, tapA21, p[205])
tapA22 = tapA(p[210])
writeA(p[216], acc41, p[217])

acc42 = mac20(acc40, p[208], 256, tapB21, p[209])
tapB22 = tapB(p[211])
writeB(p[218], acc42, p[219])

acc43 = mac20(tapA17, p[220], 256, mac20(tapA22, p[212], 256, acc41, p[213]), p[221])
tapA23 = tapA(p[224])
writeA(p[226], acc43, p[227])

acc44 = mac20(tapB17, p[222], 256, mac20(tapB22, p[214], 256, acc42, p[215]), p[223])
tapB23 = tapB(p[225])
writeB(p[230], acc44, p[231])

tapA24 = tapA(p[336])
tapA25 = tapA(p[304])
tapB24 = tapB(p[256])
tapB25 = tapB(p[252])
tapB26 = tapB(p[248])
tapB27 = tapB(p[245])
tapB28 = tapB(p[241])
tapB29 = tapB(p[235])
returnB4 = readThroughB(p[231], acc44, p[230])
acc45 = mac20(tapB29, p[238], 256, mac20(tapB23, p[232], 256, returnB4, p[233]), p[239])
acc46 = addIfGain(tapB26, p[249], addIfGain(tapB27, p[246], addIfGain(tapB28, p[242], acc45)))
acc47 = addIfGain(tapB24, p[257], addIfGain(tapB25, p[253], acc46))
tapA26 = tapA(p[296])
tapA27 = tapA(p[292])
tapA28 = tapA(p[288])
tapA29 = tapA(p[284])
tapA30 = tapA(p[281])
tapA31 = tapA(p[277])
tapA32 = tapA(p[271])
tapA33 = tapA(p[265])
tapA34 = tapA(p[261])
tapA35 = tapA(p[258])
tapA36 = tapA(p[254])
tapA37 = tapA(p[247])
tapA38 = tapA(p[240])
tapA39 = tapA(p[234])
returnA4 = readThroughA(p[227], acc43, p[226])
acc48 = mac20(tapA39, p[236], 256, mac20(tapA23, p[228], 256, returnA4, p[229]), p[237])
acc49 = mac20(tapA37, p[250], 256, mac20(tapA38, p[243], 256, acc48, p[244]), p[251])
acc50 = addIfGain(tapA34, p[262], addIfGain(tapA35, p[259], addIfGain(tapA36, p[255], acc49)))
acc51 = mac20(tapA32, p[274], 256, mac20(tapA33, p[267], 256, acc50, p[268]), p[275])
acc52 = addIfGain(tapA29, p[285], addIfGain(tapA30, p[282], addIfGain(tapA31, p[278], acc51)))
acc53 = addIfGain(tapA26, p[297], addIfGain(tapA27, p[293], addIfGain(tapA28, p[289], acc52)))
acc54 = addIfGain(tapA25, p[305], addIfGain(acc47, p[302], addIfGain(acc47, p[300], acc53)))
tapA40 = tapA(p[324])
tapA41 = tapA(p[320])
acc55 = mac20(acc54, p[328], 128, addIfGain(tapA40, p[325], mac20(tapA41, p[321], 16, 0)), p[329])
acc56 = mac20(tapA24, p[338], 256, mac20(acc55, p[332], 256, acc55, p[333]), p[339])
tapA42 = tapA(p[308])
tapA43 = tapA(p[310])
tapA44 = tapA(p[342])
writeA(p[346], acc56, p[347])

tapB30 = tapB(p[337])
tapB31 = tapB(p[306])
tapB32 = tapB(p[298])
tapB33 = tapB(p[294])
tapB34 = tapB(p[290])
tapB35 = tapB(p[283])
tapB36 = tapB(p[276])
tapB37 = tapB(p[272])
tapB38 = tapB(p[266])
tapB39 = tapB(p[260])
acc57 = mac20(tapB38, p[269], 256, mac20(tapB39, p[263], 256, acc47, p[264]), p[270])
acc58 = mac20(tapB36, p[279], 256, addIfGain(tapB37, p[273], acc57), p[280])
acc59 = addIfGain(tapB34, p[291], mac20(tapB35, p[286], 256, acc58, p[287]))
acc60 = addIfGain(acc50, p[301], addIfGain(tapB32, p[299], addIfGain(tapB33, p[295], acc59)))
acc61 = addIfGain(tapB31, p[307], addIfGain(acc50, p[303], acc60))
tapB40 = tapB(p[326])
tapB41 = tapB(p[322])
acc62 = mac20(acc61, p[330], 128, addIfGain(tapB40, p[327], mac20(tapB41, p[323], 16, 0)), p[331])
acc63 = mac20(tapB30, p[340], 256, mac20(acc62, p[334], 256, acc62, p[335]), p[341])
tapB42 = tapB(p[309])
tapB43 = tapB(p[313])
tapB44 = tapB(p[344])
writeB(p[348], acc63, p[349])

acc64 = mac20(tapA42, p[311], 256, tapA42, p[312])
acc65 = mac20(tapB42, p[314], 256, tapB42, p[315])
acc66 = mac20(tapA43, p[316], 256, acc64, p[317])
acc67 = mac20(tapB43, p[318], 256, acc65, p[319])
acc68 = addIfGain(acc55, p[343], acc56)
acc69 = addIfGain(acc62, p[345], acc63)
acc70 = mac20(tapA44, p[350], 256, tapA44, p[351])
acc71 = mac20(tapB44, p[352], 256, tapB44, p[353])
tapA45 = tapA(p[354])
acc72 = mac20(acc68, p[355], 256, acc70, p[356])
tapB45 = tapB(p[357])
acc73 = mac20(acc69, p[358], 256, acc71, p[359])

output(s[5], s[2])
remember(acc66, acc68, acc72, acc68, acc69, acc73, acc69, tapA45, tapB45, acc67)
