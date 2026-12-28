# 224X/vintage20
# Program 20. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-20.hpp

tapA1 = tapA(25964)
blend1 = mix(L, 31, tapA1, 1)
tapA2 = tapA(1875)
tapA3 = tapA(3821)
writeA(25963, blend1)
writeA(1875, mix(tapA2, 32, tapA3, 8))

blend2 = mix(tapA3, 30, tapA2, -8)
tapA4 = tapA(1703)
tapA5 = tapA(4430)
writeA(3821, blend2)
writeA(1703, mix(tapA4, 32, tapA5, p[0]))

blend3 = mix(tapA5, p[1], tapA4, p[2])
tapA6 = tapA(4776)
tapA7 = tapA(8665)
writeA(4430, blend3)
writeA(4776, mix(tapA6, 32, tapA7, p[3]))

blend4 = mix(tapA7, p[4], tapA6, p[5])
tapA8 = tapA(4945)
tapA9 = tapA(7343)
writeA(8665, blend4)
writeA(4945, mix(tapA8, 32, tapA9, 8))

blend5 = mix(tapA9, 30, tapA8, -8)
tapA10 = tapA(p[6])
tapA11 = tapA(p[8])
writeA(7343, blend5)

tapA12 = tapA(5115)
blend6 = mix(tapA10, p[7], tapA11, p[9])
writeA(5115, mix(tapA12, 32, blend6, 8))

blend7 = mix(blend6, 30, tapA12, -8)
tapA13 = tapA(14570)
tapA14 = tapA(8698)
writeA(6583, blend7)

tapA15 = tapA(4)
tapA16 = tapA(241)
writeA(4, mix(tapA15, 32, tapA16, 21))

blend8 = mix(tapA16, 19, tapA15, -21)
tapA17 = tapA(245)
tapA18 = tapA(635)
writeA(241, blend8)
writeA(245, mix(tapA17, 32, tapA18, 17))

blend9 = mix(tapA18, 23, tapA17, -17)
tapA19 = tapA(10235)
tapA20 = tapA(19146)
writeA(640, blend9)

blend10 = mix(tapA19, p[10], tapA20, p[11])
tapA21 = tapA(19150)
writeA(19145, blend10)

blend11 = mix(tapA20, p[12], tapA21, p[13])
tapA22 = tapA(p[15])
writeA(19149, blend11)

blend12 = mix(tapA20, p[14], tapA22, p[16], tapA21, p[17])
tapA23 = tapA(665)
tapA24 = tapA(4471)
tapA25 = tapA(14742)
tapA26 = tapA(9215)
writeA(10270, blend12)

tapA27 = tapA(19159)
blend13 = mix(L, 31, tapA27, 1)
tapA28 = tapA(12146)
tapA29 = tapA(14182)
writeA(19158, blend13)
writeA(12146, mix(tapA28, 32, tapA29, 8))

blend14 = mix(tapA29, 30, tapA28, -8)
tapA30 = tapA(11974)
tapA31 = tapA(14546)
writeA(14182, blend14)
writeA(11974, mix(tapA30, 32, tapA31, p[22]))

blend15 = mix(tapA31, p[23], tapA30, p[24])
tapA32 = tapA(15048)
tapA33 = tapA(19125)
writeA(14546, blend15)
writeA(15048, mix(tapA32, 32, tapA33, p[25]))

blend16 = mix(tapA33, p[26], tapA32, p[27])
tapA34 = tapA(15219)
tapA35 = tapA(17788)
writeA(19125, blend16)
writeA(15219, mix(tapA34, 32, tapA35, 8))

blend17 = mix(tapA35, 30, tapA34, -8)
tapA36 = tapA(p[28])
tapA37 = tapA(p[30])
writeA(17788, blend17)

tapA38 = tapA(15388)
blend18 = mix(tapA36, p[29], tapA37, p[31])
writeA(15388, mix(tapA38, 32, blend18, 8))

blend19 = mix(blend18, 30, tapA38, -8)
tapA39 = tapA(4707)
tapA40 = tapA(19139)
writeA(17098, blend19)

tapA41 = tapA(10273)
tapA42 = tapA(10476)
writeA(10273, mix(tapA41, 32, tapA42, 21))

blend20 = mix(tapA42, 19, tapA41, -21)
tapA43 = tapA(10483)
tapA44 = tapA(10811)
writeA(10476, blend20)
writeA(10483, mix(tapA43, 32, tapA44, 17))

blend21 = mix(tapA44, 23, tapA43, -17)
tapA45 = tapA(19142)
tapA46 = tapA(19156)
writeA(10823, blend21)

blend22 = mix(tapA45, p[32], tapA46, p[33])
tapA47 = tapA(19153)
writeA(19155, blend22)

blend23 = mix(tapA46, p[34], tapA47, p[35])
tapA48 = tapA(p[37])
writeA(19152, blend23)

blend24 = mix(tapA46, p[36], tapA48, p[38], tapA47, p[39])
tapA49 = tapA(10912)
tapA50 = tapA(15017)
tapA51 = tapA(4744)
tapA52 = tapA(19138)
writeA(2, blend24)

blend25 = mix(tapA13, 30, tapA14, 15)
blend26 = mix(tapA23, p[18], tapA24, p[19], tapA25, p[20], tapA26, p[21])
blend27 = mix(tapA39, 30, tapA40, 15)
blend28 = mix(tapA49, p[40], tapA50, p[41], tapA51, p[42], tapA52, p[43])

output(blend26, blend25, blend27, blend28)
