#pragma once
// 480L · 480-26 · 3.6 METALLICA
// Preset definition. Shared DSP code in algorithms/480L/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_hall(Dsp &,uint32_t,int,int);
namespace p480_26 {

static constexpr Patch dsp{kernel_480L_hall, "480L/hall", R"DSP(480L · 3.6 METALLICA
48000 Hz · 2 inputs · 2 outputs · 237 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ Level detector → DECAY OPT and scanning

Key    Range         Default  Panel label             Handler
   2       0 … 63        22   RTM RT MID SEC          Graph · DecayTime
   6       0 … 255       57   SHP SHAPE               Graph · HallShape480
   5       0 … 255      187   SPR SPREAD              Graph · ReverbSpread480
   0       0 … 31        22   SIZ SIZE METERS         Graph · HallSize480
  19       0 … 63        55   HFC HF CUTOFF HZ        Graph · ReverbCutoff480
   4       0 … 255        7   PDL PREDELAY MSEC       Graph · Predelay480
   3       0 … 9          6   BAS BASS MULTPLY        Graph · ReverbBass480
  20       0 … 63         8   XOV CROSSOVER HZ        Graph · ReverbCrossover480
  21       0 … 63        40   RTC RT HF CUT HZ        Graph · RtHfCut480
  22       0 … 99        90   DIF DIFFUSION           Graph · Network480
  23       0 … 19        17   DCO DECAY OPT           Graph · Optimizer
   1       0 … 255      254   MIX WET/DRY MIX         Graph · ReverbMix480
   8       0 … 26        18   [ ECHO LEVEL 1 L>L      Graph · PreEchoLevel480
  10       0 … 26        18   PRE- ECHO LEVEL 2 R>R   Graph · PreEchoLevel480
  12       0 … 26        11   ECHO ECHO LEVEL 3 R>L   Graph · PreEchoLevel480
  14       0 … 26        14   LEV ECHO LEVEL 4 L>R    Graph · PreEchoLevel480
  16       0 … 26        11   ELS ECHO LEVEL 5 L>L    Graph · PreEchoLevel480
  18       0 … 26        10   ] ECHO LEVEL 6 R>R      Graph · PreEchoLevel480
   7       0 … 255       35   [ ECHO DELAY 1 MS       Graph · PreEchoDelay480
   9       0 … 255       44   PRE- ECHO DELAY 2 MS    Graph · PreEchoDelay480
  11       0 … 255       68   ECHO ECHO DELAY 3 MS    Graph · PreEchoDelay480
  13       0 … 255       78   DEL ECHO DELAY 4 MS     Graph · PreEchoDelay480
  15       0 … 255      142   AYS ECHO DELAY 5 MS     Graph · PreEchoDelay480
  17       0 … 255      138   ] ECHO DELAY 6 MS       Graph · PreEchoDelay480

Signal tree at factory settings · from outputs to sources
Hall with stereo feedback. In DCO presets, a peak detector controls six coefficients.
Memory writes · A = 14, B = 16. Delays are in samples.
Output L
└─ frame −1 ← Z3
   └─ tap p[110] · 1 ← A6 · p[125] · sum
      ├─ tap p[103] · 13634 ← A10 · p[169] · sum
      │  ├─ tap p[152] · 532 ← A9 · p[161] · sum
      │  │  ├─ tap p[152] · 532 ← ↩ A9
      │  │  ├─ tap p[137] · 323 ← A8 · p[147] · sum
      │  │  │  ├─ tap p[137] · 323 ← ↩ A8
      │  │  │  └─ input L
      │  │  └─ input L
      │  ├─ tap p[137] · 323 ← see A8
      │  └─ input L
      ├─ tap p[99] · 3362 ← see A10
      ├─ tap p[91] · 3184 ← A4 · p[26] · sum
      │  ├─ tap p[11] · 2048 ← A3 · p[18] · sum
      │  │  ├─ tap p[11] · 2048 ← ↩ A3
      │  │  └─ tap p[5] · 4471 ← A2 · p[8] · sum
      │  │     ├─ frame −1 ← see Z0
      │  │     └─ frame −1 ← see Z5
      │  └─ tap p[5] · 4471 ← see A2
      ├─ tap p[49] · 6530 ← B8 · p[140] · sum
      │  ├─ tap p[124] · 439 ← B7 · p[134] · sum
      │  │  ├─ tap p[124] · 439 ← ↩ B7
      │  │  └─ tap p[127] · 1 ← B11 · p[163] · sum
      │  │     ├─ tap p[146] · 280 ← see B10
      │  │     └─ input R
      │  └─ tap p[127] · 1 ← see B11
      ├─ tap p[45] · 1272 ← B3 · p[20] · sum
      │  ├─ tap p[7] · 3076 ← B2 · p[13] · sum
      │  │  ├─ tap p[7] · 3076 ← ↩ B2
      │  │  └─ frame −1 ← Z2
      │  │     └─ tap p[236] · 4484 ← see B1
      │  └─ frame −1 ← see Z2
      ├─ tap p[41] · 1746 ← see B2
      ├─ tap p[37] · 4010 ← B1 · p[2]
      │  └─ frame −1 ← Z1 · sum
      │     ├─ tap p[228] · 1625 ← B16 · p[232] · sum
      │     │  ├─ tap p[228] · 1625 ← ↩ B16
      │     │  ├─ tap p[214] · 1 ← see B15
      │     │  └─ tap p[206] · 6145 ← see B14
      │     ├─ tap p[214] · 1 ← B15 · p[222] · sum
      │     │  ├─ tap p[214] · 1 ← ↩ B15
      │     │  └─ tap p[206] · 6145 ← see B14
      │     └─ tap p[206] · 6145 ← B14 · p[209] · sum
      │        ├─ tap p[192] · 841 ← see B13
      │        ├─ tap p[190] · 1 ← see B12
      │        ├─ tap p[176] · 16371 ← see B8
      │        ├─ tap p[172] · 10883 ← see B8
      │        ├─ tap p[168] · 4077 ← see B8
      │        ├─ tap p[160] · 1337 ← see B8
      │        └─ tap p[158] · 3183 ← see A4
      ├─ tap p[33] · 1444 ← see B1
      ├─ tap p[29] · 555 ← see B16
      ├─ tap p[25] · 4666 ← see B14
      ├─ tap p[17] · 2121 ← see B14
      ├─ tap p[82] · 1258 ← see A4
      ├─ tap p[79] · 438 ← see A3
      ├─ tap p[75] · 2789 ← see A2
      ├─ tap p[71] · 1567 ← A1 · p[0]
      │  └─ frame −1 ← Z0 · sum
      │     ├─ tap p[230] · 1638 ← ↩ A1
      │     ├─ tap p[218] · 1 ← A14 · p[225] · sum
      │     │  ├─ tap p[218] · 1 ← ↩ A14
      │     │  └─ tap p[212] · 5182 ← see A13
      │     └─ tap p[212] · 5182 ← A13 · p[215] · sum
      │        ├─ tap p[198] · 927 ← see A12
      │        ├─ tap p[194] · 1 ← see A11
      │        ├─ tap p[181] · 13121 ← see A10
      │        ├─ tap p[178] · 6845 ← see A10
      │        ├─ tap p[174] · 2482 ← see A10
      │        ├─ tap p[166] · 673 ← see A10
      │        └─ tap p[154] · 3032 ← see B3
      ├─ tap p[67] · 4421 ← see A13
      ├─ tap p[63] · 2351 ← see A13
      ├─ tap p[57] · 181 ← see A13
      ├─ tap p[105] · 1 ← A5 · p[116] · sum
      │  ├─ tap p[103] · 13634 ← see A10
      │  ├─ tap p[99] · 3362 ← see A10
      │  ├─ tap p[91] · 3184 ← see A4
      │  ├─ tap p[49] · 6530 ← see B8
      │  ├─ tap p[45] · 1272 ← see B3
      │  ├─ tap p[41] · 1746 ← see B2
      │  ├─ tap p[37] · 4010 ← see B1
      │  ├─ tap p[33] · 1444 ← see B1
      │  ├─ tap p[29] · 555 ← see B16
      │  ├─ tap p[25] · 4666 ← see B14
      │  ├─ tap p[17] · 2121 ← see B14
      │  ├─ tap p[82] · 1258 ← see A4
      │  ├─ tap p[79] · 438 ← see A3
      │  ├─ tap p[75] · 2789 ← see A2
      │  ├─ tap p[71] · 1567 ← see A1
      │  ├─ tap p[67] · 4421 ← see A13
      │  ├─ tap p[63] · 2351 ← see A13
      │  ├─ tap p[57] · 181 ← see A13
      │  └─ tap p[105] · 1 ← ↩ A5
      └─ tap p[114] · 1 ← A7 · p[143]
         └─ input L
Output R
└─ frame −1 ← Z4
   └─ tap p[118] · 1 ← B5 · p[121] · sum
      ├─ tap p[97] · 13250 ← see B8
      ├─ tap p[93] · 4226 ← see B8
      ├─ tap p[86] · 2329 ← see B3
      ├─ tap p[55] · 7490 ← see A10
      ├─ tap p[51] · 2544 ← see A4
      ├─ tap p[47] · 1947 ← see A3
      ├─ tap p[43] · 4348 ← see A2
      ├─ tap p[39] · 1035 ← see A2
      ├─ tap p[35] · 467 ← see A1
      ├─ tap p[31] · 3394 ← see A13
      ├─ tap p[23] · 1489 ← see A13
      ├─ tap p[77] · 0 ← see B3
      ├─ tap p[73] · 553 ← see B2
      ├─ tap p[69] · 2788 ← see B1
      ├─ tap p[65] · 208 ← see B1
      ├─ tap p[61] · 5945 ← see B14
      ├─ tap p[59] · 3235 ← see B14
      ├─ tap p[53] · 633 ← see B14
      ├─ tap p[101] · 1 ← B4 · p[111] · sum
      │  ├─ tap p[97] · 13250 ← see B8
      │  ├─ tap p[93] · 4226 ← see B8
      │  ├─ tap p[86] · 2329 ← see B3
      │  ├─ tap p[55] · 7490 ← see A10
      │  ├─ tap p[51] · 2544 ← see A4
      │  ├─ tap p[47] · 1947 ← see A3
      │  ├─ tap p[43] · 4348 ← see A2
      │  ├─ tap p[39] · 1035 ← see A2
      │  ├─ tap p[35] · 467 ← see A1
      │  ├─ tap p[31] · 3394 ← see A13
      │  ├─ tap p[23] · 1489 ← see A13
      │  ├─ tap p[77] · 0 ← see B3
      │  ├─ tap p[73] · 553 ← see B2
      │  ├─ tap p[69] · 2788 ← see B1
      │  ├─ tap p[65] · 208 ← see B1
      │  ├─ tap p[61] · 5945 ← see B14
      │  ├─ tap p[59] · 3235 ← see B14
      │  ├─ tap p[53] · 633 ← see B14
      │  └─ tap p[101] · 1 ← ↩ B4
      └─ tap p[109] · 1 ← B9 · p[149]
         └─ input R
Branch Z5
└─ tap p[230] · 1638 ← see A1
Branch B10 · p[155]
├─ tap p[146] · 280 ← ↩ B10
└─ input R
Branch B13 · p[202]
├─ tap p[192] · 841 ← ↩ B13
├─ tap p[190] · 1 ← B12 · p[195] · sum
│  ├─ tap p[190] · 1 ← ↩ B12
│  ├─ tap p[176] · 16371 ← see B8
│  ├─ tap p[172] · 10883 ← see B8
│  ├─ tap p[168] · 4077 ← see B8
│  ├─ tap p[160] · 1337 ← see B8
│  └─ tap p[158] · 3183 ← see A4
├─ tap p[176] · 16371 ← see B8
├─ tap p[172] · 10883 ← see B8
├─ tap p[168] · 4077 ← see B8
├─ tap p[160] · 1337 ← see B8
└─ tap p[158] · 3183 ← see A4
Branch A12 · p[207]
├─ tap p[198] · 927 ← ↩ A12
├─ tap p[194] · 1 ← A11 · p[200] · sum
│  ├─ tap p[194] · 1 ← ↩ A11
│  ├─ tap p[181] · 13121 ← see A10
│  ├─ tap p[178] · 6845 ← see A10
│  ├─ tap p[174] · 2482 ← see A10
│  ├─ tap p[166] · 673 ← see A10
│  └─ tap p[154] · 3032 ← see B3
├─ tap p[181] · 13121 ← see A10
├─ tap p[178] · 6845 ← see A10
├─ tap p[174] · 2482 ← see A10
├─ tap p[166] · 673 ← see A10
└─ tap p[154] · 3032 ← see B3
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-26",nullptr,0,nullptr,0,nullptr,0,nullptr,0,6,{204,211,234,4,15,22}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
// Signed diffuser ratios use the common law in src/control/diffusion480.hpp.

static constexpr Field fields[]={
    {dial(2,0,63,22,"RTM RT MID SEC"), Graph, DecayTime, {
        {12, HalfGain, {}, 1},
        {16, FullGain, {}, -1},
        {199, HalfGain, {}, 1},
        {205, FullGain, {}, -1},
        {231, HalfGain, {}, 1},
        {235, FullGain, {}, -1},
    }},
    {dial(6,0,255,57,"SHP SHAPE"), Graph, HallShape480, {}},
    {dial(5,0,255,187,"SPR SPREAD"), Graph, ReverbSpread480, {}},
    {dial(0,0,31,22,"SIZ SIZE METERS"), Graph, HallSize480, {}},
    {dial(19,0,63,55,"HFC HF CUTOFF HZ"), Graph, ReverbCutoff480, {}},
    {dial(4,0,255,7,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {89,40962,0}, {95,40962,0}, {160,41625,0}, {166,40961,0}, {168,44365,0}, {172,51171,0}, {174,42770,0}, {176,56659,0}, {178,47133,0}, {181,53409,0}
    }},
    {dial(3,0,9,6,"BAS BASS MULTPLY"), Graph, ReverbBass480, {}},
    {dial(20,0,63,8,"XOV CROSSOVER HZ"), Graph, ReverbCrossover480, {}},
    {dial(21,0,63,40,"RTC RT HF CUT HZ"), Graph, RtHfCut480, {}},
    {dial(22,0,99,90,"DIF DIFFUSION"), Graph, Network480, {
        {128, DiffuserGain, {}, -160},
        {138, DiffuserGain, {}, 160},
        {142, DiffuserGain, {}, -96},
        {151, DiffuserGain, {}, 192},
        {153, DiffuserGain, {}, -96},
        {157, DiffuserGain, {}, -80},
        {159, DiffuserGain, {}, 192},
        {165, DiffuserGain, {}, 160},
    }},
    {dial(23,0,19,17,"DCO DECAY OPT"), Graph, Optimizer, {}},
    {dial(1,0,255,254,"MIX WET/DRY MIX"), Graph, ReverbMix480, {}},
    {dial(8,0,26,18,"[ ECHO LEVEL 1 L>L"), Graph, Normal, {
        {102, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,18,"PRE- ECHO LEVEL 2 R>R"), Graph, Normal, {
        {96, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,11,"ECHO ECHO LEVEL 3 R>L"), Graph, Normal, {
        {52, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,14,"LEV ECHO LEVEL 4 L>R"), Graph, Normal, {
        {56, PreEchoLevel480, {}},
    }},
    {dial(16,0,26,11,"ELS ECHO LEVEL 5 L>L"), Graph, Normal, {
        {104, PreEchoLevel480, {}},
    }},
    {dial(18,0,26,10,"] ECHO LEVEL 6 R>R"), Graph, Normal, {
        {100, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,35,"[ ECHO DELAY 1 MS"), Graph, Normal, {
        {99, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,44,"PRE- ECHO DELAY 2 MS"), Graph, Normal, {
        {93, PreEchoDelay480, {}, 40960},
    }},
    {dial(11,0,255,68,"ECHO ECHO DELAY 3 MS"), Graph, Normal, {
        {49, PreEchoDelay480, {}, 40960},
    }},
    {dial(13,0,255,78,"DEL ECHO DELAY 4 MS"), Graph, Normal, {
        {55, PreEchoDelay480, {}, 40960},
    }},
    {dial(15,0,255,142,"AYS ECHO DELAY 5 MS"), Graph, Normal, {
        {103, PreEchoDelay480, {}, 40960},
    }},
    {dial(17,0,255,138,"] ECHO DELAY 6 MS"), Graph, Normal, {
        {97, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-26",24,fields,nullptr,0,0,0,860};

static_assert(std::size(fields)<=64);
// origin, deadline, fraction, idle phase, scan offset, first poll,
// idle scans, scans to service, decay divider, transfer skew, early display
static constexpr ClockPhase detector={7,2098,5,3,16,101,5,12,2,11,false,101,1,13,2};

static constexpr Preset description{
    {"480-26","3.6 METALLICA",480,48000,2,237,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,&detector,options
};
static const auto initial = factory::recall(description, factory::layout480L_hall, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
