# 480L/room_plate
# Rooms and plates share this graph. SIZE and RT MID set the decay time in the DCO model.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Ring buffers use A and B. The order of reads, writes and rounding affects the result.
# Preset files in presets/480L/
#   480-11.hpp, 480-12.hpp, 480-13.hpp, 480-16.hpp, 480-17.hpp
#   480-18.hpp, 480-22.hpp, 480-27.hpp, 480-28.hpp, 480-29.hpp
#   480-30.hpp, 480-31.hpp, 480-32.hpp, 480-33.hpp, 480-34.hpp
#   480-35.hpp
writeA(p[0], s[0], p[1])

tapB1 = tapB(p[29])
tapB2 = tapB(p[23])
acc1 = mac18(tapB1, p[32], 256, mac18(tapB2, p[28], 256, 0))
tapB3 = tapB(p[3])
tapB4 = tapB(p[7])
tapB5 = tapB(p[11])
tapB6 = tapB(p[15])
tapB7 = tapB(p[19])
writeB(p[35], acc1, p[36])

tapA1 = tapA(p[31])
tapA2 = tapA(p[27])
acc2 = mac18(tapA1, p[33], 256, mac18(tapA2, p[30], 256, 0))
tapA3 = tapA(p[5])
tapA4 = tapA(p[9])
tapA5 = tapA(p[13])
tapA6 = tapA(p[17])
tapA7 = tapA(p[21])
tapA8 = tapA(p[25])
writeA(p[38], acc2, p[39])

tapB8 = tapB(p[41])
acc3 = mac18(tapB8, p[44], 128, mac18(acc1, p[40], 256, mac18(tapB2, p[34], 256, 0)))
writeB(p[45], acc3, p[46])

tapA9 = tapA(p[43])
acc4 = mac18(tapA9, p[47], 128, mac18(acc2, p[42], 256, mac18(tapA2, p[37], 256, 0)))
writeA(p[50], acc4, p[51])

acc5 = mac18(acc3, p[48], 256, tapB8)
tapB9 = tapB(p[49])
tapB10 = tapB(p[55])
tapB11 = tapB(p[57])
tapB12 = tapB(p[61])
tapB13 = tapB(p[65])
tapB14 = tapB(p[69])
tapB15 = tapB(p[73])
tapB16 = tapB(p[77])
writeB(p[81], acc5, p[82])

acc6 = mac18(acc4, p[52], 256, tapA9)
tapA10 = tapA(p[53])
tapA11 = tapA(p[59])
tapA12 = tapA(p[63])
tapA13 = tapA(p[67])
tapA14 = tapA(p[71])
tapA15 = tapA(p[75])
tapA16 = tapA(p[79])
tapA17 = tapA(p[84])
tapA18 = tapA(p[88])
tapA19 = tapA(p[92])
writeA(p[96], acc6, p[97])

tapB17 = tapB(p[90])
tapB18 = tapB(p[86])
acc7 = mac18(tapA4, p[12], 16, mac18(tapA3, p[8], 16, mac18(s[1], p[4], 256, 0)))
acc8 = mac18(tapA7, p[24], 16, mac18(tapA6, p[20], 16, mac18(tapA5, p[16], 16, acc7)))
acc9 = mac18(tapB10, p[56], 16, mac18(tapB9, p[54], 256, mac18(tapA8, p[26], 16, acc8)))
acc10 = mac18(tapB13, p[68], 16, mac18(tapB12, p[64], 16, mac18(tapB11, p[60], 16, acc9)))
acc11 = mac18(tapB16, p[80], 16, mac18(tapB15, p[76], 16, mac18(tapB14, p[72], 16, acc10)))
acc12 = mac18(tapB17, p[93], 16, mac18(tapB18, p[89], 16, mac18(acc5, p[85], 16, acc11)))
tapB19 = tapB(p[94])
acc13 = mac18(acc12, p[102], 256, mac18(tapB19, p[100], 256, 0))
tapB20 = tapB(p[103])
writeB(p[105], acc13, p[106])

acc14 = mac18(tapB4, p[10], 16, mac18(tapB3, p[6], 16, mac18(s[3], p[2], 16, s[2])))
acc15 = mac18(tapB7, p[22], 16, mac18(tapB6, p[18], 16, mac18(tapB5, p[14], 16, acc14)))
acc16 = mac18(tapA12, p[66], 16, mac18(tapA11, p[62], 16, mac18(tapA10, p[58], 256, acc15)))
acc17 = mac18(tapA15, p[78], 16, mac18(tapA14, p[74], 16, mac18(tapA13, p[70], 16, acc16)))
acc18 = mac18(tapA18, p[91], 16, mac18(tapA17, p[87], 16, mac18(tapA16, p[83], 16, acc17)))
acc19 = mac18(acc6, p[98], 16, mac18(tapA19, p[95], 16, acc18))
tapA20 = tapA(p[99])
acc20 = mac18(acc19, p[107], 256, mac18(tapA20, p[101], 256, 0))
tapA21 = tapA(p[104])
tapA22 = tapA(p[108])
writeA(p[110], acc20, p[111])

acc21 = mac18(acc13, p[114], 256, mac18(tapB20, p[109], 256, 0))
tapB21 = tapB(p[112])
writeB(p[115], acc21, p[116])
writeA(p[119], mac18(acc20, p[117], 256, mac18(tapA22, p[113], 256, 0)), p[120])

tapB22 = tapB(p[118])
tapB23 = tapB(p[121])
acc22 = mac18(acc21, p[123], 16, mac18(tapB22, p[122], 256, tapB23))
writeB(p[125], acc22, p[126])
writeB(p[131], mac18(acc22, p[129], 256, tapB22), p[132])

acc23 = mac18(L, p[124], 16, 0)
tapA23 = tapA(p[128])
writeA(p[134], acc23, p[135])

acc24 = mac18(tapA23, p[133], 128, mac18(L, p[127], 16, 0))
writeA(p[138], acc24, p[139])

acc25 = mac18(R, p[130], 16, 0)
tapB24 = tapB(p[137])
writeB(p[140], acc25, p[141])

acc26 = mac18(tapB24, p[144], 128, mac18(R, p[136], 16, 0))
tapB25 = tapB(p[145])
writeB(p[146], acc26, p[147])

tapA24 = tapA(p[143])
acc27 = mac18(tapA24, p[148], 128, mac18(acc24, p[142], 256, tapA23))
tapA25 = tapA(p[149])
writeA(p[152], acc27, p[153])

tapB26 = tapB(p[151])
acc28 = mac18(tapB26, p[156], 128, mac18(acc26, p[150], 256, tapB24))
writeB(p[157], acc28, p[158])

tapA26 = tapA(p[155])
acc29 = mac18(tapA26, p[159], 128, mac18(acc27, p[154], 256, tapA24))
writeA(p[162], acc29, p[163])

acc30 = mac18(acc28, p[160], 256, tapB26)
tapB27 = tapB(p[161])
writeB(p[164], acc30, p[165])

acc31 = mac18(acc29, p[166], 256, tapA26)
tapA27 = tapA(p[167])
writeA(p[170], acc31, p[171])

tapB28 = tapB(p[190])
tapB29 = tapB(p[177])
tapB30 = tapB(p[173])
tapB31 = tapB(p[169])
acc32 = mac18(tapB30, p[176], 16, mac18(tapB31, p[172], 16, mac18(tapB27, p[168], 256, 0)))
acc33 = mac18(acc30, p[183], 16, mac18(tapB29, p[180], 16, acc32))
acc34 = mac18(mac18(acc33, p[187], 128, mac18(tapA25, p[185], 256, 0)), p[189], 256, 0)
acc35 = mac18(tapB28, p[191], 16, acc34)
tapB32 = tapB(p[192])
writeB(p[195], acc35, p[196])

tapA28 = tapA(p[194])
tapA29 = tapA(p[182])
tapA30 = tapA(p[179])
tapA31 = tapA(p[175])
acc36 = mac18(tapA30, p[181], 16, mac18(tapA31, p[178], 16, mac18(tapA27, p[174], 256, 0)))
acc37 = mac18(tapA29, p[184], 256, acc36)
acc38 = mac18(mac18(acc37, p[188], 128, mac18(tapB25, p[186], 256, 0)), p[193], 256, 0)
acc39 = mac18(tapA28, p[197], 16, acc38)
tapA32 = tapA(p[198])
writeA(p[200], acc39, p[201])

acc40 = mac18(tapB32, p[199], 128, acc35)
writeB(p[202], acc40, p[203])

acc41 = mac18(tapA32, p[204], 128, acc39)
writeA(p[207], acc41, p[208])

acc42 = mac18(acc40, p[205], 256, tapB32)
tapB33 = tapB(p[206])
writeB(p[209], acc42, p[210])

acc43 = mac18(acc41, p[211], 256, tapA32)
tapA33 = tapA(p[212])
writeA(p[215], acc43, p[216])

tapB34 = tapB(p[214])
acc44 = mac18(tapB34, p[219], 128, mac18(tapB33, p[213], 256, 0))
writeB(p[220], acc44, p[221])

tapA34 = tapA(p[218])
acc45 = mac18(tapA34, p[222], 128, mac18(tapA33, p[217], 256, 0))
writeA(p[225], acc45, p[226])

acc46 = mac18(acc44, p[223], 256, tapB34)
tapB35 = tapB(p[224])
writeB(p[227], acc46, p[228])

acc47 = mac18(acc45, p[229], 256, tapA34)
tapA35 = tapA(p[230])
acc48 = mac18(tapB35, p[231], 256, 0)
tapB36 = tapB(p[232])

output(s[4], s[5])
remember(acc47, tapA35, acc48, tapB36, tapA21, tapB21)
