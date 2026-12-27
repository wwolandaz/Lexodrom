#pragma once
// 300L · 300-142 · 15.3 CC:REV>EKOZ
// Preset definition. Shared DSP code in algorithms/300L/studio2_6_5.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio2_6_5(Dsp &,uint32_t,int,int);
namespace p300_142 {

static constexpr Patch dsp{kernel_300L_studio2_6_5, "300L/studio2_6_5", R"DSP(300L · 15.3 CC:REV>EKOZ
48000 Hz · 2 inputs · 2 outputs · 318 coefficients and addresses
Stereo → input mixer → processing → L/R

Modulation and controllers
├─ Stepped tap updates
└─ Shared source → two Q8 heads
LFO · rate code 42, offsets (0,371), depths (0,18240).
Sweeps · 1.

Key    Range         Default  Panel label             Handler
   5       0 … 63        50   RTM MID RT              Graph · StudioRT
   2       0 … 9          6   BAS BASS RT             Graph · PairBass
   1       0 … 62         5   XOV BASS XOVER          Graph
   0       0 … 111       79   SIZ SIZE                Graph · PairSize
   3       0 … 15         1   TDC TREBLE DECAY        Graph
   4       0 … 500       22   PDLY PRE DELAY          Graph · PairRoomControl
   6       0 … 99        93   RAN RANDOMNESS          Graph · PairRandomness300
  10       0 … 99        68   DIF DIFFUSION           Graph · Diffusion
   8       0 … 255      109   SHP SHAPE               Graph
   7       0 … 255      238   SPR SPREAD              Graph · PairRoomControl
   9       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl
  56       0 … 127       60   AMIX Machine A mix      Graph
  57       0 … 127      127   BMIX Machine B mix      Graph
  55       0 … 127      127   OMIX Output mix         Graph
  54       0 … 198       99   FBK B to A feedback     Graph
  52       0 … 100       51   BAL Input balance       Graph · CascadeInput
  58       0 … 25        25   LVL Input level         Graph · CascadeInput
  60       0 … 249       42   RATE LFO RATE           Graph · Rate
  24       0 … 959      371   FDL FLANGE DELAY        Graph · Flange
  25       0 … 959        1   FBD L BASE DELAY        Graph
  26       0 … 959        0   FBD R BASE DELAY        Graph
  27       0 … 198       62   LFG L FLNG GAIN         Graph
  28       0 … 198       69   RFG R FLNG GAIN         Graph
  33       0 … 29999   4534   DL1 LEFT DELAY          Graph
  34       0 … 198      114   FB1 LEFT FBK            Graph
  35       0 … 29999   2469   DL2 RIGHT DELAY         Graph
  36       0 … 198      119   FB2 RIGHT FBK           Graph
  30       0 … 191       71   AP1 L AP GAIN           Graph
  29       0 … 479      215   APD1 L AP DELAY         Graph
  32       0 … 191       74   AP2 R AP GAIN           Graph
  31       0 … 479      312   APD2 R AP DELAY         Graph
  37       0 … 29999   3643   DL3 L TO R DLY          Graph
  38       0 … 198      131   FB3 L TO R FBK          Graph
  39       0 … 29999   6792   DL4 R TO L DLY          Graph
  40       0 … 198      121   FB4 R TO L FBK          Graph
  41       0 … 29999    183   LDL L OUT DELAY         Graph
  43       0 … 127        0   LPAN L OUT PAN          Graph
  42       0 … 29999    349   RDL R OUT DELAY         Graph
  44       0 … 127      127   RPAN R OUT PAN          Graph

Signal tree at factory settings · from outputs to sources
Cascade (CC). The first stage applies reverb.
Memory writes · A = 18, B = 10. Delays are in samples.
Output L
└─ tap p[198] · 733 ← B6 · p[120] · sum
   ├─ tap p[110] · 27169 ← B9 · p[176] · sum
   │  ├─ tap p[167] · 14573 ← ↩ B6
   │  ├─ tap p[156] · 0 ← B2 · p[33] · sum
   │  │  ├─ tap p[11] · 2 ← B1 · p[5]
   │  │  │  └─ frame −1 ← Z8
   │  │  │     └─ frame −1 ← see Z12
   │  │  ├─ tap p[3] · 1 ← see B1
   │  │  └─ tap p[18] · 1 ← see B1
   │  ├─ tap p[142] · 386 ← B8 · p[161] · sum
   │  │  ├─ tap p[142] · 386 ← ↩ B8
   │  │  ├─ tap p[125] · 357 ← B7 · p[136] · sum
   │  │  │  ├─ tap p[125] · 357 ← ↩ B7
   │  │  │  └─ tap p[118] · 9877 ← ↩ B9
   │  │  └─ tap p[118] · 9877 ← ↩ B9
   │  ├─ tap p[125] · 357 ← see B7
   │  └─ tap p[118] · 9877 ← ↩ B9
   ├─ tap p[100] · 0 ← B3 · p[65] · sum
   │  ├─ tap p[39] · 2 ← B10 · p[201]
   │  │  └─ frame −1 ← Z10
   │  │     └─ frame −1 ← Z11
   │  │        └─ frame −1 ← see Z13
   │  ├─ tap p[30] · 1 ← see B10
   │  └─ tap p[47] · 2 ← see B10
   ├─ tap p[86] · 289 ← B5 · p[102] · sum
   │  ├─ tap p[86] · 289 ← ↩ B5
   │  ├─ tap p[72] · 260 ← B4 · p[78] · sum
   │  │  ├─ tap p[72] · 260 ← ↩ B4
   │  │  └─ tap p[63] · 18137 ← ↩ B6
   │  └─ tap p[63] · 18137 ← ↩ B6
   ├─ tap p[72] · 260 ← see B4
   └─ tap p[63] · 18137 ← ↩ B6
Output R
└─ tap p[184] · 1397 ← see B9
Branch Z12
└─ frame −1 ← Z14 · sum
   ├─ input R
   ├─ tap p[227] · 279 ← A18 · p[188] · sum
   │  ├─ tap p[168] · 2541 ← A17 · p[180] · sum
   │  │  ├─ tap p[168] · 2541 ← ↩ A17
   │  │  └─ tap p[165] · 3705 ← A16 · p[171] · sum
   │  │     ├─ tap p[147] · 1342 ← A15 · p[157] · sum
   │  │     │  ├─ tap p[147] · 1342 ← ↩ A15
   │  │     │  ├─ tap p[143] · 2113 ← see A3
   │  │     │  └─ tap p[140] · 5076 ← see A13
   │  │     ├─ tap p[143] · 2113 ← A3 · p[43] · sum
   │  │     │  ├─ tap p[19] · 440 ← see A2
   │  │     │  ├─ tap p[4] · 267 ← see A1
   │  │     │  ├─ frame −1 ← see Z9
   │  │     │  └─ frame −1 ← see Z4
   │  │     └─ tap p[140] · 5076 ← A13 · p[148] · sum
   │  │        ├─ tap p[124] · 1598 ← see A12
   │  │        ├─ tap p[111] · 2630 ← see A10
   │  │        └─ tap p[101] · 1 ← see A11
   │  └─ tap p[165] · 3705 ← see A16
   ├─ tap p[224] · 1247 ← see A17
   ├─ tap p[221] · 1710 ← see A16
   ├─ tap p[218] · 137 ← see A16
   ├─ tap p[215] · 3437 ← see A13
   ├─ tap p[212] · 1811 ← see A13
   ├─ tap p[208] · 351 ← A12 · p[132] · sum
   │  ├─ tap p[124] · 1598 ← ↩ A12
   │  ├─ tap p[111] · 2630 ← A10 · p[115] · sum
   │  │  ├─ tap p[93] · 1692 ← A9 · p[106] · sum
   │  │  │  ├─ tap p[93] · 1692 ← ↩ A9
   │  │  │  ├─ tap p[91] · 4589 ← see A3
   │  │  │  └─ tap p[87] · 3693 ← A8 · p[96] · sum
   │  │  │     ├─ tap p[73] · 1354 ← see A7
   │  │  │     ├─ tap p[48] · 1 ← see A6
   │  │  │     └─ tap p[56] · 4281 ← see A5
   │  │  ├─ tap p[91] · 4589 ← see A3
   │  │  └─ tap p[87] · 3693 ← see A8
   │  └─ tap p[101] · 1 ← A11 · p[126] · sum
   │     ├─ tap p[111] · 2630 ← see A10
   │     └─ tap p[101] · 1 ← ↩ A11
   ├─ tap p[205] · 582 ← see A10
   ├─ tap p[199] · 362 ← see A9
   ├─ tap p[196] · 1591 ← see A8
   ├─ tap p[193] · 3610 ← A5 · p[60] · sum
   │  ├─ tap p[40] · 766 ← A4 · p[51] · sum
   │  │  ├─ tap p[40] · 766 ← ↩ A4
   │  │  ├─ tap p[37] · 2506 ← see A18
   │  │  └─ tap p[31] · 6604 ← see A3
   │  ├─ tap p[37] · 2506 ← see A18
   │  └─ tap p[31] · 6604 ← see A3
   └─ tap p[185] · 736 ← see A5
Branch Z13
├─ input L
├─ tap p[265] · 1728 ← see A18
├─ tap p[262] · 1936 ← see A17
├─ tap p[259] · 2696 ← see A16
├─ tap p[256] · 879 ← see A15
├─ tap p[253] · 2345 ← see A13
├─ tap p[250] · 124 ← see A13
├─ tap p[247] · 2286 ← see A10
├─ tap p[244] · 1152 ← see A9
├─ tap p[241] · 3010 ← see A8
├─ tap p[238] · 451 ← see A8
├─ tap p[235] · 3723 ← see A5
└─ tap p[230] · 1152 ← see A5
Branch A2 · p[26]
├─ tap p[19] · 440 ← ↩ A2
├─ tap p[4] · 267 ← A1 · p[14] · sum
│  ├─ tap p[4] · 267 ← ↩ A1
│  ├─ frame −1 ← Z9
│  │  └─ input R
│  └─ frame −1 ← Z4
│     └─ input L
├─ frame −1 ← see Z9
└─ frame −1 ← see Z4
Branch A7 · p[82]
├─ tap p[73] · 1354 ← ↩ A7
├─ tap p[48] · 1 ← A6 · p[69] · sum
│  ├─ tap p[48] · 1 ← ↩ A6
│  └─ tap p[56] · 4281 ← see A5
└─ tap p[56] · 4281 ← see A5
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// A six-stage tank feeds the modulated fractional delay in the second lane.
static constexpr Sweep sweep[]={
    {144,53,6,{{45,53},{76,84},{98,108},{128,134},{150,159},{173,182}}}
};
static constexpr Osc300Spec lfo={false,42,{0,371},{0,18240},-1,{},{},
                                 Envelope300::Off,0,238,false,true};
static constexpr Model movement={"300-142",nullptr,0,sweep,1,nullptr,0,nullptr,0,0,{},
                                 nullptr,0,nullptr,nullptr,&lfo};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(5,0,63,50,"RTM MID RT"), Graph, StudioRT, {
        {38, StudioMid, {}},
        {64, StudioMid, {}},
        {71, StudioBass, {}},
        {88, StudioMid, {}},
        {112, StudioMid, {}},
        {141, StudioMid, {}},
        {166, StudioMid, {}},
    }},
    {dial(2,0,9,6,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(1,0,62,5,"XOV BASS XOVER"), Graph, Normal, {
        {55, PairXoverAdd300, {}},
        {57, PairXoverGain300, {}},
        {62, PairXoverReturn300, {}},
    }},
    {dial(0,0,111,79,"SIZ SIZE"), Graph, PairSize, {}, {}, &reverbDelay},
    {dial(3,0,15,1,"TDC TREBLE DECAY"), Graph, Normal, {
        {117, TrebleHistory300, {}},
        {119, TrebleInput300, {}},
    }},
    {dial(4,0,500,22,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(6,0,99,93,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(10,0,99,68,"DIF DIFFUSION"), Graph, Diffusion, {
        {9, DiffuseHalf, {}},
        {16, DiffuseFull, {}},
        {22, DiffuseHalf, {}},
        {28, DiffuseFull, {}},
    }},
    {dial(8,0,255,109,"SHP SHAPE"), Graph, Normal, {
        {32, ShapeRise300, {}},
        {92, ShapeStep300, {}},
        {144, ShapeFall300, {}},
    }},
    {dial(7,0,255,238,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(9,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
    {dial(56,0,127,60,"AMIX Machine A mix"), Graph, Normal, {
        {281, WetByte300, {}},
        {282, WetUnity300, {}},
        {285, DryGain300, {}},
        {289, WetByte300, {}},
        {290, WetUnity300, {}},
        {303, DryGain300, {}},
    }},
    {dial(57,0,127,127,"BMIX Machine B mix"), Graph, Normal, {
        {279, WetByte300, {}},
        {280, WetUnity300, {}},
        {283, DryGain300, {}},
        {287, WetByte300, {}},
        {288, WetUnity300, {}},
        {293, DryGain300, {}},
    }},
    {dial(55,0,127,127,"OMIX Output mix"), Graph, Normal, {
        {279, WetByte300, {}},
        {280, WetUnity300, {}},
        {287, WetByte300, {}},
        {288, WetUnity300, {}},
        {297, DryGain300, {}},
        {306, DryGain300, {}},
    }},
    {dial(54,0,198,99,"FBK B to A feedback"), Graph, Normal, {
        {299, PairFeedback300, {}},
        {310, PairFeedback300, {}},
    }},
    {dial(52,0,100,51,"BAL Input balance"), Graph, CascadeInput, {}, {}, nullptr, 277},
    {dial(58,0,25,25,"LVL Input level"), Graph, CascadeInput, {}, {}, nullptr, 277},
    {dial(60,0,249,42,"RATE LFO RATE"), Graph, Rate, {}},
    {dial(24,0,959,371,"FDL FLANGE DELAY"), Graph, Flange, {}},
    {dial(25,0,959,1,"FBD L BASE DELAY"), Graph, Normal, {
        {47, PairShort300, {}, 5966},
    }},
    {dial(26,0,959,0,"FBD R BASE DELAY"), Graph, Normal, {
        {18, PairShort300, {}, 5001},
    }},
    {dial(27,0,198,62,"LFG L FLNG GAIN"), Graph, Normal, {
        {49, PairFeedback300, {}},
    }},
    {dial(28,0,198,69,"RFG R FLNG GAIN"), Graph, Normal, {
        {20, PairFeedback300, {}},
    }},
    {dial(33,0,29999,4534,"DL1 LEFT DELAY"), Graph, Normal, {
        {63, PairDelay300, {}, 1},
    }},
    {dial(34,0,198,114,"FB1 LEFT FBK"), Graph, Normal, {
        {67, PairFeedback300, {}},
    }},
    {dial(35,0,29999,2469,"DL2 RIGHT DELAY"), Graph, Normal, {
        {118, PairDelay300, {}, 0},
    }},
    {dial(36,0,198,119,"FB2 RIGHT FBK"), Graph, Normal, {
        {122, PairFeedback300, {}},
    }},
    {dial(30,0,191,71,"AP1 L AP GAIN"), Graph, Normal, {
        {74, PairAllpass300, {}, 2},
        {80, PairAllpass300, {}, -1},
        {89, PairAllpass300, {}, 2},
        {94, PairAllpass300, {}, -1},
    }},
    {dial(29,0,479,215,"APD1 L AP DELAY"), Graph, Normal, {
        {72, PairShort300, {}, 2045},
        {86, PairShort300, {}, 3074},
    }},
    {dial(32,0,191,74,"AP2 R AP GAIN"), Graph, Normal, {
        {130, PairAllpass300, {}, -2},
        {138, PairAllpass300, {}, 1},
        {145, PairAllpass300, {}, -2},
        {152, PairAllpass300, {}, 1},
    }},
    {dial(31,0,479,312,"APD2 R AP DELAY"), Graph, Normal, {
        {125, PairShort300, {}, 45},
        {142, PairShort300, {}, 1074},
    }},
    {dial(37,0,29999,3643,"DL3 L TO R DLY"), Graph, Normal, {
        {167, PairDelay300, {}, 1},
    }},
    {dial(38,0,198,131,"FB3 L TO R FBK"), Graph, Normal, {
        {169, PairFeedback300, {}},
    }},
    {dial(39,0,29999,6792,"DL4 R TO L DLY"), Graph, Normal, {
        {110, PairDelay300, {}, 0},
    }},
    {dial(40,0,198,121,"FB4 R TO L FBK"), Graph, Normal, {
        {113, PairFeedback300, {}},
    }},
    {dial(41,0,29999,183,"LDL L OUT DELAY"), Graph, Normal, {
        {175, PairDelay300, {}, 1},
        {198, PairDelay300, {}, 1},
    }},
    {dial(43,0,127,0,"LPAN L OUT PAN"), Graph, Normal, {
        {178, PanRise300, {}},
        {203, PanFall300, {}},
    }},
    {dial(42,0,29999,349,"RDL R OUT DELAY"), Graph, Normal, {
        {184, PairDelay300, {}, 0},
        {207, PairDelay300, {}, 0},
    }},
    {dial(44,0,127,127,"RPAN R OUT PAN"), Graph, Normal, {
        {186, PanRise300, {}},
        {210, PanFall300, {}},
    }},
};

static constexpr PanelSpec panel={"300-142",39,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-142","15.3 CC:REV>EKOZ",300,48000,2,318,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout300L_studio2_6_5, factory::layout300L_studio2_6_5Defaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
