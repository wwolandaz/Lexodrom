# 480L/concert
# Concert halls. Two delay banks feed a channel mixer and chains of accumulators with 18-bit saturation.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Ring buffers use A and B. The order of reads, writes and rounding affects the result.
# Preset files in presets/480L/
#   480-171.hpp, 480-172.hpp, 480-173.hpp, 480-174.hpp, 480-175.hpp
#   480-176.hpp, 480-177.hpp, 480-178.hpp, 480-179.hpp, 480-180.hpp
writeA(p[0], s[0], p[1])

tapB1 = tapB(p[2])
writeB(p[6], s[1], p[7])

acc1 = mac18(s[0], p[3], 256, s[5])
tapA1 = tapA(p[4])
writeA(p[8], acc1, p[9])

acc2 = mac18(s[2], p[5], 128, tapB1)
writeB(p[10], acc2, p[11])

acc3 = mac18(acc2, p[13], 256, s[2])
tapB2 = tapB(p[14])
writeB(p[16], acc3, p[17])
writeA(p[21], mac18(s[7], p[19], 256, mac18(acc1, p[15], 16, mac18(tapA1, p[12], 256, 0))), p[22])
writeB(p[28], mac18(s[6], p[25], 256, mac18(acc3, p[20], 16, mac18(tapB2, p[18], 256, 0))), p[29])

tapA2 = tapA(p[27])
tapA3 = tapA(p[24])
acc4 = mac18(tapA2, p[30], 16, mac18(tapA3, p[26], 16, mac18(s[7], p[23], 256, 0)))
tapA4 = tapA(p[31])
acc5 = mac18(acc4, p[39], 256, mac18(tapA4, p[36], 256, 0))
tapA5 = tapA(p[40])
writeA(p[42], acc5, p[43])

tapA6 = tapA(p[44])
writeA(p[47], acc5, p[48])

tapB3 = tapB(p[35])
tapB4 = tapB(p[33])
acc6 = mac18(tapB3, p[37], 16, mac18(tapB4, p[34], 16, mac18(s[6], p[32], 256, 0)))
tapB5 = tapB(p[38])
acc7 = mac18(acc6, p[45], 256, mac18(tapB5, p[41], 256, 0))
tapB6 = tapB(p[46])
writeB(p[49], acc7, p[50])

tapB7 = tapB(p[53])
writeB(p[54], acc7, p[55])

tapA7 = tapA(p[69])
tapA8 = tapA(p[67])
tapA9 = tapA(p[63])
tapA10 = tapA(p[60])
tapA11 = tapA(p[52])
acc8 = mac18(tapB6, p[59], 256, mac18(tapA11, p[56], 256, mac18(tapA6, p[51], 256, 0)))
acc9 = mac18(tapA8, p[68], 16, mac18(tapA9, p[66], 16, mac18(tapA10, p[62], 256, acc8)))
acc10 = mac18(tapA7, p[72], 16, acc9)
tapA12 = tapA(p[73])
acc11 = mac18(acc10, p[81], 256, mac18(tapA12, p[78], 256, 0))
tapA13 = tapA(p[82])
writeA(p[84], acc11, p[85])

tapB8 = tapB(p[77])
tapB9 = tapB(p[75])
tapB10 = tapB(p[71])
tapB11 = tapB(p[65])
tapB12 = tapB(p[58])
acc12 = mac18(tapA5, p[64], 256, mac18(tapB12, p[61], 256, mac18(tapB7, p[57], 256, 0)))
acc13 = mac18(tapB9, p[76], 16, mac18(tapB10, p[74], 16, mac18(tapB11, p[70], 256, acc12)))
acc14 = mac18(tapB8, p[79], 16, acc13)
tapB13 = tapB(p[80])
acc15 = mac18(acc14, p[87], 256, mac18(tapB13, p[83], 256, 0))
tapB14 = tapB(p[88])
writeB(p[89], acc15, p[90])

acc16 = mac18(L, p[94], 16, 0)
tapA14 = tapA(p[95])
writeA(p[97], acc16, p[98])
writeA(p[99], mac18(L, p[96], 16, 0), p[100])

acc17 = mac18(R, p[101], 16, 0)
tapB15 = tapB(p[102])
writeB(p[104], acc17, p[105])
writeB(p[107], mac18(R, p[103], 16, 0), p[108])

tapA15 = tapA(p[106])
tapA16 = tapA(p[109])
acc18 = mac18(tapA15, p[110], 128, tapA16)
writeA(p[112], acc18, p[113])

tapB16 = tapB(p[111])
tapB17 = tapB(p[114])
acc19 = mac18(tapB16, p[117], 128, tapB17)
writeB(p[118], acc19, p[119])

tapA17 = tapA(p[116])
acc20 = mac18(tapA17, p[120], 128, mac18(acc18, p[115], 256, tapA15))
writeA(p[123], acc20, p[124])

tapB18 = tapB(p[122])
acc21 = mac18(tapB18, p[127], 128, mac18(acc19, p[121], 256, tapB16))
writeB(p[129], acc21, p[130])

acc22 = mac18(acc20, p[125], 256, tapA17)
tapA18 = tapA(p[126])
tapA19 = tapA(p[128])
writeA(p[132], acc22, p[133])

acc23 = mac18(tapA18, p[131], 128, tapA19)
writeA(p[136], acc23, p[137])

acc24 = mac18(acc21, p[134], 256, tapB18)
tapB19 = tapB(p[135])
tapB20 = tapB(p[138])
writeB(p[142], acc24, p[143])

acc25 = mac18(tapB19, p[141], 128, tapB20)
writeB(p[145], acc25, p[146])

acc26 = mac18(acc23, p[139], 256, tapA18)
tapA20 = tapA(p[140])
tapA21 = tapA(p[144])
writeA(p[148], acc26, p[149])

acc27 = mac18(tapA20, p[147], 128, tapA21)
writeA(p[152], acc27, p[153])

acc28 = mac18(acc25, p[150], 256, tapB19)
tapB21 = tapB(p[151])
tapB22 = tapB(p[154])
writeB(p[158], acc28, p[159])

acc29 = mac18(tapB21, p[157], 128, tapB22)
writeB(p[161], acc29, p[162])

acc30 = mac18(acc27, p[155], 256, tapA20)
tapA22 = tapA(p[156])
tapA23 = tapA(p[160])
writeA(p[164], acc30, p[165])

acc31 = mac18(tapA22, p[163], 128, tapA23)
writeA(p[168], acc31, p[169])

acc32 = mac18(acc29, p[166], 256, tapB21)
tapB23 = tapB(p[167])
tapB24 = tapB(p[170])
writeB(p[174], acc32, p[175])

acc33 = mac18(tapB23, p[173], 128, tapB24)
writeB(p[177], acc33, p[178])

acc34 = mac18(acc31, p[171], 256, tapA22)
tapA24 = tapA(p[172])
tapA25 = tapA(p[176])
writeA(p[180], acc34, p[181])

acc35 = mac18(tapA24, p[179], 128, tapA25)
writeA(p[184], acc35, p[185])

acc36 = mac18(acc33, p[182], 256, tapB23)
tapB25 = tapB(p[183])
tapB26 = tapB(p[186])
writeB(p[190], acc36, p[191])

acc37 = mac18(tapB25, p[189], 128, tapB26)
writeB(p[193], acc37, p[194])

acc38 = mac18(acc35, p[187], 256, tapA24)
tapA26 = tapA(p[188])
tapA27 = tapA(p[192])
writeA(p[196], acc38, p[197])

acc39 = mac18(acc37, p[198], 256, tapB25)
tapB27 = tapB(p[199])
tapB28 = tapB(p[200])
writeB(p[203], acc39, p[204])

acc40 = mac18(mac18(tapA26, p[201], 128, mac18(tapA26, p[195], 256, tapA27)), p[205], 256, tapA26)
tapA28 = tapA(p[206])
tapA29 = tapA(p[208])
writeA(p[210], acc40, p[211])

acc41 = mac18(acc11, p[91], 256, mac18(tapA13, p[86], 256, 0))
acc42 = mac18(acc15, p[93], 256, mac18(tapB14, p[92], 256, 0))
acc43 = mac18(tapB27, p[207], 128, mac18(tapB27, p[202], 256, tapB28))
acc44 = mac18(tapA28, p[209], 128, tapA29)
acc45 = mac18(acc43, p[212], 256, tapB27)
tapB29 = tapB(p[213])

output(s[3], s[4])
remember(acc44, acc45, tapB29, acc41, acc42, tapA28, tapA14, tapB15)
