#pragma once
// 300L · 300-60 · 7.1 SPACE & EKOZ
// Preset definition. Shared DSP code in algorithms/300L/studio0_0_0.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio0_0_0(Dsp &,uint32_t,int,int);
namespace p300_60 {

static constexpr Patch dsp{kernel_300L_studio0_0_0, "300L/studio0_0_0", R"DSP(300L · 7.1 SPACE & EKOZ
48000 Hz · 2 inputs · 2 outputs · 360 coefficients and addresses
Stereo → input mixer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER tap rotation
Codes SIZE 43, SPIN 30, WANDER 88.

Key    Range         Default  Panel label             Handler
   2       0 … 63        31   RTM MID RT              Graph · Geometry300
  11       0 … 255      110   SHP SHAPE               Graph
  10       0 … 255      191   SPR SPREAD              Graph · Geometry300
   0       0 … 63        43   SIZ SIZE                Graph · Geometry300
   5       0 … 63        54   HFC HI CUT              Graph
   8       0 … 500        7   PDLY PRE DELAY          Graph · Geometry300
   4       0 … 9          3   BAS BASS MULT           Graph · Geometry300
   3       0 … 62         5   XOV CROSSOVER           Graph
   6       0 … 15        14   TDC TREBLE DECAY        Graph
   7       0 … 99        90   DIF DIFFUSION           Graph
   9       0 … 1          0   LNK SIZE LINK           Graph · Geometry300
  24       0 … 25        18   RLVL REVERB LEVEL       Graph
  20       0 … 48        30   SPN SPIN                Graph · Rate
  21       0 … 255       88   WAN WANDER              Graph · Depth
  25       0 … 25         0   SHLF SHELF              Graph
  12       0 … 500       23   DL1 DELAY 1             Graph
  13       0 … 15         9   LV1 DELAY 1 LVL         Graph
  14       0 … 500       33   DL2 DELAY 2             Graph
  15       0 … 15         9   LV2 DELAY 2 LVL         Graph
  16       0 … 1400     215   DL3 DELAY 3             Graph
  17       0 … 15         4   LV3 DELAY 3 LVL         Graph
  22       0 … 30        19   FB3 DELAY 3 FDBK        Graph
  18       0 … 1400     226   DL4 DELAY 4             Graph
  19       0 … 15         4   LV4 DELAY 4 LVL         Graph
  23       0 … 30        20   FB4 DELAY 4 FDBK        Graph

Signal tree at factory settings · from outputs to sources
Single machine. Hall and room reverbs.
Memory writes · A = 18, B = 18. Delays are in samples.
Output L
└─ frame −1 ← Z5 · sum
   ├─ tap p[337] · 1 ← B18 · p[348] · sum
   │  ├─ tap p[337] · 1 ← ↩ B18
   │  ├─ tap p[261] · 4258 ← A11 · p[150] · sum
   │  │  ├─ tap p[122] · 214 ← A10 · p[134] · sum
   │  │  │  ├─ tap p[122] · 214 ← ↩ A10
   │  │  │  └─ tap p[124] · 1 ← A12 · p[154] · sum
   │  │  │     ├─ tap p[142] · 70 ← ↩ A11
   │  │  │     └─ tap p[144] · 0 ← see A9
   │  │  └─ tap p[124] · 1 ← see A12
   │  ├─ tap p[258] · 1682 ← see A11
   │  ├─ tap p[254] · 641 ← A13 · p[170] · sum
   │  │  ├─ tap p[142] · 70 ← see A11
   │  │  └─ tap p[144] · 0 ← A9 · p[130] · sum
   │  │     ├─ tap p[118] · 673 ← A5 · p[66] · sum
   │  │     │  ├─ tap p[44] · 518 ← see A4
   │  │     │  ├─ tap p[26] · 315 ← see A3
   │  │     │  └─ input R
   │  │     └─ tap p[102] · 760 ← ↩ A13
   │  ├─ tap p[247] · 372 ← A15 · p[202] · sum
   │  │  ├─ tap p[192] · 1596 ← ↩ A15
   │  │  ├─ tap p[182] · 5295 ← see A5
   │  │  ├─ tap p[178] · 1 ← A17 · p[226] · sum
   │  │  │  ├─ tap p[164] · 5047 ← A8 · p[110] · sum
   │  │  │  │  ├─ tap p[84] · 903 ← see A7
   │  │  │  │  ├─ tap p[74] · 9995 ← see A5
   │  │  │  │  ├─ tap p[64] · 2027 ← see A5
   │  │  │  │  ├─ frame −1 ← see Z9
   │  │  │  │  └─ tap p[78] · 1 ← see A6
   │  │  │  └─ tap p[210] · 1 ← ↩ A17
   │  │  ├─ tap p[162] · 5047 ← see A8
   │  │  └─ tap p[186] · 1 ← A14 · p[194] · sum
   │  │     ├─ tap p[182] · 5295 ← see A5
   │  │     ├─ tap p[178] · 1 ← see A17
   │  │     ├─ tap p[162] · 5047 ← see A8
   │  │     └─ tap p[186] · 1 ← ↩ A14
   │  ├─ tap p[240] · 65 ← see A15
   │  ├─ tap p[234] · 601 ← A7 · p[94] · sum
   │  │  ├─ tap p[84] · 903 ← ↩ A7
   │  │  ├─ tap p[74] · 9995 ← see A5
   │  │  ├─ tap p[64] · 2027 ← see A5
   │  │  ├─ frame −1 ← Z9
   │  │  │  └─ tap p[309] · 5522 ← B13 · p[172] · sum
   │  │  │     ├─ tap p[143] · 90 ← see B11
   │  │  │     └─ tap p[147] · 0 ← see B9
   │  │  └─ tap p[78] · 1 ← A6 · p[86] · sum
   │  │     ├─ tap p[74] · 9995 ← see A5
   │  │     ├─ tap p[64] · 2027 ← see A5
   │  │     ├─ frame −1 ← see Z9
   │  │     └─ tap p[78] · 1 ← ↩ A6
   │  ├─ tap p[224] · 336 ← see A7
   │  ├─ tap p[298] · 4836 ← see B13
   │  ├─ tap p[294] · 2568 ← see B13
   │  ├─ tap p[290] · 111 ← see B13
   │  ├─ tap p[283] · 614 ← B15 · p[206] · sum
   │  │  ├─ tap p[193] · 1582 ← ↩ B15
   │  │  ├─ tap p[184] · 8319 ← B5 · p[70] · sum
   │  │  │  ├─ tap p[45] · 427 ← B4 · p[54] · sum
   │  │  │  │  ├─ tap p[45] · 427 ← ↩ B4
   │  │  │  │  ├─ tap p[27] · 273 ← see B3
   │  │  │  │  └─ input L
   │  │  │  ├─ tap p[27] · 273 ← B3 · p[40] · sum
   │  │  │  │  ├─ tap p[27] · 273 ← ↩ B3
   │  │  │  │  └─ input L
   │  │  │  └─ input L
   │  │  ├─ tap p[180] · 1 ← B17 · p[230] · sum
   │  │  │  ├─ tap p[167] · 5985 ← B8 · p[112] · sum
   │  │  │  │  ├─ tap p[85] · 819 ← see B7
   │  │  │  │  ├─ tap p[76] · 12428 ← see B5
   │  │  │  │  ├─ tap p[65] · 3222 ← see B5
   │  │  │  │  ├─ frame −1 ← see Z0
   │  │  │  │  └─ tap p[80] · 1 ← see B6
   │  │  │  └─ tap p[211] · 1 ← ↩ B17
   │  │  ├─ tap p[163] · 5985 ← see B8
   │  │  └─ tap p[188] · 1 ← B14 · p[198] · sum
   │  │     ├─ tap p[184] · 8319 ← see B5
   │  │     ├─ tap p[180] · 1 ← see B17
   │  │     ├─ tap p[163] · 5985 ← see B8
   │  │     └─ tap p[188] · 1 ← ↩ B14
   │  ├─ tap p[276] · 255 ← see B15
   │  ├─ tap p[272] · 5789 ← see B8
   │  ├─ tap p[266] · 567 ← B7 · p[98] · sum
   │  │  ├─ tap p[85] · 819 ← ↩ B7
   │  │  ├─ tap p[76] · 12428 ← see B5
   │  │  ├─ tap p[65] · 3222 ← see B5
   │  │  ├─ frame −1 ← Z0
   │  │  │  └─ tap p[308] · 4881 ← see A11
   │  │  └─ tap p[80] · 1 ← B6 · p[90] · sum
   │  │     ├─ tap p[76] · 12428 ← see B5
   │  │     ├─ tap p[65] · 3222 ← see B5
   │  │     ├─ frame −1 ← see Z0
   │  │     └─ tap p[80] · 1 ← ↩ B6
   │  ├─ tap p[260] · 205 ← see B7
   │  ├─ tap p[326] · 2209 ← see B5
   │  └─ tap p[322] · 20640 ← B2 · p[32] · sum
   │     ├─ tap p[15] · 20641 ← ↩ B2
   │     └─ frame −1 ← Z8
   │        └─ tap p[357] · 0 ← see B5
   ├─ tap p[261] · 4258 ← see A11
   ├─ tap p[258] · 1682 ← see A11
   ├─ tap p[254] · 641 ← see A13
   ├─ tap p[247] · 372 ← see A15
   ├─ tap p[240] · 65 ← see A15
   ├─ tap p[234] · 601 ← see A7
   ├─ tap p[224] · 336 ← see A7
   ├─ tap p[298] · 4836 ← see B13
   ├─ tap p[294] · 2568 ← see B13
   ├─ tap p[290] · 111 ← see B13
   ├─ tap p[283] · 614 ← see B15
   ├─ tap p[276] · 255 ← see B15
   ├─ tap p[272] · 5789 ← see B8
   ├─ tap p[266] · 567 ← see B7
   ├─ tap p[260] · 205 ← see B7
   ├─ tap p[326] · 2209 ← see B5
   └─ tap p[322] · 20640 ← see B2
Output R
└─ frame −1 ← Z2 · sum
   ├─ tap p[336] · 1 ← A18 · p[346] · sum
   │  ├─ tap p[336] · 1 ← ↩ A18
   │  ├─ tap p[256] · 3807 ← see B13
   │  ├─ tap p[252] · 1273 ← see B13
   │  ├─ tap p[248] · 3906 ← B16 · p[218] · sum
   │  │  ├─ tap p[193] · 1582 ← see B15
   │  │  ├─ tap p[184] · 8319 ← see B5
   │  │  ├─ tap p[180] · 1 ← see B17
   │  │  ├─ tap p[163] · 5985 ← see B8
   │  │  └─ tap p[188] · 1 ← see B14
   │  ├─ tap p[245] · 1757 ← see B16
   │  ├─ tap p[241] · 539 ← see B15
   │  ├─ tap p[235] · 766 ← see B7
   │  ├─ tap p[225] · 412 ← see B7
   │  ├─ tap p[296] · 4881 ← see A11
   │  ├─ tap p[292] · 3005 ← see A11
   │  ├─ tap p[288] · 76 ← see A10
   │  ├─ tap p[284] · 2716 ← A16 · p[216] · sum
   │  │  ├─ tap p[192] · 1596 ← see A15
   │  │  ├─ tap p[182] · 5295 ← see A5
   │  │  ├─ tap p[178] · 1 ← see A17
   │  │  ├─ tap p[162] · 5047 ← see A8
   │  │  └─ tap p[186] · 1 ← see A14
   │  ├─ tap p[281] · 1526 ← see A15
   │  ├─ tap p[277] · 4305 ← see A8
   │  ├─ tap p[271] · 456 ← see A7
   │  ├─ tap p[265] · 154 ← see A7
   │  ├─ tap p[324] · 3168 ← see A5
   │  └─ tap p[320] · 21696 ← A2 · p[28] · sum
   │     ├─ tap p[14] · 21697 ← ↩ A2
   │     └─ frame −1 ← Z7
   │        └─ tap p[354] · 0 ← see A5
   ├─ tap p[256] · 3807 ← see B13
   ├─ tap p[252] · 1273 ← see B13
   ├─ tap p[248] · 3906 ← see B16
   ├─ tap p[245] · 1757 ← see B16
   ├─ tap p[241] · 539 ← see B15
   ├─ tap p[235] · 766 ← see B7
   ├─ tap p[225] · 412 ← see B7
   ├─ tap p[296] · 4881 ← see A11
   ├─ tap p[292] · 3005 ← see A11
   ├─ tap p[288] · 76 ← see A10
   ├─ tap p[284] · 2716 ← see A16
   ├─ tap p[281] · 1526 ← see A15
   ├─ tap p[277] · 4305 ← see A8
   ├─ tap p[271] · 456 ← see A7
   ├─ tap p[265] · 154 ← see A7
   ├─ tap p[324] · 3168 ← see A5
   └─ tap p[320] · 21696 ← see A2
Branch A4 · p[50]
├─ tap p[44] · 518 ← ↩ A4
├─ tap p[26] · 315 ← A3 · p[36] · sum
│  ├─ tap p[26] · 315 ← ↩ A3
│  └─ input R
└─ input R
Branch B11 · p[152]
├─ tap p[123] · 337 ← B10 · p[138] · sum
│  ├─ tap p[123] · 337 ← ↩ B10
│  └─ tap p[127] · 1 ← B12 · p[158] · sum
│     ├─ tap p[143] · 90 ← ↩ B11
│     └─ tap p[147] · 0 ← B9 · p[132] · sum
│        ├─ tap p[120] · 1170 ← see B5
│        └─ tap p[103] · 4368 ← see B16
└─ tap p[127] · 1 ← see B12
)DSP"};

// Modulation sources and their initial states.
// Four rotating pairs per channel. SIZE, SPIN and WANDER at recall.
static constexpr Spin300Spec motion={true,43,30,88};
static constexpr Model movement={"300-60",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},
                                 nullptr,0,nullptr,nullptr,nullptr,nullptr,&motion};

// Geometry300 uses src/control/room300.cpp and the current panel positions.
// Each remaining control owns its graph edges and calibration points.
// Key, minimum, maximum, initial, label, mapped, role.
// Each edge lists its law and (panel position, coefficient) pairs.

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,31,"RTM MID RT"), Graph, Geometry300, {}},
    {dial(11,0,255,110,"SHP SHAPE"), Graph, Normal, {
        {68, ShapeMiddle300, {}},
        {72, ShapeMiddle300, {}},
        {75, ShapeLate300, {}},
        {77, ShapeLate300, {}},
        {119, ShapeFront300, {}},
        {121, ShapeFront300, {}},
        {183, ShapeRear300, {}},
        {185, ShapeRear300, {}},
        {305, ShapeDirect300, {}},
        {307, ShapeDirect300, {}},
    }},
    {dial(10,0,255,191,"SPR SPREAD"), Graph, Geometry300, {}},
    {dial(0,0,63,43,"SIZ SIZE"), Graph, Geometry300, {}},
    {dial(5,0,63,54,"HFC HI CUT"), Graph, Normal, {
        {332, CutByte300, {}},
        {333, CutUnity300, {}},
        {334, CutByte300, {}},
        {335, CutUnity300, {}},
        {338, CutReturn300, {}},
        {340, CutReturn300, {}},
    }},
    {dial(8,0,500,7,"PDLY PRE DELAY"), Graph, Geometry300, {}},
    {dial(4,0,9,3,"BAS BASS MULT"), Graph, Geometry300, {}},
    {dial(3,0,62,5,"XOV CROSSOVER"), Graph, Normal, {
        {212, HallXoverReturn300, {}},
        {214, HallXoverReturn300, {}},
        {220, HallXoverGain300, {}},
        {222, HallXoverGain300, {}},
    }},
    {dial(6,0,15,14,"TDC TREBLE DECAY"), Graph, Normal, {
        {79, TrebleHistory300, {}},
        {81, TrebleHistory300, {}},
        {82, TrebleInput300, {}},
        {83, TrebleInput300, {}},
        {187, TrebleHistory300, {}},
        {189, TrebleHistory300, {}},
        {190, TrebleInput300, {}},
        {191, TrebleInput300, {}},
    }},
    {dial(7,0,99,90,"DIF DIFFUSION"), Graph, Normal, {
        {30, DiffuseHalf, {}},
        {34, DiffuseHalf, {}},
        {38, DiffuseFull, {}},
        {42, DiffuseFull, {}},
        {46, DiffuseHalf, {}},
        {48, DiffuseHalf, {}},
        {52, DiffuseFull, {}},
        {56, DiffuseFull, {}},
    }},
    {dial(9,0,1,0,"LNK SIZE LINK"), Graph, Geometry300, {}},
    {dial(24,0,25,18,"RLVL REVERB LEVEL"), Graph, Normal, {}}, // Spin300::volume
    {dial(20,0,48,30,"SPN SPIN"), Graph, Rate, {}},
    {dial(21,0,255,88,"WAN WANDER"), Graph, Depth, {}},
    {dial(25,0,25,0,"SHLF SHELF"), Graph, Normal, {
        {343, Shelf300, {}},
        {345, Shelf300, {}},
    }},
    {dial(12,0,500,23,"DL1 DELAY 1"), Graph, Normal, {
        {326, HallShort300, {}, 1},
    }},
    {dial(13,0,15,9,"LV1 DELAY 1 LVL"), Graph, Normal, {
        {327, HallLevel300, {}},
    }},
    {dial(14,0,500,33,"DL2 DELAY 2"), Graph, Normal, {
        {324, HallShort300, {}, 0},
    }},
    {dial(15,0,15,9,"LV2 DELAY 2 LVL"), Graph, Normal, {
        {325, HallLevel300, {}},
    }},
    {dial(16,0,1400,215,"DL3 DELAY 3"), Graph, Normal, {
        {15, HallLong300, {}, 1},
        {322, HallLong300, {}, 0},
    }},
    {dial(17,0,15,4,"LV3 DELAY 3 LVL"), Graph, Normal, {
        {323, HallLevel300, {}},
    }},
    {dial(22,0,30,19,"FB3 DELAY 3 FDBK"), Graph, Normal, {
        {22, HallReturn300, {}},
    }},
    {dial(18,0,1400,226,"DL4 DELAY 4"), Graph, Normal, {
        {14, HallLong300, {}, 1},
        {320, HallLong300, {}, 0},
    }},
    {dial(19,0,15,4,"LV4 DELAY 4 LVL"), Graph, Normal, {
        {321, HallLevel300, {}},
    }},
    {dial(23,0,30,20,"FB4 DELAY 4 FDBK"), Graph, Normal, {
        {18, HallReturn300, {}},
    }},
};

static constexpr PanelSpec panel={"300-60",25,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-60","7.1 SPACE & EKOZ",300,48000,2,360,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio0_0_0, factory::layout300L_studio0_0_0Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
