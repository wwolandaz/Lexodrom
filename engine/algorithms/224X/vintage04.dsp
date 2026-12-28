# 224X/vintage04
# Program 04. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-04.hpp

tapA1 = tapA(9897)
blend1 = mix(L, 24, tapA1, 8)
tapA2 = tapA(1110)
tapA3 = tapA(2083)
writeA(9896, blend1)
writeA(1110, mix(tapA2, 32, tapA3, 8))

blend2 = mix(tapA3, 30, tapA2, -8)
tapA4 = tapA(1024)
tapA5 = tapA(2388)
writeA(2083, blend2)
writeA(1024, mix(tapA4, 32, tapA5, p[0]))

blend3 = mix(tapA5, p[1], tapA4, p[2])
tapA6 = tapA(2665)
tapA7 = tapA(4611)
writeA(2388, blend3)
writeA(2665, mix(tapA6, 32, tapA7, p[3]))

blend4 = mix(tapA7, p[4], tapA6, p[5])
tapA8 = tapA(2731)
tapA9 = tapA(3930)
writeA(4611, blend4)
writeA(2731, mix(tapA8, 32, tapA9, 8))

blend5 = mix(tapA9, 30, tapA8, -8)
tapA10 = tapA(p[6])
tapA11 = tapA(p[8])
writeA(3930, blend5)

tapA12 = tapA(2817)
blend6 = mix(tapA10, p[7], tapA11, p[9])
writeA(2817, mix(tapA12, 32, blend6, 8))

blend7 = mix(blend6, 30, tapA12, -8)
tapA13 = tapA(670)
tapA14 = tapA(2530)
writeA(3551, blend7)

tapA15 = tapA(p[10])
tapA16 = tapA(244)
writeA(5, mix(tapA15, p[11], tapA16, 20))

blend8 = mix(tapA16, 20, tapA15, -20)
tapA17 = tapA(245)
tapA18 = tapA(638)
writeA(244, blend8)
writeA(245, mix(tapA17, 32, tapA18, 16))

blend9 = mix(tapA18, 24, tapA17, -16)
tapA19 = tapA(5121)
tapA20 = tapA(9884)
writeA(638, blend9)

blend10 = mix(tapA19, p[12], tapA20, p[13])
tapA21 = tapA(9887)
writeA(9883, blend10)

blend11 = mix(tapA20, p[14], tapA21, p[15])
writeA(9886, blend11)

tapA22 = tapA(5696)
blend12 = mix(tapA20, p[16], blend11, p[17], tapA22, 16)
tapA23 = tapA(776)
tapA24 = tapA(2390)
tapA25 = tapA(7545)
tapA26 = tapA(5058)
writeA(5696, blend12)

tapA27 = tapA(21333)
blend13 = mix(L, 24, tapA27, 8)
tapA28 = tapA(6009)
tapA29 = tapA(7026)
writeA(21332, blend13)
writeA(6009, mix(tapA28, 32, tapA29, 8))

blend14 = mix(tapA29, 30, tapA28, -8)
tapA30 = tapA(5923)
tapA31 = tapA(7209)
writeA(7026, blend14)
writeA(5923, mix(tapA30, 32, tapA31, p[22]))

blend15 = mix(tapA31, p[23], tapA30, p[24])
tapA32 = tapA(7820)
tapA33 = tapA(9860)
writeA(7209, blend15)
writeA(7820, mix(tapA32, 32, tapA33, p[25]))

blend16 = mix(tapA33, p[26], tapA32, p[27])
tapA34 = tapA(7852)
tapA35 = tapA(9138)
writeA(9860, blend16)
writeA(7852, mix(tapA34, 32, tapA35, 8))

blend17 = mix(tapA35, 30, tapA34, -8)
tapA36 = tapA(p[28])
tapA37 = tapA(p[30])
writeA(9138, blend17)

tapA38 = tapA(7938)
blend18 = mix(tapA36, p[29], tapA37, p[31])
writeA(7938, mix(tapA38, 32, blend18, 8))

blend19 = mix(blend18, 30, tapA38, -8)
tapA39 = tapA(5744)
tapA40 = tapA(7210)
writeA(8793, blend19)

tapA41 = tapA(p[32])
tapA42 = tapA(5365)
writeA(5160, mix(tapA41, p[33], tapA42, 20))

blend20 = mix(tapA42, 20, tapA41, -20)
tapA43 = tapA(5366)
tapA44 = tapA(5695)
writeA(5365, blend20)
writeA(5366, mix(tapA43, 32, tapA44, 16))

blend21 = mix(tapA44, 24, tapA43, -16)
tapA45 = tapA(9866)
tapA46 = tapA(9890)
writeA(5695, blend21)

blend22 = mix(tapA45, p[34], tapA46, p[35])
tapA47 = tapA(9894)
writeA(9889, blend22)

blend23 = mix(tapA46, p[36], tapA47, p[37])
writeA(9893, blend23)

tapA48 = tapA(639)
blend24 = mix(tapA46, p[38], blend23, p[39], tapA48, 16)
tapA49 = tapA(5741)
tapA50 = tapA(7818)
tapA51 = tapA(2663)
tapA52 = tapA(9863)
writeA(639, blend24)

blend25 = mix(tapA13, 30, tapA14, 15)
blend26 = mix(tapA23, p[18], tapA24, p[19], tapA25, p[20], tapA26, p[21])
blend27 = mix(tapA39, 30, tapA40, 15)
blend28 = mix(tapA49, p[40], tapA50, p[41], tapA51, p[42], tapA52, p[43])

output(blend26, blend25, blend27, blend28)
