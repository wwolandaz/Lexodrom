# 480L/random_hall
# Random Hall. SPIN sets the rate of weight changes. WANDER moves taps while they are silent.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Ring buffers use A and B. The order of reads, writes and rounding affects the result.
# Preset files in presets/480L/
#   480-101.hpp, 480-102.hpp, 480-103.hpp, 480-104.hpp, 480-105.hpp
#   480-106.hpp, 480-107.hpp, 480-108.hpp, 480-109.hpp, 480-110.hpp
#   480-111.hpp, 480-112.hpp, 480-113.hpp, 480-114.hpp, 480-115.hpp
#   480-116.hpp, 480-117.hpp, 480-118.hpp, 480-119.hpp, 480-120.hpp
#   480-131.hpp, 480-135.hpp, 480-138.hpp, 480-140.hpp

acc1 = mac18(s[2], p[5], 16, mac18(s[3], p[2], 16, 0))
tapB1 = tapB(p[6])
writeB(p[8], acc1, p[9])

tapA1 = tapA(p[1])
acc2 = mac18(tapA1, p[3], 16, mac18(s[1], p[0], 16, s[0]))
tapA2 = tapA(p[4])
acc3 = mac18(acc2, p[10], 16, mac18(tapA2, p[7], 16, 0))
tapA3 = tapA(p[11])
writeA(p[13], acc3, p[14])

acc4 = mac18(tapB1, p[12], 128, acc1)
writeB(p[15], acc4, p[16])

acc5 = mac18(tapA3, p[17], 128, acc3)
writeA(p[20], acc5, p[21])

acc6 = mac18(acc4, p[18], 256, tapB1)
tapB2 = tapB(p[19])
writeB(p[22], acc6, p[23])

acc7 = mac18(acc5, p[24], 256, tapA3)
tapA4 = tapA(p[25])
writeA(p[28], acc7, p[29])

tapB3 = tapB(p[95])
tapB4 = tapB(p[91])
tapB5 = tapB(p[88])
tapA5 = tapA(p[59])
tapA6 = tapA(p[55])
tapA7 = tapA(p[53])
tapA8 = tapA(p[49])
tapA9 = tapA(p[43])
tapA10 = tapA(p[37])
tapA11 = tapA(p[31])
acc8 = mac18(tapA10, p[42], 256, mac18(tapA11, p[36], 256, mac18(tapA4, p[30], 256, 0)))
acc9 = mac18(tapA7, p[54], 16, mac18(tapA8, p[52], 16, mac18(tapA9, p[48], 256, acc8)))
acc10 = mac18(tapA5, p[60], 16, mac18(tapA6, p[58], 16, acc9))
tapB6 = tapB(p[79])
tapB7 = tapB(p[75])
tapB8 = tapB(p[69])
tapB9 = tapB(p[65])
tapB10 = tapB(p[63])
tapB11 = tapB(p[57])
tapB12 = tapB(p[51])
acc11 = mac18(tapB10, p[64], 16, mac18(tapB11, p[62], 256, mac18(tapB12, p[56], 256, 0)))
acc12 = mac18(tapB7, p[78], 16, mac18(tapB8, p[74], 256, mac18(tapB9, p[68], 256, acc11)))
acc13 = mac18(acc10, p[87], 16, mac18(acc10, p[85], 16, mac18(tapB6, p[82], 16, acc12)))
acc14 = mac18(tapB3, p[98], 16, mac18(tapB4, p[94], 16, mac18(tapB5, p[90], 16, acc13)))
tapB13 = tapB(p[99])
acc15 = mac18(acc14, p[106], 256, mac18(tapB13, p[104], 256, 0))
tapB14 = tapB(p[27])
tapB15 = tapB(p[33])
tapB16 = tapB(p[35])
tapB17 = tapB(p[39])
tapB18 = tapB(p[41])
tapB19 = tapB(p[45])
tapB20 = tapB(p[47])
writeB(p[109], acc15, p[110])

tapA12 = tapA(p[101])
tapA13 = tapA(p[97])
tapA14 = tapA(p[93])
acc16 = mac18(tapB15, p[34], 16, mac18(tapB14, p[32], 256, mac18(tapB2, p[26], 256, 0)))
acc17 = mac18(tapB18, p[44], 16, mac18(tapB17, p[40], 16, mac18(tapB16, p[38], 16, acc16)))
acc18 = mac18(tapB20, p[50], 16, mac18(tapB19, p[46], 16, acc17))
tapA15 = tapA(p[84])
tapA16 = tapA(p[81])
tapA17 = tapA(p[77])
tapA18 = tapA(p[73])
tapA19 = tapA(p[71])
tapA20 = tapA(p[67])
tapA21 = tapA(p[61])
acc19 = mac18(tapA19, p[72], 16, mac18(tapA20, p[70], 256, mac18(tapA21, p[66], 256, 0)))
acc20 = mac18(tapA16, p[83], 16, mac18(tapA17, p[80], 16, mac18(tapA18, p[76], 16, acc19)))
acc21 = mac18(acc18, p[92], 16, mac18(acc18, p[89], 16, mac18(tapA15, p[86], 16, acc20)))
acc22 = mac18(tapA12, p[102], 16, mac18(tapA13, p[100], 16, mac18(tapA14, p[96], 16, acc21)))
tapA22 = tapA(p[103])
acc23 = mac18(acc22, p[111], 256, mac18(tapA22, p[105], 256, 0))
tapA23 = tapA(p[107])
writeA(p[113], acc23, p[114])

acc24 = mac18(acc14, p[108], 16, acc15)
acc25 = mac18(acc24, p[118], 256, mac18(s[6], p[115], 256, 0))
tapB21 = tapB(p[116])
tapB22 = tapB(p[119])
tapB23 = tapB(p[120])
writeB(p[123], acc25, p[124])

acc26 = mac18(acc22, p[112], 16, acc23)
writeA(p[125], mac18(acc26, p[121], 256, mac18(s[7], p[117], 256, 0)), p[126])

acc27 = mac18(tapB22, p[122], 128, tapB23)
writeB(p[127], acc27, p[128])
writeB(p[133], mac18(acc27, p[131], 256, tapB22), p[134])

acc28 = mac18(L, p[129], 256, 0)
tapA24 = tapA(p[130])
tapA25 = tapA(p[132])
writeA(p[136], acc28, p[137])

acc29 = mac18(tapA24, p[135], 128, acc28)
writeA(p[140], acc29, p[141])

acc30 = mac18(R, p[138], 256, 0)
tapB24 = tapB(p[139])
writeB(p[142], acc30, p[143])

acc31 = mac18(tapB24, p[146], 128, acc30)
tapB25 = tapB(p[147])
writeB(p[148], acc31, p[149])

tapA26 = tapA(p[145])
acc32 = mac18(tapA26, p[150], 128, mac18(acc29, p[144], 256, tapA24))
writeA(p[152], acc32, p[153])
writeB(p[154], mac18(acc31, p[151], 256, tapB24), p[155])
writeA(p[159], mac18(acc32, p[156], 256, tapA26), p[160])

tapB26 = tapB(p[162])
tapB27 = tapB(p[158])
acc33 = mac18(tapB26, p[165], 16, mac18(tapB27, p[161], 16, mac18(tapA25, p[157], 256, 0)))
tapB28 = tapB(p[166])
acc34 = mac18(acc33, p[172], 16, mac18(tapB28, p[169], 16, 0))
tapB29 = tapB(p[173])
writeB(p[175], acc34, p[176])

tapA27 = tapA(p[168])
tapA28 = tapA(p[164])
acc35 = mac18(tapA27, p[170], 16, mac18(tapA28, p[167], 16, mac18(tapB25, p[163], 256, 0)))
tapA29 = tapA(p[171])
acc36 = mac18(acc35, p[177], 16, mac18(tapA29, p[174], 16, 0))
tapA30 = tapA(p[178])
writeA(p[180], acc36, p[181])

acc37 = mac18(tapB29, p[179], 128, acc34)
writeB(p[182], acc37, p[183])

acc38 = mac18(tapA30, p[184], 128, acc36)
writeA(p[187], acc38, p[188])

acc39 = mac18(acc37, p[185], 256, tapB29)
tapB30 = tapB(p[186])
writeB(p[189], acc39, p[190])

acc40 = mac18(acc38, p[191], 256, tapA30)
tapA31 = tapA(p[192])
writeA(p[195], acc40, p[196])

tapB31 = tapB(p[194])
acc41 = mac18(tapB31, p[197], 16, mac18(tapB30, p[193], 256, 0))
tapB32 = tapB(p[198])
tapB33 = tapB(p[201])
writeB(p[205], acc41, p[206])

acc42 = mac18(tapB32, p[204], 128, tapB33)
writeB(p[208], acc42, p[209])

tapA32 = tapA(p[200])
acc43 = mac18(tapA32, p[202], 16, mac18(tapA31, p[199], 256, 0))
tapA33 = tapA(p[203])
tapA34 = tapA(p[207])
writeA(p[211], acc43, p[212])

acc44 = mac18(tapA33, p[210], 128, tapA34)
writeA(p[215], acc44, p[216])

acc45 = mac18(acc42, p[213], 256, tapB32)
tapB34 = tapB(p[214])
tapB35 = tapB(p[217])
writeB(p[221], acc45, p[222])

acc46 = mac18(tapB34, p[220], 128, tapB35)
writeB(p[224], acc46, p[225])

acc47 = mac18(acc44, p[218], 256, tapA33)
tapA35 = tapA(p[219])
tapA36 = tapA(p[223])
writeA(p[227], acc47, p[228])

acc48 = mac18(tapA35, p[226], 128, tapA36)
writeA(p[231], acc48, p[232])

acc49 = mac18(acc46, p[229], 256, tapB34)
tapB36 = tapB(p[230])
tapB37 = tapB(p[233])
writeB(p[237], acc49, p[238])

acc50 = mac18(acc48, p[234], 256, tapA35)
tapA37 = tapA(p[235])
tapA38 = tapA(p[239])
writeA(p[241], acc50, p[242])

acc51 = mac18(tapB37, p[243], 256, mac18(tapB36, p[236], 256, 0))
writeB(p[246], acc51, p[247])

acc52 = mac18(tapA38, p[244], 256, mac18(tapA37, p[240], 256, 0))
writeA(p[251], acc52, p[252])

acc53 = mac18(acc51, p[248], 16, mac18(tapB36, p[245], 256, 0))
tapB38 = tapB(p[249])
acc54 = mac18(tapA38, p[250], 256, 0)
acc55 = mac18(tapB38, p[253], 16, acc53)
tapB39 = tapB(p[254])

output(s[4], s[5])
remember(acc54, acc52, acc55, tapB39, tapA23, tapB21, R, L)
