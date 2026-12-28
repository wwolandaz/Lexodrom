# 224X/vintage03
# Program 03. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-03.hpp

blend1 = mix(L, 16)
tapA1 = tapA(p[0])
tapA2 = tapA(36)
writeA(22419, blend1)
writeA(1, mix(tapA1, p[1], tapA2, 26))

tapA3 = tapA(37)
acc1 = mix16(0, tapA3, 8, mix(tapA2, 11, tapA1, -26), 24)
word1 = narrow(acc1)
tapA4 = tapA(147)
writeA(36, word1)

word2 = narrow(mix16(acc1, tapA4, 23))
writeA(37, word2)

blend2 = mix(tapA4, 16, tapA3, -23)
tapA5 = tapA(148)
tapA6 = tapA(443)
writeA(147, blend2)
writeA(148, mix(tapA5, 32, tapA6, 13))

blend3 = mix(tapA6, 27, tapA5, -13)
tapA7 = tapA(2002)
tapA8 = tapA(2666)
writeA(443, blend3)
writeA(2002, mix(tapA7, 32, tapA8, 16))

blend4 = mix(tapA8, 24, tapA7, -16)
tapA9 = tapA(3400)
tapA10 = tapA(4216)
writeA(2666, blend4)
writeA(3400, mix(tapA9, 32, tapA10, p[2]))

blend5 = mix(tapA10, p[3], tapA9, p[4])
tapA11 = tapA(3300)
tapA12 = tapA(6364)
writeA(4216, blend5)
writeA(3300, mix(tapA11, 32, tapA12, p[5]))

blend6 = mix(tapA12, p[6], tapA11, p[7])
tapA13 = tapA(12056)
tapA14 = tapA(12066)
writeA(6364, blend6)

blend7 = mix(tapA13, p[8], tapA14, p[9])
tapA15 = tapA(12060)
writeA(12065, blend7)

blend8 = mix(tapA14, p[10], tapA15, p[11])
tapA16 = tapA(444)
writeA(12059, blend8)

blend9 = mix(tapA14, p[12], tapA16, -32, tapA15, p[13])
tapA17 = tapA(3111)
writeA(2001, blend9)

tapA18 = tapA(444)
blend10 = mix(tapA17, p[14], tapA18, 32)
tapA19 = tapA(p[15])
tapA20 = tapA(p[17])
writeA(3201, blend10)

blend11 = mix(tapA19, p[16], tapA20, p[18])
tapA21 = tapA(444)
blend12 = mix(blend11, p[19], tapA21, 32)
tapA22 = tapA(444)
tapA23 = tapA(2671)
tapA24 = tapA(4271)
tapA25 = tapA(6416)
writeA(4801, blend12)

blend13 = mix(L, 16)
tapA26 = tapA(p[24])
tapA27 = tapA(1025)
writeA(12070, blend13)
writeA(1001, mix(tapA26, p[25], tapA27, 26))

tapA28 = tapA(1026)
acc2 = mix16(0, tapA28, 8, mix(tapA27, 11, tapA26, -26), 24)
word3 = narrow(acc2)
tapA29 = tapA(1103)
writeA(1025, word3)

word4 = narrow(mix16(acc2, tapA29, 23))
writeA(1026, word4)

blend14 = mix(tapA29, 16, tapA28, -23)
tapA30 = tapA(1104)
tapA31 = tapA(1313)
writeA(1103, blend14)
writeA(1104, mix(tapA30, 32, tapA31, 18))

blend15 = mix(tapA31, 22, tapA30, -18)
tapA32 = tapA(7002)
tapA33 = tapA(7738)
writeA(1313, blend15)
writeA(7002, mix(tapA32, 32, tapA33, 16))

blend16 = mix(tapA33, 24, tapA32, -16)
tapA34 = tapA(8600)
tapA35 = tapA(9505)
writeA(7738, blend16)
writeA(8600, mix(tapA34, 32, tapA35, p[26]))

blend17 = mix(tapA35, p[27], tapA34, p[28])
tapA36 = tapA(8500)
tapA37 = tapA(11402)
writeA(9505, blend17)
writeA(8500, mix(tapA36, 32, tapA37, p[29]))

blend18 = mix(tapA37, p[30], tapA36, p[31])
tapA38 = tapA(6856)
tapA39 = tapA(12062)
writeA(11402, blend18)

blend19 = mix(tapA38, p[32], tapA39, p[33])
tapA40 = tapA(12064)
writeA(12061, blend19)

blend20 = mix(tapA39, p[34], tapA40, p[35])
tapA41 = tapA(1314)
writeA(12063, blend20)

blend21 = mix(tapA39, p[36], tapA41, -32, tapA40, p[37])
tapA42 = tapA(8231)
writeA(7001, blend21)

tapA43 = tapA(1314)
blend22 = mix(tapA42, p[38], tapA43, 32)
tapA44 = tapA(10075)
writeA(8401, blend22)

tapA45 = tapA(1314)
blend23 = mix(tapA44, p[39], tapA45, 32)
tapA46 = tapA(1314)
tapA47 = tapA(7791)
tapA48 = tapA(9635)
tapA49 = tapA(11616)
writeA(10201, blend23)

blend24 = mix(tapA22, p[20], tapA23, p[21], tapA24, p[22], tapA25, p[23])
blend25 = mix(tapA46, p[40], tapA47, p[41], tapA48, p[42], tapA49, p[43])

output(blend24, blend25)
