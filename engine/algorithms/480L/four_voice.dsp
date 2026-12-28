# 480L/four_voice
# Four delay voices. Two banks of ring buffers supply the signal.
# Each call processes frame n. p stores parameters and s carries state between frames.
# Ring buffers use A and B. The order of reads, writes and rounding affects the result.
# Preset files in presets/480L/
#   480-51.hpp, 480-52.hpp, 480-53.hpp, 480-54.hpp, 480-55.hpp
#   480-56.hpp, 480-57.hpp, 480-58.hpp, 480-59.hpp, 480-60.hpp

tapB1 = tapB(p[2])
acc1 = mac18(tapB1, p[3], 16, 0)
tapA1 = tapA(p[5])
acc2 = mac18(acc1, p[9], 256, mac18(tapA1, p[6], 256, mac18(L, p[4], 16, 0)))
tapA2 = tapA(p[0])
writeA(p[11], acc2, p[12])

acc3 = mac18(tapA2, p[1], 16, 0)
tapB2 = tapB(p[8])
writeB(p[15], mac18(acc3, p[14], 256, mac18(tapB2, p[10], 256, mac18(R, p[7], 16, 0))), p[16])

tapA3 = tapA(p[13])
acc4 = mac18(tapA3, p[17], 256, 0)
tapA4 = tapA(p[18])
writeA(p[20], acc4, p[21])

tapB3 = tapB(p[19])
acc5 = mac18(tapB3, p[24], 256, 0)
tapB4 = tapB(p[25])
writeB(p[26], acc5, p[27])

acc6 = mac18(tapA4, p[22], 256, 0)
tapA5 = tapA(p[23])
acc7 = mac18(acc6, p[31], 256, mac18(tapA5, p[28], 256, 0))
tapA6 = tapA(p[32])
writeA(p[34], acc7, p[35])

acc8 = mac18(tapB4, p[29], 256, 0)
tapB5 = tapB(p[30])
acc9 = mac18(acc8, p[38], 256, mac18(tapB5, p[33], 256, 0))
tapB6 = tapB(p[39])
writeB(p[40], acc9, p[41])

tapB7 = tapB(p[44])
acc10 = mac18(tapB7, p[45], 256, mac18(tapB6, p[43], 256, 0))
tapA7 = tapA(p[37])
acc11 = mac18(tapA7, p[42], 256, mac18(tapA6, p[36], 256, 0))
writeA(p[49], mac18(acc10, p[47], 256, mac18(acc11, p[46], 256, 0)), p[50])
writeB(p[54], mac18(acc11, p[53], 256, mac18(acc10, p[48], 256, 0)), p[55])

acc12 = mac18(L, p[51], 256, 0)
tapA8 = tapA(p[52])
acc13 = mac18(tapA8, p[56], 256, acc12)
acc14 = mac18(R, p[57], 256, 0)
tapB8 = tapB(p[58])
acc15 = mac18(tapB8, p[59], 256, acc14)

output(s[1], s[2])
remember(acc15, s[3], s[0], acc13)
