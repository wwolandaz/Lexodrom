#pragma once
// 480L · 480-180 · 18.0 OLIVERS WELL
// Preset definition. Shared DSP code in algorithms/480L/concert.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_concert(Dsp &,uint32_t,int,int);
namespace p480_180 {

static constexpr Patch dsp{kernel_480L_concert, "480L/concert", R"DSP(480L · 18.0 OLIVERS WELL
48000 Hz · 2 inputs · 2 outputs · 214 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ Two Concert heads · CHORUS 0…13 · taps 188/192 and 199/200 · weights 205/212

Key    Range         Default  Panel label             Handler
   3       0 … 9          7   RTL BASS MULTPLY        Graph · ConcertPlateBass480
   2       0 … 61        42   RTM RT MID SEC          Graph · ConcertPlateRT480
  16       0 … 63         7   XOV CROSSOVER HZ        Graph · ConcertPlateCross480
  17       0 … 63        29   RTC RT HF CUT HZ        Graph · ConcertPlateLoop480
  21       0 … 63        54   DEP DEPTH               Graph · ConcertDepth480
   4       0 … 6299     496   PDLY PRE DELAY MSEC     Graph · Predelay480
  22       0 … 13        10   CHO CHORUS              Graph · ConcertChorus480
  15       0 … 63        25   HFC HF CUTOFF HZ        Graph · ConcertPlateCut480
  19       0 … 99        90   DIF DIFFUSION           Graph · Network480
  18       0 … 99        38   DEF DEFINITION          Graph · ConcertDefinition480
   0       0 … 31        28   SIZ SIZE METERS         Graph · ConcertSize480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · ConcertMix480
   8       0 … 26        19   [ ECHO LEVEL 1 L>L      Graph · PreEchoLevel480
  10       0 … 26        19   PRE- ECHO LEVEL 2 R>R   Graph · PreEchoLevel480
  12       0 … 26        21   ECHO ECHO LEVEL 3 L>L   Graph · PreEchoLevel480
  14       0 … 26        21   LEV ECHO LEVEL 4 R>R    Graph · PreEchoLevel480
  24       0 … 26        23   ELS ECHO LEVEL 5 L>L    Graph · PreEchoLevel480
  26       0 … 26        23   ] ECHO LEVEL 6 R>R      Graph · PreEchoLevel480
   7       0 … 255       17   [ ECHO DELAY 1 MS       Graph · PreEchoDelay480
   9       0 … 255       21   PRE- ECHO DELAY 2 MS    Graph · PreEchoDelay480
  11       0 … 255        7   ECHO ECHO DELAY 3 MS    Graph · PreEchoDelay480
  13       0 … 255       12   DEL ECHO DELAY 4 MS     Graph · PreEchoDelay480
  23       0 … 255       15   AYS ECHO DELAY 5 MS     Graph · PreEchoDelay480
  25       0 … 255        9   ] ECHO DELAY 6 MS       Graph · PreEchoDelay480

Signal tree at factory settings · from outputs to sources
Concert halls. Two delay banks feed a channel mixer and chains of accumulators with 18-bit saturation.
Memory writes · A = 20, B = 20. Delays are in samples.
Output L
└─ frame −1 ← Z3 · sum
   ├─ tap p[69] · 1442 ← A8 · p[99]
   │  └─ input L
   ├─ tap p[67] · 674 ← see A8
   ├─ tap p[63] · 1634 ← see A8
   ├─ tap p[60] · 787 ← A17 · p[180] · sum
   │  ├─ tap p[156] · 3348 ← A19 · p[196] · sum
   │  │  ├─ tap p[172] · 1190 ← A2 · p[8] · sum
   │  │  │  ├─ frame −1 ← Z0 · sum
   │  │  │  │  ├─ tap p[206] · 542 ← see A20
   │  │  │  │  └─ tap p[208] · 247 ← see A16
   │  │  │  └─ frame −1 ← Z5
   │  │  │     └─ tap p[206] · 542 ← see A20
   │  │  └─ tap p[176] · 242 ← A1 · p[0]
   │  │     └─ frame −1 ← see Z0
   │  └─ tap p[160] · 494 ← A13 · p[148] · sum
   │     ├─ tap p[126] · 878 ← A15 · p[164] · sum
   │     │  ├─ tap p[140] · 2784 ← A14 · p[152] · sum
   │     │  │  ├─ tap p[140] · 2784 ← ↩ A14
   │     │  │  └─ tap p[144] · 240 ← see A12
   │     │  └─ tap p[144] · 240 ← A12 · p[136] · sum
   │     │     ├─ tap p[126] · 878 ← ↩ A15
   │     │     └─ tap p[128] · 1527 ← see A11
   │     └─ tap p[128] · 1527 ← A11 · p[132] · sum
   │        ├─ tap p[116] · 609 ← A10 · p[123] · sum
   │        │  ├─ tap p[116] · 609 ← ↩ A10
   │        │  ├─ tap p[106] · 371 ← see A9
   │        │  └─ tap p[109] · 0 ← see A5
   │        ├─ tap p[106] · 371 ← A9 · p[112] · sum
   │        │  ├─ tap p[106] · 371 ← ↩ A9
   │        │  └─ tap p[109] · 0 ← see A5
   │        └─ tap p[109] · 0 ← A5 · p[47] · sum
   │           ├─ tap p[27] · 1986 ← see A8
   │           ├─ tap p[24] · 1 ← see A3
   │           ├─ frame −1 ← see Z7
   │           └─ tap p[31] · 1 ← see A4
   ├─ tap p[46] · 278 ← B14 · p[158] · sum
   │  ├─ tap p[135] · 527 ← B16 · p[174] · sum
   │  │  ├─ tap p[151] · 2909 ← B15 · p[161] · sum
   │  │  │  ├─ tap p[151] · 2909 ← ↩ B15
   │  │  │  └─ tap p[154] · 236 ← B13 · p[145] · sum
   │  │  │     ├─ tap p[135] · 527 ← ↩ B16
   │  │  │     └─ tap p[138] · 2099 ← see B12
   │  │  └─ tap p[154] · 236 ← see B13
   │  └─ tap p[138] · 2099 ← B12 · p[142] · sum
   │     ├─ tap p[122] · 511 ← B11 · p[129] · sum
   │     │  ├─ tap p[122] · 511 ← ↩ B11
   │     │  ├─ tap p[111] · 319 ← B10 · p[118] · sum
   │     │  │  ├─ tap p[111] · 319 ← ↩ B10
   │     │  │  └─ tap p[114] · 0 ← see B6
   │     │  └─ tap p[114] · 0 ← B6 · p[54] · sum
   │     │     ├─ tap p[35] · 1986 ← see B9
   │     │     ├─ tap p[33] · 1 ← see B4
   │     │     ├─ frame −1 ← see Z6
   │     │     └─ tap p[38] · 1 ← see B5
   │     ├─ tap p[111] · 319 ← see B10
   │     └─ tap p[114] · 0 ← see B6
   ├─ tap p[52] · 60 ← see A13
   ├─ tap p[44] · 1 ← see A11
   └─ tap p[73] · 1 ← A6 · p[84] · sum
      ├─ tap p[69] · 1442 ← see A8
      ├─ tap p[67] · 674 ← see A8
      ├─ tap p[63] · 1634 ← see A8
      ├─ tap p[60] · 787 ← see A17
      ├─ tap p[46] · 278 ← see B14
      ├─ tap p[52] · 60 ← see A13
      ├─ tap p[44] · 1 ← see A11
      └─ tap p[73] · 1 ← ↩ A6
Output R
└─ frame −1 ← Z4 · sum
   ├─ tap p[77] · 866 ← B9 · p[107]
   │  └─ input R
   ├─ tap p[75] · 1154 ← see B9
   ├─ tap p[71] · 2018 ← see B9
   ├─ tap p[65] · 12 ← B18 · p[190] · sum
   │  ├─ tap p[167] · 1920 ← B3 · p[16] · sum
   │  │  ├─ frame −1 ← Z2
   │  │  │  └─ tap p[213] · 1353 ← B20 · p[203] · sum
   │  │  │     ├─ tap p[183] · 2079 ← see B1
   │  │  │     └─ tap p[186] · 209 ← see B2
   │  │  └─ tap p[2] · 281 ← B17 · p[177] · sum
   │  │     ├─ tap p[167] · 1920 ← ↩ B3
   │  │     └─ tap p[170] · 720 ← see B14
   │  └─ tap p[170] · 720 ← see B14
   ├─ tap p[40] · 447 ← see A13
   ├─ tap p[58] · 673 ← see B14
   ├─ tap p[53] · 422 ← see B12
   └─ tap p[80] · 1 ← B7 · p[89] · sum
      ├─ tap p[77] · 866 ← see B9
      ├─ tap p[75] · 1154 ← see B9
      ├─ tap p[71] · 2018 ← see B9
      ├─ tap p[65] · 12 ← see B18
      ├─ tap p[40] · 447 ← see A13
      ├─ tap p[58] · 673 ← see B14
      ├─ tap p[53] · 422 ← see B12
      └─ tap p[80] · 1 ← ↩ B7
Branch A20 · p[210]
├─ tap p[188] · 109 ← A18 · p[184] · sum
│  ├─ tap p[172] · 1190 ← see A2
│  └─ tap p[176] · 242 ← see A1
└─ tap p[192] · 110 ← see A18
Branch A16 · p[168]
├─ tap p[156] · 3348 ← see A19
└─ tap p[160] · 494 ← see A13
Branch A3 · p[21]
├─ frame −1 ← Z7
│  └─ tap p[102] · 22 ← see B18
└─ tap p[4] · 1 ← ↩ A3
Branch A4 · p[42]
├─ tap p[27] · 1986 ← see A8
├─ tap p[24] · 1 ← see A3
├─ frame −1 ← see Z7
└─ tap p[31] · 1 ← ↩ A4
Branch B4 · p[28]
├─ frame −1 ← Z6
│  └─ tap p[95] · 2250 ← see A17
└─ tap p[14] · 1 ← ↩ B4
Branch B5 · p[49]
├─ tap p[35] · 1986 ← see B9
├─ tap p[33] · 1 ← see B4
├─ frame −1 ← see Z6
└─ tap p[38] · 1 ← ↩ B5
Branch B1 · p[6]
└─ frame −1 ← Z1 · sum
   ├─ tap p[199] · 111 ← B19 · p[193] · sum
   │  ├─ tap p[183] · 2079 ← ↩ B1
   │  └─ tap p[186] · 209 ← B2 · p[10] · sum
   │     ├─ frame −1 ← see Z2
   │     └─ tap p[2] · 281 ← see B17
   └─ tap p[200] · 110 ← see B19
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr ConcertSpec concert={10,{{2774158,2774227},{2772155,2771983}}};

static constexpr Model movement={"480-180",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,&concert};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
// Signed diffuser ratios use the common law in src/control/diffusion480.hpp.

static constexpr Field fields[]={
    {dial(3,0,9,7,"RTL BASS MULTPLY"), Graph, ConcertPlateBass480, {}},
    {dial(2,0,61,42,"RTM RT MID SEC"), Graph, ConcertPlateRT480, {}},
    {dial(16,0,63,7,"XOV CROSSOVER HZ"), Graph, ConcertPlateCross480, {}},
    {dial(17,0,63,29,"RTC RT HF CUT HZ"), Graph, ConcertPlateLoop480, {}},
    {dial(21,0,63,54,"DEP DEPTH"), Graph, ConcertDepth480, {}},
    {dial(4,0,6299,496,"PDLY PRE DELAY MSEC"), Graph, Predelay480, {}, {
        {27,40002,0}, {35,40002,0}
    }},
    {dial(22,0,13,10,"CHO CHORUS"), Graph, ConcertChorus480, {}},
    {dial(15,0,63,25,"HFC HF CUTOFF HZ"), Graph, ConcertPlateCut480, {}},
    {dial(19,0,99,90,"DIF DIFFUSION"), Graph, Network480, {
        {110, DiffuserGain, {}, -96},
        {115, DiffuserGain, {}, 192},
        {117, DiffuserGain, {}, -96},
        {120, DiffuserGain, {}, -80},
        {121, DiffuserGain, {}, 192},
        {125, DiffuserGain, {}, 160},
        {127, DiffuserGain, {}, -80},
        {134, DiffuserGain, {}, 160},
    }},
    {dial(18,0,99,38,"DEF DEFINITION"), Graph, ConcertDefinition480, {}},
    {dial(0,0,31,28,"SIZ SIZE METERS"), Graph, ConcertSize480, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, ConcertMix480, {}},
    {dial(8,0,26,19,"[ ECHO LEVEL 1 L>L"), Graph, Normal, {
        {66, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,19,"PRE- ECHO LEVEL 2 R>R"), Graph, Normal, {
        {74, PreEchoLevel480, {}},
    }},
    {dial(12,0,26,21,"ECHO ECHO LEVEL 3 L>L"), Graph, Normal, {
        {68, PreEchoLevel480, {}},
    }},
    {dial(14,0,26,21,"LEV ECHO LEVEL 4 R>R"), Graph, Normal, {
        {76, PreEchoLevel480, {}},
    }},
    {dial(24,0,26,23,"ELS ECHO LEVEL 5 L>L"), Graph, Normal, {
        {72, PreEchoLevel480, {}},
    }},
    {dial(26,0,26,23,"] ECHO LEVEL 6 R>R"), Graph, Normal, {
        {79, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,17,"[ ECHO DELAY 1 MS"), Graph, Normal, {
        {63, PreEchoDelay480, {}, 40000},
    }},
    {dial(9,0,255,21,"PRE- ECHO DELAY 2 MS"), Graph, Normal, {
        {71, PreEchoDelay480, {}, 40000},
    }},
    {dial(11,0,255,7,"ECHO ECHO DELAY 3 MS"), Graph, Normal, {
        {67, PreEchoDelay480, {}, 40000},
    }},
    {dial(13,0,255,12,"DEL ECHO DELAY 4 MS"), Graph, Normal, {
        {75, PreEchoDelay480, {}, 40000},
    }},
    {dial(23,0,255,15,"AYS ECHO DELAY 5 MS"), Graph, Normal, {
        {69, PreEchoDelay480, {}, 40000},
    }},
    {dial(25,0,255,9,"] ECHO DELAY 6 MS"), Graph, Normal, {
        {77, PreEchoDelay480, {}, 40000},
    }},
};

static constexpr PanelSpec panel={"480-180",24,fields,nullptr,0,0,0,651};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-180","18.0 OLIVERS WELL",480,48000,2,214,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout480L_concert, {}, {
    {205, 244},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
