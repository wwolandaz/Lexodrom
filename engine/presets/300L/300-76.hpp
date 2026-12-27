#pragma once
// 300L · 300-76 · 8.7 5K HALL
// Preset definition. Shared DSP code in algorithms/300L/studio0_2_2.cpp.
#include "factory_defaults.hpp"
#include "plate300.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio0_2_2(Dsp &,uint32_t,int,int);
namespace p300_76 {

static constexpr Patch dsp{kernel_300L_studio0_2_2, "300L/studio0_2_2", R"DSP(300L · 8.7 5K HALL
48000 Hz · 2 inputs · 2 outputs · 343 coefficients and addresses
Stereo → input mixer → processing → L/R

Modulation and controllers
└─ RANDOMNESS changes the period of both sweeps. Zero stops modulation.
   First line 112/120 → 148/154 → 182/190, second line 116/124 → 150/158.
   The second weight ranges from −128 to +128. The first equals −½ times the second, truncated toward zero.

Key    Range         Default  Panel label             Handler
   2       0 … 63        49   RTM MID RT              Graph · PlateDecay300
  11       0 … 255       16   SHP SHAPE               Graph
  10       0 … 255       52   SPR SPREAD              Graph · Geometry300
   0       0 … 63        45   SIZ SIZE                Graph · Geometry300
   5       0 … 63        49   HFC HI CUT              Graph
   8       0 … 500        0   PDLY PRE DELAY          Graph · Geometry300
   4       0 … 7          4   BAS BASS MULT           Graph · PlateDecay300
   3       0 … 62         6   XOV CROSSOVER           Graph
   6       0 … 15        12   TDC TREBLE DECAY        Graph
   7       0 … 99        99   DIF DIFFUSION           Graph · Diffusion
   9       0 … 1          0   LNK SIZE LINK           Graph · PlateDecay300
  28       0 … 25        25   RLVL REVERB LEVEL       Graph
  29       0 … 99         0   RAN RANDOMNESS          Graph · PlateRandomness300
  12       0 … 1000       0   DL1 DELAY 1             Graph
  13       0 … 30        15   FB1 FEEDBACK 1          Graph
  14       0 … 1000       0   DL2 DELAY 2             Graph
  15       0 … 30        15   FB2 FEEDBACK 2          Graph
  16       0 … 500        1   DL3 DELAY 3             Graph
  17       0 … 15         0   LV3 DELAY 3 LVL         Graph
  18       0 … 500        7   DL4 DELAY 4             Graph
  19       0 … 15         0   LV4 DELAY 4 LVL         Graph
  20       0 … 1400       0   DL5 DELAY 5             Graph
  21       0 … 15         0   LV5 DELAY 5 LVL         Graph
  22       0 … 30        15   FB5 DELAY 5 FDBK        Graph
  23       0 … 1400       0   DL6 DELAY 6             Graph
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
   │  │  ├─ tap p[67] · 336 ← B5 · p[76] · sum
   │  │  │  ├─ tap p[67] · 336 ← ↩ B5
   │  │  │  ├─ tap p[53] · 197 ← B4 · p[62] · sum
   │  │  │  │  ├─ tap p[53] · 197 ← ↩ B4
   │  │  │  │  ├─ tap p[39] · 58 ← see B3
   │  │  │  │  └─ input L
   │  │  │  ├─ tap p[39] · 58 ← B3 · p[48] · sum
   │  │  │  │  ├─ tap p[39] · 58 ← ↩ B3
   │  │  │  │  └─ input L
   │  │  │  └─ input L
   │  │  ├─ tap p[53] · 197 ← see B4
   │  │  ├─ tap p[39] · 58 ← see B3
   │  │  └─ input L
   │  ├─ tap p[256] · 1397 ← A11 · p[166] · sum
   │  │  ├─ tap p[146] · 2844 ← A10 · p[152] · sum
   │  │  │  ├─ tap p[146] · 2844 ← ↩ A10
   │  │  │  ├─ tap p[142] · 1 ← A6 · p[90] · sum
   │  │  │  │  ├─ tap p[66] · 255 ← see A5
   │  │  │  │  ├─ tap p[52] · 168 ← see A4
   │  │  │  │  ├─ tap p[38] · 95 ← see A3
   │  │  │  │  └─ input R
   │  │  │  └─ tap p[126] · 4519 ← A13 · p[201] · sum
   │  │  │     ├─ tap p[179] · 1696 ← see A12
   │  │  │     └─ tap p[160] · 5404 ← see A9
   │  │  ├─ tap p[142] · 1 ← see A6
   │  │  └─ tap p[126] · 4519 ← see A13
   │  ├─ tap p[253] · 2157 ← see A10
   │  ├─ tap p[248] · 4446 ← see A13
   │  ├─ tap p[243] · 2450 ← see A13
   │  ├─ tap p[240] · 219 ← see A13
   │  ├─ tap p[234] · 5273 ← A9 · p[134] · sum
   │  │  ├─ tap p[110] · 811 ← A8 · p[118] · sum
   │  │  │  ├─ tap p[110] · 811 ← ↩ A8
   │  │  │  ├─ tap p[96] · 556 ← see A6
   │  │  │  ├─ frame −1 ← Z7
   │  │  │  │  └─ tap p[275] · 2984 ← see B12
   │  │  │  └─ tap p[86] · 1 ← A7 · p[98] · sum
   │  │  │     ├─ frame −1 ← see Z7
   │  │  │     └─ tap p[86] · 1 ← ↩ A7
   │  │  ├─ tap p[96] · 556 ← see A6
   │  │  ├─ frame −1 ← see Z7
   │  │  └─ tap p[86] · 1 ← see A7
   │  ├─ tap p[232] · 3167 ← see A9
   │  ├─ tap p[228] · 1412 ← see A9
   │  ├─ tap p[222] · 1887 ← B12 · p[168] · sum
   │  │  ├─ tap p[147] · 3224 ← B11 · p[156] · sum
   │  │  │  ├─ tap p[147] · 3224 ← ↩ B11
   │  │  │  ├─ tap p[144] · 205 ← see B6
   │  │  │  └─ tap p[127] · 6223 ← B10 · p[136] · sum
   │  │  │     ├─ tap p[111] · 892 ← see B9
   │  │  │     ├─ tap p[97] · 1046 ← see B6
   │  │  │     ├─ frame −1 ← see Z0
   │  │  │     └─ tap p[88] · 1 ← see B8
   │  │  ├─ tap p[144] · 205 ← see B6
   │  │  └─ tap p[127] · 6223 ← see B10
   │  ├─ tap p[219] · 3085 ← see B11
   │  ├─ tap p[215] · 1199 ← see B11
   │  ├─ tap p[212] · 5016 ← see B10
   │  ├─ tap p[208] · 2998 ← see B10
   │  └─ tap p[206] · 1206 ← see B10
   ├─ tap p[271] · 1 ← see B6
   ├─ tap p[256] · 1397 ← see A11
   ├─ tap p[253] · 2157 ← see A10
   ├─ tap p[248] · 4446 ← see A13
   ├─ tap p[243] · 2450 ← see A13
   ├─ tap p[240] · 219 ← see A13
   ├─ tap p[234] · 5273 ← see A9
   ├─ tap p[232] · 3167 ← see A9
   ├─ tap p[228] · 1412 ← see A9
   ├─ tap p[222] · 1887 ← see B12
   ├─ tap p[219] · 3085 ← see B11
   ├─ tap p[215] · 1199 ← see B11
   ├─ tap p[212] · 5016 ← see B10
   ├─ tap p[208] · 2998 ← see B10
   └─ tap p[206] · 1206 ← see B10
Output R
└─ frame −1 ← Z2 · sum
   ├─ tap p[318] · 1 ← A15 · p[328] · sum
   │  ├─ tap p[318] · 1 ← ↩ A15
   │  ├─ tap p[298] · 1 ← see A6
   │  ├─ tap p[195] · 2874 ← see B12
   │  ├─ tap p[192] · 768 ← see B12
   │  ├─ tap p[186] · 2018 ← see B11
   │  ├─ tap p[184] · 6149 ← see B10
   │  ├─ tap p[180] · 4270 ← see B10
   │  ├─ tap p[177] · 2245 ← see B10
   │  ├─ tap p[173] · 731 ← B9 · p[122] · sum
   │  │  ├─ tap p[111] · 892 ← ↩ B9
   │  │  ├─ tap p[97] · 1046 ← see B6
   │  │  ├─ frame −1 ← Z0
   │  │  │  └─ tap p[194] · 3371 ← see A11
   │  │  └─ tap p[88] · 1 ← B8 · p[114] · sum
   │  │     ├─ tap p[97] · 1046 ← see B6
   │  │     ├─ frame −1 ← see Z0
   │  │     └─ tap p[88] · 1 ← ↩ B8
   │  ├─ tap p[289] · 2377 ← see A11
   │  ├─ tap p[287] · 271 ← see A11
   │  ├─ tap p[283] · 862 ← see A10
   │  ├─ tap p[281] · 3547 ← see A13
   │  ├─ tap p[276] · 1287 ← see A13
   │  ├─ tap p[273] · 855 ← A12 · p[188] · sum
   │  │  ├─ tap p[179] · 1696 ← ↩ A12
   │  │  └─ tap p[160] · 5404 ← see A9
   │  ├─ tap p[269] · 4329 ← see A9
   │  ├─ tap p[266] · 2333 ← see A9
   │  └─ tap p[263] · 344 ← see A9
   ├─ tap p[298] · 1 ← see A6
   ├─ tap p[195] · 2874 ← see B12
   ├─ tap p[192] · 768 ← see B12
   ├─ tap p[186] · 2018 ← see B11
   ├─ tap p[184] · 6149 ← see B10
   ├─ tap p[180] · 4270 ← see B10
   ├─ tap p[177] · 2245 ← see B10
   ├─ tap p[173] · 731 ← see B9
   ├─ tap p[289] · 2377 ← see A11
   ├─ tap p[287] · 271 ← see A11
   ├─ tap p[283] · 862 ← see A10
   ├─ tap p[281] · 3547 ← see A13
   ├─ tap p[276] · 1287 ← see A13
   ├─ tap p[273] · 855 ← see A12
   ├─ tap p[269] · 4329 ← see A9
   ├─ tap p[266] · 2333 ← see A9
   └─ tap p[263] · 344 ← see A9
Branch A5 · p[72]
├─ tap p[66] · 255 ← ↩ A5
├─ tap p[52] · 168 ← A4 · p[58] · sum
│  ├─ tap p[52] · 168 ← ↩ A4
│  ├─ tap p[38] · 95 ← A3 · p[44] · sum
│  │  ├─ tap p[38] · 95 ← ↩ A3
│  │  └─ input R
│  └─ input R
├─ tap p[38] · 95 ← see A3
└─ input R
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr int interval=plate300::period(0);
static constexpr Sweep sweep[]={
    {128,interval,3,{{112,120},{148,154},{182,190}}},
    {128,interval,2,{{116,124},{150,158}}}
};
static constexpr Model movement={"300-76",nullptr,0,sweep,2,nullptr,0,nullptr,0,0,{}};

static constexpr SlewProfile ramps[]={
{"300-76",129,{{147584,2861,0,{1247,2978,1247,3978,2861,2861},{2861,2861,2861,2861,2861,2861}},{148674,2759,0,{1213,2919,1213,4077,2759,2759},{2759,2759,2759,2759,2759,2759}}}},
{"300-76",132,{{161405,2861,0,{1247,2978,1247,3894,2861,2861},{2861,2861,2861,2861,2861,2861}},{162504,2759,0,{1213,3291,3801,1986,2759,2759},{2759,2759,2759,2759,2759,2759}}}},
{"300-76",163,{{153863,2861,0,{3978,2861,2861,2861,2861,2861},{2861,2861,2861,2854,2341,2341}},{154792,2759,0,{4077,2759,2759,2759,2759,2759},{2759,2759,2759,2754,2273,2273}}}},
{"300-76",198,{{158648,2861,0,{2861,2861,2861,2861,2861,2861},{2861,2861,2854,2341,2341,2334}},{159642,2759,0,{2759,2759,2759,2759,2759,2759},{2759,2759,2754,2273,2273,2268}}}},
{"300-76",246,{{172385,2861,0,{2861,2861,2861,2861,2861,2861},{2861,2861,2854,2341,2341,2334}},{174341,2759,0,{2759,2759,2759,2759,2759,2759},{2759,2759,2754,2273,2268,1787}}}},
{"300-76",279,{{172385,2861,0,{2861,2861,2861,2861,2861,2861},{2861,2861,2854,2341,2341,2334}},{174341,2759,0,{2759,2759,2759,2759,2759,2759},{2759,2759,2754,2273,2268,1787}}}}
};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,49,"RTM MID RT"), Graph, PlateDecay300, {}},
    {dial(11,0,255,16,"SHP SHAPE"), Graph, Normal, {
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
    {dial(10,0,255,52,"SPR SPREAD"), Graph, Geometry300, {}},
    {dial(0,0,63,45,"SIZ SIZE"), Graph, Geometry300, {}},
    {dial(5,0,63,49,"HFC HI CUT"), Graph, Normal, {
        {316, CutByte300, {}},
        {317, CutUnity300, {}},
        {319, CutByte300, {}},
        {320, CutUnity300, {}},
        {321, CutReturn300, {}},
        {326, CutReturn300, {}},
    }},
    {dial(8,0,500,0,"PDLY PRE DELAY"), Graph, Geometry300, {}},
    {dial(4,0,7,4,"BAS BASS MULT"), Graph, PlateDecay300, {}},
    {dial(3,0,62,6,"XOV CROSSOVER"), Graph, Normal, {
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
    {dial(7,0,99,99,"DIF DIFFUSION"), Graph, Diffusion, {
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
    {dial(29,0,99,0,"RAN RANDOMNESS"), Graph, PlateRandomness300, {}},
    {dial(12,0,1000,0,"DL1 DELAY 1"), Graph, Normal, {
        {15, HallShort300, {}, 1},
    }},
    {dial(13,0,30,15,"FB1 FEEDBACK 1"), Graph, Normal, {
        {22, HallReturn300, {}},
    }},
    {dial(14,0,1000,0,"DL2 DELAY 2"), Graph, Normal, {
        {14, HallShort300, {}, 1},
    }},
    {dial(15,0,30,15,"FB2 FEEDBACK 2"), Graph, Normal, {
        {18, HallReturn300, {}},
    }},
    {dial(16,0,500,1,"DL3 DELAY 3"), Graph, Normal, {
        {310, HallShort300, {}, 1},
    }},
    {dial(17,0,15,0,"LV3 DELAY 3 LVL"), Graph, Normal, {
        {311, HallLevel300, {}},
    }},
    {dial(18,0,500,7,"DL4 DELAY 4"), Graph, Normal, {
        {306, HallShort300, {}, 0},
    }},
    {dial(19,0,15,0,"LV4 DELAY 4 LVL"), Graph, Normal, {
        {307, HallLevel300, {}},
    }},
    {dial(20,0,1400,0,"DL5 DELAY 5"), Graph, Normal, {
        {25, HallLong300, {}, 1},
        {308, HallLong300, {}, 1},
    }},
    {dial(21,0,15,0,"LV5 DELAY 5 LVL"), Graph, Normal, {
        {309, HallLevel300, {}},
    }},
    {dial(22,0,30,15,"FB5 DELAY 5 FDBK"), Graph, Normal, {
        {28, HallReturn300, {}},
    }},
    {dial(23,0,1400,0,"DL6 DELAY 6"), Graph, Normal, {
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

static constexpr PanelSpec panel={"300-76",27,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-76","8.7 5K HALL",300,48000,2,343,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,ramps,std::size(ramps),nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio0_2_2, factory::layout300L_studio0_2_2Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
