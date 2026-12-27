#pragma once
// 480L · 480-129 · 13.9 CLOSET
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_129 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 13.9 CLOSET
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN → two groups of 7 tap pairs. At WANDER 0, only gains change.
Factory codes SPIN 0, WANDER 0. inactiveSpin sets the preroll phases.

Key    Range         Default  Panel label             Handler
   2       0 … 63        45   RT REVERB TIME          Graph
   3       0 … 127      106   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44         7   SIZ SIZE METERS         Graph · AmbienceSize480
   4       0 … 63        13   ROL ROLLOFF HZ          Graph · AmbienceRolloff480
   7       0 … 99        99   DIF DIFFUSION           Graph · AmbienceDiffusion480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · AmbienceMix480
   5       0 … 48         0   SPN SPIN RATE           Controller · Rate
   6       0 … 255        0   WAN WANDER              Controller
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
         │  ├─ tap p[63] · 4537 ← A2 · p[93] · sum
         │  │  ├─ tap p[65] · 4583 ← see B5
         │  │  ├─ tap p[76] · 1219 ← see A10
         │  │  └─ tap p[80] · 1 ← see A3
         │  ├─ tap p[41] · 4152 ← B5 · p[107] · sum
         │  │  ├─ tap p[67] · 4583 ← see A2
         │  │  ├─ tap p[83] · 1328 ← see B1
         │  │  └─ tap p[91] · 1 ← see B6
         │  ├─ tap p[37] · 3582 ← see B5
         │  ├─ tap p[35] · 2924 ← see B5
         │  ├─ tap p[31] · 2350 ← see B5
         │  ├─ tap p[24] · 1694 ← see B5
         │  ├─ tap p[20] · 1043 ← see B5
         │  ├─ tap p[17] · 446 ← see B5
         │  ├─ frame −1 ← Z2
         │  │  └─ tap p[238] · 0 ← see B4
         │  ├─ frame −1 ← Z1 · sum
         │  │  ├─ tap p[184] · 1731 ← see A6
         │  │  ├─ tap p[180] · 1579 ← see A6
         │  │  ├─ tap p[176] · 1483 ← see A6
         │  │  ├─ tap p[172] · 1448 ← see A6
         │  │  ├─ tap p[168] · 1348 ← see A6
         │  │  ├─ tap p[164] · 1047 ← see A6
         │  │  ├─ tap p[158] · 874 ← see A6
         │  │  ├─ tap p[150] · 863 ← see A6
         │  │  ├─ tap p[222] · 2204 ← see B9
         │  │  ├─ tap p[219] · 2097 ← see B9
         │  │  ├─ tap p[213] · 1896 ← see B9
         │  │  ├─ tap p[210] · 1778 ← see B9
         │  │  ├─ tap p[206] · 1112 ← see B9
         │  │  ├─ tap p[202] · 980 ← see B9
         │  │  ├─ tap p[198] · 655 ← see B9
         │  │  ├─ tap p[194] · 613 ← see B9
         │  │  └─ tap p[230] · 0 ← see B2
         │  ├─ tap p[56] · 3781 ← see A2
         │  ├─ tap p[53] · 3106 ← see A2
         │  ├─ tap p[49] · 2584 ← see A2
         │  ├─ tap p[47] · 2051 ← see A2
         │  ├─ tap p[43] · 1450 ← see A2
         │  ├─ tap p[39] · 789 ← see A2
         │  └─ tap p[33] · 131 ← see A2
         ├─ tap p[215] · 2086 ← A6 · p[123] · sum
         │  ├─ tap p[105] · 107 ← A5 · p[115] · sum
         │  │  ├─ tap p[105] · 107 ← ↩ A5
         │  │  ├─ tap p[85] · 68 ← see A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  ├─ tap p[85] · 68 ← A4 · p[101] · sum
         │  │  ├─ tap p[85] · 68 ← ↩ A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  └─ tap p[89] · 1 ← A8 · p[147]
         │     └─ tap p[134] · 2 ← see A9
         ├─ tap p[190] · 1505 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 130 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 130 ← ↩ B8
         │  │  ├─ tap p[100] · 78 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 78 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 78 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 1 ← see B12
         ├─ tap p[186] · 1404 ← see B9
         ├─ tap p[182] · 1369 ← see B9
         ├─ tap p[178] · 1316 ← see B9
         ├─ tap p[174] · 1257 ← see B9
         ├─ tap p[170] · 949 ← see B9
         ├─ tap p[166] · 804 ← see B9
         ├─ tap p[160] · 751 ← see B9
         ├─ tap p[208] · 2060 ← see A6
         ├─ tap p[204] · 1855 ← see A6
         ├─ tap p[200] · 1736 ← see A6
         ├─ tap p[196] · 924 ← see A6
         ├─ tap p[192] · 611 ← see A6
         ├─ tap p[188] · 594 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 2086 ← see A6
            ├─ tap p[190] · 1505 ← see B9
            ├─ tap p[186] · 1404 ← see B9
            ├─ tap p[182] · 1369 ← see B9
            ├─ tap p[178] · 1316 ← see B9
            ├─ tap p[174] · 1257 ← see B9
            ├─ tap p[170] · 949 ← see B9
            ├─ tap p[166] · 804 ← see B9
            ├─ tap p[160] · 751 ← see B9
            ├─ tap p[208] · 2060 ← see A6
            ├─ tap p[204] · 1855 ← see A6
            ├─ tap p[200] · 1736 ← see A6
            ├─ tap p[196] · 924 ← see A6
            ├─ tap p[192] · 611 ← see A6
            ├─ tap p[188] · 594 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 2086 ← see A6
├─ tap p[190] · 1505 ← see B9
├─ tap p[186] · 1404 ← see B9
├─ tap p[182] · 1369 ← see B9
├─ tap p[178] · 1316 ← see B9
├─ tap p[174] · 1257 ← see B9
├─ tap p[170] · 949 ← see B9
├─ tap p[166] · 804 ← see B9
├─ tap p[160] · 751 ← see B9
├─ tap p[208] · 2060 ← see A6
├─ tap p[204] · 1855 ← see A6
├─ tap p[200] · 1736 ← see A6
├─ tap p[196] · 924 ← see A6
├─ tap p[192] · 611 ← see A6
├─ tap p[188] · 594 ← see A6
└─ tap p[217] · 1 ← see A11
Branch A3 · p[97]
├─ tap p[65] · 4583 ← see B5
├─ tap p[76] · 1219 ← see A10
└─ tap p[80] · 1 ← ↩ A3
Branch B1 · p[2]
└─ frame −1 ← see Z1
Branch B6 · p[110]
├─ tap p[67] · 4583 ← see A2
├─ tap p[83] · 1328 ← see B1
└─ tap p[91] · 1 ← ↩ B6
Branch B4 · p[87]
├─ tap p[78] · 4340 ← see B5
├─ tap p[75] · 3795 ← see B5
├─ tap p[73] · 3293 ← see B5
├─ tap p[69] · 2546 ← see B5
├─ tap p[61] · 1902 ← see B5
├─ tap p[58] · 1256 ← see B5
├─ tap p[29] · 3815 ← see A2
├─ tap p[26] · 3524 ← see A2
├─ tap p[22] · 2889 ← see A2
├─ tap p[15] · 2306 ← see A2
├─ tap p[10] · 1582 ← see A2
├─ tap p[5] · 1123 ← see A2
├─ tap p[0] · 397 ← see A2
├─ tap p[51] · 745 ← see B5
└─ tap p[45] · 134 ← see B5
Branch B2 · p[7]
└─ frame −1 ← see Z1
Branch A9 · p[152]
└─ input L
Branch B12 · p[161]
└─ input R
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-129",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// SPIN and WANDER use the shared seven-pair scan. Times in 1/80-frame ticks.
static constexpr AmbienceClock ambienceClock={{
    // SPIN octaves, then 36/38, 37, 45 and 46 (ticks before frame zero)
    {2900364,2897126},
    {2900329,2897137},
    {2900329,2897148},
    {2900340,2897159},
    {2900362,2897124},
    {2900327,2897135},
    {2900231,2896993},
    {2900358,2897120},
    {2900365,2897138},
    {2900326,2897134},
    {2900361,2897123}
},{spinClockBand(34),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {195,207}, {-11,12}, {195,207}, {195,207},
    {206,207}, {195,207}, {-11,12}, {301,300},
    {35,47}, {807,830}, {195,207}, {-11,12}
}
}};
static constexpr Spin480Spec inactiveSpin=ambience480::rotation(0,0,7,ambienceClock);
static constexpr Options options=[] {
    Options opts{};
    opts.inactiveSpin=&inactiveSpin;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,45,"RT REVERB TIME"), Graph, Normal, {
        {79, AmbienceRT, {}},
        {86, AmbienceRT, {}},
    }},
    {dial(3,0,127,106,"RTL REVERB LEVL"), Graph, AmbienceLevel480, {}},
    {dial(0,0,44,7,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,13,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,99,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,0,"SPN SPIN RATE"), Controller, Rate, {}},
    {dial(6,0,255,0,"WAN WANDER"), Controller, Normal, {}},
    {dial(9,0,1199,0,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,0,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-129",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-129","13.9 CLOSET",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
