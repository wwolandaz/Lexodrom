#pragma once
// 300L · 300-100 · 11.1 DM:REV/REV
// Preset definition. Shared DSP code in algorithms/300L/studio1_6_6.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio1_6_6(Dsp &,uint32_t,int,int);
namespace p300_100 {

static constexpr Patch dsp{kernel_300L_studio1_6_6, "300L/studio1_6_6", R"DSP(300L · 11.1 DM:REV/REV
48000 Hz · 2 inputs · 2 outputs · 358 coefficients and addresses
Stereo → input mixer → processing → L/R

Modulation and controllers
└─ Stepped tap updates
Sweeps · 2.

Key    Range         Default  Panel label             Handler
   5       0 … 63        52   RTM MID RT              Graph · StudioRT
   2       0 … 9          5   BAS BASS RT             Graph · PairBass
   1       0 … 62         6   XOV BASS XOVER          Graph
   0       0 … 111       43   SIZ SIZE                Graph · PairSize
   3       0 … 15         3   TDC TREBLE DECAY        Graph
   4       0 … 500        3   PDLY PRE DELAY          Graph · PairRoomControl
   6       0 … 99        96   RAN RANDOMNESS          Graph · PairRandomness300
  10       0 … 99        66   DIF DIFFUSION           Graph · Diffusion
   8       0 … 255       20   SHP SHAPE               Graph
   7       0 … 255      136   SPR SPREAD              Graph · PairRoomControl
   9       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  52       0 … 127        0   BAL Input balance       Graph · DualInput
  58       0 … 25        25   LVL Input level         Graph · DualInput
  56       0 … 127      127   MIX Effect mix          Graph
  29       0 … 63        43   RTM MID RT              Graph · StudioRT
  26       0 … 9          6   BAS BASS RT             Graph · PairBass
  25       0 … 62         4   XOV BASS XOVER          Graph
  24       0 … 111       71   SIZ SIZE                Graph · PairSize
  27       0 … 15         1   TDC TREBLE DECAY        Graph
  28       0 … 500        9   PDLY PRE DELAY          Graph · PairRoomControl
  30       0 … 99        90   RAN RANDOMNESS          Graph · PairRandomness300
  34       0 … 99        61   DIF DIFFUSION           Graph · Diffusion
  32       0 … 255      122   SHP SHAPE               Graph
  31       0 … 255      229   SPR SPREAD              Graph · PairRoomControl
  33       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  53       0 … 127      127   BAL Input balance       Graph · DualInput
  59       0 … 25        25   LVL Input level         Graph · DualInput
  57       0 … 127      127   MIX Effect mix          Graph

Signal tree at factory settings · from outputs to sources
Dual machine (DM). The first stage applies reverb.
Memory writes · A = 18, B = 18. Delays are in samples.
Output L
└─ frame −1 ← Z0 · sum
   ├─ tap p[304] · 1073 ← A18 · p[206] · sum
   │  ├─ tap p[186] · 1578 ← A17 · p[196] · sum
   │  │  ├─ tap p[186] · 1578 ← ↩ A17
   │  │  └─ tap p[182] · 2301 ← A16 · p[188] · sum
   │  │     ├─ tap p[160] · 833 ← A15 · p[174] · sum
   │  │     │  ├─ tap p[160] · 833 ← ↩ A15
   │  │     │  ├─ tap p[156] · 289 ← see A3
   │  │     │  └─ tap p[152] · 3153 ← see A13
   │  │     ├─ tap p[156] · 289 ← A3 · p[42] · sum
   │  │     │  ├─ tap p[18] · 273 ← see A2
   │  │     │  ├─ tap p[4] · 166 ← see A1
   │  │     │  ├─ frame −1 ← see Z9
   │  │     │  └─ frame −1 ← see Z4
   │  │     └─ tap p[152] · 3153 ← A13 · p[162] · sum
   │  │        ├─ tap p[134] · 992 ← see A12
   │  │        ├─ tap p[122] · 1634 ← see A10
   │  │        └─ tap p[112] · 1 ← see A11
   │  └─ tap p[182] · 2301 ← see A16
   ├─ tap p[300] · 1202 ← see A17
   ├─ tap p[296] · 1674 ← see A16
   ├─ tap p[292] · 545 ← see A15
   ├─ tap p[288] · 1456 ← see A13
   ├─ tap p[284] · 77 ← see A13
   ├─ tap p[280] · 1420 ← A10 · p[126] · sum
   │  ├─ tap p[102] · 1051 ← A9 · p[114] · sum
   │  │  ├─ tap p[102] · 1051 ← ↩ A9
   │  │  ├─ tap p[98] · 1167 ← see A3
   │  │  └─ tap p[94] · 2293 ← A8 · p[104] · sum
   │  │     ├─ tap p[80] · 841 ← A7 · p[86] · sum
   │  │     │  ├─ tap p[80] · 841 ← ↩ A7
   │  │     │  ├─ tap p[50] · 1 ← see A6
   │  │     │  └─ tap p[61] · 2659 ← see A5
   │  │     ├─ tap p[50] · 1 ← A6 · p[74] · sum
   │  │     │  ├─ tap p[50] · 1 ← ↩ A6
   │  │     │  └─ tap p[61] · 2659 ← see A5
   │  │     └─ tap p[61] · 2659 ← A5 · p[66] · sum
   │  │        ├─ tap p[40] · 475 ← see A4
   │  │        ├─ tap p[36] · 1556 ← see A18
   │  │        └─ tap p[32] · 1881 ← see A3
   │  ├─ tap p[98] · 1167 ← see A3
   │  └─ tap p[94] · 2293 ← see A8
   ├─ tap p[276] · 716 ← see A9
   ├─ tap p[272] · 1869 ← see A8
   ├─ tap p[268] · 280 ← see A8
   ├─ tap p[264] · 2312 ← see A5
   ├─ tap p[258] · 716 ← see A5
   ├─ tap p[254] · 174 ← see A18
   ├─ tap p[250] · 774 ← see A17
   ├─ tap p[246] · 1062 ← see A16
   ├─ tap p[242] · 85 ← see A16
   ├─ tap p[238] · 2135 ← see A13
   ├─ tap p[234] · 1125 ← see A13
   ├─ tap p[230] · 217 ← A12 · p[144] · sum
   │  ├─ tap p[134] · 992 ← ↩ A12
   │  ├─ tap p[122] · 1634 ← see A10
   │  └─ tap p[112] · 1 ← A11 · p[136] · sum
   │     ├─ tap p[122] · 1634 ← see A10
   │     └─ tap p[112] · 1 ← ↩ A11
   ├─ tap p[226] · 362 ← see A10
   ├─ tap p[222] · 225 ← see A9
   ├─ tap p[218] · 988 ← see A8
   ├─ tap p[214] · 2242 ← see A5
   └─ tap p[204] · 458 ← see A5
Output R
└─ frame −1 ← Z11 · sum
   ├─ tap p[306] · 1583 ← B18 · p[210] · sum
   │  ├─ tap p[187] · 2327 ← B17 · p[200] · sum
   │  │  ├─ tap p[187] · 2327 ← ↩ B17
   │  │  └─ tap p[184] · 3393 ← B16 · p[192] · sum
   │  │     ├─ tap p[161] · 1229 ← B15 · p[178] · sum
   │  │     │  ├─ tap p[161] · 1229 ← ↩ B15
   │  │     │  ├─ tap p[158] · 865 ← see B3
   │  │     │  └─ tap p[154] · 4649 ← see B13
   │  │     ├─ tap p[158] · 865 ← B3 · p[46] · sum
   │  │     │  ├─ tap p[19] · 403 ← see B2
   │  │     │  ├─ tap p[5] · 245 ← see B1
   │  │     │  ├─ frame −1 ← see Z10
   │  │     │  └─ frame −1 ← see Z8
   │  │     └─ tap p[154] · 4649 ← B13 · p[166] · sum
   │  │        ├─ tap p[135] · 1463 ← see B12
   │  │        ├─ tap p[124] · 2408 ← see B10
   │  │        └─ tap p[113] · 1 ← see B11
   │  └─ tap p[184] · 3393 ← see B16
   ├─ tap p[302] · 1773 ← see B17
   ├─ tap p[298] · 2469 ← see B16
   ├─ tap p[294] · 805 ← see B15
   ├─ tap p[290] · 2148 ← see B13
   ├─ tap p[286] · 114 ← see B13
   ├─ tap p[282] · 2093 ← B10 · p[129] · sum
   │  ├─ tap p[103] · 1550 ← B9 · p[118] · sum
   │  │  ├─ tap p[103] · 1550 ← ↩ B9
   │  │  ├─ tap p[100] · 3043 ← see B3
   │  │  └─ tap p[96] · 3382 ← B8 · p[108] · sum
   │  │     ├─ tap p[81] · 1240 ← B7 · p[90] · sum
   │  │     │  ├─ tap p[81] · 1240 ← ↩ B7
   │  │     │  ├─ tap p[51] · 1 ← see B6
   │  │     │  └─ tap p[64] · 3920 ← see B5
   │  │     ├─ tap p[51] · 1 ← B6 · p[77] · sum
   │  │     │  ├─ tap p[51] · 1 ← ↩ B6
   │  │     │  └─ tap p[64] · 3920 ← see B5
   │  │     └─ tap p[64] · 3920 ← B5 · p[69] · sum
   │  │        ├─ tap p[41] · 702 ← see B4
   │  │        ├─ tap p[38] · 2295 ← see B18
   │  │        └─ tap p[34] · 4814 ← see B3
   │  ├─ tap p[100] · 3043 ← see B3
   │  └─ tap p[96] · 3382 ← see B8
   ├─ tap p[278] · 1055 ← see B9
   ├─ tap p[274] · 2757 ← see B8
   ├─ tap p[270] · 413 ← see B8
   ├─ tap p[266] · 3409 ← see B5
   ├─ tap p[260] · 1054 ← see B5
   ├─ tap p[256] · 256 ← see B18
   ├─ tap p[252] · 1142 ← see B17
   ├─ tap p[248] · 1566 ← see B16
   ├─ tap p[244] · 125 ← see B16
   ├─ tap p[240] · 3148 ← see B13
   ├─ tap p[236] · 1659 ← see B13
   ├─ tap p[232] · 321 ← B12 · p[148] · sum
   │  ├─ tap p[135] · 1463 ← ↩ B12
   │  ├─ tap p[124] · 2408 ← see B10
   │  └─ tap p[113] · 1 ← B11 · p[140] · sum
   │     ├─ tap p[124] · 2408 ← see B10
   │     └─ tap p[113] · 1 ← ↩ B11
   ├─ tap p[228] · 532 ← see B10
   ├─ tap p[224] · 332 ← see B9
   ├─ tap p[220] · 1457 ← see B8
   ├─ tap p[216] · 3306 ← see B5
   └─ tap p[205] · 674 ← see B5
Branch A2 · p[24]
├─ tap p[18] · 273 ← ↩ A2
├─ tap p[4] · 166 ← A1 · p[10] · sum
│  ├─ tap p[4] · 166 ← ↩ A1
│  ├─ frame −1 ← Z9
│  │  └─ input L
│  └─ frame −1 ← Z4
│     └─ input L
├─ frame −1 ← see Z9
└─ frame −1 ← see Z4
Branch A4 · p[52]
├─ tap p[40] · 475 ← ↩ A4
├─ tap p[36] · 1556 ← see A18
└─ tap p[32] · 1881 ← see A3
Branch B2 · p[28]
├─ tap p[19] · 403 ← ↩ B2
├─ tap p[5] · 245 ← B1 · p[14] · sum
│  ├─ tap p[5] · 245 ← ↩ B1
│  ├─ frame −1 ← Z10
│  │  └─ input R
│  └─ frame −1 ← Z8
│     └─ input R
├─ frame −1 ← see Z10
└─ frame −1 ← see Z8
Branch B4 · p[56]
├─ tap p[41] · 702 ← ↩ B4
├─ tap p[38] · 2295 ← see B18
└─ tap p[34] · 4814 ← see B3
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Sweep sweep[]={
{144,32,6,{{44,54},{82,88},{106,116},{138,146},{164,176},{190,198}}},
{144,77,6,{{48,58},{84,92},{110,120},{142,150},{168,180},{194,202}}}
};

static constexpr Model movement={"300-100",nullptr,0,sweep,2,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(5,0,63,52,"RTM MID RT"), Graph, StudioRT, {
        {37, StudioMid, {}},
        {72, StudioMid, {}},
        {76, StudioBass, {}},
        {95, StudioMid, {}},
        {123, StudioMid, {}},
        {153, StudioMid, {}},
        {183, StudioMid, {}},
    }},
    {dial(2,0,9,5,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(1,0,62,6,"XOV BASS XOVER"), Graph, Normal, {
        {60, PairXoverAdd300, {}},
        {62, PairXoverGain300, {}},
        {68, PairXoverReturn300, {}},
    }},
    {dial(0,0,111,43,"SIZ SIZE"), Graph, PairSize, {}, {}, &dualLeft},
    {dial(3,0,15,3,"TDC TREBLE DECAY"), Graph, Normal, {
        {128, TrebleHistory300, {}},
        {132, TrebleInput300, {}},
    }},
    {dial(4,0,500,3,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(6,0,99,96,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(10,0,99,66,"DIF DIFFUSION"), Graph, Diffusion, {
        {6, DiffuseHalf, {}},
        {12, DiffuseFull, {}},
        {20, DiffuseHalf, {}},
        {26, DiffuseFull, {}},
    }},
    {dial(8,0,255,20,"SHP SHAPE"), Graph, Normal, {
        {33, ShapeRise300, {}},
        {99, ShapeStep300, {}},
        {157, ShapeFall300, {}},
    }},
    {dial(7,0,255,136,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(9,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(52,0,127,0,"BAL Input balance"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(58,0,25,25,"LVL Input level"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(56,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {342, DryByte300, {}},
        {343, DryUnity300, {}},
        {348, WetGain300, {}},
    }},
    {dial(29,0,63,43,"RTM MID RT"), Graph, StudioRT, {
        {39, StudioMid, {}},
        {73, StudioMid, {}},
        {79, StudioBass, {}},
        {97, StudioMid, {}},
        {125, StudioMid, {}},
        {155, StudioMid, {}},
        {185, StudioMid, {}},
    }},
    {dial(26,0,9,6,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(25,0,62,4,"XOV BASS XOVER"), Graph, Normal, {
        {63, PairXoverAdd300, {}},
        {65, PairXoverGain300, {}},
        {71, PairXoverReturn300, {}},
    }},
    {dial(24,0,111,71,"SIZ SIZE"), Graph, PairSize, {}, {}, &dualRight},
    {dial(27,0,15,1,"TDC TREBLE DECAY"), Graph, Normal, {
        {131, TrebleHistory300, {}},
        {133, TrebleInput300, {}},
    }},
    {dial(28,0,500,9,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(30,0,99,90,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(34,0,99,61,"DIF DIFFUSION"), Graph, Diffusion, {
        {8, DiffuseHalf, {}},
        {16, DiffuseFull, {}},
        {22, DiffuseHalf, {}},
        {30, DiffuseFull, {}},
    }},
    {dial(32,0,255,122,"SHP SHAPE"), Graph, Normal, {
        {35, ShapeRise300, {}},
        {101, ShapeStep300, {}},
        {159, ShapeFall300, {}},
    }},
    {dial(31,0,255,229,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(33,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(53,0,127,127,"BAL Input balance"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(59,0,25,25,"LVL Input level"), Graph, DualInput, {}, {}, nullptr, 318},
    {dial(57,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {344, DryByte300, {}},
        {345, DryUnity300, {}},
        {350, WetGain300, {}},
    }},
};

static constexpr PanelSpec panel={"300-100",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-100","11.1 DM:REV/REV",300,48000,2,358,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio1_6_6, factory::layout300L_studio1_6_6Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
