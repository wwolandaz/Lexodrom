#pragma once
#include "graph.hpp"

namespace rg {
// Diagnostic flag propagation follows the same memory order as the Plate graph.
// Only the scalar missing-input test path needs this shadow delay memory.
struct PlateMask {
    bool left, right;
};
inline PlateMask advancePlateMask(Dsp &d, uint32_t n) {
    const bool z0 = (d.p[0] != 0 && (d.invalid[6] || d.invalidate)) || d.invalid[7];
    if (d.p[4])
        d.missing[0][(n - d.p[3]) & 65535] = z0;
    const bool z1 = (d.p[7] != 0 && z0) || d.invalid[0];
    const bool z2 = d.missing[0][(n - d.p[8]) & 65535];
    if (d.p[10])
        d.missing[0][(n - d.p[9]) & 65535] = z1;
    const bool z3 = d.missing[1][(n - d.p[6]) & 65535];
    const bool z4 = (d.p[1] != 0 && (d.invalid[16] || d.invalidate)) || d.invalid[14];
    const bool z5 = (d.p[11] != 0 && z3) || z4;
    if (d.p[15])
        d.missing[1][(n - d.p[14]) & 65535] = z5;
    const bool z6 = (d.p[18] != 0 && z5) || z3;
    const bool z7 = d.missing[1][(n - d.p[19]) & 65535];
    if (d.p[21])
        d.missing[1][(n - d.p[20]) & 65535] = z6;
    const bool z8 = d.missing[0][(n - d.p[17]) & 65535];
    const bool z9 = (d.p[12] != 0 && z2);
    const bool z10 = (d.p[22] != 0 && z8) || z9;
    if (d.p[26])
        d.missing[0][(n - d.p[25]) & 65535] = z10;
    const bool z11 = (d.p[29] != 0 && z10) || z8;
    const bool z12 = d.missing[0][(n - d.p[30]) & 65535];
    if (d.p[34])
        d.missing[0][(n - d.p[33]) & 65535] = z11;
    const bool z13 = d.missing[1][(n - d.p[52]) & 65535];
    const bool z14 = (d.p[23] != 0 && z7);
    const bool z15 = (d.p[55] == 16 ? z13 : z14);
    const bool z16 = d.missing[1][(n - d.p[102]) & 65535];
    const bool z17 = (d.p[107] != 0 && z16);
    const bool z18 = (d.p[112] != 0 && z15) || z17;
    const bool z19 = d.missing[1][(n - d.p[113]) & 65535];
    if (d.p[117])
        d.missing[1][(n - d.p[116]) & 65535] = z18;
    const bool z20 = (d.p[119] != 0 && z19);
    const bool z21 = (d.p[123] != 0 && z18) || z20;
    if (d.p[126])
        d.missing[1][(n - d.p[125]) & 65535] = z21;
    const bool z22 = d.missing[0][(n - d.p[115]) & 65535];
    const bool z23 = d.missing[0][(n - d.p[69]) & 65535];
    const bool z24 = (d.p[37] != 0 && z12);
    const bool z25 = (d.p[72] == 16 ? z23 : z24);
    const bool z26 = (d.p[118] == 16 ? z22 : z25);
    const bool z27 = d.missing[0][(n - d.p[121]) & 65535];
    const bool z28 = (d.p[124] != 0 && z27);
    const bool z29 = (d.p[128] != 0 && z26) || z28;
    const bool z30 = d.missing[0][(n - d.p[122]) & 65535];
    if (d.p[130])
        d.missing[0][(n - d.p[129]) & 65535] = z29;
    const bool z31 = (d.p[131] == 16 ? false : z29);
    const bool z32 = d.missing[0][(n - d.p[133]) & 65535];
    if (d.p[135])
        d.missing[0][(n - d.p[134]) & 65535] = z31;
    const bool z33 = (d.p[132] == 16 ? false : z31);
    const bool z34 = (d.p[137] != 0 && z32) || z33;
    if (d.p[141])
        d.missing[0][(n - d.p[140]) & 65535] = z34;
    const bool z35 = (d.p[136] == 16 ? false : z21);
    const bool z36 = d.missing[1][(n - d.p[127]) & 65535];
    const bool z37 = d.missing[1][(n - d.p[139]) & 65535];
    if (d.p[143])
        d.missing[1][(n - d.p[142]) & 65535] = z35;
    const bool z38 = (d.p[138] == 16 ? false : z35);
    const bool z39 = (d.p[146] != 0 && z37) || z38;
    const bool z40 = d.missing[1][(n - d.p[147]) & 65535];
    if (d.p[149])
        d.missing[1][(n - d.p[148]) & 65535] = z39;
    const bool z41 = d.missing[0][(n - d.p[145]) & 65535];
    const bool z42 = (d.p[144] != 0 && z34) || z32;
    const bool z43 = (d.p[150] != 0 && z41) || z42;
    if (d.p[154])
        d.missing[0][(n - d.p[153]) & 65535] = z43;
    const bool z44 = d.missing[1][(n - d.p[152]) & 65535];
    const bool z45 = (d.p[151] != 0 && z39) || z37;
    const bool z46 = (d.p[157] != 0 && z44) || z45;
    if (d.p[160])
        d.missing[1][(n - d.p[159]) & 65535] = z46;
    const bool z47 = d.missing[0][(n - d.p[156]) & 65535];
    const bool z48 = (d.p[155] != 0 && z43) || z41;
    const bool z49 = (d.p[161] != 0 && z47) || z48;
    const bool z50 = d.missing[0][(n - d.p[158]) & 65535];
    if (d.p[165])
        d.missing[0][(n - d.p[164]) & 65535] = z49;
    const bool z51 = (d.p[166] != 0 && z49) || z47;
    if (d.p[169])
        d.missing[0][(n - d.p[168]) & 65535] = z51;
    const bool z52 = d.missing[1][(n - d.p[163]) & 65535];
    const bool z53 = (d.p[162] != 0 && z46) || z44;
    const bool z54 = (d.p[167] != 0 && z52) || z53;
    if (d.p[171])
        d.missing[1][(n - d.p[170]) & 65535] = z54;
    const bool z55 = (d.p[173] != 0 && z54) || z52;
    if (d.p[175])
        d.missing[1][(n - d.p[174]) & 65535] = z55;
    const bool z56 = (d.p[172] != 0 && z40);
    const bool z57 = (d.p[177] != 0 && z56);
    const bool z58 = d.missing[0][(n - d.p[180]) & 65535];
    if (d.p[182])
        d.missing[0][(n - d.p[181]) & 65535] = z57;
    const bool z59 = (d.p[176] != 0 && z50);
    const bool z60 = (d.p[183] != 0 && z59);
    const bool z61 = d.missing[1][(n - d.p[188]) & 65535];
    if (d.p[192])
        d.missing[1][(n - d.p[191]) & 65535] = z60;
    const bool z62 = d.missing[0][(n - d.p[190]) & 65535];
    const bool z63 = (d.p[185] != 0 && z58) || z57;
    const bool z64 = (d.p[195] != 0 && z62) || z63;
    if (d.p[197])
        d.missing[0][(n - d.p[196]) & 65535] = z64;
    const bool z65 = (d.p[200] != 0 && z64) || z62;
    const bool z66 = d.missing[0][(n - d.p[201]) & 65535];
    if (d.p[203])
        d.missing[0][(n - d.p[202]) & 65535] = z65;
    const bool z67 = d.missing[1][(n - d.p[199]) & 65535];
    const bool z68 = d.missing[1][(n - d.p[194]) & 65535];
    const bool z69 = (d.p[193] != 0 && z61) || z60;
    const bool z70 = (d.p[198] != 0 && z68) || z69;
    const bool z71 = (d.p[204] != 0 && z67) || z70;
    if (d.p[208])
        d.missing[1][(n - d.p[207]) & 65535] = z71;
    const bool z72 = (d.p[209] != 0 && z71) || z67;
    const bool z73 = d.missing[1][(n - d.p[210]) & 65535];
    if (d.p[213])
        d.missing[1][(n - d.p[212]) & 65535] = z72;
    const bool z74 = d.missing[0][(n - d.p[206]) & 65535];
    const bool z75 = (d.p[205] != 0 && z66);
    const bool z76 = (d.p[211] != 0 && z74) || z75;
    if (d.p[218])
        d.missing[0][(n - d.p[217]) & 65535] = z76;
    const bool z77 = d.missing[1][(n - d.p[215]) & 65535];
    const bool z78 = (d.p[214] != 0 && z73);
    const bool z79 = (d.p[219] != 0 && z77) || z78;
    if (d.p[226])
        d.missing[1][(n - d.p[225]) & 65535] = z79;
    const bool z80 = (d.p[216] != 0 && z66);
    const bool z81 = (d.p[220] != 0 && z76) || z80;
    const bool z82 = d.missing[0][(n - d.p[221]) & 65535];
    const bool z83 = d.missing[0][(n - d.p[223]) & 65535];
    const bool z84 = (d.p[224] != 0 && z73);
    const bool muteL = d.invalid[20], muteR = d.invalid[21];
    const bool invalid[] = {z83, z66, d.invalid[2], z82, z81,           z81,           z83,
                            z81, z50, d.invalid[9], z73, d.invalid[11], d.invalid[12], z79,
                            z84, z79, z79,          z79, z40,           d.invalid[19], z30,
                            z36};
    std::copy_n(invalid, 22, d.invalid);
    return {muteL, muteR};
}
} // namespace rg
