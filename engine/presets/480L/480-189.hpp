#pragma once
// 480L · 480-189 · 19.9 ECHO  PLATE
// Preset definition. Shared DSP code in algorithms/480L/plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_plate(Dsp &,uint32_t,int,int);
namespace p480_189 {

static constexpr Patch dsp{kernel_480L_plate, "480L/plate", R"DSP(480L · 19.9 ECHO  PLATE
48000 Hz · 2 inputs · 2 outputs · 227 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ No separate modulation generator

Key    Range         Default  Panel label             Handler
   3       0 … 7          5   RTL BASS MULTPLY        Graph · ConcertPlateBass480
   2       0 … 63        45   RTM RT MID SEC          Graph · ConcertPlateRT480
  20       0 … 63         6   XOV CROSSOVER HZ        Graph · ConcertPlateCross480
  21       0 … 63        33   RTC RT HF CUT HZ        Graph · ConcertPlateLoop480
   6       0 … 99        31   ATK ATTACK              Graph · PlateAttack480
   4       0 … 255        9   PDLY PREDELAY MSEC      Graph · Predelay480
  19       0 … 63        51   HFC HF CUTOFF HZ        Graph · ConcertPlateCut480
  22       0 … 99        41   DIF DIFFUSION           Graph · Network480
  23       0 … 19         0   DCO DECAY OPT           Graph · PlateMode480
   0       0 … 31        17   SIZ SIZE METERS         Graph · PlateSize480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · PlateMix480
   8       0 … 26        20   [ ECHO LEVEL 1 L>L      Graph · PreEchoLevel480
  10       0 … 26        20   PRE- ECHO LEVEL 2 R>R   Graph · PreEchoLevel480
  12       0 … 26        15   ECHO ECHO LEVEL 3 R>L   Graph · PreEchoLevel480
  14       0 … 26        15   LEV ECHO LEVEL 4 L>R    Graph · PreEchoLevel480
  16       0 … 26         0   ELS ECHO LEVEL 5 L>L    Graph · PreEchoLevel480
  18       0 … 26         0   ] ECHO LEVEL 6 R>R      Graph · PreEchoLevel480
   7       0 … 255      115   [ ECHO DELAY 1 MS       Graph · PreEchoDelay480
   9       0 … 255      112   PRE- ECHO DELAY 2 MS    Graph · PreEchoDelay480
  11       0 … 255      230   ECHO ECHO DELAY 3 MS    Graph · PreEchoDelay480
  13       0 … 255      220   DEL ECHO DELAY 4 MS     Graph · PreEchoDelay480
  15       0 … 255        0   AYS ECHO DELAY 5 MS     Graph · PreEchoDelay480
  17       0 … 255        0   ] ECHO DELAY 6 MS       Graph · PreEchoDelay480

Signal tree at factory settings · from outputs to sources
Plate reverbs. Two delay banks, decay coefficients and output channel mixing.
Memory writes · A = 14, B = 13. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[122] · 1 ← A5 · p[129] · sum
      ├─ tap p[109] · 11042 ← A10 · p[168] · sum
      │  ├─ tap p[156] · 201 ← A9 · p[164] · sum
      │  │  ├─ tap p[156] · 201 ← ↩ A9
      │  │  ├─ tap p[145] · 132 ← A8 · p[153] · sum
      │  │  │  ├─ tap p[145] · 132 ← ↩ A8
      │  │  │  ├─ tap p[133] · 74 ← see A7
      │  │  │  └─ input L
      │  │  ├─ tap p[133] · 74 ← A7 · p[140] · sum
      │  │  │  ├─ tap p[133] · 74 ← ↩ A7
      │  │  │  └─ input L
      │  │  └─ input L
      │  ├─ tap p[145] · 132 ← see A8
      │  ├─ tap p[133] · 74 ← see A7
      │  └─ input L
      ├─ tap p[104] · 1869 ← A4 · p[33] · sum
      │  ├─ tap p[17] · 2237 ← A3 · p[25] · sum
      │  │  ├─ tap p[17] · 2237 ← ↩ A3
      │  │  ├─ tap p[13] · 866 ← see A10
      │  │  └─ tap p[8] · 3553 ← A2 · p[9] · sum
      │  │     ├─ frame −1 ← see Z1
      │  │     ├─ frame −1 ← see Z0
      │  │     └─ frame −1 ← see Z6
      │  ├─ tap p[13] · 866 ← see A10
      │  └─ tap p[8] · 3553 ← see A2
      ├─ tap p[100] · 213 ← see A4
      ├─ tap p[96] · 104 ← see A3
      ├─ tap p[92] · 2788 ← see A2
      ├─ tap p[89] · 1012 ← see A2
      ├─ tap p[86] · 672 ← A1 · p[3] · sum
      │  ├─ frame −1 ← Z1
      │  │  └─ tap p[223] · 1333 ← ↩ A1
      │  └─ frame −1 ← Z0 · sum
      │     ├─ tap p[221] · 2673 ← see A10
      │     ├─ tap p[206] · 1 ← A14 · p[217] · sum
      │     │  ├─ tap p[206] · 1 ← ↩ A14
      │     │  └─ tap p[201] · 4250 ← see A13
      │     └─ tap p[201] · 4250 ← A13 · p[202] · sum
      │        ├─ tap p[190] · 638 ← see A12
      │        ├─ tap p[186] · 4512 ← see A10
      │        ├─ tap p[180] · 1395 ← see A10
      │        ├─ tap p[178] · 1 ← see A11
      │        └─ tap p[147] · 2345 ← see B2
      ├─ tap p[83] · 3405 ← see A13
      ├─ tap p[79] · 1836 ← see A13
      ├─ tap p[48] · 22082 ← B9 · p[174] · sum
      │  ├─ tap p[163] · 264 ← B8 · p[170] · sum
      │  │  ├─ tap p[163] · 264 ← ↩ B8
      │  │  ├─ tap p[152] · 156 ← B7 · p[159] · sum
      │  │  │  ├─ tap p[152] · 156 ← ↩ B7
      │  │  │  ├─ tap p[139] · 46 ← see B6
      │  │  │  └─ input R
      │  │  ├─ tap p[139] · 46 ← B6 · p[148] · sum
      │  │  │  ├─ tap p[139] · 46 ← ↩ B6
      │  │  │  └─ input R
      │  │  └─ input R
      │  ├─ tap p[152] · 156 ← see B7
      │  ├─ tap p[139] · 46 ← see B6
      │  └─ input R
      ├─ tap p[44] · 2259 ← B2 · p[20] · sum
      │  ├─ tap p[6] · 2536 ← B1 · p[14] · sum
      │  │  ├─ tap p[6] · 2536 ← ↩ B1
      │  │  ├─ tap p[2] · 1060 ← see B9
      │  │  ├─ frame −1 ← Z3 · sum
      │  │  │  ├─ tap p[215] · 1 ← see B13
      │  │  │  └─ tap p[210] · 4951 ← see B12
      │  │  └─ frame −1 ← Z2
      │  │     └─ tap p[210] · 4951 ← see B12
      │  ├─ tap p[2] · 1060 ← see B9
      │  ├─ frame −1 ← see Z3
      │  └─ frame −1 ← see Z2
      ├─ tap p[40] · 603 ← see B2
      ├─ tap p[36] · 1587 ← see B1
      ├─ tap p[32] · 4894 ← B12 · p[212] · sum
      │  ├─ tap p[199] · 644 ← B11 · p[207] · sum
      │  │  ├─ tap p[199] · 644 ← ↩ B11
      │  │  ├─ tap p[194] · 5464 ← see B9
      │  │  ├─ tap p[188] · 1862 ← see B9
      │  │  ├─ tap p[184] · 1 ← B10 · p[191] · sum
      │  │  │  ├─ tap p[184] · 1 ← ↩ B10
      │  │  │  └─ tap p[158] · 1948 ← see A4
      │  │  └─ tap p[158] · 1948 ← see A4
      │  ├─ tap p[194] · 5464 ← see B9
      │  ├─ tap p[188] · 1862 ← see B9
      │  ├─ tap p[184] · 1 ← see B10
      │  └─ tap p[158] · 1948 ← see A4
      ├─ tap p[28] · 3417 ← see B12
      ├─ tap p[24] · 1824 ← see B12
      ├─ tap p[19] · 576 ← see B11
      ├─ tap p[69] · 272 ← see A13
      └─ tap p[115] · 4 ← see A14
Output R
└─ frame −1 ← Z5
   └─ tap p[127] · 1 ← B4 · p[125] · sum
      ├─ tap p[94] · 10754 ← see B9
      ├─ tap p[65] · 21122 ← see A10
      ├─ tap p[61] · 1098 ← see A4
      ├─ tap p[57] · 1696 ← see A3
      ├─ tap p[54] · 3496 ← see A2
      ├─ tap p[50] · 1926 ← see A2
      ├─ tap p[46] · 172 ← see A2
      ├─ tap p[42] · 4147 ← see A13
      ├─ tap p[38] · 2491 ← see A13
      ├─ tap p[30] · 1111 ← see A13
      ├─ tap p[77] · 1314 ← see B12
      ├─ tap p[74] · 1483 ← see B2
      ├─ tap p[71] · 2426 ← see B1
      ├─ tap p[67] · 943 ← see B1
      ├─ tap p[63] · 4003 ← see B12
      ├─ tap p[59] · 2416 ← see B12
      ├─ tap p[52] · 1007 ← see B12
      └─ tap p[102] · 1 ← B3 · p[116] · sum
         ├─ tap p[94] · 10754 ← see B9
         ├─ tap p[65] · 21122 ← see A10
         ├─ tap p[61] · 1098 ← see A4
         ├─ tap p[57] · 1696 ← see A3
         ├─ tap p[54] · 3496 ← see A2
         ├─ tap p[50] · 1926 ← see A2
         ├─ tap p[46] · 172 ← see A2
         ├─ tap p[42] · 4147 ← see A13
         ├─ tap p[38] · 2491 ← see A13
         ├─ tap p[30] · 1111 ← see A13
         ├─ tap p[77] · 1314 ← see B12
         ├─ tap p[74] · 1483 ← see B2
         ├─ tap p[71] · 2426 ← see B1
         ├─ tap p[67] · 943 ← see B1
         ├─ tap p[63] · 4003 ← see B12
         ├─ tap p[59] · 2416 ← see B12
         ├─ tap p[52] · 1007 ← see B12
         └─ tap p[102] · 1 ← ↩ B3
Branch Z6
└─ tap p[223] · 1333 ← see A1
Branch A12 · p[196]
├─ tap p[190] · 638 ← ↩ A12
├─ tap p[186] · 4512 ← see A10
├─ tap p[180] · 1395 ← see A10
├─ tap p[178] · 1 ← A11 · p[181] · sum
│  ├─ tap p[178] · 1 ← ↩ A11
│  └─ tap p[147] · 2345 ← see B2
└─ tap p[147] · 2345 ← see B2
Branch B13 · p[225]
├─ tap p[215] · 1 ← ↩ B13
└─ tap p[210] · 4951 ← see B12
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-189",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
// Signed diffuser ratios use the common law in src/control/diffusion480.hpp.

static constexpr Field fields[]={
    {dial(3,0,7,5,"RTL BASS MULTPLY"), Graph, ConcertPlateBass480, {}},
    {dial(2,0,63,45,"RTM RT MID SEC"), Graph, ConcertPlateRT480, {}},
    {dial(20,0,63,6,"XOV CROSSOVER HZ"), Graph, ConcertPlateCross480, {}},
    {dial(21,0,63,33,"RTC RT HF CUT HZ"), Graph, ConcertPlateLoop480, {}},
    {dial(6,0,99,31,"ATK ATTACK"), Graph, PlateAttack480, {}},
    {dial(4,0,255,9,"PDLY PREDELAY MSEC"), Graph, Predelay480, {}, {
        {2,41156,1}, {13,40962,0}, {81,40962,0}, {106,40962,0}, {180,41491,0}, {186,44608,0}, {188,41958,0}, {194,45560,0}, {221,42769,0}
    }},
    {dial(19,0,63,51,"HFC HF CUTOFF HZ"), Graph, ConcertPlateCut480, {}},
    {dial(22,0,99,41,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(0,0,31,17,"SIZ SIZE METERS"), Graph, PlateSize480, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, PlateMix480, {}},
    {dial(8,0,26,20,"[ ECHO LEVEL 1 L>L"), Graph, Normal, {
        {110, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,20,"PRE- ECHO LEVEL 2 R>R"), Graph, Normal, {
        {97, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,15,"ECHO ECHO LEVEL 3 R>L"), Graph, Normal, {
        {51, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,15,"LEV ECHO LEVEL 4 L>R"), Graph, Normal, {
        {68, PreEchoLevel480, {}},
    }},
    {dial(16,0,26,0,"ELS ECHO LEVEL 5 L>L"), Graph, Normal, {
        {114, PreEchoLevel480, {}},
    }},
    {dial(18,0,26,0,"] ECHO LEVEL 6 R>R"), Graph, Normal, {
        {101, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,115,"[ ECHO DELAY 1 MS"), Graph, Normal, {
        {109, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,112,"PRE- ECHO DELAY 2 MS"), Graph, Normal, {
        {94, PreEchoDelay480, {}, 40960},
    }},
    {dial(11,0,255,230,"ECHO ECHO DELAY 3 MS"), Graph, Normal, {
        {48, PreEchoDelay480, {}, 40960},
    }},
    {dial(13,0,255,220,"DEL ECHO DELAY 4 MS"), Graph, Normal, {
        {65, PreEchoDelay480, {}, 40960},
    }},
    {dial(15,0,255,0,"AYS ECHO DELAY 5 MS"), Graph, Normal, {
        {111, PreEchoDelay480, {}, 40960},
    }},
    {dial(17,0,255,0,"] ECHO DELAY 6 MS"), Graph, Normal, {
        {98, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-189",23,fields,nullptr,0,0,0,741};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-189","19.9 ECHO  PLATE",480,48000,2,227,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
