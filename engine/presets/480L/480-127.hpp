#pragma once
// 480L · 480-127 · 13.7 AMB. HALL
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_127 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 13.7 AMB. HALL
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 29, WANDER 185, SIZE 40.

Key    Range         Default  Panel label             Handler
   2       0 … 63        47   RT REVERB TIME          Graph
   3       0 … 127      106   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44        40   SIZ SIZE METERS         Graph · AmbienceSize480
   4       0 … 63        19   ROL ROLLOFF HZ          Graph · AmbienceRolloff480
   7       0 … 99        94   DIF DIFFUSION           Graph · AmbienceDiffusion480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · AmbienceMix480
   5       0 … 48        29   SPN SPIN RATE           Graph · Rate
   6       0 … 255      185   WAN WANDER              Graph · Depth
   9       0 … 1199     325   PDL PREDELAY MS         Graph · AmbiencePredelay480
  10       0 … 1199       0   IND DRY DELAY MS        Graph · AmbienceDryDelay480

Signal tree at factory settings · from outputs to sources
Ambience. The graph reads delays from two memory banks and sums them in stereo.
Memory writes · A = 12, B = 12. Delays are in samples.
Output L
└─ frame −1 ← Z3
   └─ tap p[130] · 1 ← A7 · p[136]
      └─ frame −1 ← Z0 · sum
         ├─ tap p[224] · 0 ← A1 · p[70] · sum
         │  ├─ tap p[63] · 23661 ← A2 · p[93] · sum
         │  │  ├─ tap p[65] · 23898 ← see B5
         │  │  ├─ tap p[76] · 6352 ← see A10
         │  │  └─ tap p[80] · 1 ← see A3
         │  ├─ tap p[41] · 21654 ← B5 · p[107] · sum
         │  │  ├─ tap p[67] · 23898 ← see A2
         │  │  ├─ tap p[83] · 6925 ← see B1
         │  │  └─ tap p[91] · 1 ← see B6
         │  ├─ tap p[37] · 18679 ← see B5
         │  ├─ tap p[35] · 15248 ← see B5
         │  ├─ tap p[31] · 12255 ← see B5
         │  ├─ tap p[24] · 8833 ← see B5
         │  ├─ tap p[20] · 5439 ← see B5
         │  ├─ tap p[17] · 2327 ← see B5
         │  ├─ frame −1 ← Z2
         │  │  └─ tap p[238] · 0 ← see B4
         │  ├─ frame −1 ← Z1 · sum
         │  │  ├─ tap p[184] · 9032 ← see A6
         │  │  ├─ tap p[180] · 8677 ← see A6
         │  │  ├─ tap p[176] · 7737 ← see A6
         │  │  ├─ tap p[172] · 7269 ← see A6
         │  │  ├─ tap p[168] · 7034 ← see A6
         │  │  ├─ tap p[164] · 5463 ← see A6
         │  │  ├─ tap p[158] · 4561 ← see A6
         │  │  ├─ tap p[150] · 4351 ← see A6
         │  │  ├─ tap p[222] · 11496 ← see B9
         │  │  ├─ tap p[219] · 10939 ← see B9
         │  │  ├─ tap p[213] · 9890 ← see B9
         │  │  ├─ tap p[210] · 9279 ← see B9
         │  │  ├─ tap p[206] · 5802 ← see B9
         │  │  ├─ tap p[202] · 5118 ← see B9
         │  │  ├─ tap p[198] · 3420 ← see B9
         │  │  ├─ tap p[194] · 3200 ← see B9
         │  │  └─ tap p[230] · 0 ← see B2
         │  ├─ tap p[56] · 19719 ← see A2
         │  ├─ tap p[53] · 16197 ← see A2
         │  ├─ tap p[49] · 13478 ← see A2
         │  ├─ tap p[47] · 10695 ← see A2
         │  ├─ tap p[43] · 7565 ← see A2
         │  ├─ tap p[39] · 4115 ← see A2
         │  └─ tap p[33] · 684 ← see A2
         ├─ tap p[215] · 10885 ← A6 · p[123] · sum
         │  ├─ tap p[105] · 556 ← A5 · p[115] · sum
         │  │  ├─ tap p[105] · 556 ← ↩ A5
         │  │  ├─ tap p[85] · 356 ← see A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  ├─ tap p[85] · 356 ← A4 · p[101] · sum
         │  │  ├─ tap p[85] · 356 ← ↩ A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  └─ tap p[89] · 1 ← A8 · p[147]
         │     └─ tap p[134] · 1302 ← see A9
         ├─ tap p[190] · 7855 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 676 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 676 ← ↩ B8
         │  │  ├─ tap p[100] · 410 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 410 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 410 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 1301 ← see B12
         ├─ tap p[186] · 7326 ← see B9
         ├─ tap p[182] · 7143 ← see B9
         ├─ tap p[178] · 6870 ← see B9
         ├─ tap p[174] · 6559 ← see B9
         ├─ tap p[170] · 4953 ← see B9
         ├─ tap p[166] · 4196 ← see B9
         ├─ tap p[160] · 3637 ← see B9
         ├─ tap p[208] · 10748 ← see A6
         ├─ tap p[204] · 9680 ← see A6
         ├─ tap p[200] · 9060 ← see A6
         ├─ tap p[196] · 4826 ← see A6
         ├─ tap p[192] · 3192 ← see A6
         ├─ tap p[188] · 2643 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 10885 ← see A6
            ├─ tap p[190] · 7855 ← see B9
            ├─ tap p[186] · 7326 ← see B9
            ├─ tap p[182] · 7143 ← see B9
            ├─ tap p[178] · 6870 ← see B9
            ├─ tap p[174] · 6559 ← see B9
            ├─ tap p[170] · 4953 ← see B9
            ├─ tap p[166] · 4196 ← see B9
            ├─ tap p[160] · 3637 ← see B9
            ├─ tap p[208] · 10748 ← see A6
            ├─ tap p[204] · 9680 ← see A6
            ├─ tap p[200] · 9060 ← see A6
            ├─ tap p[196] · 4826 ← see A6
            ├─ tap p[192] · 3192 ← see A6
            ├─ tap p[188] · 2643 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 10885 ← see A6
├─ tap p[190] · 7855 ← see B9
├─ tap p[186] · 7326 ← see B9
├─ tap p[182] · 7143 ← see B9
├─ tap p[178] · 6870 ← see B9
├─ tap p[174] · 6559 ← see B9
├─ tap p[170] · 4953 ← see B9
├─ tap p[166] · 4196 ← see B9
├─ tap p[160] · 3637 ← see B9
├─ tap p[208] · 10748 ← see A6
├─ tap p[204] · 9680 ← see A6
├─ tap p[200] · 9060 ← see A6
├─ tap p[196] · 4826 ← see A6
├─ tap p[192] · 3192 ← see A6
├─ tap p[188] · 2643 ← see A6
└─ tap p[217] · 1 ← see A11
Branch A3 · p[97]
├─ tap p[65] · 23898 ← see B5
├─ tap p[76] · 6352 ← see A10
└─ tap p[80] · 1 ← ↩ A3
Branch B1 · p[2]
└─ frame −1 ← see Z1
Branch B6 · p[110]
├─ tap p[67] · 23898 ← see A2
├─ tap p[83] · 6925 ← see B1
└─ tap p[91] · 1 ← ↩ B6
Branch B4 · p[87]
├─ tap p[78] · 22630 ← see B5
├─ tap p[75] · 19792 ← see B5
├─ tap p[73] · 17173 ← see B5
├─ tap p[69] · 13277 ← see B5
├─ tap p[61] · 9919 ← see B5
├─ tap p[58] · 6552 ← see B5
├─ tap p[29] · 19893 ← see A2
├─ tap p[26] · 18378 ← see A2
├─ tap p[22] · 15065 ← see A2
├─ tap p[15] · 12027 ← see A2
├─ tap p[10] · 8249 ← see A2
├─ tap p[5] · 5858 ← see A2
├─ tap p[0] · 2071 ← see A2
├─ tap p[51] · 3887 ← see B5
└─ tap p[45] · 703 ← see B5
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
    {2900384,2897172},
    {2900384,2897183},
    {2900395,2897148},
    {2900406,2897159},
    {2900406,2897159},
    {2900382,2897170},
    {2900274,2897027},
    {2900402,2897155},
    {2900385,2897173},
    {2900277,2897030},
    {2900301,2897032}
},{spinClockBand(29),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {-2749,-1531}, {-2773,-1531}, {-2738,-1485}, {-2749,-1531},
    {-2738,-1496}, {-2738,-1531}, {-2749,-1496}, {-2795,-1542},
    {-2773,-1531}, {-2773,-1531}, {-2749,-1531}, {-2773,-1531}
}
},{2900165,2896940},{
    {2900349,2897113},
    {2900326,2897079},
    {2900349,2897113},
    {2900406,2897159}
}};
static constexpr Spin480Spec spin=ambience480::rotation(29,185,40,ambienceClock);
static constexpr Model movement={"480-127",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=3;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,47,"RT REVERB TIME"), Graph, Normal, {
        {79, AmbienceRT, {}},
        {86, AmbienceRT, {}},
    }},
    {dial(3,0,127,106,"RTL REVERB LEVL"), Graph, AmbienceLevel480, {}},
    {dial(0,0,44,40,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,19,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,94,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,29,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(6,0,255,185,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,325,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,0,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-127",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-127","13.7 AMB. HALL",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
