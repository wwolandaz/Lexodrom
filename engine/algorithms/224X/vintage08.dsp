# 224X/vintage08
# Program 08. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-08.hpp
writeA(20943, s[0])

blend1 = mix(L, 32)
tapA1 = tapA(p[0])
tapA2 = tapA(2284)
writeA(20940, blend1)
writeA(2047, mix(tapA1, p[1], tapA2, 16))

tapA3 = tapA(2286)
acc1 = mix16(0, tapA3, 6, mix(tapA2, 24, tapA1, -16), 26)
word1 = narrow(acc1)
tapA4 = tapA(2929)
writeA(2285, word1)

word2 = narrow(mix16(acc1, tapA4, 16))
writeA(2286, word2)

blend2 = mix(tapA4, 24, tapA3, -16)
tapA5 = tapA(3785)
tapA6 = tapA(5832)
writeA(2929, blend2)
writeA(3785, mix(tapA5, 32, tapA6, 8))

blend3 = mix(tapA6, 30, tapA5, -8)
tapA7 = tapA(3957)
tapA8 = tapA(5184)
writeA(5832, blend3)
writeA(3957, mix(tapA7, 32, tapA8, 8))

blend4 = mix(tapA8, 30, tapA7, -8)
tapA9 = tapA(20947)
tapA10 = tapA(20944)
writeA(5184, blend4)

tapA11 = tapA(4126)
tapA12 = tapA(4912)
writeA(4126, mix(tapA11, 32, tapA12, 8))

blend5 = mix(tapA12, 30, tapA11, -8)
tapA13 = tapA(7029)
tapA14 = tapA(11077)
writeA(4912, blend5)
writeA(7029, mix(tapA13, 32, tapA14, p[2]))

blend6 = mix(tapA14, p[3], tapA13, p[4])
tapA15 = tapA(7370)
tapA16 = tapA(10217)
writeA(11077, blend6)
writeA(7370, mix(tapA15, 32, tapA16, 13))

blend7 = mix(tapA16, 27, tapA15, -13)
tapA17 = tapA(p[5])
tapA18 = tapA(p[7])
writeA(10217, blend7)

blend8 = mix(tapA17, p[6], tapA18, p[8])
tapA19 = tapA(20960)
blend9 = mix(blend8, p[9], tapA19, p[10])
tapA20 = tapA(20957)
writeA(20959, blend9)

blend10 = mix(tapA19, p[11], tapA20, p[12])
tapA21 = tapA(2932)
writeA(20956, blend10)

blend11 = mix(tapA19, p[13], tapA21, 32, tapA20, p[14])
tapA22 = tapA(6345)
tapA23 = tapA(15081)
tapA24 = tapA(11601)
tapA25 = tapA(20337)
writeA(11669, blend11)

blend12 = mix(tapA22, p[15], tapA23, p[16], tapA24, p[17], tapA25, p[18])
tapA26 = tapA(20940)
writeA(20946, blend12)

blend13 = mix(L, 12, tapA26, 12)
tapA27 = tapA(3616)
tapA28 = tapA(6242)
writeA(20971, blend13)
writeA(3616, mix(tapA27, 32, tapA28, p[19]))

blend14 = mix(tapA28, p[20], tapA27, p[21])
tapA29 = tapA(11737)
tapA30 = tapA(14809)
writeA(6242, blend14)
writeA(11737, mix(tapA29, 32, tapA30, p[22]))

blend15 = mix(tapA30, p[23], tapA29, p[24])
tapA31 = tapA(p[25])
tapA32 = tapA(p[27])
writeA(14809, blend15)

blend16 = mix(tapA31, p[26], tapA32, p[28])
tapA33 = tapA(20954)
blend17 = mix(blend16, p[29], tapA33, p[30])
tapA34 = tapA(20951)
writeA(20953, blend17)

blend18 = mix(tapA33, p[31], tapA34, p[32])
tapA35 = tapA(2932)
writeA(20950, blend18)

blend19 = mix(tapA33, p[33], tapA35, 32, tapA34, p[34])
tapA36 = tapA(11822)
tapA37 = tapA(14246)
writeA(2933, blend19)
writeA(11822, mix(tapA36, 32, tapA37, 8))

blend20 = mix(tapA37, 30, tapA36, -8)
tapA38 = tapA(11991)
tapA39 = tapA(13391)
writeA(14246, blend20)
writeA(11991, mix(tapA38, 32, tapA39, 8))

blend21 = mix(tapA39, 30, tapA38, -8)
tapA40 = tapA(12162)
tapA41 = tapA(12538)
writeA(13391, blend21)
writeA(12162, mix(tapA40, 32, tapA41, 8))

blend22 = mix(tapA41, 30, tapA40, -8)
tapA42 = tapA(15748)
tapA43 = tapA(19332)
writeA(12538, blend22)
writeA(15748, mix(tapA42, 32, tapA43, p[35]))

blend23 = mix(tapA43, p[36], tapA42, p[37])
tapA44 = tapA(16089)
tapA45 = tapA(18443)
writeA(19332, blend23)
writeA(16089, mix(tapA44, 32, tapA45, 13))

blend24 = mix(tapA45, 27, tapA44, -13)
tapA46 = tapA(15731)
tapA47 = tapA(6995)
tapA48 = tapA(19892)
tapA49 = tapA(11156)
writeA(18443, blend24)

blend25 = mix(tapA9, 32, tapA10, 32)
blend26 = mix(tapA9, 32, tapA10, -32)
blend27 = mix(tapA46, p[38], tapA47, p[39], tapA48, p[40], tapA49, p[41])

output(blend25, blend26, blend12, blend27)
remember(blend27)
