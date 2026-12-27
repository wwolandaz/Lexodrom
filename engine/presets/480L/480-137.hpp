#pragma once
// 480L · 480-137 · 14.7 WAREHOUSE
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_137 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 14.7 WAREHOUSE
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 48, WANDER 56, SIZE 44.

Key    Range         Default  Panel label             Handler
   2       0 … 63        46   RT REVERB TIME          Graph
   3       0 … 127       44   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44        44   SIZ SIZE METERS         Graph · AmbienceSize480
   4       0 … 63        26   ROL ROLLOFF HZ          Graph · AmbienceRolloff480
   7       0 … 99        60   DIF DIFFUSION           Graph · AmbienceDiffusion480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · AmbienceMix480
   5       0 … 48        48   SPN SPIN RATE           Graph · Rate
   6       0 … 255       56   WAN WANDER              Graph · Depth
   9       0 … 1199     496   PDL PREDELAY MS         Graph · AmbiencePredelay480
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
         │  │  ├─ tap p[184] · 9978 ← see A6
         │  │  ├─ tap p[180] · 9185 ← see A6
         │  │  ├─ tap p[176] · 8657 ← see A6
         │  │  ├─ tap p[172] · 8303 ← see A6
         │  │  ├─ tap p[168] · 7785 ← see A6
         │  │  ├─ tap p[164] · 6117 ← see A6
         │  │  ├─ tap p[158] · 4976 ← see A6
         │  │  ├─ tap p[150] · 4828 ← see A6
         │  │  ├─ tap p[222] · 12599 ← see B9
         │  │  ├─ tap p[219] · 11989 ← see B9
         │  │  ├─ tap p[213] · 10661 ← see B9
         │  │  ├─ tap p[210] · 10064 ← see B9
         │  │  ├─ tap p[206] · 6438 ← see B9
         │  │  ├─ tap p[202] · 5787 ← see B9
         │  │  ├─ tap p[194] · 3656 ← see B9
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
         │     └─ tap p[134] · 1986 ← see A9
         ├─ tap p[190] · 8431 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 740 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 740 ← ↩ B8
         │  │  ├─ tap p[100] · 450 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 450 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 450 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 1985 ← see B12
         ├─ tap p[186] · 7871 ← see B9
         ├─ tap p[182] · 7674 ← see B9
         ├─ tap p[178] · 7565 ← see B9
         ├─ tap p[174] · 7367 ← see B9
         ├─ tap p[170] · 5508 ← see B9
         ├─ tap p[166] · 4777 ← see B9
         ├─ tap p[160] · 4378 ← see B9
         ├─ tap p[208] · 11601 ← see A6
         ├─ tap p[200] · 10087 ← see A6
         ├─ tap p[196] · 5437 ← see A6
         ├─ tap p[192] · 3578 ← see A6
         ├─ tap p[188] · 3221 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 11929 ← see A6
            ├─ tap p[190] · 8431 ← see B9
            ├─ tap p[186] · 7871 ← see B9
            ├─ tap p[182] · 7674 ← see B9
            ├─ tap p[178] · 7565 ← see B9
            ├─ tap p[174] · 7367 ← see B9
            ├─ tap p[170] · 5508 ← see B9
            ├─ tap p[166] · 4777 ← see B9
            ├─ tap p[160] · 4378 ← see B9
            ├─ tap p[208] · 11601 ← see A6
            ├─ tap p[200] · 10087 ← see A6
            ├─ tap p[196] · 5437 ← see A6
            ├─ tap p[192] · 3578 ← see A6
            ├─ tap p[188] · 3221 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 11929 ← see A6
├─ tap p[190] · 8431 ← see B9
├─ tap p[186] · 7871 ← see B9
├─ tap p[182] · 7674 ← see B9
├─ tap p[178] · 7565 ← see B9
├─ tap p[174] · 7367 ← see B9
├─ tap p[170] · 5508 ← see B9
├─ tap p[166] · 4777 ← see B9
├─ tap p[160] · 4378 ← see B9
├─ tap p[208] · 11601 ← see A6
├─ tap p[200] · 10087 ← see A6
├─ tap p[196] · 5437 ← see A6
├─ tap p[192] · 3578 ← see A6
├─ tap p[188] · 3221 ← see A6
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
    {2900634,2897417},
    {2900634,2897428},
    {2900622,2897416},
    {2900667,2897439},
    {2900644,2897438},
    {2900655,2897438},
    {2900639,2897422},
    {2900640,2897434},
    {2900612,2897406},
    {2900642,2897425},
    {2900654,2897426}
},{spinClockBand(48),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {-404,-422}, {425,405}, {-324,-331}, {470,485},
    {-404,-411}, {-404,-422}, {425,394}, {310,279},
    {425,394}, {150,174}, {425,405}, {459,485}
}
},{2900919,2897702},{
    {2900511,2897283},
    {2900373,2897364},
    {2900511,2897283},
    {2900639,2897422}
},3,{2900351,2897364}};
static constexpr Spin480Spec spin=ambience480::rotation(48,56,44,ambienceClock);
static constexpr Model movement={"480-137",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=3;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,46,"RT REVERB TIME"), Graph, Normal, {
        {79, AmbienceRT, {}},
        {86, AmbienceRT, {}},
    }},
    {dial(3,0,127,44,"RTL REVERB LEVL"), Graph, AmbienceLevel480, {}},
    {dial(0,0,44,44,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,26,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,60,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,48,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(6,0,255,56,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,496,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,0,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-137",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-137","14.7 WAREHOUSE",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
