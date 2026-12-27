#pragma once
// 480L · 480-8 · 1.8 SMALL CHURCH
// Preset definition. Shared DSP code in algorithms/480L/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_hall(Dsp &,uint32_t,int,int);
namespace p480_8 {

static constexpr Patch dsp{kernel_480L_hall, "480L/hall", R"DSP(480L · 1.8 SMALL CHURCH
48000 Hz · 2 inputs · 2 outputs · 237 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ Level detector → DECAY OPT and scanning

Key    Range         Default  Panel label             Handler
   2       0 … 63        46   RTM RT MID SEC          Graph · DecayTime
   6       0 … 255       65   SHP SHAPE               Graph · HallShape480
   5       0 … 255      138   SPR SPREAD              Graph · ReverbSpread480
   0       0 … 31        24   SIZ SIZE METERS         Graph · HallSize480
  19       0 … 63        23   HFC HF CUTOFF HZ        Graph · ReverbCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC       Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY        Graph · ReverbBass480
  20       0 … 63         6   XOV CROSSOVER HZ        Graph · ReverbCrossover480
  21       0 … 63        24   RTC RT HF CUT HZ        Graph · RtHfCut480
  22       0 … 99        70   DIF DIFFUSION           Graph · Network480
  23       0 … 19         7   DCO DECAY OPT           Graph · Optimizer
   1       0 … 255      255   MIX WET/DRY MIX         Graph · ReverbMix480
   8       0 … 26         0   [ ECHO LEVEL 1 L>L      Graph · PreEchoLevel480
  10       0 … 26         0   PRE- ECHO LEVEL 2 R>R   Graph · PreEchoLevel480
  12       0 … 26         0   ECHO ECHO LEVEL 3 R>L   Graph · PreEchoLevel480
  14       0 … 26         0   LEV ECHO LEVEL 4 L>R    Graph · PreEchoLevel480
  16       0 … 26         0   ELS ECHO LEVEL 5 L>L    Graph · PreEchoLevel480
  18       0 … 26         0   ] ECHO LEVEL 6 R>R      Graph · PreEchoLevel480
   7       0 … 255        0   [ ECHO DELAY 1 MS       Graph · PreEchoDelay480
   9       0 … 255        0   PRE- ECHO DELAY 2 MS    Graph · PreEchoDelay480
  11       0 … 255        0   ECHO ECHO DELAY 3 MS    Graph · PreEchoDelay480
  13       0 … 255        0   DEL ECHO DELAY 4 MS     Graph · PreEchoDelay480
  15       0 … 255        0   AYS ECHO DELAY 5 MS     Graph · PreEchoDelay480
  17       0 … 255        0   ] ECHO DELAY 6 MS       Graph · PreEchoDelay480

Signal tree at factory settings · from outputs to sources
Hall with stereo feedback. In DCO presets, a peak detector controls six coefficients.
Memory writes · A = 14, B = 16. Delays are in samples.
Output L
└─ frame −1 ← Z3
   └─ tap p[110] · 1 ← A6 · p[125] · sum
      ├─ tap p[91] · 3433 ← A4 · p[26] · sum
      │  ├─ tap p[11] · 2209 ← A3 · p[18] · sum
      │  │  ├─ tap p[11] · 2209 ← ↩ A3
      │  │  └─ tap p[5] · 4820 ← A2 · p[8] · sum
      │  │     ├─ frame −1 ← see Z0
      │  │     └─ frame −1 ← see Z5
      │  └─ tap p[5] · 4820 ← see A2
      ├─ tap p[45] · 1371 ← B3 · p[20] · sum
      │  ├─ tap p[7] · 3317 ← B2 · p[13] · sum
      │  │  ├─ tap p[7] · 3317 ← ↩ B2
      │  │  └─ frame −1 ← Z2
      │  │     └─ tap p[236] · 4835 ← see B1
      │  └─ frame −1 ← see Z2
      ├─ tap p[41] · 1883 ← see B2
      ├─ tap p[37] · 4324 ← B1 · p[2]
      │  └─ frame −1 ← Z1 · sum
      │     ├─ tap p[228] · 1752 ← B16 · p[232] · sum
      │     │  ├─ tap p[228] · 1752 ← ↩ B16
      │     │  └─ tap p[206] · 6626 ← see B14
      │     └─ tap p[206] · 6626 ← B14 · p[209] · sum
      │        ├─ tap p[192] · 907 ← see B13
      │        ├─ tap p[190] · 1 ← see B12
      │        ├─ tap p[176] · 9784 ← see B8
      │        ├─ tap p[172] · 6365 ← see B8
      │        ├─ tap p[168] · 2122 ← see B8
      │        ├─ tap p[160] · 415 ← see B8
      │        └─ tap p[158] · 3432 ← see A4
      ├─ tap p[33] · 1557 ← see B1
      ├─ tap p[29] · 598 ← see B16
      ├─ tap p[25] · 5031 ← see B14
      ├─ tap p[17] · 2287 ← see B14
      ├─ tap p[82] · 1356 ← see A4
      ├─ tap p[79] · 473 ← see A3
      ├─ tap p[75] · 3007 ← see A2
      ├─ tap p[71] · 1689 ← A1 · p[0]
      │  └─ frame −1 ← Z0 · sum
      │     ├─ tap p[230] · 1766 ← ↩ A1
      │     └─ tap p[212] · 5588 ← A13 · p[215] · sum
      │        ├─ tap p[198] · 1000 ← see A12
      │        ├─ tap p[194] · 1 ← see A11
      │        ├─ tap p[181] · 7759 ← see A10
      │        ├─ tap p[178] · 3848 ← see A10
      │        ├─ tap p[174] · 1128 ← see A10
      │        ├─ tap p[166] · 1 ← see A10
      │        └─ tap p[154] · 3269 ← see B3
      ├─ tap p[67] · 4767 ← see A13
      ├─ tap p[63] · 2535 ← see A13
      ├─ tap p[57] · 195 ← see A13
      └─ tap p[105] · 1 ← A5 · p[116] · sum
         ├─ tap p[91] · 3433 ← see A4
         ├─ tap p[45] · 1371 ← see B3
         ├─ tap p[41] · 1883 ← see B2
         ├─ tap p[37] · 4324 ← see B1
         ├─ tap p[33] · 1557 ← see B1
         ├─ tap p[29] · 598 ← see B16
         ├─ tap p[25] · 5031 ← see B14
         ├─ tap p[17] · 2287 ← see B14
         ├─ tap p[82] · 1356 ← see A4
         ├─ tap p[79] · 473 ← see A3
         ├─ tap p[75] · 3007 ← see A2
         ├─ tap p[71] · 1689 ← see A1
         ├─ tap p[67] · 4767 ← see A13
         ├─ tap p[63] · 2535 ← see A13
         ├─ tap p[57] · 195 ← see A13
         └─ tap p[105] · 1 ← ↩ A5
Output R
└─ frame −1 ← Z4
   └─ tap p[118] · 1 ← B5 · p[121] · sum
      ├─ tap p[86] · 2511 ← see B3
      ├─ tap p[51] · 2743 ← see A4
      ├─ tap p[47] · 2100 ← see A3
      ├─ tap p[43] · 4688 ← see A2
      ├─ tap p[39] · 1116 ← see A2
      ├─ tap p[35] · 503 ← see A1
      ├─ tap p[31] · 3659 ← see A13
      ├─ tap p[23] · 1605 ← see A13
      ├─ tap p[77] · 0 ← see B3
      ├─ tap p[73] · 596 ← see B2
      ├─ tap p[69] · 3007 ← see B1
      ├─ tap p[65] · 224 ← see B1
      ├─ tap p[61] · 6410 ← see B14
      ├─ tap p[59] · 3488 ← see B14
      ├─ tap p[53] · 683 ← see B14
      └─ tap p[101] · 1 ← B4 · p[111] · sum
         ├─ tap p[86] · 2511 ← see B3
         ├─ tap p[51] · 2743 ← see A4
         ├─ tap p[47] · 2100 ← see A3
         ├─ tap p[43] · 4688 ← see A2
         ├─ tap p[39] · 1116 ← see A2
         ├─ tap p[35] · 503 ← see A1
         ├─ tap p[31] · 3659 ← see A13
         ├─ tap p[23] · 1605 ← see A13
         ├─ tap p[77] · 0 ← see B3
         ├─ tap p[73] · 596 ← see B2
         ├─ tap p[69] · 3007 ← see B1
         ├─ tap p[65] · 224 ← see B1
         ├─ tap p[61] · 6410 ← see B14
         ├─ tap p[59] · 3488 ← see B14
         ├─ tap p[53] · 683 ← see B14
         └─ tap p[101] · 1 ← ↩ B4
Branch Z5
└─ tap p[230] · 1766 ← see A1
Branch B13 · p[202]
├─ tap p[192] · 907 ← ↩ B13
├─ tap p[190] · 1 ← B12 · p[195] · sum
│  ├─ tap p[190] · 1 ← ↩ B12
│  ├─ tap p[176] · 9784 ← B8 · p[140] · sum
│  │  ├─ tap p[124] · 473 ← B7 · p[134] · sum
│  │  │  ├─ tap p[124] · 473 ← ↩ B7
│  │  │  └─ tap p[127] · 1 ← B11 · p[163] · sum
│  │  │     ├─ tap p[146] · 302 ← B10 · p[155] · sum
│  │  │     │  ├─ tap p[146] · 302 ← ↩ B10
│  │  │     │  └─ input R
│  │  │     └─ input R
│  │  └─ tap p[127] · 1 ← see B11
│  ├─ tap p[172] · 6365 ← see B8
│  ├─ tap p[168] · 2122 ← see B8
│  ├─ tap p[160] · 415 ← see B8
│  └─ tap p[158] · 3432 ← see A4
├─ tap p[176] · 9784 ← see B8
├─ tap p[172] · 6365 ← see B8
├─ tap p[168] · 2122 ← see B8
├─ tap p[160] · 415 ← see B8
└─ tap p[158] · 3432 ← see A4
Branch A12 · p[207]
├─ tap p[198] · 1000 ← ↩ A12
├─ tap p[194] · 1 ← A11 · p[200] · sum
│  ├─ tap p[194] · 1 ← ↩ A11
│  ├─ tap p[181] · 7759 ← A10 · p[169] · sum
│  │  ├─ tap p[152] · 574 ← A9 · p[161] · sum
│  │  │  ├─ tap p[152] · 574 ← ↩ A9
│  │  │  ├─ tap p[137] · 348 ← A8 · p[147] · sum
│  │  │  │  ├─ tap p[137] · 348 ← ↩ A8
│  │  │  │  └─ input L
│  │  │  └─ input L
│  │  ├─ tap p[137] · 348 ← see A8
│  │  └─ input L
│  ├─ tap p[178] · 3848 ← see A10
│  ├─ tap p[174] · 1128 ← see A10
│  ├─ tap p[166] · 1 ← see A10
│  └─ tap p[154] · 3269 ← see B3
├─ tap p[181] · 7759 ← see A10
├─ tap p[178] · 3848 ← see A10
├─ tap p[174] · 1128 ← see A10
├─ tap p[166] · 1 ← see A10
└─ tap p[154] · 3269 ← see B3
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-8",nullptr,0,nullptr,0,nullptr,0,nullptr,0,6,{204,211,234,4,15,22}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,46,"RTM RT MID SEC"), Graph, DecayTime, {
        {12, HalfGain, {}, 1},
        {16, FullGain, {}, -1},
        {199, HalfGain, {}, 1},
        {205, FullGain, {}, -1},
        {231, HalfGain, {}, 1},
        {235, FullGain, {}, -1},
    }},
    {dial(6,0,255,65,"SHP SHAPE"), Graph, HallShape480, {}},
    {dial(5,0,255,138,"SPR SPREAD"), Graph, ReverbSpread480, {}},
    {dial(0,0,31,24,"SIZ SIZE METERS"), Graph, HallSize480, {}},
    {dial(19,0,63,23,"HFC HF CUTOFF HZ"), Graph, ReverbCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {89,40962,0}, {95,40962,0}, {160,41375,0}, {166,40961,0}, {168,43082,0}, {172,47325,0}, {174,42088,0}, {176,50744,0}, {178,44808,0}, {181,48719,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, ReverbBass480, {}},
    {dial(20,0,63,6,"XOV CROSSOVER HZ"), Graph, ReverbCrossover480, {}},
    {dial(21,0,63,24,"RTC RT HF CUT HZ"), Graph, RtHfCut480, {}},
    {dial(22,0,99,70,"DIF DIFFUSION"), Graph, Network480, {
        {128, DiffuserGain, {}, -160},
        {138, DiffuserGain, {}, 160},
        {142, DiffuserGain, {}, -96},
        {151, DiffuserGain, {}, 192},
        {153, DiffuserGain, {}, -96},
        {157, DiffuserGain, {}, -80},
        {159, DiffuserGain, {}, 192},
        {165, DiffuserGain, {}, 160},
    }},
    {dial(23,0,19,7,"DCO DECAY OPT"), Graph, Optimizer, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, ReverbMix480, {}},
    {dial(8,0,26,0,"[ ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,0,"PRE- ECHO LEVEL 2 R>R"), Graph, Normal, {
        {96, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,0,"ECHO ECHO LEVEL 3 R>L"), Graph, Normal, {
        {52, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,0,"LEV ECHO LEVEL 4 L>R"), Graph, Normal, {
        {56, PreEchoLevel480, {}},
    }},
    {dial(16,0,26,0,"ELS ECHO LEVEL 5 L>L"), Graph, Normal, {
        {104, PreEchoLevel480, {}},
    }},
    {dial(18,0,26,0,"] ECHO LEVEL 6 R>R"), Graph, Normal, {
        {100, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,0,"[ ECHO DELAY 1 MS"), Graph, Normal, {
        {99, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,0,"PRE- ECHO DELAY 2 MS"), Graph, Normal, {
        {93, PreEchoDelay480, {}, 40960},
    }},
    {dial(11,0,255,0,"ECHO ECHO DELAY 3 MS"), Graph, Normal, {
        {49, PreEchoDelay480, {}, 40960},
    }},
    {dial(13,0,255,0,"DEL ECHO DELAY 4 MS"), Graph, Normal, {
        {55, PreEchoDelay480, {}, 40960},
    }},
    {dial(15,0,255,0,"AYS ECHO DELAY 5 MS"), Graph, Normal, {
        {103, PreEchoDelay480, {}, 40960},
    }},
    {dial(17,0,255,0,"] ECHO DELAY 6 MS"), Graph, Normal, {
        {97, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-8",24,fields,nullptr,0,0,0,860};

static_assert(std::size(fields)<=64);
// origin, deadline, fraction, idle phase, scan offset, first poll,
// idle scans, scans to service, decay divider, transfer skew, early display
static constexpr ClockPhase detector={54,2332,22,4,17,126,2,10,2,11,false,110,8,11,2};

static constexpr Preset description{
    {"480-8","1.8 SMALL CHURCH",480,48000,2,237,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,&detector,options
};
static const auto initial = factory::recall(description, factory::layout480L_hall, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
