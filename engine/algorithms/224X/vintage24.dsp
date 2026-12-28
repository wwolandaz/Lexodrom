# 224X/vintage24
# Program 24. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-24.hpp

tapA1 = tapA(1)
tapA2 = tapA(32531)
tapA3 = tapA(32532)
blend1 = mix(L, 16, tapA1, 32, tapA2, 1, tapA3, 1)
tapA4 = tapA(2)
tapA5 = tapA(61)
writeA(1, blend1)
writeA(2, mix(tapA4, 32))

blend2 = mix(tapA5, 32)
tapA6 = tapA(63)
tapA7 = tapA(251)
writeA(61, blend2)
writeA(63, mix(tapA6, 32))

blend3 = mix(tapA7, 32)
tapA8 = tapA(253)
tapA9 = tapA(756)
writeA(251, blend3)
writeA(253, mix(tapA8, 32))

blend4 = mix(tapA9, 32)
tapA10 = tapA(9479)
tapA11 = tapA(32601)
writeA(756, blend4)

blend5 = mix(tapA10, 1, tapA11, 31)
tapA12 = tapA(32501)
writeA(32600, blend5)

blend6 = mix(tapA11, 1, tapA12, 31)
tapA13 = tapA(32503)
writeA(32500, blend6)

blend7 = mix(tapA12, -1, tapA13, 31)
tapA14 = tapA(32603)
writeA(32502, blend7)

blend8 = mix(tapA13, 1, tapA14, 31)
writeA(32602, blend8)

blend9 = mix(tapA12, p[0], blend8, p[1])
tapA15 = tapA(11658)
tapA16 = tapA(32505)
writeA(32530, blend9)

blend10 = mix(tapA15, 2, tapA16, 30)
tapA17 = tapA(32507)
writeA(32504, blend10)

blend11 = mix(tapA16, -2, tapA17, 30)
writeA(32506, blend11)

blend12 = mix(blend10, p[2], blend11, p[3])
tapA18 = tapA(13840)
tapA19 = tapA(32509)
writeA(32531, blend12)

blend13 = mix(tapA18, 3, tapA19, 29)
tapA20 = tapA(32511)
writeA(32508, blend13)

blend14 = mix(tapA19, -3, tapA20, 29)
writeA(32510, blend14)
writeA(32532, mix(blend13, p[4], blend14, p[5]))

blend15 = mix(L, 16)
tapA21 = tapA(32530)
tapA22 = tapA(32531)
tapA23 = tapA(32532)
tapA24 = tapA(32534)
tapA25 = tapA(32536)
tapA26 = tapA(32538)
tapA27 = tapA(16024)
tapA28 = tapA(32513)
writeA(0, blend15)

blend16 = mix(tapA27, 6, tapA28, 26)
tapA29 = tapA(32515)
writeA(32512, blend16)

blend17 = mix(tapA28, -6, tapA29, 26)
writeA(32514, blend17)

blend18 = mix(blend16, p[6], blend17, p[7])
tapA30 = tapA(18209)
tapA31 = tapA(32517)
writeA(32533, blend18)

blend19 = mix(tapA30, 16, tapA31, 16)
tapA32 = tapA(32519)
writeA(32516, blend19)

blend20 = mix(tapA31, -16, tapA32, 16)
writeA(32518, blend20)

blend21 = mix(blend19, p[8], blend20, p[9])
tapA33 = tapA(20393)
tapA34 = tapA(32521)
writeA(32535, blend21)

blend22 = mix(tapA33, 31, tapA34, 1)
tapA35 = tapA(32523)
writeA(32520, blend22)

blend23 = mix(tapA34, -31, tapA35, 1)
writeA(32522, blend23)
writeA(32537, mix(blend22, p[10], blend23, p[11]))

blend24 = mix(tapA21, 1, tapA22, 2, tapA23, 9, tapA24, 16, tapA25, 23, tapA26, 29)
tapA36 = tapA(32530)
tapA37 = tapA(32531)
tapA38 = tapA(32532)
tapA39 = tapA(32534)
tapA40 = tapA(32536)
tapA41 = tapA(32538)
blend25 = mix(tapA36, 31, tapA37, 30, tapA38, 23, tapA39, 16, tapA40, 9, tapA41, 3)

output(blend24, blend25)
