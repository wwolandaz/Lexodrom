#pragma once
// 300L · 300-126 · 13.7 CC:DLY>REV
// Preset definition. Shared DSP code in algorithms/300L/studio2_5_6.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio2_5_6(Dsp &,uint32_t,int,int);
namespace p300_126 {

static constexpr Patch dsp{kernel_300L_studio2_5_6, "300L/studio2_5_6", R"DSP(300L · 13.7 CC:DLY>REV
48000 Hz · 2 inputs · 2 outputs · 318 coefficients and addresses
Stereo → input mixer → processing → L/R

Modulation and controllers
└─ Stepped tap updates
Sweeps · 1.
Startup events · 5.

Key    Range         Default  Panel label             Handler
   0       0 … 959        0   FDL FLANGE DELAY        Graph · FlangeDelay
   1       0 … 959        0   FBD L BASE DELAY        Graph
   2       0 … 959        0   FBD R BASE DELAY        Graph
   3       0 … 198       99   LFG L FLNG GAIN         Graph
   4       0 … 198       99   RFG R FLNG GAIN         Graph
   9       0 … 29999    445   DL1 LEFT DELAY          Graph
  10       0 … 198      110   FB1 LEFT FBK            Graph
  11       0 … 29999    633   DL2 RIGHT DELAY         Graph
  12       0 … 198      111   FB2 RIGHT FBK           Graph
   6       0 … 191        0   AP1 L AP GAIN           Graph
   5       0 … 479        0   APD1 L AP DELAY         Graph
   8       0 … 191        0   AP2 R AP GAIN           Graph
   7       0 … 479        0   APD2 R AP DELAY         Graph
  13       0 … 29999      0   DL3 L TO R DLY          Graph
  14       0 … 198       99   FB3 L TO R FBK          Graph
  15       0 … 29999      0   DL4 R TO L DLY          Graph
  16       0 … 198       99   FB4 R TO L FBK          Graph
  17       0 … 29999    681   LDL L OUT DELAY         Graph
  19       0 … 127        0   LPAN L OUT PAN          Graph
  18       0 … 29999    681   RDL R OUT DELAY         Graph
  20       0 … 127      127   RPAN R OUT PAN          Graph
  56       0 … 127       65   AMIX Machine A mix      Graph
  57       0 … 127      127   BMIX Machine B mix      Graph
  55       0 … 127      127   OMIX Output mix         Graph
  54       0 … 198       99   FBK B to A feedback     Graph
  52       0 … 100       51   BAL Input balance       Graph · CascadeInput
  58       0 … 25        25   LVL Input level         Graph · CascadeInput
  29       0 … 63        43   RTM MID RT              Graph · StudioRT
  26       0 … 9          6   BAS BASS RT             Graph · PairBass
  25       0 … 62        11   XOV BASS XOVER          Graph
  24       0 … 111       14   SIZ SIZE                Graph · PairSize
  27       0 … 15         6   TDC TREBLE DECAY        Graph
  28       0 … 500       11   PDLY PRE DELAY          Graph · PairRoomControl
  30       0 … 99        98   RAN RANDOMNESS          Graph · PairRandomness300
  34       0 … 99        66   DIF DIFFUSION           Graph · Diffusion
  32       0 … 255       20   SHP SHAPE               Graph
  31       0 … 255      189   SPR SPREAD              Graph · PairRoomControl
  33       0 … 1          0   LINK SIZE LINK          Graph · PairRoomControl

Signal tree at factory settings · from outputs to sources
Cascade (CC). The first stage applies delay.
Memory writes · A = 10, B = 18. Delays are in samples.
Output L
├─ tap p[266] · 546 ← B18 · p[189] · sum
│  ├─ tap p[170] · 802 ← B17 · p[181] · sum
│  │  ├─ tap p[170] · 802 ← ↩ B17
│  │  └─ tap p[166] · 1170 ← B16 · p[172] · sum
│  │     ├─ tap p[147] · 424 ← B15 · p[161] · sum
│  │     │  ├─ tap p[147] · 424 ← ↩ B15
│  │     │  ├─ tap p[145] · 1057 ← B3 · p[44] · sum
│  │     │  │  ├─ tap p[21] · 139 ← see B2
│  │     │  │  ├─ tap p[8] · 84 ← see B1
│  │     │  │  ├─ frame −1 ← see Z9
│  │     │  │  └─ frame −1 ← see Z8
│  │     │  └─ tap p[141] · 1603 ← B13 · p[150] · sum
│  │     │     ├─ tap p[125] · 505 ← see B12
│  │     │     ├─ tap p[113] · 830 ← see B10
│  │     │     └─ tap p[105] · 1 ← see B11
│  │     ├─ tap p[145] · 1057 ← see B3
│  │     └─ tap p[141] · 1603 ← see B13
│  └─ tap p[166] · 1170 ← see B16
├─ tap p[263] · 611 ← see B17
├─ tap p[260] · 851 ← see B16
├─ tap p[257] · 277 ← see B15
├─ tap p[254] · 740 ← see B13
├─ tap p[251] · 39 ← see B13
├─ tap p[248] · 722 ← B10 · p[116] · sum
│  ├─ tap p[95] · 535 ← B9 · p[107] · sum
│  │  ├─ tap p[95] · 535 ← ↩ B9
│  │  ├─ tap p[91] · 1671 ← see B3
│  │  └─ tap p[89] · 1166 ← B8 · p[97] · sum
│  │     ├─ tap p[75] · 427 ← B7 · p[83] · sum
│  │     │  ├─ tap p[75] · 427 ← ↩ B7
│  │     │  ├─ tap p[50] · 1 ← B6 · p[70] · sum
│  │     │  │  ├─ tap p[50] · 1 ← ↩ B6
│  │     │  │  └─ tap p[58] · 1352 ← see B5
│  │     │  └─ tap p[58] · 1352 ← B5 · p[61] · sum
│  │     │     ├─ tap p[42] · 242 ← see B4
│  │     │     ├─ tap p[38] · 791 ← see B18
│  │     │     └─ tap p[35] · 2171 ← see B3
│  │     ├─ tap p[50] · 1 ← see B6
│  │     └─ tap p[58] · 1352 ← see B5
│  ├─ tap p[91] · 1671 ← see B3
│  └─ tap p[89] · 1166 ← see B8
├─ tap p[245] · 364 ← see B9
├─ tap p[242] · 951 ← see B8
├─ tap p[239] · 143 ← see B8
├─ tap p[236] · 1175 ← see B5
└─ tap p[231] · 363 ← see B5
Output R
├─ tap p[228] · 88 ← see B18
├─ tap p[225] · 393 ← see B17
├─ tap p[222] · 540 ← see B16
├─ tap p[219] · 43 ← see B16
├─ tap p[216] · 1085 ← see B13
├─ tap p[213] · 572 ← see B13
├─ tap p[210] · 111 ← B12 · p[136] · sum
│  ├─ tap p[125] · 505 ← ↩ B12
│  ├─ tap p[113] · 830 ← see B10
│  └─ tap p[105] · 1 ← B11 · p[128] · sum
│     ├─ tap p[113] · 830 ← see B10
│     └─ tap p[105] · 1 ← ↩ B11
├─ tap p[206] · 183 ← see B10
├─ tap p[203] · 115 ← see B9
├─ tap p[197] · 503 ← see B8
├─ tap p[194] · 1140 ← see B5
└─ tap p[187] · 232 ← see B5
Branch B2 · p[27]
├─ tap p[21] · 139 ← ↩ B2
├─ tap p[8] · 84 ← B1 · p[15] · sum
│  ├─ tap p[8] · 84 ← ↩ B1
│  ├─ frame −1 ← Z9
│  │  └─ frame −1 ← Z12
│  │     └─ frame −1 ← Z14 · sum
│  │        ├─ input R
│  │        └─ tap p[180] · 2725 ← A9 · p[176] · sum
│  │           ├─ tap p[154] · 0 ← see A2
│  │           └─ tap p[140] · 74 ← see A8
│  └─ frame −1 ← Z8
│     └─ frame −1 ← Z11
│        └─ frame −1 ← Z13 · sum
│           ├─ input L
│           └─ tap p[196] · 2725 ← A6 · p[119] · sum
│              ├─ tap p[96] · 0 ← see A3
│              └─ tap p[82] · 74 ← see A5
├─ frame −1 ← see Z9
└─ frame −1 ← see Z8
Branch B4 · p[51]
├─ tap p[42] · 242 ← ↩ B4
├─ tap p[38] · 791 ← see B18
└─ tap p[35] · 2171 ← see B3
Branch A2 · p[31]
├─ tap p[9] · 2 ← A1 · p[4]
│  └─ frame −1 ← Z4
│     └─ input R
└─ tap p[2] · 1 ← see A1
Branch A8 · p[157]
└─ tap p[124] · 45 ← A7 · p[132]
   └─ tap p[115] · 2533 ← see A9
Branch A3 · p[64]
├─ tap p[37] · 2 ← A10 · p[199]
│  └─ frame −1 ← Z10
│     └─ input L
└─ tap p[26] · 1 ← see A10
Branch A5 · p[101]
└─ tap p[69] · 45 ← A4 · p[78]
   └─ tap p[60] · 1781 ← see A6
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Sweep sweep[]={
{144,17,6,{{46,53},{76,85},{99,109},{130,138},{152,163},{174,183}}}
};

static constexpr Start start[]={
{2,3,5002},
{9,3,5001},
{24,1,0},
{26,2,5968},
{55,1,128}
};

static constexpr Model movement={"300-126",nullptr,0,sweep,1,start,5,nullptr,0,0,{}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,0,959,0,"FDL FLANGE DELAY"), Graph, FlangeDelay, {
        {2, Tap, {}},{9, Tap, {}},{24, Tap, {}},{26, Tap, {}},{37, Tap, {}},{55, Tap, {}}
    }},
    {dial(1,0,959,0,"FBD L BASE DELAY"), Graph, Normal, {
        {43, PairShort300, {}, 5966},
    }},
    {dial(2,0,959,0,"FBD R BASE DELAY"), Graph, Normal, {
        {14, PairShort300, {}, 5001},
    }},
    {dial(3,0,198,99,"LFG L FLNG GAIN"), Graph, Normal, {
        {48, PairFeedback300, {}},
    }},
    {dial(4,0,198,99,"RFG R FLNG GAIN"), Graph, Normal, {
        {19, PairFeedback300, {}},
    }},
    {dial(9,0,29999,445,"DL1 LEFT DELAY"), Graph, Normal, {
        {60, PairDelay300, {}, 1},
    }},
    {dial(10,0,198,110,"FB1 LEFT FBK"), Graph, Normal, {
        {66, PairFeedback300, {}},
    }},
    {dial(11,0,29999,633,"DL2 RIGHT DELAY"), Graph, Normal, {
        {115, PairDelay300, {}, 0},
    }},
    {dial(12,0,198,111,"FB2 RIGHT FBK"), Graph, Normal, {
        {121, PairFeedback300, {}},
    }},
    {dial(6,0,191,0,"AP1 L AP GAIN"), Graph, Normal, {
        {73, PairAllpass300, {}, 2},
        {80, PairAllpass300, {}, -1},
        {87, PairAllpass300, {}, 2},
        {93, PairAllpass300, {}, -1},
    }},
    {dial(5,0,479,0,"APD1 L AP DELAY"), Graph, Normal, {
        {69, PairShort300, {}, 2045},
        {82, PairShort300, {}, 3074},
    }},
    {dial(8,0,191,0,"AP2 R AP GAIN"), Graph, Normal, {
        {126, PairAllpass300, {}, -2},
        {134, PairAllpass300, {}, 1},
        {143, PairAllpass300, {}, -2},
        {148, PairAllpass300, {}, 1},
    }},
    {dial(7,0,479,0,"APD2 R AP DELAY"), Graph, Normal, {
        {124, PairShort300, {}, 45},
        {140, PairShort300, {}, 1074},
    }},
    {dial(13,0,29999,0,"DL3 L TO R DLY"), Graph, Normal, {
        {165, PairDelay300, {}, 1},
    }},
    {dial(14,0,198,99,"FB3 L TO R FBK"), Graph, Normal, {
        {168, PairFeedback300, {}},
    }},
    {dial(15,0,29999,0,"DL4 R TO L DLY"), Graph, Normal, {
        {106, PairDelay300, {}, 0},
    }},
    {dial(16,0,198,99,"FB4 R TO L FBK"), Graph, Normal, {
        {111, PairFeedback300, {}},
    }},
    {dial(17,0,29999,681,"LDL L OUT DELAY"), Graph, Normal, {
        {171, PairDelay300, {}, 1},
        {196, PairDelay300, {}, 1},
    }},
    {dial(19,0,127,0,"LPAN L OUT PAN"), Graph, Normal, {
        {178, PanRise300, {}},
        {201, PanFall300, {}},
    }},
    {dial(18,0,29999,681,"RDL R OUT DELAY"), Graph, Normal, {
        {180, PairDelay300, {}, 0},
        {205, PairDelay300, {}, 0},
    }},
    {dial(20,0,127,127,"RPAN R OUT PAN"), Graph, Normal, {
        {185, PanRise300, {}},
        {208, PanFall300, {}},
    }},
    {dial(56,0,127,65,"AMIX Machine A mix"), Graph, Normal, {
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
    {dial(29,0,63,43,"RTM MID RT"), Graph, StudioRT, {
        {39, StudioMid, {}},
        {68, StudioMid, {}},
        {72, StudioBass, {}},
        {90, StudioMid, {}},
        {114, StudioMid, {}},
        {142, StudioMid, {}},
        {167, StudioMid, {}},
    }},
    {dial(26,0,9,6,"BAS BASS RT"), Graph, PairBass, {}},
    {dial(25,0,62,11,"XOV BASS XOVER"), Graph, Normal, {
        {57, PairXoverAdd300, {}},
        {59, PairXoverGain300, {}},
        {63, PairXoverReturn300, {}},
    }},
    {dial(24,0,111,14,"SIZ SIZE"), Graph, PairSize, {}, {}, &delayReverb},
    {dial(27,0,15,6,"TDC TREBLE DECAY"), Graph, Normal, {
        {118, TrebleHistory300, {}},
        {123, TrebleInput300, {}},
    }},
    {dial(28,0,500,11,"PDLY PRE DELAY"), Graph, PairRoomControl, {}},
    {dial(30,0,99,98,"RAN RANDOMNESS"), Graph, PairRandomness300, {}},
    {dial(34,0,99,66,"DIF DIFFUSION"), Graph, Diffusion, {
        {10, DiffuseHalf, {}},
        {17, DiffuseFull, {}},
        {22, DiffuseHalf, {}},
        {29, DiffuseFull, {}},
    }},
    {dial(32,0,255,20,"SHP SHAPE"), Graph, Normal, {
        {36, ShapeRise300, {}},
        {92, ShapeStep300, {}},
        {146, ShapeFall300, {}},
    }},
    {dial(31,0,255,189,"SPR SPREAD"), Graph, PairRoomControl, {}},
    {dial(33,0,1,0,"LINK SIZE LINK"), Graph, PairRoomControl, {}},
};

static constexpr PanelSpec panel={"300-126",38,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-126","13.7 CC:DLY>REV",300,48000,2,318,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout300L_studio2_5_6, {}, {
    {2, 5001}, {9, 5002}, {24, -1}, {26, 5966}, {37, 5967}, {46, 72},
    {53, -144}, {55, -1}, {76, 72}, {85, -144}, {99, 72}, {109, -144},
    {130, 72}, {138, -144}, {152, 72}, {163, -144}, {174, 72}, {183, -144},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
