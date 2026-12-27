#pragma once
// 300L · 300-117 · 12.8 DM:REVPAN
// Preset definition. Shared DSP code in algorithms/300L/studio1_6_6.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio1_6_6(Dsp &,uint32_t,int,int);
namespace p300_117 {

static constexpr Patch dsp{kernel_300L_studio1_6_6, "300L/studio1_6_6", R"DSP(300L · 12.8 DM:REVPAN
48000 Hz · 2 inputs · 2 outputs · 358 coefficients and addresses
Stereo → input mixer → processing → L/R

Modulation and controllers
├─ Stepped tap updates
└─ Shared source → two Q8 heads
Sweeps · 2.

Key    Range         Default  Panel label             Handler
   5       0 … 63        49   RTM MID RT              Graph · StudioRT
   2       0 … 9          5   BAS BASS RT             Graph · PairBass
   1       0 … 62         5   XOV BASS XOVER          Graph
   0       0 … 111       50   SIZ SIZE                Graph · PairSize
   3       0 … 15         2   TDC TREBLE DECAY        Graph
   4       0 … 500        4   PDLY PRE DELAY          Graph · PairRoomControl
   6       0 … 99        98   RAN RANDOMNESS          Graph · PairRandomness300
  10       0 … 99        56   DIF DIFFUSION           Graph · Diffusion
   8       0 … 255       83   SHP SHAPE               Graph
   7       0 … 255      148   SPR SPREAD              Graph · PairRoomControl
   9       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  52       0 … 127        0   BAL Input balance       Graph · SplitPan
  58       0 … 25        25   LVL Input level         Graph · SplitPan
  56       0 … 127      127   MIX Effect mix          Graph
  60       0 … 249        3   RATE LFO RATE           Graph · Rate
  29       0 … 63        49   RTM MID RT              Graph · StudioRT
  26       0 … 9          5   BAS BASS RT             Graph · PairBass
  25       0 … 62         5   XOV BASS XOVER          Graph
  24       0 … 111       45   SIZ SIZE                Graph · PairSize
  27       0 … 15         3   TDC TREBLE DECAY        Graph
  28       0 … 500        2   PDLY PRE DELAY          Graph · PairRoomControl
  30       0 … 99        98   RAN RANDOMNESS          Graph · PairRandomness300
  34       0 … 99        77   DIF DIFFUSION           Graph · Diffusion
  32       0 … 255      164   SHP SHAPE               Graph
  31       0 … 255       83   SPR SPREAD              Graph · PairRoomControl
  33       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  53       0 … 127      127   BAL Input balance       Graph · SplitPan
  59       0 … 25        25   LVL Input level         Graph · SplitPan
  57       0 … 127      127   MIX Effect mix          Graph

Signal tree at factory settings · from outputs to sources
Dual machine (DM). The first stage applies reverb.
Memory writes · A = 18, B = 18. Delays are in samples.
Output L
└─ frame −1 ← Z0 · sum
   ├─ tap p[304] · 1200 ← A18 · p[206] · sum
   │  ├─ tap p[186] · 1765 ← A17 · p[196] · sum
   │  │  ├─ tap p[186] · 1765 ← ↩ A17
   │  │  └─ tap p[182] · 2574 ← A16 · p[188] · sum
   │  │     ├─ tap p[160] · 933 ← A15 · p[174] · sum
   │  │     │  ├─ tap p[160] · 933 ← ↩ A15
   │  │     │  ├─ tap p[156] · 385 ← see A3
   │  │     │  └─ tap p[152] · 3527 ← see A13
   │  │     ├─ tap p[156] · 385 ← A3 · p[42] · sum
   │  │     │  ├─ tap p[18] · 305 ← see A2
   │  │     │  ├─ tap p[4] · 186 ← see A1
   │  │     │  ├─ frame −1 ← see Z9
   │  │     │  └─ frame −1 ← see Z4
   │  │     └─ tap p[152] · 3527 ← A13 · p[162] · sum
   │  │        ├─ tap p[134] · 1109 ← see A12
   │  │        ├─ tap p[122] · 1828 ← see A10
   │  │        └─ tap p[112] · 1 ← see A11
   │  └─ tap p[182] · 2574 ← see A16
   ├─ tap p[300] · 1344 ← see A17
   ├─ tap p[296] · 1872 ← see A16
   ├─ tap p[292] · 611 ← see A15
   ├─ tap p[288] · 1630 ← see A13
   ├─ tap p[284] · 87 ← see A13
   ├─ tap p[280] · 1589 ← A10 · p[126] · sum
   │  ├─ tap p[102] · 1175 ← A9 · p[114] · sum
   │  │  ├─ tap p[102] · 1175 ← ↩ A9
   │  │  ├─ tap p[98] · 1456 ← see A3
   │  │  └─ tap p[94] · 2566 ← A8 · p[104] · sum
   │  │     ├─ tap p[80] · 940 ← A7 · p[86] · sum
   │  │     │  ├─ tap p[80] · 940 ← ↩ A7
   │  │     │  ├─ tap p[50] · 1 ← see A6
   │  │     │  └─ tap p[61] · 2975 ← see A5
   │  │     ├─ tap p[50] · 1 ← A6 · p[74] · sum
   │  │     │  ├─ tap p[50] · 1 ← ↩ A6
   │  │     │  └─ tap p[61] · 2975 ← see A5
   │  │     └─ tap p[61] · 2975 ← A5 · p[66] · sum
   │  │        ├─ tap p[40] · 532 ← see A4
   │  │        ├─ tap p[36] · 1741 ← see A18
   │  │        └─ tap p[32] · 2327 ← see A3
   │  ├─ tap p[98] · 1456 ← see A3
   │  └─ tap p[94] · 2566 ← see A8
   ├─ tap p[276] · 800 ← see A9
   ├─ tap p[272] · 2091 ← see A8
   ├─ tap p[268] · 314 ← see A8
   ├─ tap p[264] · 2587 ← see A5
   ├─ tap p[258] · 801 ← see A5
   ├─ tap p[254] · 194 ← see A18
   ├─ tap p[250] · 866 ← see A17
   ├─ tap p[246] · 1188 ← see A16
   ├─ tap p[242] · 94 ← see A16
   ├─ tap p[238] · 2389 ← see A13
   ├─ tap p[234] · 1259 ← see A13
   ├─ tap p[230] · 243 ← A12 · p[144] · sum
   │  ├─ tap p[134] · 1109 ← ↩ A12
   │  ├─ tap p[122] · 1828 ← see A10
   │  └─ tap p[112] · 1 ← A11 · p[136] · sum
   │     ├─ tap p[122] · 1828 ← see A10
   │     └─ tap p[112] · 1 ← ↩ A11
   ├─ tap p[226] · 405 ← see A10
   ├─ tap p[222] · 251 ← see A9
   ├─ tap p[218] · 1106 ← see A8
   ├─ tap p[214] · 2508 ← see A5
   └─ tap p[204] · 512 ← see A5
Output R
└─ frame −1 ← Z11 · sum
   ├─ tap p[306] · 1109 ← B18 · p[210] · sum
   │  ├─ tap p[187] · 1632 ← B17 · p[200] · sum
   │  │  ├─ tap p[187] · 1632 ← ↩ B17
   │  │  └─ tap p[184] · 2379 ← B16 · p[192] · sum
   │  │     ├─ tap p[161] · 862 ← B15 · p[178] · sum
   │  │     │  ├─ tap p[161] · 862 ← ↩ B15
   │  │     │  ├─ tap p[158] · 193 ← see B3
   │  │     │  └─ tap p[154] · 3259 ← see B13
   │  │     ├─ tap p[158] · 193 ← B3 · p[46] · sum
   │  │     │  ├─ tap p[19] · 282 ← see B2
   │  │     │  ├─ tap p[5] · 171 ← see B1
   │  │     │  ├─ frame −1 ← see Z10
   │  │     │  └─ frame −1 ← see Z8
   │  │     └─ tap p[154] · 3259 ← B13 · p[166] · sum
   │  │        ├─ tap p[135] · 1026 ← see B12
   │  │        ├─ tap p[124] · 1689 ← see B10
   │  │        └─ tap p[113] · 1 ← see B11
   │  └─ tap p[184] · 2379 ← see B16
   ├─ tap p[302] · 1243 ← see B17
   ├─ tap p[298] · 1731 ← see B16
   ├─ tap p[294] · 565 ← see B15
   ├─ tap p[290] · 1506 ← see B13
   ├─ tap p[286] · 80 ← see B13
   ├─ tap p[282] · 1468 ← B10 · p[129] · sum
   │  ├─ tap p[103] · 1086 ← B9 · p[118] · sum
   │  │  ├─ tap p[103] · 1086 ← ↩ B9
   │  │  ├─ tap p[100] · 737 ← see B3
   │  │  └─ tap p[96] · 2372 ← B8 · p[108] · sum
   │  │     ├─ tap p[81] · 869 ← B7 · p[90] · sum
   │  │     │  ├─ tap p[81] · 869 ← ↩ B7
   │  │     │  ├─ tap p[51] · 1 ← see B6
   │  │     │  └─ tap p[64] · 2749 ← see B5
   │  │     ├─ tap p[51] · 1 ← B6 · p[77] · sum
   │  │     │  ├─ tap p[51] · 1 ← ↩ B6
   │  │     │  └─ tap p[64] · 2749 ← see B5
   │  │     └─ tap p[64] · 2749 ← B5 · p[69] · sum
   │  │        ├─ tap p[41] · 492 ← see B4
   │  │        ├─ tap p[38] · 1609 ← see B18
   │  │        └─ tap p[34] · 1180 ← see B3
   │  ├─ tap p[100] · 737 ← see B3
   │  └─ tap p[96] · 2372 ← see B8
   ├─ tap p[278] · 739 ← see B9
   ├─ tap p[274] · 1933 ← see B8
   ├─ tap p[270] · 290 ← see B8
   ├─ tap p[266] · 2391 ← see B5
   ├─ tap p[260] · 740 ← see B5
   ├─ tap p[256] · 179 ← see B18
   ├─ tap p[252] · 801 ← see B17
   ├─ tap p[248] · 1098 ← see B16
   ├─ tap p[244] · 88 ← see B16
   ├─ tap p[240] · 2207 ← see B13
   ├─ tap p[236] · 1163 ← see B13
   ├─ tap p[232] · 225 ← B12 · p[148] · sum
   │  ├─ tap p[135] · 1026 ← ↩ B12
   │  ├─ tap p[124] · 1689 ← see B10
   │  └─ tap p[113] · 1 ← B11 · p[140] · sum
   │     ├─ tap p[124] · 1689 ← see B10
   │     └─ tap p[113] · 1 ← ↩ B11
   ├─ tap p[228] · 374 ← see B10
   ├─ tap p[224] · 232 ← see B9
   ├─ tap p[220] · 1022 ← see B8
   ├─ tap p[216] · 2318 ← see B5
   └─ tap p[205] · 473 ← see B5
Branch A2 · p[24]
├─ tap p[18] · 305 ← ↩ A2
├─ tap p[4] · 186 ← A1 · p[10] · sum
│  ├─ tap p[4] · 186 ← ↩ A1
│  ├─ frame −1 ← Z9
│  │  └─ input L
│  └─ frame −1 ← Z4
│     └─ input L
├─ frame −1 ← see Z9
└─ frame −1 ← see Z4
Branch A4 · p[52]
├─ tap p[40] · 532 ← ↩ A4
├─ tap p[36] · 1741 ← see A18
└─ tap p[32] · 2327 ← see A3
Branch B2 · p[28]
├─ tap p[19] · 282 ← ↩ B2
├─ tap p[5] · 171 ← B1 · p[14] · sum
│  ├─ tap p[5] · 171 ← ↩ B1
│  ├─ frame −1 ← Z10
│  │  └─ input R
│  └─ frame −1 ← Z8
│     └─ input R
├─ frame −1 ← see Z10
└─ frame −1 ← see Z8
Branch B4 · p[56]
├─ tap p[41] · 492 ← ↩ B4
├─ tap p[38] · 1609 ← see B18
└─ tap p[34] · 1180 ← see B3
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// Six swept diffusers per lane. The triangle independently pans both inputs.
static constexpr Sweep sweep[]={
    {144,17,6,{{44,54},{82,88},{106,116},{138,146},{164,176},{190,198}}},
    {144,17,6,{{48,58},{84,92},{110,120},{142,150},{168,180},{194,202}}}
};
static constexpr Osc300Spec lfo={false,3,{},{},52,{0,127},{32736,-32768},
                                 Envelope300::Off,0,318,true};
static constexpr Model movement={"300-117",nullptr,0,sweep,2,nullptr,0,nullptr,0,0,{},
                                 nullptr,0,nullptr,nullptr,&lfo};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(5,0,63,49,"RTM MID RT"), Graph, StudioRT, {
        {37, StudioMid, {}},
        {72, StudioMid, {}},
        {76, StudioBass, {}},
        {95, StudioMid, {}},
        {123, StudioMid, {}},
        {153, StudioMid, {}},
        {183, StudioMid, {}},
    }},
    {dial(2,0,9,5,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(1,0,62,5,"XOV BASS XOVER"), Graph, Normal, {
        {60, PairXoverAdd300, {}},
        {62, PairXoverGain300, {}},
        {68, PairXoverReturn300, {}},
    }},
    {dial(0,0,111,50,"SIZ SIZE"), Graph, PairSize, {}, {}, &dualLeft},
    {dial(3,0,15,2,"TDC TREBLE DECAY"), Graph, Normal, {
        {128, TrebleHistory300, {}},
        {132, TrebleInput300, {}},
    }},
    {dial(4,0,500,4,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(6,0,99,98,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(10,0,99,56,"DIF DIFFUSION"), Graph, Diffusion, {
        {6, DiffuseHalf, {}},
        {12, DiffuseFull, {}},
        {20, DiffuseHalf, {}},
        {26, DiffuseFull, {}},
    }},
    {dial(8,0,255,83,"SHP SHAPE"), Graph, Normal, {
        {33, ShapeRise300, {}},
        {99, ShapeStep300, {}},
        {157, ShapeFall300, {}},
    }},
    {dial(7,0,255,148,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(9,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(52,0,127,0,"BAL Input balance"), Graph, SplitPan, {}},
    {dial(58,0,25,25,"LVL Input level"), Graph, SplitPan, {}},
    {dial(56,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {342, DryByte300, {}},
        {343, DryUnity300, {}},
        {348, WetGain300, {}},
    }},
    {dial(60,0,249,3,"RATE LFO RATE"), Graph, Rate, {}},
    {dial(29,0,63,49,"RTM MID RT"), Graph, StudioRT, {
        {39, StudioMid, {}},
        {73, StudioMid, {}},
        {79, StudioBass, {}},
        {97, StudioMid, {}},
        {125, StudioMid, {}},
        {155, StudioMid, {}},
        {185, StudioMid, {}},
    }},
    {dial(26,0,9,5,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(25,0,62,5,"XOV BASS XOVER"), Graph, Normal, {
        {63, PairXoverAdd300, {}},
        {65, PairXoverGain300, {}},
        {71, PairXoverReturn300, {}},
    }},
    {dial(24,0,111,45,"SIZ SIZE"), Graph, PairSize, {}, {}, &dualRight},
    {dial(27,0,15,3,"TDC TREBLE DECAY"), Graph, Normal, {
        {131, TrebleHistory300, {}},
        {133, TrebleInput300, {}},
    }},
    {dial(28,0,500,2,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(30,0,99,98,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(34,0,99,77,"DIF DIFFUSION"), Graph, Diffusion, {
        {8, DiffuseHalf, {}},
        {16, DiffuseFull, {}},
        {22, DiffuseHalf, {}},
        {30, DiffuseFull, {}},
    }},
    {dial(32,0,255,164,"SHP SHAPE"), Graph, Normal, {
        {35, ShapeRise300, {}},
        {101, ShapeStep300, {}},
        {159, ShapeFall300, {}},
    }},
    {dial(31,0,255,83,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(33,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(53,0,127,127,"BAL Input balance"), Graph, SplitPan, {}},
    {dial(59,0,25,25,"LVL Input level"), Graph, SplitPan, {}},
    {dial(57,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {344, DryByte300, {}},
        {345, DryUnity300, {}},
        {350, WetGain300, {}},
    }},
};

static constexpr PanelSpec panel={"300-117",29,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-117","12.8 DM:REVPAN",300,48000,2,358,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio1_6_6, factory::layout300L_studio1_6_6Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
