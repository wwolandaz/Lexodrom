# 480L/six_band
# Six frequency bands with independent delay and pan settings. Each DL1…DL6 step spans four addresses.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Ring buffers use A and B. The order of reads, writes and rounding affects the result.
# Preset files in presets/480L/
#   480-201.hpp, 480-202.hpp, 480-203.hpp, 480-204.hpp, 480-205.hpp
#   480-206.hpp, 480-207.hpp, 480-208.hpp, 480-209.hpp, 480-210.hpp
writeA(p[1], s[0], p[2])

acc1 = mac18(s[3], p[3], 256, s[2])
tapB1 = tapB(p[4])
writeB(p[8], acc1, p[9])

acc2 = mac18(s[0], p[5], 256, mac18(s[1], p[0], 256, 0))
tapA1 = tapA(p[6])
writeA(p[11], acc2, p[12])

acc3 = mac18(acc1, p[15], 256, mac18(tapB1, p[7], 256, 0))
tapB2 = tapB(p[16])
writeB(p[20], acc3, p[21])

acc4 = mac18(s[0], p[13], 16, mac18(s[0], p[10], 16, acc2))
tapA2 = tapA(p[14])
tapA3 = tapA(p[18])
writeA(p[23], acc4, p[24])

acc5 = mac18(acc1, p[25], 16, mac18(acc1, p[19], 16, acc3))
tapB3 = tapB(p[26])
tapB4 = tapB(p[28])
writeB(p[31], acc5, p[32])

acc6 = mac18(tapA3, p[22], 16, mac18(tapA2, p[17], 16, 0))
acc7 = mac18(acc6, p[33], 256, mac18(tapA1, p[29], 256, 0))
tapA4 = tapA(p[34])
writeA(p[37], acc7, p[38])

acc8 = mac18(tapB4, p[30], 16, mac18(tapB3, p[27], 16, 0))
acc9 = mac18(acc8, p[39], 256, mac18(tapB2, p[35], 256, 0))
tapB5 = tapB(p[40])
writeB(p[43], acc9, p[44])

acc10 = mac18(acc7, p[41], 256, mac18(tapA4, p[36], 256, 0))
writeA(p[46], acc10, p[47])

acc11 = mac18(acc9, p[50], 256, mac18(tapB5, p[42], 256, 0))
writeB(p[52], acc11, p[53])

acc12 = mac18(acc7, p[48], 16, mac18(acc7, p[45], 16, acc10))
tapA5 = tapA(p[49])
acc13 = mac18(acc12, p[57], 256, mac18(tapA5, p[54], 256, 0))
tapA6 = tapA(p[58])
writeA(p[61], acc13, p[62])

acc14 = mac18(acc9, p[55], 16, mac18(acc9, p[51], 16, acc11))
tapB6 = tapB(p[56])
acc15 = mac18(acc14, p[63], 256, mac18(tapB6, p[59], 256, 0))
tapB7 = tapB(p[64])
writeB(p[68], acc15, p[69])

acc16 = mac18(acc13, p[65], 256, mac18(tapA6, p[60], 256, 0))
tapA7 = tapA(p[66])
writeA(p[71], acc16, p[72])

acc17 = mac18(acc13, p[73], 16, mac18(acc13, p[70], 16, acc16))
tapA8 = tapA(p[74])
writeA(p[78], acc17, p[79])

acc18 = mac18(acc15, p[75], 256, mac18(tapB7, p[67], 256, 0))
tapB8 = tapB(p[76])
writeB(p[81], acc18, p[82])

acc19 = mac18(acc15, p[85], 16, mac18(acc15, p[80], 16, acc18))
tapB9 = tapB(p[86])
writeB(p[90], acc19, p[91])

tapB10 = tapB(p[94])
acc20 = mac18(tapB10, p[97], 16, mac18(acc19, p[93], 16, mac18(tapB9, p[89], 16, 0)))
tapA9 = tapA(p[84])
acc21 = mac18(tapA9, p[87], 16, mac18(acc17, p[83], 16, mac18(tapA8, p[77], 16, 0)))
tapA10 = tapA(p[96])
tapA11 = tapA(p[88])
acc22 = mac18(tapA10, p[99], 16, mac18(tapA7, p[95], 16, mac18(tapA11, p[92], 16, 0)))
acc23 = mac18(acc20, p[107], 16, mac18(acc20, p[104], 16, mac18(acc21, p[101], 16, acc22)))
tapA12 = tapA(p[105])
tapA13 = tapA(p[108])
acc24 = mac18(acc23, p[116], 16, mac18(tapA12, p[113], 16, mac18(tapA13, p[110], 16, 0)))
tapA14 = tapA(p[117])
acc25 = mac18(L, p[127], 16, mac18(acc24, p[124], 16, mac18(tapA14, p[120], 256, 0)))
tapA15 = tapA(p[121])
writeA(p[128], acc25, p[129])

tapB11 = tapB(p[126])
acc26 = mac18(R, p[132], 16, mac18(tapB11, p[130], 256, 0))
tapB12 = tapB(p[98])
tapB13 = tapB(p[103])
tapB14 = tapB(p[112])
tapB15 = tapB(p[115])
tapB16 = tapB(p[123])
writeB(p[133], acc26, p[134])

acc27 = mac18(acc24, p[135], 256, mac18(tapA15, p[131], 256, 0))
tapA16 = tapA(p[136])
writeA(p[139], acc27, p[140])

acc28 = mac18(tapB13, p[106], 16, mac18(tapB8, p[102], 16, mac18(tapB12, p[100], 16, 0)))
acc29 = mac18(acc21, p[114], 16, mac18(acc21, p[111], 16, mac18(acc20, p[109], 16, acc28)))
acc30 = mac18(acc29, p[122], 16, mac18(tapB14, p[119], 16, mac18(tapB15, p[118], 16, 0)))
acc31 = mac18(acc29, p[125], 16, acc30)
acc32 = mac18(acc31, p[141], 256, mac18(tapB16, p[137], 256, 0))
tapB17 = tapB(p[142])
writeB(p[145], acc32, p[146])

acc33 = mac18(acc27, p[143], 256, mac18(tapA16, p[138], 256, 0))
writeA(p[148], acc33, p[149])

acc34 = mac18(acc32, p[152], 256, mac18(tapB17, p[144], 256, 0))
writeB(p[154], acc34, p[155])

acc35 = mac18(acc27, p[150], 16, mac18(acc27, p[147], 16, acc33))
tapA17 = tapA(p[151])
acc36 = mac18(acc35, p[159], 256, mac18(tapA17, p[156], 256, 0))
tapA18 = tapA(p[160])
writeA(p[163], acc36, p[164])

acc37 = mac18(acc32, p[157], 16, mac18(acc32, p[153], 16, acc34))
tapB18 = tapB(p[158])
acc38 = mac18(acc37, p[165], 256, mac18(tapB18, p[161], 256, 0))
tapB19 = tapB(p[166])
writeB(p[170], acc38, p[171])

acc39 = mac18(acc36, p[167], 256, mac18(tapA18, p[162], 256, 0))
tapA19 = tapA(p[168])
writeA(p[173], acc39, p[174])

acc40 = mac18(acc38, p[177], 256, mac18(tapB19, p[169], 256, 0))
tapB20 = tapB(p[178])
writeB(p[182], acc40, p[183])

acc41 = mac18(acc36, p[175], 16, mac18(acc36, p[172], 16, acc39))
tapA20 = tapA(p[176])
tapA21 = tapA(p[180])
writeA(p[185], acc41, p[186])

acc42 = mac18(acc38, p[187], 16, mac18(acc38, p[181], 16, acc40))
tapB21 = tapB(p[188])
tapB22 = tapB(p[190])
writeB(p[193], acc42, p[194])

acc43 = mac18(tapA21, p[184], 16, mac18(tapA20, p[179], 16, 0))
acc44 = mac18(acc43, p[195], 256, mac18(tapA19, p[191], 256, 0))
tapA22 = tapA(p[196])
writeA(p[199], acc44, p[200])

acc45 = mac18(tapB22, p[192], 16, mac18(tapB21, p[189], 16, 0))
acc46 = mac18(acc45, p[201], 256, mac18(tapB20, p[197], 256, 0))
tapB23 = tapB(p[202])
writeB(p[205], acc46, p[206])

acc47 = mac18(acc44, p[203], 256, mac18(tapA22, p[198], 256, 0))
writeA(p[208], acc47, p[209])

acc48 = mac18(acc46, p[212], 256, mac18(tapB23, p[204], 256, 0))
writeB(p[214], acc48, p[215])

acc49 = mac18(acc44, p[210], 16, mac18(acc44, p[207], 16, acc47))
tapA23 = tapA(p[211])
acc50 = mac18(acc46, p[213], 16, acc48)
acc51 = mac18(tapA23, p[216], 256, 0)
acc52 = mac18(acc46, p[217], 16, acc50)
tapB24 = tapB(p[218])
acc53 = mac18(acc49, p[219], 256, acc51)
tapA24 = tapA(p[220])
acc54 = mac18(tapB24, p[221], 256, 0)

output(s[4], s[5])
remember(acc53, tapA24, acc54, acc52, acc23, acc29)
