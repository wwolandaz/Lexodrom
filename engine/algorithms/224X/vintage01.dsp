# 224X/vintage01
# Program 01. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-01.hpp

tapA1 = tapA(19165)
blend1 = mix(L, 26, tapA1, 6)
tapA2 = tapA(1877)
tapA3 = tapA(3822)
writeA(19164, blend1)
writeA(1877, mix(tapA2, 32, tapA3, 8))

blend2 = mix(tapA3, 30, tapA2, -8)
tapA4 = tapA(1707)
tapA5 = tapA(4433)
writeA(3822, blend2)
writeA(1707, mix(tapA4, 32, tapA5, p[0]))

blend3 = mix(tapA5, p[1], tapA4, p[2])
tapA6 = tapA(4778)
tapA7 = tapA(8669)
writeA(4433, blend3)
writeA(4778, mix(tapA6, 32, tapA7, p[3]))

blend4 = mix(tapA7, p[4], tapA6, p[5])
tapA8 = tapA(4949)
tapA9 = tapA(7406)
writeA(8669, blend4)
writeA(4949, mix(tapA8, 32, tapA9, 8))

blend5 = mix(tapA9, 30, tapA8, -8)
tapA10 = tapA(p[6])
tapA11 = tapA(p[8])
writeA(7406, blend5)

tapA12 = tapA(5120)
blend6 = mix(tapA10, p[7], tapA11, p[9])
writeA(5120, mix(tapA12, 32, blend6, 8))

blend7 = mix(blend6, 30, tapA12, -8)
tapA13 = tapA(14574)
tapA14 = tapA(8703)
writeA(6587, blend7)

tapA15 = tapA(5)
tapA16 = tapA(244)
writeA(5, mix(tapA15, 32, tapA16, 12))

blend8 = mix(tapA16, 28, tapA15, -12)
tapA17 = tapA(246)
tapA18 = tapA(638)
writeA(244, blend8)
writeA(246, mix(tapA17, 32, tapA18, 10))

blend9 = mix(tapA18, 29, tapA17, -10)
tapA19 = tapA(10239)
tapA20 = tapA(19162)
writeA(638, blend9)

blend10 = mix(tapA19, p[10], tapA20, p[11])
writeA(19161, blend10)

tapA21 = tapA(10274)
tapA22 = tapA(p[14])
blend11 = mix(tapA21, p[16], mix(tapA19, p[12], blend10, p[13], tapA22, p[15]), p[17])
tapA23 = tapA(653)
tapA24 = tapA(4471)
tapA25 = tapA(14742)
tapA26 = tapA(9215)
writeA(10273, blend11)

tapA27 = tapA(25967)
blend12 = mix(L, 26, tapA27, 6)
tapA28 = tapA(12150)
tapA29 = tapA(14184)
writeA(25966, blend12)
writeA(12150, mix(tapA28, 32, tapA29, 8))

blend13 = mix(tapA29, 30, tapA28, -8)
tapA30 = tapA(11980)
tapA31 = tapA(14550)
writeA(14184, blend13)
writeA(11980, mix(tapA30, 32, tapA31, p[22]))

blend14 = mix(tapA31, p[23], tapA30, p[24])
tapA32 = tapA(15051)
tapA33 = tapA(19130)
writeA(14550, blend14)
writeA(15051, mix(tapA32, 32, tapA33, p[25]))

blend15 = mix(tapA33, p[26], tapA32, p[27])
tapA34 = tapA(15222)
tapA35 = tapA(17792)
writeA(19130, blend15)
writeA(15222, mix(tapA34, 32, tapA35, 8))

blend16 = mix(tapA35, 30, tapA34, -8)
tapA36 = tapA(p[28])
tapA37 = tapA(p[30])
writeA(17792, blend16)

tapA38 = tapA(15393)
blend17 = mix(tapA36, p[29], tapA37, p[31])
writeA(15393, mix(tapA38, 32, blend17, 8))

blend18 = mix(blend17, 30, tapA38, -8)
tapA39 = tapA(4710)
writeA(17103, blend18)

tapA40 = tapA(10278)
tapA41 = tapA(10483)
writeA(10278, mix(tapA40, 32, tapA41, 12))

blend19 = mix(tapA41, 28, tapA40, -12)
tapA42 = tapA(10485)
tapA43 = tapA(10814)
writeA(10483, blend19)
writeA(10485, mix(tapA42, 32, tapA43, 10))

blend20 = mix(tapA43, 29, tapA42, -10)
tapA44 = tapA(19147)
tapA45 = tapA(19159)
writeA(10814, blend20)

blend21 = mix(tapA44, p[32], tapA45, p[33])
writeA(19158, blend21)

tapA46 = tapA(3)
tapA47 = tapA(p[36])
blend22 = mix(tapA46, p[38], mix(tapA44, p[34], blend21, p[35], tapA47, p[37]), p[39])
tapA48 = tapA(11143)
tapA49 = tapA(15017)
tapA50 = tapA(4746)
tapA51 = tapA(19138)
writeA(2, blend22)

blend23 = mix(tapA13, 30, tapA14, 15)
blend24 = mix(tapA23, p[18], tapA24, p[19], tapA25, p[20], tapA26, p[21])
blend25 = mix(tapA39, 30)
blend26 = mix(tapA48, p[40], tapA49, p[41], tapA50, p[42], tapA51, p[43])

output(blend24, blend23, blend25, blend26)
