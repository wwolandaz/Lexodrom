# 224X/vintage0C
# Program 0C. Mono input, separate outputs and a ring buffer. See the preset file for fader keys.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Preset files in presets/224X/
#   224-0C.hpp
writeA(0, mix(L, 16))

tapA1 = tapA(3075)
tapA2 = tapA(755)
blend1 = mix(tapA1, p[0], mix(tapA2, 32), p[1])
tapA3 = tapA(4300)
writeA(3074, blend1)

blend2 = mix(tapA3, 32)
tapA4 = tapA(3892)
writeA(1536, blend2)

blend3 = mix(tapA4, 32)
tapA5 = tapA(5932)
writeA(1792, blend3)

blend4 = mix(tapA5, 32)
tapA6 = tapA(20983)
writeA(2048, blend4)

blend5 = mix(tapA6, 32)
tapA7 = tapA(22071)
writeA(2304, blend5)

blend6 = mix(tapA7, 32)
tapA8 = tapA(22751)
writeA(2560, blend6)

blend7 = mix(tapA8, 32)
tapA9 = tapA(p[2])
tapA10 = tapA(p[4])
writeA(2816, blend7)

blend8 = mix(tapA9, p[3], tapA10, p[5])
tapA11 = tapA(p[6])
tapA12 = tapA(p[8])
writeA(1411, blend8)

blend9 = mix(tapA11, p[7], tapA12, p[9])
tapA13 = tapA(p[10])
tapA14 = tapA(p[12])
writeA(1413, blend9)

blend10 = mix(tapA13, p[11], tapA14, p[13])
tapA15 = tapA(p[14])
tapA16 = tapA(p[16])
writeA(1415, blend10)

blend11 = mix(tapA15, p[15], tapA16, p[17])
tapA17 = tapA(p[18])
tapA18 = tapA(p[20])
writeA(1417, blend11)

blend12 = mix(tapA17, p[19], tapA18, p[21])
tapA19 = tapA(p[22])
tapA20 = tapA(p[24])
writeA(1419, blend12)

blend13 = mix(tapA19, p[23], tapA20, p[25])
tapA21 = tapA(1424)
tapA22 = tapA(1426)
tapA23 = tapA(1428)
tapA24 = tapA(1430)
tapA25 = tapA(1432)
tapA26 = tapA(1434)
writeA(1421, blend13)

blend14 = mix(L, 16)
tapA27 = tapA(760)
tapA28 = tapA(810)
writeA(759, blend14)
writeA(760, mix(tapA27, 32, tapA28, p[26]))

blend15 = mix(tapA28, p[27], tapA27, p[28])
tapA29 = tapA(811)
tapA30 = tapA(970)
writeA(810, blend15)
writeA(811, mix(tapA29, 32, tapA30, p[29]))

blend16 = mix(tapA30, p[30], tapA29, p[31])
tapA31 = tapA(971)
tapA32 = tapA(1379)
writeA(970, blend16)
writeA(971, mix(tapA31, 32, tapA32, p[32]))

tapA33 = tapA(17922)
blend17 = mix(tapA33, p[35], mix(mix(tapA32, p[33], tapA31, p[34]), 32), p[36])
tapA34 = tapA(2)
tapA35 = tapA(61)
writeA(17921, blend17)
writeA(2, mix(tapA34, 32, tapA35, p[37]))

blend18 = mix(tapA35, p[38], tapA34, p[39])
tapA36 = tapA(62)
tapA37 = tapA(250)
writeA(61, blend18)
writeA(62, mix(tapA36, 32, tapA37, p[40]))

blend19 = mix(tapA37, p[41], tapA36, p[42])
tapA38 = tapA(251)
tapA39 = tapA(754)
writeA(250, blend19)
writeA(251, mix(tapA38, 32, tapA39, p[43]))

blend20 = mix(tapA39, p[44], tapA38, p[45])
tapA40 = tapA(1412)
writeA(754, blend20)

blend21 = mix(tapA40, 36)
tapA41 = tapA(1414)
writeA(1423, blend21)

blend22 = mix(tapA41, 36)
tapA42 = tapA(1416)
writeA(1425, blend22)

blend23 = mix(tapA42, 32)
tapA43 = tapA(1418)
writeA(1427, blend23)

blend24 = mix(tapA43, 32)
tapA44 = tapA(1420)
writeA(1429, blend24)

blend25 = mix(tapA44, 28)
tapA45 = tapA(1422)
writeA(1431, blend25)

blend26 = mix(tapA45, 28)
tapA46 = tapA(1424)
tapA47 = tapA(1426)
tapA48 = tapA(1428)
tapA49 = tapA(1430)
tapA50 = tapA(1432)
tapA51 = tapA(1434)
writeA(1433, blend26)

blend27 = mix(tapA21, 31, tapA22, 1, tapA23, 24, tapA24, 20, tapA25, 31, tapA26, 1)
blend28 = mix(tapA46, 1, tapA47, 31, tapA48, 8, tapA49, 12, tapA50, 1, tapA51, 31)

output(blend27, blend28)
