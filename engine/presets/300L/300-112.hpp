#pragma once
// 300L · 300-112 · 12.3 DM:X-TRAFFIC
// Preset definition. Shared DSP code in algorithms/300L/studio1_5_5.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_300L_studio1_5_5(Dsp &,uint32_t,int,int);
namespace p300_112 {

static constexpr Patch dsp{kernel_300L_studio1_5_5, "300L/studio1_5_5", R"DSP(300L · 12.3 DM:X-TRAFFIC
48000 Hz · 2 inputs · 2 outputs · 278 coefficients and addresses
Stereo → input mixer → processing → L/R

Modulation and controllers
└─ Shared source → two Q8 heads
LFO · rate code 3, offsets (371,78), depths (18240,184080).

Key    Range         Default  Panel label             Handler
   0       0 … 959      371   FDL FLANGE DELAY        Graph · Flange
   1       0 … 959        1   FBD L BASE DELAY        Graph
   2       0 … 959        0   FBD R BASE DELAY        Graph
   3       0 … 198       62   LFG L FLNG GAIN         Graph
   4       0 … 198       69   RFG R FLNG GAIN         Graph
   9       0 … 29999   4534   DL1 LEFT DELAY          Graph
  10       0 … 198      114   FB1 LEFT FBK            Graph
  11       0 … 29999   2469   DL2 RIGHT DELAY         Graph
  12       0 … 198      119   FB2 RIGHT FBK           Graph
   6       0 … 191       71   AP1 L AP GAIN           Graph
   5       0 … 479      215   APD1 L AP DELAY         Graph
   8       0 … 191       74   AP2 R AP GAIN           Graph
   7       0 … 479      312   APD2 R AP DELAY         Graph
  13       0 … 29999   3643   DL3 L TO R DLY          Graph
  14       0 … 198      131   FB3 L TO R FBK          Graph
  15       0 … 29999   6792   DL4 R TO L DLY          Graph
  16       0 … 198      121   FB4 R TO L FBK          Graph
  17       0 … 29999    183   LDL L OUT DELAY         Graph
  19       0 … 127        0   LPAN L OUT PAN          Graph · SplitPan
  18       0 … 29999    349   RDL R OUT DELAY         Graph
  20       0 … 127      127   RPAN R OUT PAN          Graph · SplitPan
  52       0 … 127        0   BAL Input balance       Graph · SplitPan
  58       0 … 25        25   LVL Input level         Graph · SplitPan
  56       0 … 127      127   MIX Effect mix          Graph
  60       0 … 249        3   RATE LFO RATE           Graph · Rate
  24       0 … 959       78   FDL FLANGE DELAY        Graph · Flange
  25       0 … 959      255   FBD L BASE DELAY        Graph
  26       0 … 959      188   FBD R BASE DELAY        Graph
  27       0 … 198       71   LFG L FLNG GAIN         Graph
  28       0 … 198      127   RFG R FLNG GAIN         Graph
  33       0 … 29999    880   DL1 LEFT DELAY          Graph
  34       0 … 198      121   FB1 LEFT FBK            Graph
  35       0 … 29999    316   DL2 RIGHT DELAY         Graph
  36       0 … 198       79   FB2 RIGHT FBK           Graph
  30       0 … 191       47   AP1 L AP GAIN           Graph
  29       0 … 479      450   APD1 L AP DELAY         Graph
  32       0 … 191       36   AP2 R AP GAIN           Graph
  31       0 … 479      245   APD2 R AP DELAY         Graph
  37       0 … 29999    901   DL3 L TO R DLY          Graph
  38       0 … 198      139   FB3 L TO R FBK          Graph
  39       0 … 29999    617   DL4 R TO L DLY          Graph
  40       0 … 198       69   FB4 R TO L FBK          Graph
  41       0 … 29999   2839   LDL L OUT DELAY         Graph
  43       0 … 127        0   LPAN L OUT PAN          Graph · SplitPan
  42       0 … 29999   2848   RDL R OUT DELAY         Graph
  44       0 … 127      127   RPAN R OUT PAN          Graph · SplitPan
  53       0 … 127      127   BAL Input balance       Graph · SplitPan
  59       0 … 25        25   LVL Input level         Graph · SplitPan
  57       0 … 127      127   MIX Effect mix          Graph

Signal tree at factory settings · from outputs to sources
Dual machine (DM). The first stage applies delay.
Memory writes · A = 10, B = 10. Delays are in samples.
Output L
└─ frame −1 ← Z0 · sum
   ├─ tap p[174] · 733 ← A6 · p[106] · sum
   │  ├─ tap p[98] · 27169 ← A9 · p[156] · sum
   │  │  ├─ tap p[148] · 14573 ← ↩ A6
   │  │  ├─ tap p[138] · 0 ← A2 · p[30] · sum
   │  │  │  ├─ tap p[12] · 2 ← A1 · p[4]
   │  │  │  │  └─ frame −1 ← see Z4
   │  │  │  ├─ tap p[2] · 1 ← see A1
   │  │  │  └─ tap p[18] · 1 ← see A1
   │  │  ├─ tap p[128] · 386 ← A8 · p[140] · sum
   │  │  │  ├─ tap p[128] · 386 ← ↩ A8
   │  │  │  ├─ tap p[114] · 357 ← A7 · p[120] · sum
   │  │  │  │  ├─ tap p[114] · 357 ← ↩ A7
   │  │  │  │  └─ tap p[104] · 9877 ← ↩ A9
   │  │  │  └─ tap p[104] · 9877 ← ↩ A9
   │  │  ├─ tap p[114] · 357 ← see A7
   │  │  └─ tap p[104] · 9877 ← ↩ A9
   │  ├─ tap p[88] · 0 ← A3 · p[56] · sum
   │  │  ├─ tap p[38] · 2 ← A10 · p[176]
   │  │  │  └─ frame −1 ← Z9
   │  │  │     └─ input L
   │  │  ├─ tap p[28] · 1 ← see A10
   │  │  └─ tap p[44] · 2 ← see A10
   │  ├─ tap p[78] · 289 ← A5 · p[90] · sum
   │  │  ├─ tap p[78] · 289 ← ↩ A5
   │  │  ├─ tap p[64] · 260 ← A4 · p[70] · sum
   │  │  │  ├─ tap p[64] · 260 ← ↩ A4
   │  │  │  └─ tap p[54] · 18137 ← ↩ A6
   │  │  └─ tap p[54] · 18137 ← ↩ A6
   │  ├─ tap p[64] · 260 ← see A4
   │  └─ tap p[54] · 18137 ← ↩ A6
   └─ tap p[164] · 1397 ← see A9
Output R
└─ frame −1 ← Z11 · sum
   ├─ tap p[175] · 11357 ← B6 · p[110] · sum
   │  ├─ tap p[99] · 2469 ← B9 · p[160] · sum
   │  │  ├─ tap p[149] · 3605 ← ↩ B6
   │  │  ├─ tap p[139] · 0 ← B2 · p[34] · sum
   │  │  │  ├─ tap p[13] · 2 ← B1 · p[8]
   │  │  │  │  └─ frame −1 ← see Z8
   │  │  │  ├─ tap p[3] · 1 ← see B1
   │  │  │  └─ tap p[19] · 189 ← see B1
   │  │  ├─ tap p[129] · 319 ← B8 · p[144] · sum
   │  │  │  ├─ tap p[129] · 319 ← ↩ B8
   │  │  │  ├─ tap p[115] · 290 ← B7 · p[124] · sum
   │  │  │  │  ├─ tap p[115] · 290 ← ↩ B7
   │  │  │  │  └─ tap p[105] · 1265 ← ↩ B9
   │  │  │  └─ tap p[105] · 1265 ← ↩ B9
   │  │  ├─ tap p[115] · 290 ← see B7
   │  │  └─ tap p[105] · 1265 ← ↩ B9
   │  ├─ tap p[89] · 0 ← B3 · p[60] · sum
   │  │  ├─ tap p[39] · 2 ← B10 · p[180]
   │  │  │  └─ frame −1 ← Z10
   │  │  │     └─ input R
   │  │  ├─ tap p[29] · 1 ← see B10
   │  │  └─ tap p[45] · 256 ← see B10
   │  ├─ tap p[79] · 524 ← B5 · p[94] · sum
   │  │  ├─ tap p[79] · 524 ← ↩ B5
   │  │  ├─ tap p[65] · 495 ← B4 · p[74] · sum
   │  │  │  ├─ tap p[65] · 495 ← ↩ B4
   │  │  │  └─ tap p[55] · 3521 ← ↩ B6
   │  │  └─ tap p[55] · 3521 ← ↩ B6
   │  ├─ tap p[65] · 495 ← see B4
   │  └─ tap p[55] · 3521 ← ↩ B6
   └─ tap p[165] · 11393 ← see B9
Branch Z4
└─ input L
Branch Z8
└─ input R
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Osc300Spec lfo={false,3,{371,78},{18240,184080},52,{0,127},{32512,-32512}};
static constexpr Model movement={"300-112",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,&lfo};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,0,959,371,"FDL FLANGE DELAY"), Graph, Flange, {}},
    {dial(1,0,959,1,"FBD L BASE DELAY"), Graph, Normal, {
        {44, PairShort300, {}, 5966},
    }},
    {dial(2,0,959,0,"FBD R BASE DELAY"), Graph, Normal, {
        {18, PairShort300, {}, 5001},
    }},
    {dial(3,0,198,62,"LFG L FLNG GAIN"), Graph, Normal, {
        {46, PairFeedback300, {}},
    }},
    {dial(4,0,198,69,"RFG R FLNG GAIN"), Graph, Normal, {
        {20, PairFeedback300, {}},
    }},
    {dial(9,0,29999,4534,"DL1 LEFT DELAY"), Graph, Normal, {
        {54, PairDelay300, {}, 1},
    }},
    {dial(10,0,198,114,"FB1 LEFT FBK"), Graph, Normal, {
        {58, PairFeedback300, {}},
    }},
    {dial(11,0,29999,2469,"DL2 RIGHT DELAY"), Graph, Normal, {
        {104, PairDelay300, {}, 0},
    }},
    {dial(12,0,198,119,"FB2 RIGHT FBK"), Graph, Normal, {
        {108, PairFeedback300, {}},
    }},
    {dial(6,0,191,71,"AP1 L AP GAIN"), Graph, Normal, {
        {66, PairAllpass300, {}, 2},
        {72, PairAllpass300, {}, -1},
        {80, PairAllpass300, {}, 2},
        {84, PairAllpass300, {}, -1},
    }},
    {dial(5,0,479,215,"APD1 L AP DELAY"), Graph, Normal, {
        {64, PairShort300, {}, 2045},
        {78, PairShort300, {}, 3074},
    }},
    {dial(8,0,191,74,"AP2 R AP GAIN"), Graph, Normal, {
        {116, PairAllpass300, {}, -2},
        {122, PairAllpass300, {}, 1},
        {130, PairAllpass300, {}, -2},
        {134, PairAllpass300, {}, 1},
    }},
    {dial(7,0,479,312,"APD2 R AP DELAY"), Graph, Normal, {
        {114, PairShort300, {}, 45},
        {128, PairShort300, {}, 1074},
    }},
    {dial(13,0,29999,3643,"DL3 L TO R DLY"), Graph, Normal, {
        {148, PairDelay300, {}, 1},
    }},
    {dial(14,0,198,131,"FB3 L TO R FBK"), Graph, Normal, {
        {150, PairFeedback300, {}},
    }},
    {dial(15,0,29999,6792,"DL4 R TO L DLY"), Graph, Normal, {
        {98, PairDelay300, {}, 0},
    }},
    {dial(16,0,198,121,"FB4 R TO L FBK"), Graph, Normal, {
        {100, PairFeedback300, {}},
    }},
    {dial(17,0,29999,183,"LDL L OUT DELAY"), Graph, Normal, {
        {154, PairDelay300, {}, 1},
        {174, PairDelay300, {}, 1},
    }},
    {dial(19,0,127,0,"LPAN L OUT PAN"), Graph, SplitPan, {}},
    {dial(18,0,29999,349,"RDL R OUT DELAY"), Graph, Normal, {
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
    {dial(60,0,249,3,"RATE LFO RATE"), Graph, Rate, {}},
    {dial(24,0,959,78,"FDL FLANGE DELAY"), Graph, Flange, {}},
    {dial(25,0,959,255,"FBD L BASE DELAY"), Graph, Normal, {
        {45, PairShort300, {}, 5966},
    }},
    {dial(26,0,959,188,"FBD R BASE DELAY"), Graph, Normal, {
        {19, PairShort300, {}, 5001},
    }},
    {dial(27,0,198,71,"LFG L FLNG GAIN"), Graph, Normal, {
        {48, PairFeedback300, {}},
    }},
    {dial(28,0,198,127,"RFG R FLNG GAIN"), Graph, Normal, {
        {22, PairFeedback300, {}},
    }},
    {dial(33,0,29999,880,"DL1 LEFT DELAY"), Graph, Normal, {
        {55, PairDelay300, {}, 1},
    }},
    {dial(34,0,198,121,"FB1 LEFT FBK"), Graph, Normal, {
        {62, PairFeedback300, {}},
    }},
    {dial(35,0,29999,316,"DL2 RIGHT DELAY"), Graph, Normal, {
        {105, PairDelay300, {}, 0},
    }},
    {dial(36,0,198,79,"FB2 RIGHT FBK"), Graph, Normal, {
        {112, PairFeedback300, {}},
    }},
    {dial(30,0,191,47,"AP1 L AP GAIN"), Graph, Normal, {
        {68, PairAllpass300, {}, 2},
        {76, PairAllpass300, {}, -1},
        {82, PairAllpass300, {}, 2},
        {86, PairAllpass300, {}, -1},
    }},
    {dial(29,0,479,450,"APD1 L AP DELAY"), Graph, Normal, {
        {65, PairShort300, {}, 2045},
        {79, PairShort300, {}, 3074},
    }},
    {dial(32,0,191,36,"AP2 R AP GAIN"), Graph, Normal, {
        {118, PairAllpass300, {}, -2},
        {126, PairAllpass300, {}, 1},
        {132, PairAllpass300, {}, -2},
        {136, PairAllpass300, {}, 1},
    }},
    {dial(31,0,479,245,"APD2 R AP DELAY"), Graph, Normal, {
        {115, PairShort300, {}, 45},
        {129, PairShort300, {}, 1074},
    }},
    {dial(37,0,29999,901,"DL3 L TO R DLY"), Graph, Normal, {
        {149, PairDelay300, {}, 1},
    }},
    {dial(38,0,198,139,"FB3 L TO R FBK"), Graph, Normal, {
        {152, PairFeedback300, {}},
    }},
    {dial(39,0,29999,617,"DL4 R TO L DLY"), Graph, Normal, {
        {99, PairDelay300, {}, 0},
    }},
    {dial(40,0,198,69,"FB4 R TO L FBK"), Graph, Normal, {
        {102, PairFeedback300, {}},
    }},
    {dial(41,0,29999,2839,"LDL L OUT DELAY"), Graph, Normal, {
        {155, PairDelay300, {}, 1},
        {175, PairDelay300, {}, 1},
    }},
    {dial(43,0,127,0,"LPAN L OUT PAN"), Graph, SplitPan, {}},
    {dial(42,0,29999,2848,"RDL R OUT DELAY"), Graph, Normal, {
        {165, PairDelay300, {}, 0},
        {185, PairDelay300, {}, 0},
    }},
    {dial(44,0,127,127,"RPAN R OUT PAN"), Graph, SplitPan, {}},
    {dial(53,0,127,127,"BAL Input balance"), Graph, SplitPan, {}},
    {dial(59,0,25,25,"LVL Input level"), Graph, SplitPan, {}},
    {dial(57,0,127,127,"MIX Effect mix"), Graph, Normal, {
        {264, DryByte300, {}},
        {265, DryUnity300, {}},
        {270, WetGain300, {}},
    }},
};

static constexpr PanelSpec panel={"300-112",49,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"300-112","12.3 DM:X-TRAFFIC",300,48000,2,278,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout300L_studio1_5_5, factory::layout300L_studio1_5_5Defaults, {
    {242, 1}, {243, 1}, {266, 3}, {267, 3},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
