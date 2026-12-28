# 224X/vintage02
# Program 02. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-02.hpp

blend1 = mix(L, 16)
tapA1 = tapA(p[0])
tapA2 = tapA(61)
writeA(26681, blend1)
writeA(2, mix(tapA1, p[1], tapA2, 26))

tapA3 = tapA(62)
acc1 = mix16(0, tapA3, 8, mix(tapA2, 11, tapA1, -26), 24)
word1 = narrow(acc1)
tapA4 = tapA(251)
writeA(61, word1)

word2 = narrow(mix16(acc1, tapA4, 23))
writeA(63, word2)

blend2 = mix(tapA4, 16, tapA3, -23)
tapA5 = tapA(253)
tapA6 = tapA(756)
writeA(251, blend2)
writeA(253, mix(tapA5, 32, tapA6, 13))

blend3 = mix(tapA6, 27, tapA5, -13)
tapA7 = tapA(3416)
tapA8 = tapA(4550)
writeA(756, blend3)
writeA(3416, mix(tapA7, 32, tapA8, 16))

blend4 = mix(tapA8, 24, tapA7, -16)
tapA9 = tapA(p[2])
tapA10 = tapA(p[4])
writeA(4550, blend4)

tapA11 = tapA(5803)
blend5 = mix(tapA9, p[3], tapA10, p[5])
writeA(5803, mix(tapA11, 32, blend5, p[6]))

blend6 = mix(blend5, p[7], tapA11, p[8])
tapA12 = tapA(5631)
tapA13 = tapA(10866)
writeA(7195, blend6)
writeA(5631, mix(tapA12, 32, tapA13, p[9]))

blend7 = mix(tapA13, p[10], tapA12, p[11])
tapA14 = tapA(20574)
tapA15 = tapA(20591)
writeA(10866, blend7)

blend8 = mix(tapA14, p[12], tapA15, p[13])
tapA16 = tapA(20580)
writeA(20590, blend8)

blend9 = mix(tapA15, p[14], tapA16, p[15])
writeA(20579, blend9)

tapA17 = tapA(758)
blend10 = mix(tapA15, p[16], blend9, p[17], tapA17, -32)
tapA18 = tapA(5309)
writeA(3414, blend10)

blend11 = mix(tapA18, p[18], tapA17, 32)
tapA19 = tapA(8039)
writeA(5462, blend11)

blend12 = mix(tapA19, p[19], tapA17, 32)
tapA20 = tapA(939)
tapA21 = tapA(4558)
tapA22 = tapA(16442)
tapA23 = tapA(10949)
writeA(8192, blend12)

blend13 = mix(L, 16)
tapA24 = tapA(p[24])
tapA25 = tapA(1749)
writeA(20594, blend13)
writeA(1708, mix(tapA24, p[25], tapA25, 26))

tapA26 = tapA(1750)
acc2 = mix16(0, tapA26, 8, mix(tapA25, 11, tapA24, -26), 24)
word3 = narrow(acc2)
tapA27 = tapA(1882)
writeA(1749, word3)

word4 = narrow(mix16(acc2, tapA27, 23))
writeA(1751, word4)

blend14 = mix(tapA27, 16, tapA26, -23)
tapA28 = tapA(1884)
tapA29 = tapA(2241)
writeA(1882, blend14)
writeA(1884, mix(tapA28, 32, tapA29, 13))

blend15 = mix(tapA29, 27, tapA28, -13)
tapA30 = tapA(11949)
tapA31 = tapA(13205)
writeA(2241, blend15)
writeA(11949, mix(tapA30, 32, tapA31, 16))

blend16 = mix(tapA31, 24, tapA30, -16)
tapA32 = tapA(14676)
tapA33 = tapA(16220)
writeA(13205, blend16)
writeA(14676, mix(tapA32, 32, tapA33, p[26]))

blend17 = mix(tapA33, p[27], tapA32, p[28])
tapA34 = tapA(14505)
tapA35 = tapA(19458)
writeA(16220, blend17)
writeA(14505, mix(tapA34, 32, tapA35, p[29]))

blend18 = mix(tapA35, p[30], tapA34, p[31])
tapA36 = tapA(11700)
tapA37 = tapA(20584)
writeA(19458, blend18)

blend19 = mix(tapA36, p[32], tapA37, p[33])
tapA38 = tapA(20587)
writeA(20583, blend19)

blend20 = mix(tapA37, p[34], tapA38, p[35])
writeA(20586, blend20)

tapA39 = tapA(2242)
blend21 = mix(tapA37, p[36], blend20, p[37], tapA39, -32)
tapA40 = tapA(14046)
writeA(11947, blend21)

tapA41 = tapA(2242)
blend22 = mix(tapA40, p[38], tapA41, 32)
tapA42 = tapA(17193)
writeA(14336, blend22)

tapA43 = tapA(2242)
blend23 = mix(tapA42, p[39], tapA43, 32)
tapA44 = tapA(2242)
tapA45 = tapA(13295)
tapA46 = tapA(7288)
tapA47 = tapA(19823)
writeA(17407, blend23)

blend24 = mix(tapA20, p[20], tapA21, p[21], tapA22, p[22], tapA23, p[23])
blend25 = mix(tapA44, p[40], tapA45, p[41], tapA46, p[42], tapA47, p[43])

output(blend24, blend25)
