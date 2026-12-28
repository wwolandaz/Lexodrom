# 480L/echo
# Echo. Two independent banks of circular delay lines with adjustable weights.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Ring buffers use A and B. The order of reads, writes and rounding affects the result.
# Preset files in presets/480L/
#   480-197.hpp, 480-198.hpp
writeB(p[0], s[4], p[1])

acc1 = mac18(s[1], p[2], 256, s[0])
tapA1 = tapA(p[3])
acc2 = mac18(acc1, p[9], 256, mac18(tapA1, p[6], 256, 0))
tapA2 = tapA(p[10])
writeA(p[12], acc2, p[13])

acc3 = mac18(tapA2, p[14], 256, 0)
tapA3 = tapA(p[15])
writeA(p[18], acc3, p[19])

tapB1 = tapB(p[5])
acc4 = mac18(tapB1, p[7], 256, mac18(s[3], p[4], 256, s[2]))
tapB2 = tapB(p[8])
acc5 = mac18(acc4, p[16], 256, mac18(tapB2, p[11], 256, 0))
tapB3 = tapB(p[17])
writeB(p[20], acc5, p[21])

acc6 = mac18(tapA3, p[22], 256, 0)
tapA4 = tapA(p[23])
writeA(p[26], acc6, p[27])

acc7 = mac18(tapB3, p[24], 256, 0)
tapB4 = tapB(p[25])
writeB(p[28], acc7, p[29])

acc8 = mac18(tapA4, p[30], 256, 0)
tapA5 = tapA(p[31])
writeA(p[34], acc8, p[35])

acc9 = mac18(tapB4, p[32], 256, 0)
tapB5 = tapB(p[33])
writeB(p[36], acc9, p[37])

acc10 = mac18(tapA5, p[38], 256, 0)
tapA6 = tapA(p[39])
writeA(p[42], acc10, p[43])

acc11 = mac18(tapB5, p[40], 256, 0)
tapB6 = tapB(p[41])
writeB(p[44], acc11, p[45])

acc12 = mac18(tapA6, p[46], 256, 0)
tapA7 = tapA(p[47])
writeA(p[50], acc12, p[51])

acc13 = mac18(tapB6, p[48], 256, 0)
tapB7 = tapB(p[49])
writeB(p[52], acc13, p[53])

acc14 = mac18(tapA7, p[54], 256, 0)
tapA8 = tapA(p[55])
writeA(p[58], acc14, p[59])

acc15 = mac18(tapB7, p[56], 256, 0)
tapB8 = tapB(p[57])
writeB(p[60], acc15, p[61])

acc16 = mac18(tapB8, p[64], 256, 0)
tapB9 = tapB(p[65])
writeB(p[66], acc16, p[67])

acc17 = mac18(L, p[98], 16, 0)
tapA9 = tapA(p[63])
tapA10 = tapA(p[69])
tapA11 = tapA(p[73])
tapA12 = tapA(p[77])
tapA13 = tapA(p[81])
tapA14 = tapA(p[89])
tapA15 = tapA(p[99])
writeA(p[100], acc17, p[101])
writeA(p[103], acc17, p[104])

acc18 = mac18(tapA15, p[102], 128, acc17)
writeA(p[107], acc18, p[108])

acc19 = mac18(R, p[105], 16, 0)
tapB10 = tapB(p[71])
tapB11 = tapB(p[75])
tapB12 = tapB(p[79])
tapB13 = tapB(p[83])
tapB14 = tapB(p[86])
tapB15 = tapB(p[94])
tapB16 = tapB(p[106])
writeB(p[109], acc19, p[110])
writeB(p[114], acc19, p[115])

acc20 = mac18(tapB16, p[113], 128, acc19)
writeB(p[116], acc20, p[117])

tapA16 = tapA(p[112])
acc21 = mac18(tapA16, p[118], 128, mac18(acc18, p[111], 256, tapA15))
writeA(p[121], acc21, p[122])

acc22 = mac18(acc20, p[119], 256, tapB16)
tapB17 = tapB(p[120])
tapB18 = tapB(p[123])
writeB(p[127], acc22, p[128])

acc23 = mac18(tapB17, p[126], 128, tapB18)
writeB(p[129], acc23, p[130])

tapA17 = tapA(p[125])
acc24 = mac18(tapA17, p[131], 128, mac18(acc21, p[124], 256, tapA16))
writeA(p[134], acc24, p[135])

acc25 = mac18(acc23, p[132], 256, tapB17)
tapB19 = tapB(p[133])
tapB20 = tapB(p[136])
writeB(p[140], acc25, p[141])

acc26 = mac18(acc24, p[137], 256, tapA17)
tapA18 = tapA(p[138])
writeA(p[143], acc26, p[144])

acc27 = mac18(tapB19, p[139], 128, tapB20)
writeB(p[145], acc27, p[146])

acc28 = mac18(acc27, p[149], 256, tapB19)
tapB21 = tapB(p[150])
writeB(p[153], acc28, p[154])

acc29 = mac18(acc26, p[147], 16, mac18(tapA18, p[142], 16, 0))
tapA19 = tapA(p[148])
tapA20 = tapA(p[151])
writeA(p[156], acc29, p[157])

acc30 = mac18(acc28, p[158], 16, mac18(tapB21, p[152], 16, 0))
tapB22 = tapB(p[159])
tapB23 = tapB(p[160])
writeB(p[163], acc30, p[164])

acc31 = mac18(mac18(tapA19, p[161], 128, mac18(tapA19, p[155], 256, tapA20)), p[165], 256, tapA19)
tapA21 = tapA(p[166])
tapA22 = tapA(p[168])
writeA(p[170], acc31, p[171])

acc32 = mac18(mac18(tapB22, p[167], 128, mac18(tapB22, p[162], 256, tapB23)), p[172], 256, tapB22)
tapB24 = tapB(p[173])
tapB25 = tapB(p[174])
writeB(p[177], acc32, p[178])

acc33 = mac18(mac18(tapA21, p[175], 128, mac18(tapA21, p[169], 256, tapA22)), p[179], 256, tapA21)
tapA23 = tapA(p[180])
tapA24 = tapA(p[182])
writeA(p[184], acc33, p[185])

acc34 = mac18(mac18(tapB24, p[181], 128, mac18(tapB24, p[176], 256, tapB25)), p[186], 256, tapB24)
tapB26 = tapB(p[187])
tapB27 = tapB(p[188])
writeB(p[191], acc34, p[192])

acc35 = mac18(mac18(tapA23, p[189], 128, mac18(tapA23, p[183], 256, tapA24)), p[193], 256, tapA23)
tapA25 = tapA(p[194])
tapA26 = tapA(p[196])
tapA27 = tapA(p[198])
writeA(p[201], acc35, p[202])

acc36 = mac18(tapA9, p[68], 256, mac18(tapA8, p[62], 256, 0))
acc37 = mac18(tapB9, p[70], 256, 0)
acc38 = mac18(tapA10, p[72], 256, acc36)
acc39 = mac18(tapB10, p[74], 256, acc37)
acc40 = mac18(tapA11, p[76], 256, 0)
acc41 = mac18(tapB11, p[78], 256, acc39)
acc42 = mac18(tapA12, p[80], 256, acc40)
acc43 = mac18(tapB12, p[82], 256, 0)
acc44 = mac18(tapA13, p[84], 256, acc42)
acc45 = mac18(tapB13, p[85], 256, acc43)
acc46 = mac18(acc41, p[88], 16, mac18(acc41, p[87], 16, acc44))
acc47 = mac18(acc38, p[91], 16, mac18(tapB14, p[90], 256, acc45))
acc48 = mac18(tapA14, p[92], 256, 0)
acc49 = mac18(acc38, p[93], 16, acc47)
acc50 = mac18(acc46, p[95], 256, acc48)
acc51 = mac18(acc49, p[97], 256, mac18(tapB15, p[96], 256, 0))
acc52 = mac18(tapB26, p[195], 128, mac18(tapB26, p[190], 256, tapB27))
acc53 = mac18(tapA25, p[197], 256, tapA26)
acc54 = mac18(acc52, p[199], 256, tapB26)
tapB28 = tapB(p[200])
tapB29 = tapB(p[203])
acc55 = mac18(tapA27, p[204], 256, acc53)
tapA28 = tapA(p[205])
acc56 = mac18(tapB28, p[206], 256, tapB29)
tapB30 = tapB(p[207])

output(s[5], s[6])
remember(acc55, tapA28, acc56, tapB30, acc54, acc50, acc51)
