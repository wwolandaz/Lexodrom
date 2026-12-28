# 480L/glide
# Glide delays. A fractional weight interpolates between two adjacent reads.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Ring buffers use A and B. The order of reads, writes and rounding affects the result.
# Preset files in presets/480L/
#   480-142.hpp, 480-143.hpp
writeB(p[0], s[0], p[1])

tapA1 = tapA(p[2])
tapA2 = tapA(p[4])
acc1 = mac18(mac18(tapA1, p[8], 128, mac18(tapA1, p[6], 256, tapA2)), p[10], 256, tapA1)
writeA(p[12], acc1, p[13])

tapB1 = tapB(p[3])
tapB2 = tapB(p[5])
acc2 = mac18(mac18(tapB1, p[9], 128, mac18(tapB1, p[7], 256, tapB2)), p[11], 256, tapB1)
writeB(p[14], acc2, p[15])

acc3 = mac18(s[3], p[30], 16, 0)
tapB3 = tapB(p[17])
tapB4 = tapB(p[25])
writeB(p[31], acc3, p[32])

acc4 = mac18(L, p[36], 16, 0)
tapA3 = tapA(p[16])
tapA4 = tapA(p[24])
tapA5 = tapA(p[33])
writeA(p[38], acc4, p[39])

tapA6 = tapA(p[43])
tapA7 = tapA(p[40])
acc5 = mac18(tapA6, p[46], 256, mac18(tapA7, p[42], 256, 0))
writeA(p[48], acc5, p[49])

tapB5 = tapB(p[45])
tapB6 = tapB(p[41])
acc6 = mac18(tapB5, p[47], 256, mac18(tapB6, p[44], 256, 0))
tapB7 = tapB(p[35])
writeB(p[50], acc6, p[51])

acc7 = mac18(tapB7, p[37], 16, 0)
acc8 = mac18(acc7, p[57], 256, mac18(acc5, p[54], 16, mac18(acc5, p[52], 256, L)))
writeA(p[59], acc8, p[60])
writeA(p[61], acc8, p[62])

acc9 = mac18(tapA5, p[34], 16, 0)
acc10 = mac18(acc6, p[56], 16, mac18(acc6, p[55], 16, mac18(acc6, p[53], 256, R)))
acc11 = mac18(acc9, p[63], 256, mac18(acc6, p[58], 16, acc10))
writeB(p[64], acc11, p[65])

acc12 = mac18(tapA3, p[18], 256, 0)
acc13 = mac18(tapB3, p[19], 256, 0)
acc14 = mac18(acc1, p[21], 16, mac18(acc1, p[20], 16, acc12))
acc15 = mac18(tapA3, p[22], 256, acc13)
acc16 = mac18(tapB3, p[23], 256, acc14)
acc17 = mac18(tapA4, p[26], 256, 0)
acc18 = mac18(tapB4, p[27], 256, 0)
acc19 = mac18(acc16, p[28], 256, acc17)
acc20 = mac18(acc15, p[29], 256, acc18)

output(s[1], s[2])
remember(acc11, acc19, acc20, R)
