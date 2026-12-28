# 224X/vintage14
# Program 14. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-14.hpp

tapA1 = tapA(28218)
tapA2 = tapA(13330)
blend1 = mix(L, 16, tapA1, -1, tapA2, -1)
tapA3 = tapA(6666)
tapA4 = tapA(143)
writeA(6528, blend1)

blend2 = mix(tapA3, p[0], tapA4, 31)
tapA5 = tapA(1)
blend3 = mix(blend2, 22, tapA5, 10)
tapA6 = tapA(8230)
tapA7 = tapA(1278)
writeA(0, blend3)

blend4 = mix(tapA6, p[1], tapA7, 31)
tapA8 = tapA(1089)
blend5 = mix(blend4, 22, tapA8, 10)
tapA9 = tapA(13330)
tapA10 = tapA(2401)
writeA(1088, blend5)

blend6 = mix(tapA9, p[2], tapA10, 31)
tapA11 = tapA(2177)
writeA(2176, mix(blend6, 22, tapA11, 10))

tapA12 = tapA(13330)
tapA13 = tapA(28218)
blend7 = mix(L, 16, tapA12, 1, tapA13, 1)
tapA14 = tapA(1)
tapA15 = tapA(1089)
tapA16 = tapA(2177)
tapA17 = tapA(3265)
tapA18 = tapA(4353)
tapA19 = tapA(5441)
tapA20 = tapA(24750)
tapA21 = tapA(3546)
writeA(19648, blend7)

blend8 = mix(tapA20, p[3], tapA21, 31)
tapA22 = tapA(3265)
blend9 = mix(blend8, 22, tapA22, 10)
tapA23 = tapA(22982)
tapA24 = tapA(4726)
writeA(3264, blend9)

blend10 = mix(tapA23, p[4], tapA24, 31)
tapA25 = tapA(4353)
blend11 = mix(blend10, 22, tapA25, 10)
tapA26 = tapA(28218)
tapA27 = tapA(5997)
writeA(4352, blend11)

blend12 = mix(tapA26, p[5], tapA27, 31)
tapA28 = tapA(5441)
writeA(5440, mix(blend12, 22, tapA28, 10))

blend13 = mix(tapA14, 1, tapA15, 2, tapA16, 11, tapA17, 22, tapA18, 28, tapA19, 31)
tapA29 = tapA(1)
tapA30 = tapA(1089)
tapA31 = tapA(2177)
tapA32 = tapA(3265)
tapA33 = tapA(4353)
tapA34 = tapA(5441)
blend14 = mix(tapA29, 31, tapA30, 30, tapA31, 21, tapA32, 10, tapA33, 4, tapA34, 1)

output(blend13, blend14)
