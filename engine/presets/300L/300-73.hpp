#pragma once
// 300L · 300-73 · 8.4 PERC PLATE
// Preset definition. Shared DSP code in algorithms/300L/studio0_2_2.cpp.
#include "factory_defaults.hpp"
#include "plate300.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio0_2_2(Dsp &,uint32_t,int,int);
namespace p300_73 {

static constexpr Patch dsp{kernel_300L_studio0_2_2, "300L/studio0_2_2", R"DSP(300L · 8.4 PERC PLATE
48000 Hz · 2 inputs · 2 outputs · 343 coefficients and addresses
Stereo → input mixer → processing → L/R

Modulation and controllers
└─ RANDOMNESS changes the period of both sweeps. Zero stops modulation.
   First line 112/120 → 148/154 → 182/190, second line 116/124 → 150/158.
   The second weight ranges from −128 to +128. The first equals −½ times the second, truncated toward zero.

Key    Range         Default  Panel label             Handler
   2       0 … 63        44   RTM MID RT              Graph · StudioRT
  11       0 … 255       15   SHP SHAPE               Graph
  10       0 … 255       73   SPR SPREAD              Graph · Geometry300
   0       0 … 63        25   SIZ SIZE                Graph · Geometry300
   5       0 … 63        49   HFC HI CUT              Graph
   8       0 … 500        0   PDLY PRE DELAY          Graph · Geometry300
   4       0 … 7          3   BAS BASS MULT           Graph · PlateDecay300
   3       0 … 62        11   XOV CROSSOVER           Graph
   6       0 … 15        12   TDC TREBLE DECAY        Graph
   7       0 … 99        60   DIF DIFFUSION           Graph · Diffusion
   9       0 … 1          0   LNK SIZE LINK           Graph · PlateDecay300
  28       0 … 25        25   RLVL REVERB LEVEL       Graph
  29       0 … 99        80   RAN RANDOMNESS          Graph · PlateRandomness300
  12       0 … 1000      45   DL1 DELAY 1             Graph
  13       0 … 30        15   FB1 FEEDBACK 1          Graph
  14       0 … 1000      46   DL2 DELAY 2             Graph
  15       0 … 30        15   FB2 FEEDBACK 2          Graph
  16       0 … 500        9   DL3 DELAY 3             Graph
  17       0 … 15        10   LV3 DELAY 3 LVL         Graph
  18       0 … 500        4   DL4 DELAY 4             Graph
  19       0 … 15        10   LV4 DELAY 4 LVL         Graph
  20       0 … 1400       4   DL5 DELAY 5             Graph
  21       0 … 15         0   LV5 DELAY 5 LVL         Graph
  22       0 … 30        15   FB5 DELAY 5 FDBK        Graph
  23       0 … 1400       8   DL6 DELAY 6             Graph
  24       0 … 15         0   LV6 DELAY 6 LVL         Graph
  25       0 … 30        15   FB6 DELAY 6 FDBK        Graph

Signal tree at factory settings · from outputs to sources
Single machine. Plate reverbs.
Memory writes · A = 15, B = 16. Delays are in samples.
Output L
└─ frame −1 ← Z5 · sum
   ├─ tap p[323] · 1 ← B16 · p[333] · sum
   │  ├─ tap p[323] · 1 ← ↩ B16
   │  ├─ tap p[271] · 1 ← B6 · p[93] · sum
   │  │  ├─ tap p[67] · 207 ← B5 · p[76] · sum
   │  │  │  ├─ tap p[67] · 207 ← ↩ B5
   │  │  │  ├─ tap p[53] · 121 ← B4 · p[62] · sum
   │  │  │  │  ├─ tap p[53] · 121 ← ↩ B4
   │  │  │  │  ├─ tap p[39] · 36 ← see B3
   │  │  │  │  └─ input L
   │  │  │  ├─ tap p[39] · 36 ← B3 · p[48] · sum
   │  │  │  │  ├─ tap p[39] · 36 ← ↩ B3
   │  │  │  │  └─ input L
   │  │  │  └─ input L
   │  │  ├─ tap p[53] · 121 ← see B4
   │  │  ├─ tap p[39] · 36 ← see B3
   │  │  └─ input L
   │  ├─ tap p[256] · 860 ← A11 · p[166] · sum
   │  │  ├─ tap p[146] · 1750 ← A10 · p[152] · sum
   │  │  │  ├─ tap p[146] · 1750 ← ↩ A10
   │  │  │  ├─ tap p[142] · 1 ← A6 · p[90] · sum
   │  │  │  │  ├─ tap p[66] · 157 ← see A5
   │  │  │  │  ├─ tap p[52] · 103 ← see A4
   │  │  │  │  ├─ tap p[38] · 58 ← see A3
   │  │  │  │  └─ input R
   │  │  │  └─ tap p[126] · 2781 ← A13 · p[201] · sum
   │  │  │     ├─ tap p[179] · 1044 ← see A12
   │  │  │     └─ tap p[160] · 3326 ← see A9
   │  │  ├─ tap p[142] · 1 ← see A6
   │  │  └─ tap p[126] · 2781 ← see A13
   │  ├─ tap p[253] · 1327 ← see A10
   │  ├─ tap p[248] · 2736 ← see A13
   │  ├─ tap p[243] · 1507 ← see A13
   │  ├─ tap p[240] · 135 ← see A13
   │  ├─ tap p[234] · 3245 ← A9 · p[134] · sum
   │  │  ├─ tap p[110] · 499 ← A8 · p[118] · sum
   │  │  │  ├─ tap p[110] · 499 ← ↩ A8
   │  │  │  ├─ tap p[96] · 505 ← see A6
   │  │  │  ├─ frame −1 ← Z7 · sum
   │  │  │  │  ├─ tap p[294] · 1 ← see B15
   │  │  │  │  ├─ tap p[278] · 1836 ← see B12
   │  │  │  │  └─ tap p[275] · 1836 ← see B12
   │  │  │  └─ tap p[86] · 1 ← A7 · p[98] · sum
   │  │  │     ├─ frame −1 ← see Z7
   │  │  │     └─ tap p[86] · 1 ← ↩ A7
   │  │  ├─ tap p[96] · 505 ← see A6
   │  │  ├─ frame −1 ← see Z7
   │  │  └─ tap p[86] · 1 ← see A7
   │  ├─ tap p[232] · 1949 ← see A9
   │  ├─ tap p[228] · 869 ← see A9
   │  ├─ tap p[222] · 1161 ← B12 · p[168] · sum
   │  │  ├─ tap p[147] · 1984 ← B11 · p[156] · sum
   │  │  │  ├─ tap p[147] · 1984 ← ↩ B11
   │  │  │  ├─ tap p[144] · 186 ← see B6
   │  │  │  └─ tap p[127] · 3829 ← B10 · p[136] · sum
   │  │  │     ├─ tap p[111] · 549 ← see B9
   │  │  │     ├─ tap p[97] · 951 ← see B6
   │  │  │     ├─ frame −1 ← see Z0
   │  │  │     └─ tap p[88] · 1 ← see B8
   │  │  ├─ tap p[144] · 186 ← see B6
   │  │  └─ tap p[127] · 3829 ← see B10
   │  ├─ tap p[219] · 1899 ← see B11
   │  ├─ tap p[215] · 738 ← see B11
   │  ├─ tap p[212] · 3087 ← see B10
   │  ├─ tap p[208] · 1845 ← see B10
   │  ├─ tap p[206] · 742 ← see B10
   │  └─ tap p[310] · 865 ← see B6
   ├─ tap p[271] · 1 ← see B6
   ├─ tap p[256] · 860 ← see A11
   ├─ tap p[253] · 1327 ← see A10
   ├─ tap p[248] · 2736 ← see A13
   ├─ tap p[243] · 1507 ← see A13
   ├─ tap p[240] · 135 ← see A13
   ├─ tap p[234] · 3245 ← see A9
   ├─ tap p[232] · 1949 ← see A9
   ├─ tap p[228] · 869 ← see A9
   ├─ tap p[222] · 1161 ← see B12
   ├─ tap p[219] · 1899 ← see B11
   ├─ tap p[215] · 738 ← see B11
   ├─ tap p[212] · 3087 ← see B10
   ├─ tap p[208] · 1845 ← see B10
   ├─ tap p[206] · 742 ← see B10
   └─ tap p[310] · 865 ← see B6
Output R
└─ frame −1 ← Z2 · sum
   ├─ tap p[318] · 1 ← A15 · p[328] · sum
   │  ├─ tap p[318] · 1 ← ↩ A15
   │  ├─ tap p[298] · 1 ← see A6
   │  ├─ tap p[195] · 1769 ← see B12
   │  ├─ tap p[192] · 473 ← see B12
   │  ├─ tap p[186] · 1242 ← see B11
   │  ├─ tap p[184] · 3784 ← see B10
   │  ├─ tap p[180] · 2628 ← see B10
   │  ├─ tap p[177] · 1381 ← see B10
   │  ├─ tap p[173] · 450 ← B9 · p[122] · sum
   │  │  ├─ tap p[111] · 549 ← ↩ B9
   │  │  ├─ tap p[97] · 951 ← see B6
   │  │  ├─ frame −1 ← Z0 · sum
   │  │  │  ├─ tap p[214] · 1 ← A14 · p[224] · sum
   │  │  │  │  ├─ tap p[214] · 1 ← ↩ A14
   │  │  │  │  └─ tap p[197] · 2075 ← see A11
   │  │  │  ├─ tap p[197] · 2075 ← see A11
   │  │  │  └─ tap p[194] · 2075 ← see A11
   │  │  └─ tap p[88] · 1 ← B8 · p[114] · sum
   │  │     ├─ tap p[97] · 951 ← see B6
   │  │     ├─ frame −1 ← see Z0
   │  │     └─ tap p[88] · 1 ← ↩ B8
   │  ├─ tap p[289] · 1463 ← see A11
   │  ├─ tap p[287] · 167 ← see A11
   │  ├─ tap p[283] · 531 ← see A10
   │  ├─ tap p[281] · 2182 ← see A13
   │  ├─ tap p[276] · 792 ← see A13
   │  ├─ tap p[273] · 526 ← A12 · p[188] · sum
   │  │  ├─ tap p[179] · 1044 ← ↩ A12
   │  │  └─ tap p[160] · 3326 ← see A9
   │  ├─ tap p[269] · 2664 ← see A9
   │  ├─ tap p[266] · 1436 ← see A9
   │  ├─ tap p[263] · 212 ← see A9
   │  └─ tap p[306] · 384 ← see A6
   ├─ tap p[298] · 1 ← see A6
   ├─ tap p[195] · 1769 ← see B12
   ├─ tap p[192] · 473 ← see B12
   ├─ tap p[186] · 1242 ← see B11
   ├─ tap p[184] · 3784 ← see B10
   ├─ tap p[180] · 2628 ← see B10
   ├─ tap p[177] · 1381 ← see B10
   ├─ tap p[173] · 450 ← see B9
   ├─ tap p[289] · 1463 ← see A11
   ├─ tap p[287] · 167 ← see A11
   ├─ tap p[283] · 531 ← see A10
   ├─ tap p[281] · 2182 ← see A13
   ├─ tap p[276] · 792 ← see A13
   ├─ tap p[273] · 526 ← see A12
   ├─ tap p[269] · 2664 ← see A9
   ├─ tap p[266] · 1436 ← see A9
   ├─ tap p[263] · 212 ← see A9
   └─ tap p[306] · 384 ← see A6
Branch A5 · p[72]
├─ tap p[66] · 157 ← ↩ A5
├─ tap p[52] · 103 ← A4 · p[58] · sum
│  ├─ tap p[52] · 103 ← ↩ A4
│  ├─ tap p[38] · 58 ← A3 · p[44] · sum
│  │  ├─ tap p[38] · 58 ← ↩ A3
│  │  └─ input R
│  └─ input R
├─ tap p[38] · 58 ← see A3
└─ input R
Branch B15 · p[303]
├─ tap p[294] · 1 ← ↩ B15
└─ tap p[278] · 1836 ← see B12
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr int interval=plate300::period(80);
static constexpr Sweep sweep[]={
    {128,interval,3,{{112,120},{148,154},{182,190}}},
    {128,interval,2,{{116,124},{150,158}}}
};
static constexpr Model movement={"300-73",nullptr,0,sweep,2,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,44,"RTM MID RT"), Graph, StudioRT, {}},
    {dial(11,0,255,15,"SHP SHAPE"), Graph, Normal, {
        {100, ShapeMiddle300, {}},
        {104, ShapeMiddle300, {}},
        {107, ShapeLate300, {}},
        {109, ShapeLate300, {}},
        {143, ShapeFront300, {}},
        {145, ShapeFront300, {}},
        {176, ShapeRear300, {}},
        {272, ShapeDirect300, {}},
        {299, ShapeDirect300, {}},
    }},
    {dial(10,0,255,73,"SPR SPREAD"), Graph, Geometry300, {}},
    {dial(0,0,63,25,"SIZ SIZE"), Graph, Geometry300, {}},
    {dial(5,0,63,49,"HFC HI CUT"), Graph, Normal, {
        {316, CutByte300, {}},
        {317, CutUnity300, {}},
        {319, CutByte300, {}},
        {320, CutUnity300, {}},
        {321, CutReturn300, {}},
        {326, CutReturn300, {}},
    }},
    {dial(8,0,500,0,"PDLY PRE DELAY"), Graph, Geometry300, {}},
    {dial(4,0,7,3,"BAS BASS MULT"), Graph, PlateDecay300, {}},
    {dial(3,0,62,11,"XOV CROSSOVER"), Graph, Normal, {
        {210, HallXoverGain300, {}},
        {217, HallXoverReturn300, {}},
        {291, HallXoverGain300, {}},
        {296, HallXoverReturn300, {}},
    }},
    {dial(6,0,15,12,"TDC TREBLE DECAY"), Graph, Normal, {
        {87, TrebleHistory300, {}},
        {89, TrebleHistory300, {}},
        {92, TrebleInput300, {}},
        {95, TrebleInput300, {}},
    }},
    {dial(7,0,99,60,"DIF DIFFUSION"), Graph, Diffusion, {
        {40, DiffuseHalf, {}},
        {42, DiffuseHalf, {}},
        {46, DiffuseFull, {}},
        {50, DiffuseFull, {}},
        {54, DiffuseHalf, {}},
        {56, DiffuseHalf, {}},
        {60, DiffuseFull, {}},
        {64, DiffuseFull, {}},
        {68, DiffuseHalf, {}},
        {70, DiffuseHalf, {}},
        {74, DiffuseFull, {}},
        {78, DiffuseFull, {}},
    }},
    {dial(9,0,1,0,"LNK SIZE LINK"), Graph, PlateDecay300, {}},
    {dial(28,0,25,25,"RLVL REVERB LEVEL"), Graph, Normal, {
        {312, PlateLevel300, {}},
        {314, PlateLevel300, {}},
    }},
    {dial(29,0,99,80,"RAN RANDOMNESS"), Graph, PlateRandomness300, {}},
    {dial(12,0,1000,45,"DL1 DELAY 1"), Graph, Normal, {
        {15, HallShort300, {}, 1},
    }},
    {dial(13,0,30,15,"FB1 FEEDBACK 1"), Graph, Normal, {
        {22, HallReturn300, {}},
    }},
    {dial(14,0,1000,46,"DL2 DELAY 2"), Graph, Normal, {
        {14, HallShort300, {}, 1},
    }},
    {dial(15,0,30,15,"FB2 FEEDBACK 2"), Graph, Normal, {
        {18, HallReturn300, {}},
    }},
    {dial(16,0,500,9,"DL3 DELAY 3"), Graph, Normal, {
        {310, HallShort300, {}, 1},
    }},
    {dial(17,0,15,10,"LV3 DELAY 3 LVL"), Graph, Normal, {
        {311, HallLevel300, {}},
    }},
    {dial(18,0,500,4,"DL4 DELAY 4"), Graph, Normal, {
        {306, HallShort300, {}, 0},
    }},
    {dial(19,0,15,10,"LV4 DELAY 4 LVL"), Graph, Normal, {
        {307, HallLevel300, {}},
    }},
    {dial(20,0,1400,4,"DL5 DELAY 5"), Graph, Normal, {
        {25, HallLong300, {}, 1},
        {308, HallLong300, {}, 1},
    }},
    {dial(21,0,15,0,"LV5 DELAY 5 LVL"), Graph, Normal, {
        {309, HallLevel300, {}},
    }},
    {dial(22,0,30,15,"FB5 DELAY 5 FDBK"), Graph, Normal, {
        {28, HallReturn300, {}},
    }},
    {dial(23,0,1400,8,"DL6 DELAY 6"), Graph, Normal, {
        {24, HallLong300, {}, 1},
        {301, HallLong300, {}, 0},
    }},
    {dial(24,0,15,0,"LV6 DELAY 6 LVL"), Graph, Normal, {
        {302, HallLevel300, {}},
    }},
    {dial(25,0,30,15,"FB6 DELAY 6 FDBK"), Graph, Normal, {
        {26, HallReturn300, {}},
    }},
};

static constexpr PanelSpec panel={"300-73",27,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-73","8.4 PERC PLATE",300,48000,2,343,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio0_2_2, factory::layout300L_studio0_2_2Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
