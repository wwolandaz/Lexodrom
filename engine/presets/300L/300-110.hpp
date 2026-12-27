#pragma once
// 300L · 300-110 · 12.1 DM:SLOW SPIN
// Preset definition. Shared DSP code in algorithms/300L/studio1_5_5.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio1_5_5(Dsp &,uint32_t,int,int);
namespace p300_110 {

static constexpr Patch dsp{kernel_300L_studio1_5_5, "300L/studio1_5_5", R"DSP(300L · 12.1 DM:SLOW SPIN
48000 Hz · 2 inputs · 2 outputs · 278 coefficients and addresses
Stereo → input mixer → processing → L/R

Modulation and controllers
└─ Shared source → two Q8 heads
LFO · rate code 21, offsets (266,427), depths (-54000,23280).

Key    Range         Default  Panel label             Handler
   0       0 … 959      266   FDL FLANGE DELAY        Graph · Flange
   1       0 … 959       82   FBD L BASE DELAY        Graph
   2       0 … 959      248   FBD R BASE DELAY        Graph
   3       0 … 198        0   LFG L FLNG GAIN         Graph
   4       0 … 198      198   RFG R FLNG GAIN         Graph
   9       0 … 29999   4216   DL1 LEFT DELAY          Graph
  10       0 … 198      122   FB1 LEFT FBK            Graph
  11       0 … 29999   4040   DL2 RIGHT DELAY         Graph
  12       0 … 198      128   FB2 RIGHT FBK           Graph
   6       0 … 191      164   AP1 L AP GAIN           Graph
   5       0 … 479      289   APD1 L AP DELAY         Graph
   8       0 … 191      152   AP2 R AP GAIN           Graph
   7       0 … 479      368   APD2 R AP DELAY         Graph
  13       0 … 29999   1645   DL3 L TO R DLY          Graph
  14       0 … 198      117   FB3 L TO R FBK          Graph
  15       0 … 29999   1433   DL4 R TO L DLY          Graph
  16       0 … 198      125   FB4 R TO L FBK          Graph
  17       0 … 29999    201   LDL L OUT DELAY         Graph
  19       0 … 127        0   LPAN L OUT PAN          Graph · SplitPan
  18       0 … 29999    136   RDL R OUT DELAY         Graph
  20       0 … 127      127   RPAN R OUT PAN          Graph · SplitPan
  52       0 … 127        0   BAL Input balance       Graph · SplitPan
  58       0 … 25        25   LVL Input level         Graph · SplitPan
  56       0 … 127      127   MIX Effect mix          Graph
  60       0 … 249       21   RATE LFO RATE           Graph · Rate
  24       0 … 959      427   FDL FLANGE DELAY        Graph · Flange
  25       0 … 959       61   FBD L BASE DELAY        Graph
  26       0 … 959      854   FBD R BASE DELAY        Graph
  27       0 … 198      118   LFG L FLNG GAIN         Graph
  28       0 … 198      118   RFG R FLNG GAIN         Graph
  33       0 … 29999      0   DL1 LEFT DELAY          Graph
  34       0 … 198       99   FB1 LEFT FBK            Graph
  35       0 … 29999      0   DL2 RIGHT DELAY         Graph
  36       0 … 198       99   FB2 RIGHT FBK           Graph
  30       0 … 191        0   AP1 L AP GAIN           Graph
  29       0 … 479        1   APD1 L AP DELAY         Graph
  32       0 … 191        0   AP2 R AP GAIN           Graph
  31       0 … 479        0   APD2 R AP DELAY         Graph
  37       0 … 29999      0   DL3 L TO R DLY          Graph
  38       0 … 198       99   FB3 L TO R FBK          Graph
  39       0 … 29999      0   DL4 R TO L DLY          Graph
  40       0 … 198       99   FB4 R TO L FBK          Graph
  41       0 … 29999     63   LDL L OUT DELAY         Graph
  43       0 … 127      127   LPAN L OUT PAN          Graph · SplitPan
  42       0 … 29999    176   RDL R OUT DELAY         Graph
  44       0 … 127        0   RPAN R OUT PAN          Graph · SplitPan
  53       0 … 127      127   BAL Input balance       Graph · SplitPan
  59       0 … 25        25   LVL Input level         Graph · SplitPan
  57       0 … 127      127   MIX Effect mix          Graph

Signal tree at factory settings · from outputs to sources
Dual machine (DM). The first stage applies delay.
Memory writes · A = 10, B = 10. Delays are in samples.
Output L
└─ frame −1 ← Z0 · sum
   ├─ tap p[174] · 805 ← A6 · p[106] · sum
   │  ├─ tap p[98] · 5733 ← A9 · p[156] · sum
   │  │  ├─ tap p[148] · 6581 ← ↩ A6
   │  │  ├─ tap p[138] · 0 ← A2 · p[30] · sum
   │  │  │  ├─ tap p[12] · 2 ← A1 · p[4]
   │  │  │  │  └─ frame −1 ← see Z4
   │  │  │  ├─ tap p[2] · 1 ← see A1
   │  │  │  └─ tap p[18] · 249 ← see A1
   │  │  ├─ tap p[128] · 442 ← A8 · p[140] · sum
   │  │  │  ├─ tap p[128] · 442 ← ↩ A8
   │  │  │  ├─ tap p[114] · 413 ← A7 · p[120] · sum
   │  │  │  │  ├─ tap p[114] · 413 ← ↩ A7
   │  │  │  │  └─ tap p[104] · 16161 ← ↩ A9
   │  │  │  └─ tap p[104] · 16161 ← ↩ A9
   │  │  ├─ tap p[114] · 413 ← see A7
   │  │  └─ tap p[104] · 16161 ← ↩ A9
   │  ├─ tap p[88] · 0 ← A3 · p[56] · sum
   │  │  ├─ tap p[38] · 2 ← A10 · p[176]
   │  │  │  └─ frame −1 ← Z9
   │  │  │     └─ input L
   │  │  ├─ tap p[28] · 1 ← see A10
   │  │  └─ tap p[44] · 83 ← see A10
   │  ├─ tap p[78] · 363 ← A5 · p[90] · sum
   │  │  ├─ tap p[78] · 363 ← ↩ A5
   │  │  ├─ tap p[64] · 334 ← A4 · p[70] · sum
   │  │  │  ├─ tap p[64] · 334 ← ↩ A4
   │  │  │  └─ tap p[54] · 16865 ← ↩ A6
   │  │  └─ tap p[54] · 16865 ← ↩ A6
   │  ├─ tap p[64] · 334 ← see A4
   │  └─ tap p[54] · 16865 ← ↩ A6
   └─ tap p[164] · 545 ← see A9
Output R
└─ frame −1 ← Z11 · sum
   ├─ tap p[185] · 705 ← B9 · p[160] · sum
   │  ├─ tap p[139] · 0 ← B2 · p[34] · sum
   │  │  ├─ tap p[13] · 2 ← B1 · p[8]
   │  │  │  └─ frame −1 ← Z8
   │  │  │     └─ input R
   │  │  ├─ tap p[3] · 1 ← see B1
   │  │  └─ tap p[19] · 855 ← see B1
   │  └─ tap p[129] · 74 ← B8 · p[144]
   │     └─ tap p[115] · 45 ← B7 · p[124]
   │        └─ 0
   └─ tap p[155] · 253 ← B6 · p[110] · sum
      ├─ tap p[89] · 0 ← B3 · p[60] · sum
      │  ├─ tap p[39] · 2 ← B10 · p[180]
      │  │  └─ frame −1 ← Z10
      │  │     └─ input R
      │  ├─ tap p[29] · 1 ← see B10
      │  └─ tap p[45] · 62 ← see B10
      └─ tap p[79] · 75 ← B5 · p[94]
         └─ tap p[65] · 46 ← B4 · p[74]
            └─ 0
Branch Z4
└─ input L
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Osc300Spec lfo={false,21,{266,427},{-54000,23280}};

static constexpr Model movement={"300-110",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,&lfo};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,0,959,266,"FDL FLANGE DELAY"), Graph, Flange, {}},
    {dial(1,0,959,82,"FBD L BASE DELAY"), Graph, Normal, {
        {44, PairShort300, {}, 5966},
    }},
    {dial(2,0,959,248,"FBD R BASE DELAY"), Graph, Normal, {
        {18, PairShort300, {}, 5001},
    }},
    {dial(3,0,198,0,"LFG L FLNG GAIN"), Graph, Normal, {
        {46, PairFeedback300, {}},
    }},
    {dial(4,0,198,198,"RFG R FLNG GAIN"), Graph, Normal, {
        {20, PairFeedback300, {}},
    }},
    {dial(9,0,29999,4216,"DL1 LEFT DELAY"), Graph, Normal, {
        {54, PairDelay300, {}, 1},
    }},
    {dial(10,0,198,122,"FB1 LEFT FBK"), Graph, Normal, {
        {58, PairFeedback300, {}},
    }},
    {dial(11,0,29999,4040,"DL2 RIGHT DELAY"), Graph, Normal, {
        {104, PairDelay300, {}, 0},
    }},
    {dial(12,0,198,128,"FB2 RIGHT FBK"), Graph, Normal, {
        {108, PairFeedback300, {}},
    }},
    {dial(6,0,191,164,"AP1 L AP GAIN"), Graph, Normal, {
        {66, PairAllpass300, {}, 2},
        {72, PairAllpass300, {}, -1},
        {80, PairAllpass300, {}, 2},
        {84, PairAllpass300, {}, -1},
    }},
    {dial(5,0,479,289,"APD1 L AP DELAY"), Graph, Normal, {
        {64, PairShort300, {}, 2045},
        {78, PairShort300, {}, 3074},
    }},
    {dial(8,0,191,152,"AP2 R AP GAIN"), Graph, Normal, {
        {116, PairAllpass300, {}, -2},
        {122, PairAllpass300, {}, 1},
        {130, PairAllpass300, {}, -2},
        {134, PairAllpass300, {}, 1},
    }},
    {dial(7,0,479,368,"APD2 R AP DELAY"), Graph, Normal, {
        {114, PairShort300, {}, 45},
        {128, PairShort300, {}, 1074},
    }},
    {dial(13,0,29999,1645,"DL3 L TO R DLY"), Graph, Normal, {
        {148, PairDelay300, {}, 1},
    }},
    {dial(14,0,198,117,"FB3 L TO R FBK"), Graph, Normal, {
        {150, PairFeedback300, {}},
    }},
    {dial(15,0,29999,1433,"DL4 R TO L DLY"), Graph, Normal, {
        {98, PairDelay300, {}, 0},
    }},
    {dial(16,0,198,125,"FB4 R TO L FBK"), Graph, Normal, {
        {100, PairFeedback300, {}},
    }},
    {dial(17,0,29999,201,"LDL L OUT DELAY"), Graph, Normal, {
        {154, PairDelay300, {}, 1},
        {174, PairDelay300, {}, 1},
    }},
    {dial(19,0,127,0,"LPAN L OUT PAN"), Graph, SplitPan, {}},
    {dial(18,0,29999,136,"RDL R OUT DELAY"), Graph, Normal, {
        {164, PairDelay300, {}, 0},
        {184, PairDelay300, {}, 0},
    }},
    {dial(20,0,127,127,"RPAN R OUT PAN"), Graph, SplitPan, {}},
    {dial(52,0,127,0,"BAL Input balance"), Graph, SplitPan, {}},
    {dial(58,0,25,25,"LVL Input level"), Graph, SplitPan, {}},
    {dial(56,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {262, DryByte300, {}},
        {263, DryUnity300, {}},
        {268, WetGain300, {}},
    }},
    {dial(60,0,249,21,"RATE LFO RATE"), Graph, Rate, {}},
    {dial(24,0,959,427,"FDL FLANGE DELAY"), Graph, Flange, {}},
    {dial(25,0,959,61,"FBD L BASE DELAY"), Graph, Normal, {
        {45, PairShort300, {}, 5966},
    }},
    {dial(26,0,959,854,"FBD R BASE DELAY"), Graph, Normal, {
        {19, PairShort300, {}, 5001},
    }},
    {dial(27,0,198,118,"LFG L FLNG GAIN"), Graph, Normal, {
        {48, PairFeedback300, {}},
    }},
    {dial(28,0,198,118,"RFG R FLNG GAIN"), Graph, Normal, {
        {22, PairFeedback300, {}},
    }},
    {dial(33,0,29999,0,"DL1 LEFT DELAY"), Graph, Normal, {
        {55, PairDelay300, {}, 1},
    }},
    {dial(34,0,198,99,"FB1 LEFT FBK"), Graph, Normal, {
        {62, PairFeedback300, {}},
    }},
    {dial(35,0,29999,0,"DL2 RIGHT DELAY"), Graph, Normal, {
        {105, PairDelay300, {}, 0},
    }},
    {dial(36,0,198,99,"FB2 RIGHT FBK"), Graph, Normal, {
        {112, PairFeedback300, {}},
    }},
    {dial(30,0,191,0,"AP1 L AP GAIN"), Graph, Normal, {
        {68, PairAllpass300, {}, 2},
        {76, PairAllpass300, {}, -1},
        {82, PairAllpass300, {}, 2},
        {86, PairAllpass300, {}, -1},
    }},
    {dial(29,0,479,1,"APD1 L AP DELAY"), Graph, Normal, {
        {65, PairShort300, {}, 2045},
        {79, PairShort300, {}, 3074},
    }},
    {dial(32,0,191,0,"AP2 R AP GAIN"), Graph, Normal, {
        {118, PairAllpass300, {}, -2},
        {126, PairAllpass300, {}, 1},
        {132, PairAllpass300, {}, -2},
        {136, PairAllpass300, {}, 1},
    }},
    {dial(31,0,479,0,"APD2 R AP DELAY"), Graph, Normal, {
        {115, PairShort300, {}, 45},
        {129, PairShort300, {}, 1074},
    }},
    {dial(37,0,29999,0,"DL3 L TO R DLY"), Graph, Normal, {
        {149, PairDelay300, {}, 1},
    }},
    {dial(38,0,198,99,"FB3 L TO R FBK"), Graph, Normal, {
        {152, PairFeedback300, {}},
    }},
    {dial(39,0,29999,0,"DL4 R TO L DLY"), Graph, Normal, {
        {99, PairDelay300, {}, 0},
    }},
    {dial(40,0,198,99,"FB4 R TO L FBK"), Graph, Normal, {
        {102, PairFeedback300, {}},
    }},
    {dial(41,0,29999,63,"LDL L OUT DELAY"), Graph, Normal, {
        {155, PairDelay300, {}, 1},
        {175, PairDelay300, {}, 1},
    }},
    {dial(43,0,127,127,"LPAN L OUT PAN"), Graph, SplitPan, {}},
    {dial(42,0,29999,176,"RDL R OUT DELAY"), Graph, Normal, {
        {165, PairDelay300, {}, 0},
        {185, PairDelay300, {}, 0},
    }},
    {dial(44,0,127,0,"RPAN R OUT PAN"), Graph, SplitPan, {}},
    {dial(53,0,127,127,"BAL Input balance"), Graph, SplitPan, {}},
    {dial(59,0,25,25,"LVL Input level"), Graph, SplitPan, {}},
    {dial(57,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {264, DryByte300, {}},
        {265, DryUnity300, {}},
        {270, WetGain300, {}},
    }},
};

static constexpr PanelSpec panel={"300-110",49,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-110","12.1 DM:SLOW SPIN",300,48000,2,278,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout300L_studio1_5_5, factory::layout300L_studio1_5_5Defaults, {
    {242, 1}, {243, 1}, {266, 3}, {267, 3},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
