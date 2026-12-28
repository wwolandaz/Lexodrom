# 224X/vintage05
# Program 05. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-05.hpp

tapA1 = tapA(22119)
blend1 = mix(L, 22, tapA1, 10)
tapA2 = tapA(p[0])
tapA3 = tapA(p[2])
writeA(22118, blend1)

tapA4 = tapA(2665)
blend2 = mix(tapA2, p[1], tapA3, p[3])
writeA(2665, mix(tapA4, 32, blend2, 8))

blend3 = mix(blend2, 30, tapA4, -8)
tapA5 = tapA(1885)
tapA6 = tapA(4611)
writeA(4610, blend3)
writeA(1885, mix(tapA5, 32, tapA6, p[4]))

blend4 = mix(tapA6, p[5], tapA5, p[6])
tapA7 = tapA(4860)
tapA8 = tapA(8751)
writeA(4611, blend4)
writeA(4860, mix(tapA7, 32, tapA8, p[7]))

blend5 = mix(tapA8, p[8], tapA7, p[9])
tapA9 = tapA(p[10])
tapA10 = tapA(p[12])
writeA(8751, blend5)

blend6 = mix(tapA9, p[11], tapA10, p[13])
tapA11 = tapA(4861)
tapA12 = tapA(7318)
writeA(5121, blend6)
writeA(4861, mix(tapA11, 32, tapA12, 8))

blend7 = mix(tapA12, 30, tapA11, -8)
tapA13 = tapA(4862)
tapA14 = tapA(6347)
writeA(7318, blend7)
writeA(4862, mix(tapA13, 32, tapA14, 8))

blend8 = mix(tapA14, 30, tapA13, -8)
tapA15 = tapA(5)
tapA16 = tapA(244)
writeA(6347, blend8)
writeA(5, mix(tapA15, 32, tapA16, 12))

blend9 = mix(tapA16, 28, tapA15, -12)
tapA17 = tapA(246)
tapA18 = tapA(638)
writeA(244, blend9)
writeA(246, mix(tapA17, 32, tapA18, 10))

blend10 = mix(tapA18, 29, tapA17, -10)
tapA19 = tapA(10381)
tapA20 = tapA(22110)
writeA(638, blend10)

blend11 = mix(tapA19, p[14], tapA20, p[15])
tapA21 = tapA(22112)
writeA(22109, blend11)

blend12 = mix(tapA20, p[16], tapA21, p[17])
writeA(22111, blend12)

tapA22 = tapA(p[20])
blend13 = mix(tapA20, p[18], blend12, p[19], tapA22, p[21])
tapA23 = tapA(653)
tapA24 = tapA(4613)
tapA25 = tapA(15108)
tapA26 = tapA(9215)
writeA(10479, blend13)

tapA27 = tapA(27444)
blend14 = mix(L, 22, tapA27, 10)
tapA28 = tapA(p[26])
tapA29 = tapA(p[28])
writeA(27443, blend14)

tapA30 = tapA(13071)
blend15 = mix(tapA28, p[27], tapA29, p[29])
writeA(13071, mix(tapA30, 32, blend15, 8))

blend16 = mix(blend15, 30, tapA30, -8)
tapA31 = tapA(p[30])
tapA32 = tapA(p[32])
writeA(15105, blend16)

blend17 = mix(tapA31, p[31], tapA32, p[33])
tapA33 = tapA(12536)
tapA34 = tapA(15106)
writeA(15617, blend17)
writeA(12536, mix(tapA33, 32, tapA34, p[34]))

blend18 = mix(tapA34, p[35], tapA33, p[36])
tapA35 = tapA(15354)
tapA36 = tapA(19433)
writeA(15106, blend18)
writeA(15354, mix(tapA35, 32, tapA36, p[37]))

blend19 = mix(tapA36, p[38], tapA35, p[39])
tapA37 = tapA(15355)
tapA38 = tapA(17925)
writeA(19433, blend19)
writeA(15355, mix(tapA37, 32, tapA38, 8))

blend20 = mix(tapA38, 30, tapA37, -8)
tapA39 = tapA(15356)
tapA40 = tapA(17066)
writeA(17925, blend20)
writeA(15356, mix(tapA39, 32, tapA40, 8))

blend21 = mix(tapA40, 30, tapA39, -8)
tapA41 = tapA(10481)
tapA42 = tapA(10686)
writeA(17066, blend21)
writeA(10481, mix(tapA41, 32, tapA42, 12))

blend22 = mix(tapA42, 28, tapA41, -12)
tapA43 = tapA(10687)
tapA44 = tapA(11017)
writeA(10686, blend22)
writeA(10687, mix(tapA43, 32, tapA44, 10))

blend23 = mix(tapA44, 29, tapA43, -10)
tapA45 = tapA(19740)
tapA46 = tapA(22114)
writeA(11035, blend23)

blend24 = mix(tapA45, p[40], tapA46, p[41])
tapA47 = tapA(22116)
writeA(22113, blend24)

blend25 = mix(tapA46, p[42], tapA47, p[43])
writeA(22115, blend25)

tapA48 = tapA(p[46])
blend26 = mix(tapA46, p[44], blend25, p[45], tapA48, p[47])
tapA49 = tapA(11499)
tapA50 = tapA(15381)
tapA51 = tapA(4886)
tapA52 = tapA(19738)
writeA(2, blend26)

blend27 = mix(tapA23, p[22], tapA24, p[23], tapA25, p[24], tapA26, p[25])
blend28 = mix(tapA49, p[48], tapA50, p[49], tapA51, p[50], tapA52, p[51])

output(blend27, blend28)
