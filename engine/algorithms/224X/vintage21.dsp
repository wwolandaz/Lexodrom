# 224X/vintage21
# Program 21. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-21.hpp

blend1 = mix(L, 16)
tapA1 = tapA(12111)
tapA2 = tapA(13546)
writeA(15525, blend1)

acc1 = mix16(0, tapA1, 24, tapA2, 24)
word1 = narrow(acc1)
tapA3 = tapA(112)
writeA(65535, word1)

word2 = narrow(acc1)
writeA(33, mix(word2, 32, tapA3, 23))

tapA4 = tapA(113)
acc2 = mix16(0, tapA4, 1, mix(tapA3, 16, word2, -23), 31)
word3 = narrow(acc2)
tapA5 = tapA(306)
writeA(112, word3)

word4 = narrow(mix16(acc2, tapA5, 23))
writeA(113, word4)

blend2 = mix(tapA5, 16, tapA4, -23)
tapA6 = tapA(308)
tapA7 = tapA(826)
writeA(306, blend2)
writeA(308, mix(tapA6, 32, tapA7, 23))

blend3 = mix(tapA7, 16, tapA6, -23)
tapA8 = tapA(4290)
tapA9 = tapA(1)
writeA(826, blend3)

blend4 = mix(tapA8, p[0], tapA9, p[1])
tapA10 = tapA(4)
writeA(0, blend4)

blend5 = mix(tapA9, p[2], tapA10, p[3])
writeA(3, blend5)

tapA11 = tapA(1009)
blend6 = mix(tapA9, p[4], blend5, p[5], tapA11, 32)
tapA12 = tapA(7930)
tapA13 = tapA(7)
writeA(1364, blend6)

blend7 = mix(tapA12, p[6], tapA13, p[7])
tapA14 = tapA(10)
writeA(6, blend7)

blend8 = mix(tapA13, p[8], tapA14, p[9])
writeA(9, blend8)

tapA15 = tapA(1009)
blend9 = mix(tapA13, p[10], blend8, p[11], tapA15, 32)
tapA16 = tapA(11859)
tapA17 = tapA(14)
writeA(4605, blend9)

blend10 = mix(tapA16, p[12], tapA17, p[13])
tapA18 = tapA(17)
writeA(13, blend10)

blend11 = mix(tapA17, p[14], tapA18, p[15])
writeA(16, blend11)

tapA19 = tapA(1009)
blend12 = mix(tapA17, p[16], blend11, p[17], tapA19, 32)
tapA20 = tapA(12521)
tapA21 = tapA(13136)
tapA22 = tapA(13511)
tapA23 = tapA(15243)
tapA24 = tapA(1276)
tapA25 = tapA(16071)
tapA26 = tapA(17873)
tapA27 = tapA(22966)
writeA(8190, blend12)

tapA28 = tapA(p[21])
writeA(12110, mix(tapA28, p[22]))

blend13 = mix(L, 16)
tapA29 = tapA(p[23])
tapA30 = tapA(p[25])
tapA31 = tapA(p[27])
tapA32 = tapA(p[29])
tapA33 = tapA(p[31])
tapA34 = tapA(p[33])
tapA35 = tapA(4290)
tapA36 = tapA(5659)
tapA37 = tapA(p[35])
tapA38 = tapA(p[37])
tapA39 = tapA(p[39])
tapA40 = tapA(p[41])
tapA41 = tapA(p[43])
tapA42 = tapA(p[45])
tapA43 = tapA(p[47])
tapA44 = tapA(p[49])
tapA45 = tapA(10568)
tapA46 = tapA(p[51])
tapA47 = tapA(p[53])
tapA48 = tapA(p[55])
tapA49 = tapA(p[57])
writeA(21740, blend13)

blend14 = mix(tapA29, p[24], tapA30, p[26], tapA31, p[28], tapA32, p[30], tapA33, p[32], tapA34, p[34], tapA35, -14, tapA36, -14, tapA37, p[36], tapA38, p[38], tapA39, p[40], tapA40, p[42], tapA41, p[44], tapA42, p[46], tapA43, p[48], tapA44, p[50], tapA45, 14, tapA46, p[52], tapA47, p[54], tapA48, p[56], tapA49, p[58])
tapA50 = tapA(13675)
tapA51 = tapA(14270)
tapA52 = tapA(14742)
tapA53 = tapA(14843)
tapA54 = tapA(1009)
tapA55 = tapA(22558)
tapA56 = tapA(23612)
tapA57 = tapA(17159)
writeA(14842, blend14)

tapA58 = tapA(p[62])
blend15 = mix(tapA58, p[63])
tapA59 = tapA(3633)
writeA(13545, blend15)

blend16 = mix(tapA59, p[64])
tapA60 = tapA(5780)
writeA(3633, blend16)

blend17 = mix(tapA60, p[65])
tapA61 = tapA(10908)
writeA(5780, blend17)
writeA(10908, mix(tapA61, p[66]))

blend18 = mix(tapA20, p[18], tapA21, p[19], tapA22, p[20], tapA23, -18, tapA24, -13, tapA25, 1, tapA26, 1, tapA27, 1)
blend19 = mix(tapA50, p[59], tapA51, p[60], tapA52, p[61], tapA53, 18, tapA54, 13, tapA55, 1, tapA56, 1, tapA57, 1)

output(blend18, blend19)
