#pragma once
// 480L · 480-134 · 14.4 KITCHEN AMB.
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_134 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 14.4 KITCHEN AMB.
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 18, WANDER 2, SIZE 3.

Key    Range         Default  Panel label             Handler
   2       0 … 63        53   RT REVERB TIME          Graph
   3       0 … 127       78   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44         3   SIZ SIZE METERS         Graph · AmbienceSize480
   4       0 … 63        39   ROL ROLLOFF HZ          Graph · AmbienceRolloff480
   7       0 … 99        36   DIF DIFFUSION           Graph · AmbienceDiffusion480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · AmbienceMix480
   5       0 … 48        18   SPN SPIN RATE           Graph · Rate
   6       0 … 255        2   WAN WANDER              Graph · Depth
   9       0 … 1199      56   PDL PREDELAY MS         Graph · AmbiencePredelay480
  10       0 … 1199     354   IND DRY DELAY MS        Graph · AmbienceDryDelay480

Signal tree at factory settings · from outputs to sources
Ambience. The graph reads delays from two memory banks and sums them in stereo.
Memory writes · A = 12, B = 12. Delays are in samples.
Output L
└─ frame −1 ← Z3
   └─ tap p[130] · 1 ← A7 · p[136]
      └─ frame −1 ← Z0 · sum
         ├─ tap p[224] · 0 ← A1 · p[70] · sum
         │  ├─ tap p[63] · 2269 ← A2 · p[93] · sum
         │  │  ├─ tap p[65] · 2292 ← see B5
         │  │  ├─ tap p[76] · 610 ← see A10
         │  │  └─ tap p[80] · 1 ← see A3
         │  ├─ tap p[41] · 2076 ← B5 · p[107] · sum
         │  │  ├─ tap p[67] · 2292 ← see A2
         │  │  ├─ tap p[83] · 664 ← see B1
         │  │  └─ tap p[91] · 1 ← see B6
         │  ├─ tap p[37] · 1791 ← see B5
         │  ├─ tap p[35] · 1462 ← see B5
         │  ├─ tap p[31] · 1175 ← see B5
         │  ├─ tap p[24] · 847 ← see B5
         │  ├─ tap p[20] · 522 ← see B5
         │  ├─ tap p[17] · 223 ← see B5
         │  ├─ frame −1 ← Z2
         │  │  └─ tap p[238] · 0 ← see B4
         │  ├─ frame −1 ← Z1 · sum
         │  │  ├─ tap p[184] · 865 ← see A6
         │  │  ├─ tap p[180] · 787 ← see A6
         │  │  ├─ tap p[176] · 741 ← see A6
         │  │  ├─ tap p[172] · 725 ← see A6
         │  │  ├─ tap p[168] · 673 ← see A6
         │  │  ├─ tap p[164] · 522 ← see A6
         │  │  ├─ tap p[158] · 436 ← see A6
         │  │  ├─ tap p[150] · 431 ← see A6
         │  │  ├─ tap p[222] · 1101 ← see B9
         │  │  ├─ tap p[219] · 1048 ← see B9
         │  │  ├─ tap p[213] · 947 ← see B9
         │  │  ├─ tap p[210] · 888 ← see B9
         │  │  ├─ tap p[206] · 555 ← see B9
         │  │  ├─ tap p[202] · 489 ← see B9
         │  │  ├─ tap p[198] · 327 ← see B9
         │  │  ├─ tap p[194] · 306 ← see B9
         │  │  └─ tap p[230] · 0 ← see B2
         │  ├─ tap p[56] · 1891 ← see A2
         │  ├─ tap p[53] · 1553 ← see A2
         │  ├─ tap p[49] · 1292 ← see A2
         │  ├─ tap p[47] · 1026 ← see A2
         │  ├─ tap p[43] · 725 ← see A2
         │  ├─ tap p[39] · 395 ← see A2
         │  └─ tap p[33] · 66 ← see A2
         ├─ tap p[215] · 1042 ← A6 · p[123] · sum
         │  ├─ tap p[105] · 54 ← A5 · p[115] · sum
         │  │  ├─ tap p[105] · 54 ← ↩ A5
         │  │  ├─ tap p[85] · 34 ← see A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  ├─ tap p[85] · 34 ← A4 · p[101] · sum
         │  │  ├─ tap p[85] · 34 ← ↩ A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  └─ tap p[89] · 1 ← A8 · p[147]
         │     └─ tap p[134] · 226 ← see A9
         ├─ tap p[190] · 752 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 65 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 65 ← ↩ B8
         │  │  ├─ tap p[100] · 39 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 39 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 39 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 225 ← see B12
         ├─ tap p[186] · 701 ← see B9
         ├─ tap p[182] · 684 ← see B9
         ├─ tap p[178] · 657 ← see B9
         ├─ tap p[174] · 628 ← see B9
         ├─ tap p[170] · 474 ← see B9
         ├─ tap p[166] · 401 ← see B9
         ├─ tap p[160] · 375 ← see B9
         ├─ tap p[208] · 1029 ← see A6
         ├─ tap p[204] · 927 ← see A6
         ├─ tap p[200] · 867 ← see A6
         ├─ tap p[196] · 461 ← see A6
         ├─ tap p[192] · 305 ← see A6
         ├─ tap p[188] · 296 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 1042 ← see A6
            ├─ tap p[190] · 752 ← see B9
            ├─ tap p[186] · 701 ← see B9
            ├─ tap p[182] · 684 ← see B9
            ├─ tap p[178] · 657 ← see B9
            ├─ tap p[174] · 628 ← see B9
            ├─ tap p[170] · 474 ← see B9
            ├─ tap p[166] · 401 ← see B9
            ├─ tap p[160] · 375 ← see B9
            ├─ tap p[208] · 1029 ← see A6
            ├─ tap p[204] · 927 ← see A6
            ├─ tap p[200] · 867 ← see A6
            ├─ tap p[196] · 461 ← see A6
            ├─ tap p[192] · 305 ← see A6
            ├─ tap p[188] · 296 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 1042 ← see A6
├─ tap p[190] · 752 ← see B9
├─ tap p[186] · 701 ← see B9
├─ tap p[182] · 684 ← see B9
├─ tap p[178] · 657 ← see B9
├─ tap p[174] · 628 ← see B9
├─ tap p[170] · 474 ← see B9
├─ tap p[166] · 401 ← see B9
├─ tap p[160] · 375 ← see B9
├─ tap p[208] · 1029 ← see A6
├─ tap p[204] · 927 ← see A6
├─ tap p[200] · 867 ← see A6
├─ tap p[196] · 461 ← see A6
├─ tap p[192] · 305 ← see A6
├─ tap p[188] · 296 ← see A6
└─ tap p[217] · 1 ← see A11
Branch A3 · p[97]
├─ tap p[65] · 2292 ← see B5
├─ tap p[76] · 610 ← see A10
└─ tap p[80] · 1 ← ↩ A3
Branch B1 · p[2]
└─ frame −1 ← see Z1
Branch B6 · p[110]
├─ tap p[67] · 2292 ← see A2
├─ tap p[83] · 664 ← see B1
└─ tap p[91] · 1 ← ↩ B6
Branch B4 · p[87]
├─ tap p[78] · 2170 ← see B5
├─ tap p[75] · 1898 ← see B5
├─ tap p[73] · 1647 ← see B5
├─ tap p[69] · 1273 ← see B5
├─ tap p[61] · 951 ← see B5
├─ tap p[58] · 628 ← see B5
├─ tap p[29] · 1908 ← see A2
├─ tap p[26] · 1762 ← see A2
├─ tap p[22] · 1445 ← see A2
├─ tap p[15] · 1153 ← see A2
├─ tap p[10] · 791 ← see A2
├─ tap p[5] · 562 ← see A2
├─ tap p[0] · 199 ← see A2
├─ tap p[51] · 373 ← see B5
└─ tap p[45] · 67 ← see B5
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
    {2900634,2897400},
    {2900542,2897319},
    {2900542,2897295},
    {2900610,2897398},
    {2900610,2897398},
    {2900643,2897398},
    {2900545,2897357},
    {2900514,2897302},
    {2900543,2897309},
    {2900548,2897360},
    {2900609,2897397}
},{spinClockBand(18),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {79,59}, {79,81}, {90,81}, {-35,-22},
    {22,35}, {-24,-11}, {44,46}, {79,59},
    {22,35}, {-35,-11}, {79,59}, {-35,-11}
}
},{2900622,2897410},{
    {2900542,2897295},
    {2900656,2897422},
    {2900542,2897295},
    {2900542,2897330}
}};
static constexpr Spin480Spec spin=ambience480::rotation(18,2,3,ambienceClock);
static constexpr Model movement={"480-134",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=3;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,53,"RT REVERB TIME"), Graph, Normal, {
        {79, AmbienceRT, {}},
        {86, AmbienceRT, {}},
    }},
    {dial(3,0,127,78,"RTL REVERB LEVL"), Graph, AmbienceLevel480, {}},
    {dial(0,0,44,3,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,39,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,36,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,18,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(6,0,255,2,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,56,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,354,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-134",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-134","14.4 KITCHEN AMB.",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
