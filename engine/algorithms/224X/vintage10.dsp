# 224X/vintage10
# Program 10. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-10.hpp

tapA1 = tapA(16083)
blend1 = mix(L, 24, tapA1, 8)
tapA2 = tapA(p[0])
writeA(16082, blend1)

blend2 = mix(tapA2, p[1])
tapA3 = tapA(61)
writeA(2, mix(blend2, 32, tapA3, 23))

blend3 = mix(tapA3, 16, blend2, -23)
tapA4 = tapA(63)
tapA5 = tapA(251)
writeA(61, blend3)
writeA(63, mix(tapA4, 32, tapA5, 23))

blend4 = mix(tapA5, 16, tapA4, -23)
tapA6 = tapA(253)
tapA7 = tapA(756)
writeA(251, blend4)
writeA(253, mix(tapA6, 32, tapA7, 23))

blend5 = mix(tapA7, 16, tapA6, -23)
tapA8 = tapA(3686)
tapA9 = tapA(16081)
writeA(756, blend5)

blend6 = mix(tapA8, p[2], tapA9, p[3])
tapA10 = tapA(16067)
writeA(16080, blend6)

blend7 = mix(tapA9, p[4], tapA10, p[5])
writeA(16066, blend7)

tapA11 = tapA(758)
blend8 = mix(tapA9, p[6], blend7, p[7], tapA11, 32)
tapA12 = tapA(7012)
tapA13 = tapA(16069)
writeA(759, blend8)

blend9 = mix(tapA12, p[8], tapA13, p[9])
tapA14 = tapA(16071)
writeA(16068, blend9)

blend10 = mix(tapA13, p[10], tapA14, p[11])
writeA(16070, blend10)

tapA15 = tapA(758)
blend11 = mix(tapA13, p[12], blend10, p[13], tapA15, 32)
tapA16 = tapA(10686)
tapA17 = tapA(16073)
writeA(3689, blend11)

blend12 = mix(tapA16, p[14], tapA17, p[15])
tapA18 = tapA(16075)
writeA(16072, blend12)

blend13 = mix(tapA17, p[16], tapA18, p[17])
writeA(16074, blend13)

tapA19 = tapA(16064)
blend14 = mix(tapA17, p[18], blend13, p[19], tapA19, 32)
tapA20 = tapA(757)
tapA21 = tapA(15530)
tapA22 = tapA(1611)
tapA23 = tapA(p[21])
tapA24 = tapA(p[23])
tapA25 = tapA(p[25])
tapA26 = tapA(p[27])
tapA27 = tapA(3686)
writeA(7015, blend14)

tapA28 = tapA(24425)
blend15 = mix(L, 24, tapA28, 8)
tapA29 = tapA(14661)
tapA30 = tapA(16077)
writeA(24424, blend15)

blend16 = mix(tapA29, p[29], tapA30, p[30])
tapA31 = tapA(16079)
writeA(16076, blend16)

blend17 = mix(tapA30, p[31], tapA31, p[32])
writeA(16078, blend17)

tapA32 = tapA(16064)
blend18 = mix(tapA30, p[33], blend17, p[34], tapA32, 32)
tapA33 = tapA(p[35])
writeA(10689, blend18)

blend19 = mix(tapA33, p[36])
tapA34 = tapA(15573)
writeA(15532, mix(blend19, 32, tapA34, 23))

blend20 = mix(tapA34, 16, blend19, -23)
tapA35 = tapA(15574)
tapA36 = tapA(15705)
writeA(15573, blend20)
writeA(15574, mix(tapA35, 32, tapA36, 23))

blend21 = mix(tapA36, 16, tapA35, -23)
tapA37 = tapA(15706)
tapA38 = tapA(16063)
writeA(15705, blend21)
writeA(15706, mix(tapA37, 32, tapA38, 23))

blend22 = mix(tapA38, 16, tapA37, -23)
tapA39 = tapA(4164)
tapA40 = tapA(p[37])
tapA41 = tapA(p[39])
tapA42 = tapA(5873)
tapA43 = tapA(p[41])
tapA44 = tapA(p[43])
tapA45 = tapA(p[45])
tapA46 = tapA(p[47])
tapA47 = tapA(8815)
tapA48 = tapA(9591)
tapA49 = tapA(p[49])
tapA50 = tapA(p[51])
writeA(16063, blend22)

blend23 = mix(tapA39, -15, tapA40, p[38], tapA41, p[40], tapA42, -12, tapA43, p[42], tapA44, p[44], tapA45, p[46], tapA46, p[48], tapA47, 13, tapA48, 12, tapA49, p[50], tapA50, p[52])
tapA51 = tapA(16064)
tapA52 = tapA(14981)
tapA53 = tapA(p[54])
tapA54 = tapA(p[56])
tapA55 = tapA(p[58])
tapA56 = tapA(p[60])
tapA57 = tapA(14272)
tapA58 = tapA(14954)
writeA(14980, blend23)

blend24 = mix(tapA20, p[20], tapA21, 32, tapA22, 15, tapA23, p[22], tapA24, p[24], tapA25, p[26], tapA26, p[28], tapA27, -11)
blend25 = mix(tapA51, p[53], tapA52, 32, tapA53, p[55], tapA54, p[57], tapA55, p[59], tapA56, p[61], tapA57, 12, tapA58, -11)

output(blend24, blend25)
