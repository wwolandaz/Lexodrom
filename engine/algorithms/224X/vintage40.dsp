# 224X/vintage40
# Program 40. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-40.hpp

tapA1 = tapA(6651)
blend1 = mix(L, 24, tapA1, 8)
tapA2 = tapA(p[0])
tapA3 = tapA(p[2])
writeA(6650, blend1)

tapA4 = tapA(871)
blend2 = mix(tapA2, p[1], tapA3, p[3])
writeA(871, mix(tapA4, 32, blend2, 8))

blend3 = mix(blend2, 30, tapA4, -8)
tapA5 = tapA(656)
tapA6 = tapA(1538)
writeA(1537, blend3)
writeA(656, mix(tapA5, 32, tapA6, p[4]))

blend4 = mix(tapA6, p[5], tapA5, p[6])
tapA7 = tapA(1789)
tapA8 = tapA(2992)
writeA(1538, blend4)
writeA(1789, mix(tapA7, 32, tapA8, p[7]))

blend5 = mix(tapA8, p[8], tapA7, p[9])
tapA9 = tapA(p[10])
tapA10 = tapA(p[12])
writeA(2992, blend5)

blend6 = mix(tapA9, p[11], tapA10, p[13])
tapA11 = tapA(1790)
tapA12 = tapA(2580)
writeA(2048, blend6)
writeA(1790, mix(tapA11, 32, tapA12, 8))

blend7 = mix(tapA12, 30, tapA11, -8)
tapA13 = tapA(1791)
tapA14 = tapA(2325)
writeA(2580, blend7)
writeA(1791, mix(tapA13, 32, tapA14, 8))

blend8 = mix(tapA14, 30, tapA13, -8)
tapA15 = tapA(p[14])
tapA16 = tapA(249)
writeA(2325, blend8)
writeA(90, mix(tapA15, p[15], tapA16, 12))

blend9 = mix(tapA16, 28, tapA15, -12)
tapA17 = tapA(250)
tapA18 = tapA(512)
writeA(249, blend9)
writeA(250, mix(tapA17, 32, tapA18, 10))

blend10 = mix(tapA18, 29, tapA17, -10)
tapA19 = tapA(3172)
tapA20 = tapA(6644)
writeA(512, blend10)

blend11 = mix(tapA19, p[16], tapA20, p[17])
tapA21 = tapA(6646)
writeA(6643, blend11)

blend12 = mix(tapA20, p[18], tapA21, p[19])
writeA(6645, blend12)

tapA22 = tapA(3948)
blend13 = mix(tapA20, p[20], blend12, p[21], tapA22, 16)
tapA23 = tapA(591)
tapA24 = tapA(1539)
tapA25 = tapA(5123)
tapA26 = tapA(3072)
writeA(3948, blend13)

tapA27 = tapA(19694)
blend14 = mix(L, 24, tapA27, 8)
tapA28 = tapA(p[26])
tapA29 = tapA(p[28])
writeA(19693, blend14)

tapA30 = tapA(4431)
blend15 = mix(tapA28, p[27], tapA29, p[29])
writeA(4431, mix(tapA30, 32, blend15, 8))

blend16 = mix(blend15, 30, tapA30, -8)
tapA31 = tapA(4284)
tapA32 = tapA(5122)
writeA(5121, blend16)
writeA(4284, mix(tapA31, 32, tapA32, p[30]))

blend17 = mix(tapA32, p[31], tapA31, p[32])
tapA33 = tapA(5373)
tapA34 = tapA(6628)
writeA(5122, blend17)
writeA(5373, mix(tapA33, 32, tapA34, p[33]))

blend18 = mix(tapA34, p[34], tapA33, p[35])
tapA35 = tapA(p[36])
tapA36 = tapA(p[38])
writeA(6628, blend18)

blend19 = mix(tapA35, p[37], tapA36, p[39])
tapA37 = tapA(5374)
tapA38 = tapA(6212)
writeA(5631, blend19)
writeA(5374, mix(tapA37, 32, tapA38, 8))

blend20 = mix(tapA38, 30, tapA37, -8)
tapA39 = tapA(5375)
tapA40 = tapA(5975)
writeA(6212, blend20)
writeA(5375, mix(tapA39, 32, tapA40, 8))

blend21 = mix(tapA40, 30, tapA39, -8)
tapA41 = tapA(p[40])
tapA42 = tapA(3727)
writeA(5975, blend21)
writeA(3590, mix(tapA41, p[41], tapA42, 12))

blend22 = mix(tapA42, 28, tapA41, -12)
tapA43 = tapA(3728)
tapA44 = tapA(3947)
writeA(3727, blend22)
writeA(3728, mix(tapA43, 32, tapA44, 10))

blend23 = mix(tapA44, 29, tapA43, -10)
tapA45 = tapA(6635)
tapA46 = tapA(6640)
writeA(3947, blend23)

blend24 = mix(tapA45, p[42], tapA46, p[43])
tapA47 = tapA(6642)
writeA(6639, blend24)

blend25 = mix(tapA46, p[44], tapA47, p[45])
writeA(6641, blend25)

tapA48 = tapA(513)
blend26 = mix(tapA46, p[46], blend25, p[47], tapA48, 16)
tapA49 = tapA(4038)
tapA50 = tapA(5372)
tapA51 = tapA(1788)
tapA52 = tapA(6630)
writeA(513, blend26)

blend27 = mix(tapA23, p[22], tapA24, p[23], tapA25, p[24], tapA26, p[25])
blend28 = mix(tapA49, p[48], tapA50, p[49], tapA51, p[50], tapA52, p[51])

output(blend27, blend28)
