#pragma once
// 480L · 480-123 · 13.3 MED AMBIENCE
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_123 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 13.3 MED AMBIENCE
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 34, WANDER 76, SIZE 23.

Key    Range         Default  Panel label             Handler
   2       0 … 63        47   RT REVERB TIME          Graph
   3       0 … 127       71   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44        23   SIZ SIZE METERS         Graph · AmbienceSize480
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
         │  ├─ tap p[63] · 13776 ← A2 · p[93] · sum
         │  │  ├─ tap p[65] · 13914 ← see B5
         │  │  ├─ tap p[76] · 3699 ← see A10
         │  │  └─ tap p[80] · 1 ← see A3
         │  ├─ tap p[41] · 12607 ← B5 · p[107] · sum
         │  │  ├─ tap p[67] · 13914 ← see A2
         │  │  ├─ tap p[83] · 4032 ← see B1
         │  │  └─ tap p[91] · 1 ← see B6
         │  ├─ tap p[37] · 10875 ← see B5
         │  ├─ tap p[35] · 8877 ← see B5
         │  ├─ tap p[31] · 7135 ← see B5
         │  ├─ tap p[24] · 5143 ← see B5
         │  ├─ tap p[20] · 3167 ← see B5
         │  ├─ tap p[17] · 1355 ← see B5
         │  ├─ frame −1 ← Z2
         │  │  └─ tap p[238] · 0 ← see B4
         │  ├─ frame −1 ← Z1 · sum
         │  │  ├─ tap p[184] · 5515 ← see A6
         │  │  ├─ tap p[180] · 4458 ← see A6
         │  │  ├─ tap p[176] · 4746 ← see A6
         │  │  ├─ tap p[172] · 4112 ← see A6
         │  │  ├─ tap p[168] · 4351 ← see A6
         │  │  ├─ tap p[164] · 3180 ← see A6
         │  │  ├─ tap p[150] · 2468 ← see A6
         │  │  ├─ tap p[222] · 6692 ← see B9
         │  │  ├─ tap p[219] · 6368 ← see B9
         │  │  ├─ tap p[213] · 5757 ← see B9
         │  │  ├─ tap p[210] · 5401 ← see B9
         │  │  ├─ tap p[206] · 3377 ← see B9
         │  │  ├─ tap p[202] · 2824 ← see B9
         │  │  ├─ tap p[198] · 2329 ← see B9
         │  │  ├─ tap p[194] · 1862 ← see B9
         │  │  └─ tap p[230] · 0 ← see B2
         │  ├─ tap p[56] · 11481 ← see A2
         │  ├─ tap p[53] · 9430 ← see A2
         │  ├─ tap p[49] · 7847 ← see A2
         │  ├─ tap p[47] · 6227 ← see A2
         │  ├─ tap p[43] · 4404 ← see A2
         │  ├─ tap p[39] · 2396 ← see A2
         │  └─ tap p[33] · 399 ← see A2
         ├─ tap p[215] · 6336 ← A6 · p[123] · sum
         │  ├─ tap p[105] · 324 ← A5 · p[115] · sum
         │  │  ├─ tap p[105] · 324 ← ↩ A5
         │  │  ├─ tap p[85] · 207 ← see A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  ├─ tap p[85] · 207 ← A4 · p[101] · sum
         │  │  ├─ tap p[85] · 207 ← ↩ A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  └─ tap p[89] · 1 ← A8 · p[147]
         │     └─ tap p[134] · 2 ← see A9
         ├─ tap p[190] · 4573 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 393 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 393 ← ↩ B8
         │  │  ├─ tap p[100] · 239 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 239 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 239 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 1 ← see B12
         ├─ tap p[186] · 4264 ← see B9
         ├─ tap p[182] · 4158 ← see B9
         ├─ tap p[178] · 3999 ← see B9
         ├─ tap p[174] · 3818 ← see B9
         ├─ tap p[170] · 2545 ← see B9
         ├─ tap p[166] · 2442 ← see B9
         ├─ tap p[160] · 1998 ← see B9
         ├─ tap p[208] · 6257 ← see A6
         ├─ tap p[204] · 5635 ← see A6
         ├─ tap p[200] · 5274 ← see A6
         ├─ tap p[196] · 2661 ← see A6
         ├─ tap p[192] · 2112 ← see A6
         ├─ tap p[188] · 2143 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 6336 ← see A6
            ├─ tap p[190] · 4573 ← see B9
            ├─ tap p[186] · 4264 ← see B9
            ├─ tap p[182] · 4158 ← see B9
            ├─ tap p[178] · 3999 ← see B9
            ├─ tap p[174] · 3818 ← see B9
            ├─ tap p[170] · 2545 ← see B9
            ├─ tap p[166] · 2442 ← see B9
            ├─ tap p[160] · 1998 ← see B9
            ├─ tap p[208] · 6257 ← see A6
            ├─ tap p[204] · 5635 ← see A6
            ├─ tap p[200] · 5274 ← see A6
            ├─ tap p[196] · 2661 ← see A6
            ├─ tap p[192] · 2112 ← see A6
            ├─ tap p[188] · 2143 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 6336 ← see A6
├─ tap p[190] · 4573 ← see B9
├─ tap p[186] · 4264 ← see B9
├─ tap p[182] · 4158 ← see B9
├─ tap p[178] · 3999 ← see B9
├─ tap p[174] · 3818 ← see B9
├─ tap p[170] · 2545 ← see B9
├─ tap p[166] · 2442 ← see B9
├─ tap p[160] · 1998 ← see B9
├─ tap p[208] · 6257 ← see A6
├─ tap p[204] · 5635 ← see A6
├─ tap p[200] · 5274 ← see A6
├─ tap p[196] · 2661 ← see A6
├─ tap p[192] · 2112 ← see A6
├─ tap p[188] · 2143 ← see A6
└─ tap p[217] · 1 ← see A11
Branch A3 · p[97]
├─ tap p[65] · 13914 ← see B5
├─ tap p[76] · 3699 ← see A10
└─ tap p[80] · 1 ← ↩ A3
Branch B1 · p[2]
└─ frame −1 ← see Z1
Branch B6 · p[110]
├─ tap p[67] · 13914 ← see A2
├─ tap p[83] · 4032 ← see B1
└─ tap p[91] · 1 ← ↩ B6
Branch B4 · p[87]
├─ tap p[78] · 13175 ← see B5
├─ tap p[75] · 11523 ← see B5
├─ tap p[73] · 9998 ← see B5
├─ tap p[69] · 7730 ← see B5
├─ tap p[61] · 5775 ← see B5
├─ tap p[58] · 3815 ← see B5
├─ tap p[29] · 11582 ← see A2
├─ tap p[26] · 10700 ← see A2
├─ tap p[22] · 8771 ← see A2
├─ tap p[15] · 7002 ← see A2
├─ tap p[10] · 4803 ← see A2
├─ tap p[5] · 3411 ← see A2
├─ tap p[0] · 1206 ← see A2
├─ tap p[51] · 2263 ← see B5
└─ tap p[45] · 409 ← see B5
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
    {2900167,2896938},
    {2900167,2896938},
    {2900178,2896949},
    {2900178,2896960},
    {2900154,2896936},
    {2900165,2896936},
    {2900137,2896886},
    {2900150,2896921},
    {2900168,2896939},
    {2900140,2896889},
    {2900118,2896889}
},{spinClockBand(34),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {-2284,-1291}, {-2318,-1334}, {-2495,-1277}, {-2284,-1291},
    {-2484,-1277}, {-2495,-1277}, {-2530,-1277}, {-2284,-1291},
    {-2353,-1371}, {-2318,-1369}, {-2284,-1291}, {-2318,-1334}
}
},{2900154,2896914},{
    {2900360,2897120},
    {2900360,2897131},
    {2900360,2897120},
    {2900154,2896936}
}};
static constexpr Spin480Spec spin=ambience480::rotation(34,76,23,ambienceClock);
static constexpr Model movement={"480-123",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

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
    {dial(0,0,44,23,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,23,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,75,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,34,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(6,0,255,76,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,0,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,0,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-123",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-123","13.3 MED AMBIENCE",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
