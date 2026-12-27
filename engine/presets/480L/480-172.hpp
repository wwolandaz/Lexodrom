#pragma once
// 480L · 480-172 · 18.2 MEDIUM HALL
// Preset definition. Shared DSP code in algorithms/480L/concert.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_concert(Dsp &,uint32_t,int,int);
namespace p480_172 {

static constexpr Patch dsp{kernel_480L_concert, "480L/concert", R"DSP(480L · 18.2 MEDIUM HALL
48000 Hz · 2 inputs · 2 outputs · 214 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ Two Concert heads · CHORUS 0…13 · taps 188/192 and 199/200 · weights 205/212

Key    Range         Default  Panel label             Handler
   3       0 … 9          5   RTL BASS MULTPLY        Graph · ConcertPlateBass480
   2       0 … 61        36   RTM RT MID SEC          Graph · ConcertPlateRT480
  16       0 … 63         6   XOV CROSSOVER HZ        Graph · ConcertPlateCross480
  17       0 … 63        31   RTC RT HF CUT HZ        Graph · ConcertPlateLoop480
  21       0 … 63        20   DEP DEPTH               Graph · ConcertDepth480
   4       0 … 6299      99   PDLY PRE DELAY MSEC     Graph · Predelay480
  22       0 … 13         9   CHO CHORUS              Graph · ConcertChorus480
  15       0 … 63        40   HFC HF CUTOFF HZ        Graph · ConcertPlateCut480
  19       0 … 99        69   DIF DIFFUSION           Graph · Network480
  18       0 … 99        50   DEF DEFINITION          Graph · ConcertDefinition480
   0       0 … 31        18   SIZ SIZE METERS         Graph · ConcertSize480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · ConcertMix480
   8       0 … 26         0   [ ECHO LEVEL 1 L>L      Graph · PreEchoLevel480
  10       0 … 26         0   PRE- ECHO LEVEL 2 R>R   Graph · PreEchoLevel480
  12       0 … 26         0   ECHO ECHO LEVEL 3 L>L   Graph · PreEchoLevel480
  14       0 … 26         0   LEV ECHO LEVEL 4 R>R    Graph · PreEchoLevel480
  24       0 … 26         0   ELS ECHO LEVEL 5 L>L    Graph · PreEchoLevel480
  26       0 … 26         0   ] ECHO LEVEL 6 R>R      Graph · PreEchoLevel480
   7       0 … 255        0   [ ECHO DELAY 1 MS       Graph · PreEchoDelay480
   9       0 … 255        0   PRE- ECHO DELAY 2 MS    Graph · PreEchoDelay480
  11       0 … 255        0   ECHO ECHO DELAY 3 MS    Graph · PreEchoDelay480
  13       0 … 255        0   DEL ECHO DELAY 4 MS     Graph · PreEchoDelay480
  23       0 … 255        0   AYS ECHO DELAY 5 MS     Graph · PreEchoDelay480
  25       0 … 255        0   ] ECHO DELAY 6 MS       Graph · PreEchoDelay480

Signal tree at factory settings · from outputs to sources
Concert halls. Two delay banks feed a channel mixer and chains of accumulators with 18-bit saturation.
Memory writes · A = 20, B = 20. Delays are in samples.
Output L
└─ frame −1 ← Z3 · sum
   ├─ tap p[60] · 574 ← A17 · p[180] · sum
   │  ├─ tap p[156] · 2440 ← A19 · p[196] · sum
   │  │  ├─ tap p[172] · 867 ← A2 · p[8] · sum
   │  │  │  ├─ frame −1 ← Z0 · sum
   │  │  │  │  ├─ tap p[206] · 395 ← see A20
   │  │  │  │  └─ tap p[208] · 180 ← see A16
   │  │  │  └─ frame −1 ← Z5
   │  │  │     └─ tap p[206] · 395 ← see A20
   │  │  └─ tap p[176] · 176 ← A1 · p[0]
   │  │     └─ frame −1 ← see Z0
   │  └─ tap p[160] · 360 ← A13 · p[148] · sum
   │     ├─ tap p[126] · 640 ← A15 · p[164] · sum
   │     │  ├─ tap p[140] · 2029 ← A14 · p[152] · sum
   │     │  │  ├─ tap p[140] · 2029 ← ↩ A14
   │     │  │  └─ tap p[144] · 175 ← see A12
   │     │  └─ tap p[144] · 175 ← A12 · p[136] · sum
   │     │     ├─ tap p[126] · 640 ← ↩ A15
   │     │     └─ tap p[128] · 1113 ← see A11
   │     └─ tap p[128] · 1113 ← A11 · p[132] · sum
   │        ├─ tap p[116] · 609 ← A10 · p[123] · sum
   │        │  ├─ tap p[116] · 609 ← ↩ A10
   │        │  ├─ tap p[106] · 371 ← see A9
   │        │  └─ tap p[109] · 0 ← see A5
   │        ├─ tap p[106] · 371 ← A9 · p[112] · sum
   │        │  ├─ tap p[106] · 371 ← ↩ A9
   │        │  └─ tap p[109] · 0 ← see A5
   │        └─ tap p[109] · 0 ← A5 · p[47] · sum
   │           ├─ tap p[27] · 398 ← see A8
   │           ├─ tap p[24] · 1 ← see A3
   │           ├─ frame −1 ← see Z7
   │           └─ tap p[31] · 1 ← see A4
   ├─ tap p[46] · 203 ← B14 · p[158] · sum
   │  ├─ tap p[135] · 384 ← B16 · p[174] · sum
   │  │  ├─ tap p[151] · 2120 ← B15 · p[161] · sum
   │  │  │  ├─ tap p[151] · 2120 ← ↩ B15
   │  │  │  └─ tap p[154] · 172 ← B13 · p[145] · sum
   │  │  │     ├─ tap p[135] · 384 ← ↩ B16
   │  │  │     └─ tap p[138] · 1530 ← see B12
   │  │  └─ tap p[154] · 172 ← see B13
   │  └─ tap p[138] · 1530 ← B12 · p[142] · sum
   │     ├─ tap p[122] · 511 ← B11 · p[129] · sum
   │     │  ├─ tap p[122] · 511 ← ↩ B11
   │     │  ├─ tap p[111] · 319 ← B10 · p[118] · sum
   │     │  │  ├─ tap p[111] · 319 ← ↩ B10
   │     │  │  └─ tap p[114] · 0 ← see B6
   │     │  └─ tap p[114] · 0 ← B6 · p[54] · sum
   │     │     ├─ tap p[35] · 398 ← see B9
   │     │     ├─ tap p[33] · 1 ← see B4
   │     │     ├─ frame −1 ← see Z6
   │     │     └─ tap p[38] · 1 ← see B5
   │     ├─ tap p[111] · 319 ← see B10
   │     └─ tap p[114] · 0 ← see B6
   ├─ tap p[52] · 44 ← see A13
   ├─ tap p[44] · 1 ← see A11
   └─ tap p[73] · 1 ← A6 · p[84] · sum
      ├─ tap p[60] · 574 ← see A17
      ├─ tap p[46] · 203 ← see B14
      ├─ tap p[52] · 44 ← see A13
      ├─ tap p[44] · 1 ← see A11
      └─ tap p[73] · 1 ← ↩ A6
Output R
└─ frame −1 ← Z4 · sum
   ├─ tap p[65] · 9 ← B18 · p[190] · sum
   │  ├─ tap p[167] · 1399 ← B3 · p[16] · sum
   │  │  ├─ frame −1 ← Z2
   │  │  │  └─ tap p[213] · 986 ← B20 · p[203] · sum
   │  │  │     ├─ tap p[183] · 1515 ← see B1
   │  │  │     └─ tap p[186] · 152 ← see B2
   │  │  └─ tap p[2] · 205 ← B17 · p[177] · sum
   │  │     ├─ tap p[167] · 1399 ← ↩ B3
   │  │     └─ tap p[170] · 525 ← see B14
   │  └─ tap p[170] · 525 ← see B14
   ├─ tap p[40] · 326 ← see A13
   ├─ tap p[58] · 491 ← see B14
   ├─ tap p[53] · 308 ← see B12
   └─ tap p[80] · 1 ← B7 · p[89] · sum
      ├─ tap p[65] · 9 ← see B18
      ├─ tap p[40] · 326 ← see A13
      ├─ tap p[58] · 491 ← see B14
      ├─ tap p[53] · 308 ← see B12
      └─ tap p[80] · 1 ← ↩ B7
Branch A20 · p[210]
├─ tap p[188] · 145 ← A18 · p[184] · sum
│  ├─ tap p[172] · 867 ← see A2
│  └─ tap p[176] · 176 ← see A1
└─ tap p[192] · 144 ← see A18
Branch A16 · p[168]
├─ tap p[156] · 2440 ← see A19
└─ tap p[160] · 360 ← see A13
Branch A8 · p[99]
└─ input L
Branch A3 · p[21]
├─ frame −1 ← Z7
│  └─ tap p[102] · 16 ← see B18
└─ tap p[4] · 1 ← ↩ A3
Branch A4 · p[42]
├─ tap p[27] · 398 ← see A8
├─ tap p[24] · 1 ← see A3
├─ frame −1 ← see Z7
└─ tap p[31] · 1 ← ↩ A4
Branch B9 · p[107]
└─ input R
Branch B4 · p[28]
├─ frame −1 ← Z6
│  └─ tap p[95] · 1640 ← see A17
└─ tap p[14] · 1 ← ↩ B4
Branch B5 · p[49]
├─ tap p[35] · 398 ← see B9
├─ tap p[33] · 1 ← see B4
├─ frame −1 ← see Z6
└─ tap p[38] · 1 ← ↩ B5
Branch B1 · p[6]
└─ frame −1 ← Z1 · sum
   ├─ tap p[199] · 145 ← B19 · p[193] · sum
   │  ├─ tap p[183] · 1515 ← ↩ B1
   │  └─ tap p[186] · 152 ← B2 · p[10] · sum
   │     ├─ frame −1 ← see Z2
   │     └─ tap p[2] · 205 ← see B17
   └─ tap p[200] · 144 ← see B19
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr ConcertSpec concert={9,{{2771334,2771334},{2769081,2769081}}};

static constexpr Model movement={"480-172",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,&concert};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
// Signed diffuser ratios use the common law in src/control/diffusion480.hpp.

static constexpr Field fields[]={
    {dial(3,0,9,5,"RTL BASS MULTPLY"), Graph, ConcertPlateBass480, {}},
    {dial(2,0,61,36,"RTM RT MID SEC"), Graph, ConcertPlateRT480, {}},
    {dial(16,0,63,6,"XOV CROSSOVER HZ"), Graph, ConcertPlateCross480, {}},
    {dial(17,0,63,31,"RTC RT HF CUT HZ"), Graph, ConcertPlateLoop480, {}},
    {dial(21,0,63,20,"DEP DEPTH"), Graph, ConcertDepth480, {}},
    {dial(4,0,6299,99,"PDLY PRE DELAY MSEC"), Graph, Predelay480, {}, {
        {27,40002,0}, {35,40002,0}
    }},
    {dial(22,0,13,9,"CHO CHORUS"), Graph, ConcertChorus480, {}},
    {dial(15,0,63,40,"HFC HF CUTOFF HZ"), Graph, ConcertPlateCut480, {}},
    {dial(19,0,99,69,"DIF DIFFUSION"), Graph, Network480, {
        {110, DiffuserGain, {}, -96},
        {115, DiffuserGain, {}, 192},
        {117, DiffuserGain, {}, -96},
        {120, DiffuserGain, {}, -80},
        {121, DiffuserGain, {}, 192},
        {125, DiffuserGain, {}, 160},
        {127, DiffuserGain, {}, -80},
        {134, DiffuserGain, {}, 160},
    }},
    {dial(18,0,99,50,"DEF DEFINITION"), Graph, ConcertDefinition480, {}},
    {dial(0,0,31,18,"SIZ SIZE METERS"), Graph, ConcertSize480, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, ConcertMix480, {}},
    {dial(8,0,26,0,"[ ECHO LEVEL 1 L>L"), Graph, Normal, {
        {66, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,0,"PRE- ECHO LEVEL 2 R>R"), Graph, Normal, {
        {74, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,0,"ECHO ECHO LEVEL 3 L>L"), Graph, Normal, {
        {68, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,0,"LEV ECHO LEVEL 4 R>R"), Graph, Normal, {
        {76, PreEchoLevel480, {}},
    }},
    {dial(24,0,26,0,"ELS ECHO LEVEL 5 L>L"), Graph, Normal, {
        {72, PreEchoLevel480, {}},
    }},
    {dial(26,0,26,0,"] ECHO LEVEL 6 R>R"), Graph, Normal, {
        {79, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,0,"[ ECHO DELAY 1 MS"), Graph, Normal, {
        {63, PreEchoDelay480, {}, 40000},
    }},
    {dial(9,0,255,0,"PRE- ECHO DELAY 2 MS"), Graph, Normal, {
        {71, PreEchoDelay480, {}, 40000},
    }},
    {dial(11,0,255,0,"ECHO ECHO DELAY 3 MS"), Graph, Normal, {
        {67, PreEchoDelay480, {}, 40000},
    }},
    {dial(13,0,255,0,"DEL ECHO DELAY 4 MS"), Graph, Normal, {
        {75, PreEchoDelay480, {}, 40000},
    }},
    {dial(23,0,255,0,"AYS ECHO DELAY 5 MS"), Graph, Normal, {
        {69, PreEchoDelay480, {}, 40000},
    }},
    {dial(25,0,255,0,"] ECHO DELAY 6 MS"), Graph, Normal, {
        {77, PreEchoDelay480, {}, 40000},
    }},
};

static constexpr PanelSpec panel={"480-172",24,fields,nullptr,0,0,0,651};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-172","18.2 MEDIUM HALL",480,48000,2,214,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_concert, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
