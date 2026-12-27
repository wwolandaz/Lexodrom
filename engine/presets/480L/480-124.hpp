#pragma once
// 480L · 480-124 · 13.4 SM  AMBIENCE
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_124 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 13.4 SM  AMBIENCE
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 34, WANDER 76, SIZE 14.

Key    Range         Default  Panel label             Handler
   2       0 … 63        47   RT REVERB TIME          Graph
   3       0 … 127       71   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44        14   SIZ SIZE METERS         Graph · AmbienceSize480
   4       0 … 63        20   ROL ROLLOFF HZ          Graph · AmbienceRolloff480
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
         │  ├─ tap p[63] · 8590 ← A2 · p[93] · sum
         │  │  ├─ tap p[65] · 8676 ← see B5
         │  │  ├─ tap p[76] · 2307 ← see A10
         │  │  └─ tap p[80] · 1 ← see A3
         │  ├─ tap p[41] · 7861 ← B5 · p[107] · sum
         │  │  ├─ tap p[67] · 8676 ← see A2
         │  │  ├─ tap p[83] · 2514 ← see B1
         │  │  └─ tap p[91] · 1 ← see B6
         │  ├─ tap p[37] · 6781 ← see B5
         │  ├─ tap p[35] · 5535 ← see B5
         │  ├─ tap p[31] · 4449 ← see B5
         │  ├─ tap p[24] · 3207 ← see B5
         │  ├─ tap p[20] · 1975 ← see B5
         │  ├─ tap p[17] · 845 ← see B5
         │  ├─ frame −1 ← Z2
         │  │  └─ tap p[238] · 0 ← see B4
         │  ├─ frame −1 ← Z1 · sum
         │  │  ├─ tap p[184] · 3535 ← see A6
         │  │  ├─ tap p[180] · 2652 ← see A6
         │  │  ├─ tap p[176] · 3050 ← see A6
         │  │  ├─ tap p[172] · 2456 ← see A6
         │  │  ├─ tap p[168] · 2809 ← see A6
         │  │  ├─ tap p[164] · 1982 ← see A6
         │  │  ├─ tap p[150] · 1480 ← see A6
         │  │  ├─ tap p[222] · 4172 ← see B9
         │  │  ├─ tap p[219] · 3970 ← see B9
         │  │  ├─ tap p[213] · 3589 ← see B9
         │  │  ├─ tap p[210] · 3367 ← see B9
         │  │  ├─ tap p[206] · 2105 ← see B9
         │  │  ├─ tap p[202] · 1702 ← see B9
         │  │  ├─ tap p[198] · 1579 ← see B9
         │  │  ├─ tap p[194] · 1160 ← see B9
         │  │  └─ tap p[230] · 0 ← see B2
         │  ├─ tap p[56] · 7159 ← see A2
         │  ├─ tap p[53] · 5880 ← see A2
         │  ├─ tap p[49] · 4893 ← see A2
         │  ├─ tap p[47] · 3883 ← see A2
         │  ├─ tap p[43] · 2746 ← see A2
         │  ├─ tap p[39] · 1494 ← see A2
         │  └─ tap p[33] · 249 ← see A2
         ├─ tap p[215] · 3950 ← A6 · p[123] · sum
         │  ├─ tap p[105] · 202 ← A5 · p[115] · sum
         │  │  ├─ tap p[105] · 202 ← ↩ A5
         │  │  ├─ tap p[85] · 129 ← see A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  ├─ tap p[85] · 129 ← A4 · p[101] · sum
         │  │  ├─ tap p[85] · 129 ← ↩ A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  └─ tap p[89] · 1 ← A8 · p[147]
         │     └─ tap p[134] · 2 ← see A9
         ├─ tap p[190] · 2851 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 245 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 245 ← ↩ B8
         │  │  ├─ tap p[100] · 149 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 149 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 149 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 1 ← see B12
         ├─ tap p[186] · 2658 ← see B9
         ├─ tap p[182] · 2592 ← see B9
         ├─ tap p[178] · 2493 ← see B9
         ├─ tap p[174] · 2380 ← see B9
         ├─ tap p[170] · 1459 ← see B9
         ├─ tap p[166] · 1522 ← see B9
         ├─ tap p[160] · 1138 ← see B9
         ├─ tap p[208] · 3901 ← see A6
         ├─ tap p[204] · 3513 ← see A6
         ├─ tap p[200] · 3288 ← see A6
         ├─ tap p[196] · 1603 ← see A6
         ├─ tap p[192] · 1412 ← see A6
         ├─ tap p[188] · 1463 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 3950 ← see A6
            ├─ tap p[190] · 2851 ← see B9
            ├─ tap p[186] · 2658 ← see B9
            ├─ tap p[182] · 2592 ← see B9
            ├─ tap p[178] · 2493 ← see B9
            ├─ tap p[174] · 2380 ← see B9
            ├─ tap p[170] · 1459 ← see B9
            ├─ tap p[166] · 1522 ← see B9
            ├─ tap p[160] · 1138 ← see B9
            ├─ tap p[208] · 3901 ← see A6
            ├─ tap p[204] · 3513 ← see A6
            ├─ tap p[200] · 3288 ← see A6
            ├─ tap p[196] · 1603 ← see A6
            ├─ tap p[192] · 1412 ← see A6
            ├─ tap p[188] · 1463 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 3950 ← see A6
├─ tap p[190] · 2851 ← see B9
├─ tap p[186] · 2658 ← see B9
├─ tap p[182] · 2592 ← see B9
├─ tap p[178] · 2493 ← see B9
├─ tap p[174] · 2380 ← see B9
├─ tap p[170] · 1459 ← see B9
├─ tap p[166] · 1522 ← see B9
├─ tap p[160] · 1138 ← see B9
├─ tap p[208] · 3901 ← see A6
├─ tap p[204] · 3513 ← see A6
├─ tap p[200] · 3288 ← see A6
├─ tap p[196] · 1603 ← see A6
├─ tap p[192] · 1412 ← see A6
├─ tap p[188] · 1463 ← see A6
└─ tap p[217] · 1 ← see A11
Branch A3 · p[97]
├─ tap p[65] · 8676 ← see B5
├─ tap p[76] · 2307 ← see A10
└─ tap p[80] · 1 ← ↩ A3
Branch B1 · p[2]
└─ frame −1 ← see Z1
Branch B6 · p[110]
├─ tap p[67] · 8676 ← see A2
├─ tap p[83] · 2514 ← see B1
└─ tap p[91] · 1 ← ↩ B6
Branch B4 · p[87]
├─ tap p[78] · 8215 ← see B5
├─ tap p[75] · 7185 ← see B5
├─ tap p[73] · 6234 ← see B5
├─ tap p[69] · 4820 ← see B5
├─ tap p[61] · 3601 ← see B5
├─ tap p[58] · 2379 ← see B5
├─ tap p[29] · 7222 ← see A2
├─ tap p[26] · 6672 ← see A2
├─ tap p[22] · 5469 ← see A2
├─ tap p[15] · 4366 ← see A2
├─ tap p[10] · 2995 ← see A2
├─ tap p[5] · 2127 ← see A2
├─ tap p[0] · 752 ← see A2
├─ tap p[51] · 1411 ← see B5
└─ tap p[45] · 255 ← see B5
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
    {2897799,2895818},
    {2897810,2895783},
    {2897775,2895794},
    {2897775,2895805},
    {2897786,2895816},
    {2897614,2895640},
    {2897632,2895647},
    {2897782,2895812},
    {2897628,2895643},
    {2897635,2895650},
    {2897648,2895628}
},{spinClockBand(34),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {45,-253}, {23,-238}, {-121,-159}, {125,-173},
    {-121,-170}, {-121,-159}, {-121,-159}, {45,-253},
    {125,-173}, {34,-238}, {125,-173}, {23,-238}
}
},{2897888,2895885},{
    {2897880,2895656},
    {2897845,2895621},
    {2897443,2895434},
    {2897786,2895816}
}};
static constexpr Spin480Spec spin=ambience480::rotation(34,76,14,ambienceClock);
static constexpr Model movement={"480-124",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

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
    {dial(0,0,44,14,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,20,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,75,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,34,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(6,0,255,76,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,0,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,0,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-124",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-124","13.4 SM  AMBIENCE",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
