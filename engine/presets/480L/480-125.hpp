#pragma once
// 480L · 480-125 · 13.5 STRONG AMB.
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_125 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 13.5 STRONG AMB.
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 38, WANDER 107, SIZE 30.

Key    Range         Default  Panel label             Handler
   2       0 … 63        19   RT REVERB TIME          Graph
   3       0 … 127       34   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44        30   SIZ SIZE METERS         Graph · AmbienceSize480
   4       0 … 63        25   ROL ROLLOFF HZ          Graph · AmbienceRolloff480
   7       0 … 99        56   DIF DIFFUSION           Graph · AmbienceDiffusion480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · AmbienceMix480
   5       0 … 48        38   SPN SPIN RATE           Graph · Rate
   6       0 … 255      107   WAN WANDER              Graph · Depth
   9       0 … 1199     122   PDL PREDELAY MS         Graph · AmbiencePredelay480
  10       0 … 1199       0   IND DRY DELAY MS        Graph · AmbienceDryDelay480

Signal tree at factory settings · from outputs to sources
Ambience. The graph reads delays from two memory banks and sums them in stereo.
Memory writes · A = 12, B = 12. Delays are in samples.
Output L
└─ frame −1 ← Z3
   └─ tap p[130] · 1 ← A7 · p[136]
      └─ frame −1 ← Z0 · sum
         ├─ tap p[224] · 0 ← A1 · p[70] · sum
         │  ├─ tap p[63] · 17827 ← A2 · p[93] · sum
         │  │  ├─ tap p[76] · 4786 ← see A10
         │  │  └─ tap p[80] · 1 ← see A3
         │  ├─ tap p[41] · 16314 ← B5 · p[107] · sum
         │  │  ├─ tap p[83] · 5218 ← see B1
         │  │  └─ tap p[91] · 1 ← see B6
         │  ├─ tap p[37] · 14073 ← see B5
         │  ├─ tap p[35] · 11488 ← see B5
         │  ├─ tap p[31] · 9233 ← see B5
         │  ├─ tap p[24] · 6655 ← see B5
         │  ├─ tap p[20] · 4098 ← see B5
         │  ├─ tap p[17] · 1753 ← see B5
         │  ├─ frame −1 ← Z2
         │  │  └─ tap p[238] · 0 ← see B4
         │  ├─ frame −1 ← Z1 · sum
         │  │  ├─ tap p[184] · 7062 ← see A6
         │  │  ├─ tap p[180] · 6646 ← see A6
         │  │  ├─ tap p[176] · 6071 ← see A6
         │  │  ├─ tap p[172] · 5406 ← see A6
         │  │  ├─ tap p[168] · 5556 ← see A6
         │  │  ├─ tap p[158] · 3908 ← see A6
         │  │  ├─ tap p[150] · 3240 ← see A6
         │  │  ├─ tap p[222] · 8661 ← see B9
         │  │  ├─ tap p[219] · 8242 ← see B9
         │  │  ├─ tap p[213] · 7451 ← see B9
         │  │  ├─ tap p[210] · 6990 ← see B9
         │  │  ├─ tap p[206] · 4371 ← see B9
         │  │  ├─ tap p[202] · 3700 ← see B9
         │  │  ├─ tap p[198] · 2119 ← see B9
         │  │  ├─ tap p[194] · 2411 ← see B9
         │  │  └─ tap p[230] · 0 ← see B2
         │  ├─ tap p[56] · 14857 ← see A2
         │  ├─ tap p[53] · 12203 ← see A2
         │  ├─ tap p[49] · 10154 ← see A2
         │  ├─ tap p[47] · 8058 ← see A2
         │  ├─ tap p[43] · 5699 ← see A2
         │  ├─ tap p[39] · 3101 ← see A2
         │  └─ tap p[33] · 516 ← see A2
         ├─ tap p[215] · 8200 ← A6 · p[123] · sum
         │  ├─ tap p[105] · 420 ← A5 · p[115] · sum
         │  │  ├─ tap p[105] · 420 ← ↩ A5
         │  │  ├─ tap p[85] · 268 ← see A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  ├─ tap p[85] · 268 ← A4 · p[101] · sum
         │  │  ├─ tap p[85] · 268 ← ↩ A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  └─ tap p[89] · 1 ← A8 · p[147]
         │     └─ tap p[134] · 490 ← see A9
         ├─ tap p[190] · 5918 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 509 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 509 ← ↩ B8
         │  │  ├─ tap p[100] · 309 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 309 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 309 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 489 ← see B12
         ├─ tap p[186] · 5519 ← see B9
         ├─ tap p[182] · 5382 ← see B9
         ├─ tap p[178] · 5175 ← see B9
         ├─ tap p[174] · 5184 ← see B9
         ├─ tap p[170] · 4171 ← see B9
         ├─ tap p[166] · 3418 ← see B9
         ├─ tap p[160] · 2670 ← see B9
         ├─ tap p[208] · 8097 ← see A6
         ├─ tap p[204] · 7293 ← see A6
         ├─ tap p[200] · 6825 ← see A6
         ├─ tap p[196] · 3487 ← see A6
         ├─ tap p[192] · 2659 ← see A6
         ├─ tap p[188] · 1878 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 8200 ← see A6
            ├─ tap p[190] · 5918 ← see B9
            ├─ tap p[186] · 5519 ← see B9
            ├─ tap p[182] · 5382 ← see B9
            ├─ tap p[178] · 5175 ← see B9
            ├─ tap p[174] · 5184 ← see B9
            ├─ tap p[170] · 4171 ← see B9
            ├─ tap p[166] · 3418 ← see B9
            ├─ tap p[160] · 2670 ← see B9
            ├─ tap p[208] · 8097 ← see A6
            ├─ tap p[204] · 7293 ← see A6
            ├─ tap p[200] · 6825 ← see A6
            ├─ tap p[196] · 3487 ← see A6
            ├─ tap p[192] · 2659 ← see A6
            ├─ tap p[188] · 1878 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 8200 ← see A6
├─ tap p[190] · 5918 ← see B9
├─ tap p[186] · 5519 ← see B9
├─ tap p[182] · 5382 ← see B9
├─ tap p[178] · 5175 ← see B9
├─ tap p[174] · 5184 ← see B9
├─ tap p[170] · 4171 ← see B9
├─ tap p[166] · 3418 ← see B9
├─ tap p[160] · 2670 ← see B9
├─ tap p[208] · 8097 ← see A6
├─ tap p[204] · 7293 ← see A6
├─ tap p[200] · 6825 ← see A6
├─ tap p[196] · 3487 ← see A6
├─ tap p[192] · 2659 ← see A6
├─ tap p[188] · 1878 ← see A6
└─ tap p[217] · 1 ← see A11
Branch A3 · p[97]
├─ tap p[76] · 4786 ← see A10
└─ tap p[80] · 1 ← ↩ A3
Branch B1 · p[2]
└─ frame −1 ← see Z1
Branch B6 · p[110]
├─ tap p[83] · 5218 ← see B1
└─ tap p[91] · 1 ← ↩ B6
Branch B4 · p[87]
├─ tap p[78] · 17050 ← see B5
├─ tap p[75] · 14912 ← see B5
├─ tap p[73] · 12939 ← see B5
├─ tap p[69] · 10003 ← see B5
├─ tap p[61] · 7473 ← see B5
├─ tap p[58] · 4936 ← see B5
├─ tap p[29] · 14988 ← see A2
├─ tap p[26] · 13846 ← see A2
├─ tap p[22] · 11351 ← see A2
├─ tap p[15] · 9061 ← see A2
├─ tap p[10] · 6215 ← see A2
├─ tap p[5] · 4414 ← see A2
├─ tap p[0] · 1561 ← see A2
├─ tap p[51] · 2929 ← see B5
└─ tap p[45] · 529 ← see B5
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
    {2895110,2893125},
    {2895075,2893136},
    {2895075,2893101},
    {2895097,2893101},
    {2895062,2892790},
    {2895084,2892847},
    {2895080,2892854},
    {2895104,2893097},
    {2895087,2892850},
    {2895083,2892857},
    {2895061,2892789}
},{spinClockBand(38),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {-219,-413}, {0,-240}, {91,-160}, {80,-160},
    {-208,-424}, {91,-160}, {91,-114}, {-219,-413},
    {0,-240}, {-431,-685}, {-219,-413}, {-431,-661}
}
},{2895093,2892867},{
    {2895138,2892912},
    {2895115,2892878},
    {2895138,2892912},
    {2895104,2893097}
}};
static constexpr Spin480Spec spin=ambience480::rotation(38,107,30,ambienceClock);
static constexpr Model movement={"480-125",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=5;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,19,"RT REVERB TIME"), Graph, Normal, {
        {79, AmbienceRT, {}},
        {86, AmbienceRT, {}},
    }},
    {dial(3,0,127,34,"RTL REVERB LEVL"), Graph, AmbienceLevel480, {}},
    {dial(0,0,44,30,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,25,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,56,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,38,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(6,0,255,107,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,122,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,0,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-125",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-125","13.5 STRONG AMB.",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
