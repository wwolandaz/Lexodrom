#pragma once
// 480L · 480-121 · 13.1 VERY LG AMB
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_121 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 13.1 VERY LG AMB
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 34, WANDER 76, SIZE 44.

Key    Range         Default  Panel label             Handler
   2       0 … 63        47   RT REVERB TIME          Graph
   3       0 … 127       71   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44        44   SIZ SIZE METERS         Graph · AmbienceSize480
   4       0 … 63        23   ROL ROLLOFF HZ          Graph · AmbienceRolloff480
   7       0 … 99        75   DIF DIFFUSION           Graph · AmbienceDiffusion480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · AmbienceMix480
   5       0 … 48        34   SPN SPIN RATE           Graph · Rate
   6       0 … 255       76   WAN WANDER              Graph · Depth
   9       0 … 1199       0   PDL PREDELAY MS         Graph · AmbiencePredelay480
  10       0 … 1199       0   IND DRY DELAY MS        Graph · AmbienceDryDelay480

Signal tree at factory settings · from outputs to sources
Ambience. The graph reads delays from two memory banks and sums them in stereo.
Memory writes · A = 12, B = 12. Delays are in samples.
Output L
└─ frame −1 ← Z3
   └─ tap p[130] · 1 ← A7 · p[136]
      └─ frame −1 ← Z0 · sum
         ├─ tap p[224] · 0 ← A1 · p[70] · sum
         │  ├─ tap p[63] · 25930 ← A2 · p[93] · sum
         │  │  ├─ tap p[65] · 26190 ← see B5
         │  │  ├─ tap p[76] · 6961 ← see A10
         │  │  └─ tap p[80] · 1 ← see A3
         │  ├─ tap p[41] · 23730 ← B5 · p[107] · sum
         │  │  ├─ tap p[67] · 26190 ← see A2
         │  │  ├─ tap p[83] · 7590 ← see B1
         │  │  └─ tap p[91] · 1 ← see B6
         │  ├─ tap p[37] · 20470 ← see B5
         │  ├─ tap p[35] · 16710 ← see B5
         │  ├─ tap p[31] · 13430 ← see B5
         │  ├─ tap p[24] · 9680 ← see B5
         │  ├─ tap p[20] · 5960 ← see B5
         │  ├─ tap p[17] · 2550 ← see B5
         │  ├─ frame −1 ← Z2
         │  │  └─ tap p[238] · 0 ← see B4
         │  ├─ frame −1 ← Z1 · sum
         │  │  ├─ tap p[184] · 10156 ← see A6
         │  │  ├─ tap p[180] · 8691 ← see A6
         │  │  ├─ tap p[176] · 8721 ← see A6
         │  │  ├─ tap p[172] · 7994 ← see A6
         │  │  ├─ tap p[168] · 7966 ← see A6
         │  │  ├─ tap p[164] · 5988 ← see A6
         │  │  ├─ tap p[150] · 4784 ← see A6
         │  │  ├─ tap p[222] · 12599 ← see B9
         │  │  ├─ tap p[219] · 11989 ← see B9
         │  │  ├─ tap p[213] · 10839 ← see B9
         │  │  ├─ tap p[210] · 10169 ← see B9
         │  │  ├─ tap p[206] · 6359 ← see B9
         │  │  ├─ tap p[202] · 5454 ← see B9
         │  │  ├─ tap p[198] · 4087 ← see B9
         │  │  ├─ tap p[194] · 3508 ← see B9
         │  │  └─ tap p[230] · 0 ← see B2
         │  ├─ tap p[56] · 21610 ← see A2
         │  ├─ tap p[53] · 17750 ← see A2
         │  ├─ tap p[49] · 14770 ← see A2
         │  ├─ tap p[47] · 11720 ← see A2
         │  ├─ tap p[43] · 8290 ← see A2
         │  ├─ tap p[39] · 4510 ← see A2
         │  └─ tap p[33] · 750 ← see A2
         ├─ tap p[215] · 11929 ← A6 · p[123] · sum
         │  ├─ tap p[105] · 610 ← A5 · p[115] · sum
         │  │  ├─ tap p[105] · 610 ← ↩ A5
         │  │  ├─ tap p[85] · 390 ← see A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  ├─ tap p[85] · 390 ← A4 · p[101] · sum
         │  │  ├─ tap p[85] · 390 ← ↩ A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  └─ tap p[89] · 1 ← A8 · p[147]
         │     └─ tap p[134] · 2 ← see A9
         ├─ tap p[190] · 8609 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 740 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 740 ← ↩ B8
         │  │  ├─ tap p[100] · 450 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 450 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 450 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 1 ← see B12
         ├─ tap p[186] · 8029 ← see B9
         ├─ tap p[182] · 7829 ← see B9
         ├─ tap p[178] · 7529 ← see B9
         ├─ tap p[174] · 7189 ← see B9
         ├─ tap p[170] · 5091 ← see B9
         ├─ tap p[166] · 4599 ← see B9
         ├─ tap p[160] · 4014 ← see B9
         ├─ tap p[208] · 11779 ← see A6
         ├─ tap p[204] · 10609 ← see A6
         ├─ tap p[200] · 9929 ← see A6
         ├─ tap p[196] · 5141 ← see A6
         ├─ tap p[192] · 3753 ← see A6
         ├─ tap p[188] · 3737 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 11929 ← see A6
            ├─ tap p[190] · 8609 ← see B9
            ├─ tap p[186] · 8029 ← see B9
            ├─ tap p[182] · 7829 ← see B9
            ├─ tap p[178] · 7529 ← see B9
            ├─ tap p[174] · 7189 ← see B9
            ├─ tap p[170] · 5091 ← see B9
            ├─ tap p[166] · 4599 ← see B9
            ├─ tap p[160] · 4014 ← see B9
            ├─ tap p[208] · 11779 ← see A6
            ├─ tap p[204] · 10609 ← see A6
            ├─ tap p[200] · 9929 ← see A6
            ├─ tap p[196] · 5141 ← see A6
            ├─ tap p[192] · 3753 ← see A6
            ├─ tap p[188] · 3737 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 11929 ← see A6
├─ tap p[190] · 8609 ← see B9
├─ tap p[186] · 8029 ← see B9
├─ tap p[182] · 7829 ← see B9
├─ tap p[178] · 7529 ← see B9
├─ tap p[174] · 7189 ← see B9
├─ tap p[170] · 5091 ← see B9
├─ tap p[166] · 4599 ← see B9
├─ tap p[160] · 4014 ← see B9
├─ tap p[208] · 11779 ← see A6
├─ tap p[204] · 10609 ← see A6
├─ tap p[200] · 9929 ← see A6
├─ tap p[196] · 5141 ← see A6
├─ tap p[192] · 3753 ← see A6
├─ tap p[188] · 3737 ← see A6
└─ tap p[217] · 1 ← see A11
Branch A3 · p[97]
├─ tap p[65] · 26190 ← see B5
├─ tap p[76] · 6961 ← see A10
└─ tap p[80] · 1 ← ↩ A3
Branch B1 · p[2]
└─ frame −1 ← see Z1
Branch B6 · p[110]
├─ tap p[67] · 26190 ← see A2
├─ tap p[83] · 7590 ← see B1
└─ tap p[91] · 1 ← ↩ B6
Branch B4 · p[87]
├─ tap p[78] · 24800 ← see B5
├─ tap p[75] · 21690 ← see B5
├─ tap p[73] · 18820 ← see B5
├─ tap p[69] · 14550 ← see B5
├─ tap p[61] · 10870 ← see B5
├─ tap p[58] · 7180 ← see B5
├─ tap p[29] · 21800 ← see A2
├─ tap p[26] · 20140 ← see A2
├─ tap p[22] · 16510 ← see A2
├─ tap p[15] · 13180 ← see A2
├─ tap p[10] · 9040 ← see A2
├─ tap p[5] · 6420 ← see A2
├─ tap p[0] · 2270 ← see A2
├─ tap p[51] · 4260 ← see B5
└─ tap p[45] · 770 ← see B5
Branch B2 · p[7]
└─ frame −1 ← see Z1
Branch A9 · p[152]
└─ input L
Branch B12 · p[161]
└─ input R
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// SPIN and WANDER use the shared seven-pair scan. Times in 1/80-frame ticks.
static constexpr AmbienceClock ambienceClock={{
    // SPIN octaves, then 36/38, 37, 45 and 46 (ticks before frame zero)
    {2897922,2895668},
    {2897933,2895679},
    {2897898,2895690},
    {2897898,2895666},
    {2897898,2895666},
    {2897944,2895677},
    {2897951,2895673},
    {2897940,2895662},
    {2897821,2895854},
    {2897908,2895676},
    {2897852,2895839}
},{spinClockBand(34),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {-64,162}, {-442,-220}, {-431,-220}, {-110,162},
    {30,254}, {30,-11}, {-123,127}, {-50,-56},
    {-442,-220}, {-77,151}, {-64,162}, {-110,151}
}
},{2897829,2895575},{
    {2897818,2895575},
    {2897849,2895873},
    {2897853,2895610},
    {2897898,2895666}
}};
static constexpr Spin480Spec spin=ambience480::rotation(34,76,44,ambienceClock);
static constexpr Model movement={"480-121",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=5;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,47,"RT REVERB TIME"), Graph, Normal, {
        {79, AmbienceRT, {}},
        {86, AmbienceRT, {}},
    }},
    {dial(3,0,127,71,"RTL REVERB LEVL"), Graph, AmbienceLevel480, {}},
    {dial(0,0,44,44,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,23,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,75,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,34,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(6,0,255,76,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,0,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,0,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-121",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-121","13.1 VERY LG AMB",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
