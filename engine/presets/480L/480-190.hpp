#pragma once
// 480L · 480-190 · 19.0 SILVER PLATE
// Preset definition. Shared DSP code in algorithms/480L/plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_plate(Dsp &,uint32_t,int,int);
namespace p480_190 {

static constexpr Patch dsp{kernel_480L_plate, "480L/plate", R"DSP(480L · 19.0 SILVER PLATE
48000 Hz · 2 inputs · 2 outputs · 227 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ No separate modulation generator

Key    Range         Default  Panel label             Handler
   3       0 … 7          4   RTL BASS MULTPLY        Graph · ConcertPlateBass480
   2       0 … 63        45   RTM RT MID SEC          Graph · ConcertPlateRT480
  20       0 … 63         6   XOV CROSSOVER HZ        Graph · ConcertPlateCross480
  21       0 … 63        44   RTC RT HF CUT HZ        Graph · ConcertPlateLoop480
   6       0 … 99        37   ATK ATTACK              Graph · PlateAttack480
   4       0 … 255        7   PDLY PREDELAY MSEC      Graph · Predelay480
  19       0 … 63        59   HFC HF CUTOFF HZ        Graph · ConcertPlateCut480
  22       0 … 99        99   DIF DIFFUSION           Graph · Network480
  23       0 … 19         0   DCO DECAY OPT           Graph · PlateMode480
   0       0 … 31        28   SIZ SIZE METERS         Graph · PlateSize480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · PlateMix480
   8       0 … 26        17   [ ECHO LEVEL 1 L>L      Graph · PreEchoLevel480
  10       0 … 26        17   PRE- ECHO LEVEL 2 R>R   Graph · PreEchoLevel480
  12       0 … 26        14   ECHO ECHO LEVEL 3 R>L   Graph · PreEchoLevel480
  14       0 … 26        14   LEV ECHO LEVEL 4 L>R    Graph · PreEchoLevel480
  16       0 … 26         0   ELS ECHO LEVEL 5 L>L    Graph · PreEchoLevel480
  18       0 … 26         0   ] ECHO LEVEL 6 R>R      Graph · PreEchoLevel480
   7       0 … 255       31   [ ECHO DELAY 1 MS       Graph · PreEchoDelay480
   9       0 … 255       31   PRE- ECHO DELAY 2 MS    Graph · PreEchoDelay480
  11       0 … 255       48   ECHO ECHO DELAY 3 MS    Graph · PreEchoDelay480
  13       0 … 255       48   DEL ECHO DELAY 4 MS     Graph · PreEchoDelay480
  15       0 … 255        0   AYS ECHO DELAY 5 MS     Graph · PreEchoDelay480
  17       0 … 255        0   ] ECHO DELAY 6 MS       Graph · PreEchoDelay480

Signal tree at factory settings · from outputs to sources
Plate reverbs. Two delay banks, decay coefficients and output channel mixing.
Memory writes · A = 14, B = 13. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[122] · 1 ← A5 · p[129] · sum
      ├─ tap p[109] · 2978 ← A10 · p[168] · sum
      │  ├─ tap p[156] · 310 ← A9 · p[164] · sum
      │  │  ├─ tap p[156] · 310 ← ↩ A9
      │  │  ├─ tap p[145] · 204 ← A8 · p[153] · sum
      │  │  │  ├─ tap p[145] · 204 ← ↩ A8
      │  │  │  ├─ tap p[133] · 115 ← see A7
      │  │  │  └─ input L
      │  │  ├─ tap p[133] · 115 ← A7 · p[140] · sum
      │  │  │  ├─ tap p[133] · 115 ← ↩ A7
      │  │  │  └─ input L
      │  │  └─ input L
      │  ├─ tap p[145] · 204 ← see A8
      │  ├─ tap p[133] · 115 ← see A7
      │  └─ input L
      ├─ tap p[104] · 2885 ← A4 · p[33] · sum
      │  ├─ tap p[17] · 3452 ← A3 · p[25] · sum
      │  │  ├─ tap p[17] · 3452 ← ↩ A3
      │  │  ├─ tap p[13] · 674 ← see A10
      │  │  └─ tap p[8] · 5485 ← A2 · p[9] · sum
      │  │     ├─ frame −1 ← see Z1
      │  │     ├─ frame −1 ← see Z0
      │  │     └─ frame −1 ← see Z6
      │  ├─ tap p[13] · 674 ← see A10
      │  └─ tap p[8] · 5485 ← see A2
      ├─ tap p[100] · 329 ← see A4
      ├─ tap p[96] · 160 ← see A3
      ├─ tap p[92] · 4304 ← see A2
      ├─ tap p[89] · 1562 ← see A2
      ├─ tap p[86] · 1038 ← A1 · p[3] · sum
      │  ├─ frame −1 ← Z1
      │  │  └─ tap p[223] · 2058 ← ↩ A1
      │  └─ frame −1 ← Z0 · sum
      │     ├─ tap p[221] · 3027 ← see A10
      │     └─ tap p[201] · 6559 ← A13 · p[202] · sum
      │        ├─ tap p[190] · 985 ← see A12
      │        ├─ tap p[186] · 5420 ← see A10
      │        ├─ tap p[180] · 1363 ← see A10
      │        ├─ tap p[178] · 1 ← see A11
      │        └─ tap p[147] · 3620 ← see B2
      ├─ tap p[83] · 5255 ← see A13
      ├─ tap p[79] · 2833 ← see A13
      ├─ tap p[48] · 4610 ← B9 · p[174] · sum
      │  ├─ tap p[163] · 408 ← B8 · p[170] · sum
      │  │  ├─ tap p[163] · 408 ← ↩ B8
      │  │  ├─ tap p[152] · 240 ← B7 · p[159] · sum
      │  │  │  ├─ tap p[152] · 240 ← ↩ B7
      │  │  │  ├─ tap p[139] · 71 ← see B6
      │  │  │  └─ input R
      │  │  ├─ tap p[139] · 71 ← B6 · p[148] · sum
      │  │  │  ├─ tap p[139] · 71 ← ↩ B6
      │  │  │  └─ input R
      │  │  └─ input R
      │  ├─ tap p[152] · 240 ← see B7
      │  ├─ tap p[139] · 71 ← see B6
      │  └─ input R
      ├─ tap p[44] · 3487 ← B2 · p[20] · sum
      │  ├─ tap p[6] · 3914 ← B1 · p[14] · sum
      │  │  ├─ tap p[6] · 3914 ← ↩ B1
      │  │  ├─ tap p[2] · 927 ← see B9
      │  │  └─ frame −1 ← Z2
      │  │     └─ tap p[210] · 7642 ← see B12
      │  ├─ tap p[2] · 927 ← see B9
      │  └─ frame −1 ← see Z2
      ├─ tap p[40] · 931 ← see B2
      ├─ tap p[36] · 2449 ← see B1
      ├─ tap p[32] · 7554 ← B12 · p[212] · sum
      │  ├─ tap p[199] · 994 ← B11 · p[207] · sum
      │  │  ├─ tap p[199] · 994 ← ↩ B11
      │  │  ├─ tap p[194] · 6660 ← see B9
      │  │  ├─ tap p[188] · 1971 ← see B9
      │  │  ├─ tap p[184] · 1 ← B10 · p[191] · sum
      │  │  │  ├─ tap p[184] · 1 ← ↩ B10
      │  │  │  └─ tap p[158] · 3008 ← see A4
      │  │  └─ tap p[158] · 3008 ← see A4
      │  ├─ tap p[194] · 6660 ← see B9
      │  ├─ tap p[188] · 1971 ← see B9
      │  ├─ tap p[184] · 1 ← see B10
      │  └─ tap p[158] · 3008 ← see A4
      ├─ tap p[28] · 5273 ← see B12
      ├─ tap p[24] · 2815 ← see B12
      ├─ tap p[19] · 889 ← see B11
      ├─ tap p[69] · 419 ← see A13
      └─ tap p[115] · 4 ← A14 · p[217] · sum
         ├─ tap p[206] · 1 ← ↩ A14
         └─ tap p[201] · 6559 ← see A13
Output R
└─ frame −1 ← Z5
   └─ tap p[127] · 1 ← B4 · p[125] · sum
      ├─ tap p[94] · 2978 ← see B9
      ├─ tap p[65] · 4610 ← see A10
      ├─ tap p[61] · 1695 ← see A4
      ├─ tap p[57] · 2618 ← see A3
      ├─ tap p[54] · 5396 ← see A2
      ├─ tap p[50] · 2973 ← see A2
      ├─ tap p[46] · 266 ← see A2
      ├─ tap p[42] · 6400 ← see A13
      ├─ tap p[38] · 3844 ← see A13
      ├─ tap p[30] · 1714 ← see A13
      ├─ tap p[77] · 558 ← see B12
      ├─ tap p[74] · 2289 ← see B2
      ├─ tap p[71] · 3745 ← see B1
      ├─ tap p[67] · 1455 ← see B1
      ├─ tap p[63] · 6178 ← see B12
      ├─ tap p[59] · 3729 ← see B12
      ├─ tap p[52] · 1554 ← see B12
      └─ tap p[102] · 1 ← B3 · p[116] · sum
         ├─ tap p[94] · 2978 ← see B9
         ├─ tap p[65] · 4610 ← see A10
         ├─ tap p[61] · 1695 ← see A4
         ├─ tap p[57] · 2618 ← see A3
         ├─ tap p[54] · 5396 ← see A2
         ├─ tap p[50] · 2973 ← see A2
         ├─ tap p[46] · 266 ← see A2
         ├─ tap p[42] · 6400 ← see A13
         ├─ tap p[38] · 3844 ← see A13
         ├─ tap p[30] · 1714 ← see A13
         ├─ tap p[77] · 558 ← see B12
         ├─ tap p[74] · 2289 ← see B2
         ├─ tap p[71] · 3745 ← see B1
         ├─ tap p[67] · 1455 ← see B1
         ├─ tap p[63] · 6178 ← see B12
         ├─ tap p[59] · 3729 ← see B12
         ├─ tap p[52] · 1554 ← see B12
         └─ tap p[102] · 1 ← ↩ B3
Branch Z6
└─ tap p[223] · 2058 ← see A1
Branch A12 · p[196]
├─ tap p[190] · 985 ← ↩ A12
├─ tap p[186] · 5420 ← see A10
├─ tap p[180] · 1363 ← see A10
├─ tap p[178] · 1 ← A11 · p[181] · sum
│  ├─ tap p[178] · 1 ← ↩ A11
│  └─ tap p[147] · 3620 ← see B2
└─ tap p[147] · 3620 ← see B2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-190",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(3,0,7,4,"RTL BASS MULTPLY"), Graph, ConcertPlateBass480, {}},
    {dial(2,0,63,45,"RTM RT MID SEC"), Graph, ConcertPlateRT480, {}},
    {dial(20,0,63,6,"XOV CROSSOVER HZ"), Graph, ConcertPlateCross480, {}},
    {dial(21,0,63,44,"RTC RT HF CUT HZ"), Graph, ConcertPlateLoop480, {}},
    {dial(6,0,99,37,"ATK ATTACK"), Graph, PlateAttack480, {}},
    {dial(4,0,255,7,"PDLY PREDELAY MSEC"), Graph, Predelay480, {}, {
        {2,41215,1}, {13,40962,0}, {81,40962,0}, {106,40962,0}, {180,41651,0}, {186,45708,0}, {188,42259,0}, {194,46948,0}, {221,43315,0}
    }},
    {dial(19,0,63,59,"HFC HF CUTOFF HZ"), Graph, ConcertPlateCut480, {}},
    {dial(22,0,99,99,"DIF DIFFUSION"), Graph, Network480, {
        {137, DiffuserGain, {}, -112},
        {144, DiffuserGain, {}, 224},
        {146, DiffuserGain, {}, -112},
        {150, DiffuserGain, {}, -96},
        {151, DiffuserGain, {}, 224},
        {155, DiffuserGain, {}, 192},
        {157, DiffuserGain, {}, -96},
        {161, DiffuserGain, {}, -80},
        {162, DiffuserGain, {}, 192},
        {166, DiffuserGain, {}, 160},
        {167, DiffuserGain, {}, -80},
        {173, DiffuserGain, {}, 160},
    }},
    {dial(23,0,19,0,"DCO DECAY OPT"), Graph, PlateMode480, {}},
    {dial(0,0,31,28,"SIZ SIZE METERS"), Graph, PlateSize480, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, PlateMix480, {}},
    {dial(8,0,26,17,"[ ECHO LEVEL 1 L>L"), Graph, Normal, {
        {110, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,17,"PRE- ECHO LEVEL 2 R>R"), Graph, Normal, {
        {97, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,14,"ECHO ECHO LEVEL 3 R>L"), Graph, Normal, {
        {51, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,14,"LEV ECHO LEVEL 4 L>R"), Graph, Normal, {
        {68, PreEchoLevel480, {}},
    }},
    {dial(16,0,26,0,"ELS ECHO LEVEL 5 L>L"), Graph, Normal, {
        {114, PreEchoLevel480, {}},
    }},
    {dial(18,0,26,0,"] ECHO LEVEL 6 R>R"), Graph, Normal, {
        {101, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,31,"[ ECHO DELAY 1 MS"), Graph, Normal, {
        {109, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,31,"PRE- ECHO DELAY 2 MS"), Graph, Normal, {
        {94, PreEchoDelay480, {}, 40960},
    }},
    {dial(11,0,255,48,"ECHO ECHO DELAY 3 MS"), Graph, Normal, {
        {48, PreEchoDelay480, {}, 40960},
    }},
    {dial(13,0,255,48,"DEL ECHO DELAY 4 MS"), Graph, Normal, {
        {65, PreEchoDelay480, {}, 40960},
    }},
    {dial(15,0,255,0,"AYS ECHO DELAY 5 MS"), Graph, Normal, {
        {111, PreEchoDelay480, {}, 40960},
    }},
    {dial(17,0,255,0,"] ECHO DELAY 6 MS"), Graph, Normal, {
        {98, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-190",23,fields,nullptr,0,0,0,741};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-190","19.0 SILVER PLATE",480,48000,2,227,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
