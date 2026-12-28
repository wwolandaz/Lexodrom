# 480L/hall
# Hall with stereo feedback. In DCO presets, a peak detector controls six coefficients.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Ring buffers use A and B. The order of reads, writes and rounding affects the result.
# Preset files in presets/480L/
#   480-1.hpp, 480-10.hpp, 480-132.hpp, 480-133.hpp, 480-14.hpp
#   480-15.hpp, 480-19.hpp, 480-2.hpp, 480-20.hpp, 480-21.hpp
#   480-23.hpp, 480-24.hpp, 480-25.hpp, 480-26.hpp, 480-3.hpp
#   480-4.hpp, 480-5.hpp, 480-6.hpp, 480-7.hpp, 480-8.hpp
#   480-9.hpp
writeA(p[0], s[0], p[1])
writeB(p[2], s[1], p[3])

acc1 = mac18(s[0], p[4], 256, s[5])
tapA1 = tapA(p[5])
writeA(p[8], acc1, p[9])

tapB1 = tapB(p[7])
acc2 = mac18(tapB1, p[12], 128, mac18(s[2], p[6], 256, 0))
writeB(p[13], acc2, p[14])

tapA2 = tapA(p[11])
acc3 = mac18(tapA2, p[15], 128, mac18(tapA1, p[10], 256, 0))
writeA(p[18], acc3, p[19])

acc4 = mac18(acc2, p[16], 256, tapB1)
tapB2 = tapB(p[17])
writeB(p[20], acc4, p[21])

acc5 = mac18(acc3, p[22], 256, tapA2)
tapA3 = tapA(p[23])
writeA(p[26], acc5, p[27])

tapB3 = tapB(p[97])
tapB4 = tapB(p[93])
tapB5 = tapB(p[89])
tapB6 = tapB(p[86])
tapA4 = tapA(p[55])
tapA5 = tapA(p[51])
tapA6 = tapA(p[47])
tapA7 = tapA(p[43])
tapA8 = tapA(p[39])
tapA9 = tapA(p[35])
tapA10 = tapA(p[31])
acc6 = mac18(tapA9, p[38], 16, mac18(tapA10, p[34], 16, mac18(tapA3, p[30], 256, 0)))
acc7 = mac18(tapA6, p[50], 16, mac18(tapA7, p[46], 16, mac18(tapA8, p[42], 16, acc6)))
acc8 = mac18(tapA4, p[56], 16, mac18(tapA5, p[54], 16, acc7))
tapB7 = tapB(p[77])
tapB8 = tapB(p[73])
tapB9 = tapB(p[69])
tapB10 = tapB(p[65])
tapB11 = tapB(p[61])
tapB12 = tapB(p[59])
tapB13 = tapB(p[53])
acc9 = mac18(tapB11, p[64], 16, mac18(tapB12, p[60], 16, mac18(tapB13, p[58], 256, 0)))
acc10 = mac18(tapB8, p[76], 16, mac18(tapB9, p[72], 16, mac18(tapB10, p[68], 16, acc9)))
acc11 = mac18(acc8, p[85], 16, mac18(acc8, p[83], 16, mac18(tapB7, p[80], 16, acc10)))
acc12 = mac18(tapB4, p[96], 16, mac18(tapB5, p[92], 16, mac18(tapB6, p[88], 16, acc11)))
acc13 = mac18(tapB3, p[100], 16, acc12)
tapB14 = tapB(p[101])
acc14 = mac18(acc13, p[108], 256, mac18(tapB14, p[106], 256, 0))
tapB15 = tapB(p[25])
tapB16 = tapB(p[29])
tapB17 = tapB(p[33])
tapB18 = tapB(p[37])
tapB19 = tapB(p[41])
tapB20 = tapB(p[45])
tapB21 = tapB(p[49])
tapB22 = tapB(p[109])
writeB(p[111], acc14, p[112])

tapA11 = tapA(p[103])
tapA12 = tapA(p[99])
tapA13 = tapA(p[95])
tapA14 = tapA(p[91])
acc15 = mac18(tapB16, p[32], 16, mac18(tapB15, p[28], 16, mac18(tapB2, p[24], 256, 0)))
acc16 = mac18(tapB19, p[44], 16, mac18(tapB18, p[40], 16, mac18(tapB17, p[36], 16, acc15)))
acc17 = mac18(tapB21, p[52], 16, mac18(tapB20, p[48], 16, acc16))
tapA15 = tapA(p[82])
tapA16 = tapA(p[79])
tapA17 = tapA(p[75])
tapA18 = tapA(p[71])
tapA19 = tapA(p[67])
tapA20 = tapA(p[63])
tapA21 = tapA(p[57])
acc18 = mac18(tapA19, p[70], 16, mac18(tapA20, p[66], 16, mac18(tapA21, p[62], 256, 0)))
acc19 = mac18(tapA16, p[81], 16, mac18(tapA17, p[78], 16, mac18(tapA18, p[74], 16, acc18)))
acc20 = mac18(acc17, p[90], 16, mac18(acc17, p[87], 16, mac18(tapA15, p[84], 16, acc19)))
acc21 = mac18(tapA12, p[102], 16, mac18(tapA13, p[98], 16, mac18(tapA14, p[94], 16, acc20)))
acc22 = mac18(tapA11, p[104], 16, acc21)
tapA22 = tapA(p[105])
acc23 = mac18(acc22, p[113], 256, mac18(tapA22, p[107], 256, 0))
tapA23 = tapA(p[110])
tapA24 = tapA(p[114])
writeA(p[116], acc23, p[117])

acc24 = mac18(acc14, p[120], 256, mac18(tapB22, p[115], 256, 0))
tapB23 = tapB(p[118])
writeB(p[121], acc24, p[122])
writeA(p[125], mac18(acc23, p[123], 256, mac18(tapA24, p[119], 256, 0)), p[126])

tapB24 = tapB(p[124])
tapB25 = tapB(p[127])
writeB(p[131], acc24, p[132])

acc25 = mac18(acc24, p[130], 16, mac18(acc24, p[129], 16, mac18(tapB24, p[128], 256, tapB25)))
writeB(p[134], acc25, p[135])
writeB(p[140], mac18(acc25, p[138], 256, tapB24), p[141])

acc26 = mac18(L, p[133], 16, 0)
tapA25 = tapA(p[137])
writeA(p[143], acc26, p[144])

acc27 = mac18(tapA25, p[142], 128, mac18(L, p[136], 16, 0))
writeA(p[147], acc27, p[148])

acc28 = mac18(R, p[139], 16, 0)
tapB26 = tapB(p[146])
writeB(p[149], acc28, p[150])

acc29 = mac18(tapB26, p[153], 128, mac18(R, p[145], 16, 0))
tapB27 = tapB(p[154])
writeB(p[155], acc29, p[156])

tapA26 = tapA(p[152])
acc30 = mac18(tapA26, p[157], 128, mac18(acc27, p[151], 256, tapA25))
tapA27 = tapA(p[158])
writeA(p[161], acc30, p[162])

acc31 = mac18(acc29, p[159], 256, tapB26)
tapB28 = tapB(p[160])
writeB(p[163], acc31, p[164])

acc32 = mac18(acc30, p[165], 256, tapA26)
tapA28 = tapA(p[166])
writeA(p[169], acc32, p[170])

tapB29 = tapB(p[190])
tapB30 = tapB(p[176])
tapB31 = tapB(p[172])
tapB32 = tapB(p[168])
acc33 = mac18(tapB31, p[175], 16, mac18(tapB32, p[171], 16, mac18(tapB28, p[167], 256, 0)))
acc34 = mac18(acc31, p[182], 16, mac18(tapB30, p[179], 16, acc33))
acc35 = mac18(mac18(acc34, p[187], 128, mac18(tapA27, p[185], 256, 0)), p[189], 256, 0)
acc36 = mac18(tapB29, p[191], 16, acc35)
tapB33 = tapB(p[192])
writeB(p[195], acc36, p[196])

tapA29 = tapA(p[194])
tapA30 = tapA(p[181])
tapA31 = tapA(p[178])
tapA32 = tapA(p[174])
acc37 = mac18(tapA31, p[180], 16, mac18(tapA32, p[177], 16, mac18(tapA28, p[173], 256, 0)))
acc38 = mac18(acc32, p[184], 16, mac18(tapA30, p[183], 16, acc37))
acc39 = mac18(mac18(acc38, p[188], 128, mac18(tapB27, p[186], 256, 0)), p[193], 256, 0)
acc40 = mac18(tapA29, p[197], 16, acc39)
tapA33 = tapA(p[198])
writeA(p[200], acc40, p[201])

acc41 = mac18(tapB33, p[199], 128, acc36)
writeB(p[202], acc41, p[203])

acc42 = mac18(tapA33, p[204], 128, acc40)
writeA(p[207], acc42, p[208])

acc43 = mac18(acc41, p[205], 256, tapB33)
tapB34 = tapB(p[206])
writeB(p[209], acc43, p[210])

acc44 = mac18(acc42, p[211], 256, tapA33)
tapA34 = tapA(p[212])
writeA(p[215], acc44, p[216])

tapB35 = tapB(p[214])
acc45 = mac18(tapB35, p[219], 256, mac18(tapB34, p[213], 256, 0))
writeB(p[222], acc45, p[223])

tapA35 = tapA(p[218])
acc46 = mac18(tapA35, p[220], 256, mac18(tapA34, p[217], 256, 0))
writeA(p[225], acc46, p[226])

tapB36 = tapB(p[228])
acc47 = mac18(tapB36, p[231], 128, mac18(acc45, p[227], 256, mac18(tapB34, p[221], 256, 0)))
writeB(p[232], acc47, p[233])

acc48 = mac18(acc46, p[229], 256, mac18(tapA34, p[224], 256, 0))
tapA36 = tapA(p[230])
acc49 = mac18(tapA36, p[234], 128, acc48)
acc50 = mac18(acc47, p[235], 256, tapB36)
tapB37 = tapB(p[236])

output(s[3], s[4])
remember(acc49, acc50, tapB37, tapA23, tapB23, tapA36)
