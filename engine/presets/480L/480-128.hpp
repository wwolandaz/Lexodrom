#pragma once
// 480L · 480-128 · 13.8 ANNOUNCER
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_128 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 13.8 ANNOUNCER
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 16, WANDER 32, SIZE 11.

Key    Range         Default  Panel label             Handler
   2       0 … 63        43   RT REVERB TIME          Graph
   3       0 … 127       48   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44        11   SIZ SIZE METERS         Graph · AmbienceSize480
   4       0 … 63        22   ROL ROLLOFF HZ          Graph · AmbienceRolloff480
   7       0 … 99        88   DIF DIFFUSION           Graph · AmbienceDiffusion480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · AmbienceMix480
   5       0 … 48        16   SPN SPIN RATE           Graph · Rate
   6       0 … 255       32   WAN WANDER              Graph · Depth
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
         │  ├─ tap p[63] · 6968 ← A2 · p[93] · sum
         │  │  ├─ tap p[65] · 7038 ← see B5
         │  │  ├─ tap p[76] · 1872 ← see A10
         │  │  └─ tap p[80] · 1 ← see A3
         │  ├─ tap p[41] · 6377 ← B5 · p[107] · sum
         │  │  ├─ tap p[67] · 7038 ← see A2
         │  │  ├─ tap p[83] · 2040 ← see B1
         │  │  └─ tap p[91] · 1 ← see B6
         │  ├─ tap p[37] · 5501 ← see B5
         │  ├─ tap p[35] · 4491 ← see B5
         │  ├─ tap p[31] · 3609 ← see B5
         │  ├─ tap p[24] · 2601 ← see B5
         │  ├─ tap p[20] · 1602 ← see B5
         │  ├─ tap p[17] · 685 ← see B5
         │  ├─ frame −1 ← Z2
         │  │  └─ tap p[238] · 0 ← see B4
         │  ├─ frame −1 ← Z1 · sum
         │  │  ├─ tap p[184] · 2659 ← see A6
         │  │  ├─ tap p[180] · 2367 ← see A6
         │  │  ├─ tap p[176] · 2278 ← see A6
         │  │  ├─ tap p[172] · 2282 ← see A6
         │  │  ├─ tap p[168] · 2071 ← see A6
         │  │  ├─ tap p[164] · 1607 ← see A6
         │  │  ├─ tap p[158] · 1342 ← see A6
         │  │  ├─ tap p[150] · 1326 ← see A6
         │  │  ├─ tap p[222] · 3385 ← see B9
         │  │  ├─ tap p[219] · 3221 ← see B9
         │  │  ├─ tap p[213] · 2912 ← see B9
         │  │  ├─ tap p[210] · 2732 ← see B9
         │  │  ├─ tap p[206] · 1708 ← see B9
         │  │  ├─ tap p[202] · 1506 ← see B9
         │  │  ├─ tap p[198] · 1006 ← see B9
         │  │  ├─ tap p[194] · 942 ← see B9
         │  │  └─ tap p[230] · 0 ← see B2
         │  ├─ tap p[56] · 5807 ← see A2
         │  ├─ tap p[53] · 4770 ← see A2
         │  ├─ tap p[49] · 3969 ← see A2
         │  ├─ tap p[47] · 3150 ← see A2
         │  ├─ tap p[43] · 2228 ← see A2
         │  ├─ tap p[39] · 1212 ← see A2
         │  └─ tap p[33] · 201 ← see A2
         ├─ tap p[215] · 3205 ← A6 · p[123] · sum
         │  ├─ tap p[105] · 164 ← A5 · p[115] · sum
         │  │  ├─ tap p[105] · 164 ← ↩ A5
         │  │  ├─ tap p[85] · 105 ← see A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  ├─ tap p[85] · 105 ← A4 · p[101] · sum
         │  │  ├─ tap p[85] · 105 ← ↩ A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  └─ tap p[89] · 1 ← A8 · p[147]
         │     └─ tap p[134] · 2 ← see A9
         ├─ tap p[190] · 2312 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 199 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 199 ← ↩ B8
         │  │  ├─ tap p[100] · 120 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 120 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 120 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 1 ← see B12
         ├─ tap p[186] · 2157 ← see B9
         ├─ tap p[182] · 2103 ← see B9
         ├─ tap p[178] · 2022 ← see B9
         ├─ tap p[174] · 1931 ← see B9
         ├─ tap p[170] · 1458 ← see B9
         ├─ tap p[166] · 1235 ← see B9
         ├─ tap p[160] · 1154 ← see B9
         ├─ tap p[208] · 3164 ← see A6
         ├─ tap p[204] · 2850 ← see A6
         ├─ tap p[200] · 2667 ← see A6
         ├─ tap p[196] · 1420 ← see A6
         ├─ tap p[192] · 939 ← see A6
         ├─ tap p[188] · 912 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 3205 ← see A6
            ├─ tap p[190] · 2312 ← see B9
            ├─ tap p[186] · 2157 ← see B9
            ├─ tap p[182] · 2103 ← see B9
            ├─ tap p[178] · 2022 ← see B9
            ├─ tap p[174] · 1931 ← see B9
            ├─ tap p[170] · 1458 ← see B9
            ├─ tap p[166] · 1235 ← see B9
            ├─ tap p[160] · 1154 ← see B9
            ├─ tap p[208] · 3164 ← see A6
            ├─ tap p[204] · 2850 ← see A6
            ├─ tap p[200] · 2667 ← see A6
            ├─ tap p[196] · 1420 ← see A6
            ├─ tap p[192] · 939 ← see A6
            ├─ tap p[188] · 912 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 3205 ← see A6
├─ tap p[190] · 2312 ← see B9
├─ tap p[186] · 2157 ← see B9
├─ tap p[182] · 2103 ← see B9
├─ tap p[178] · 2022 ← see B9
├─ tap p[174] · 1931 ← see B9
├─ tap p[170] · 1458 ← see B9
├─ tap p[166] · 1235 ← see B9
├─ tap p[160] · 1154 ← see B9
├─ tap p[208] · 3164 ← see A6
├─ tap p[204] · 2850 ← see A6
├─ tap p[200] · 2667 ← see A6
├─ tap p[196] · 1420 ← see A6
├─ tap p[192] · 939 ← see A6
├─ tap p[188] · 912 ← see A6
└─ tap p[217] · 1 ← see A11
Branch A3 · p[97]
├─ tap p[65] · 7038 ← see B5
├─ tap p[76] · 1872 ← see A10
└─ tap p[80] · 1 ← ↩ A3
Branch B1 · p[2]
└─ frame −1 ← see Z1
Branch B6 · p[110]
├─ tap p[67] · 7038 ← see A2
├─ tap p[83] · 2040 ← see B1
└─ tap p[91] · 1 ← ↩ B6
Branch B4 · p[87]
├─ tap p[78] · 6665 ← see B5
├─ tap p[75] · 5829 ← see B5
├─ tap p[73] · 5058 ← see B5
├─ tap p[69] · 3910 ← see B5
├─ tap p[61] · 2921 ← see B5
├─ tap p[58] · 1929 ← see B5
├─ tap p[29] · 5859 ← see A2
├─ tap p[26] · 5412 ← see A2
├─ tap p[22] · 4437 ← see A2
├─ tap p[15] · 3542 ← see A2
├─ tap p[10] · 2429 ← see A2
├─ tap p[5] · 1725 ← see A2
├─ tap p[0] · 610 ← see A2
├─ tap p[51] · 1145 ← see B5
└─ tap p[45] · 207 ← see B5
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
    {2900304,2897089},
    {2900348,2897122},
    {2900348,2897133},
    {2900313,2897144},
    {2900313,2897109},
    {2900324,2897120},
    {2900273,2897069},
    {2900355,2897105},
    {2900327,2897123},
    {2900276,2897072},
    {2900358,2897108}
},{spinClockBand(16),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {576,608}, {528,505}, {806,782}, {576,608},
    {449,438}, {622,608}, {449,438}, {576,608},
    {528,505}, {528,505}, {576,608}, {528,505}
}
},{2900348,2897109},{
    {2900543,2897293},
    {2900337,2897133},
    {2900348,2897133},
    {2900336,2897099}
},3,{2900325,2897099}};
static constexpr Spin480Spec spin=ambience480::rotation(16,32,11,ambienceClock);
static constexpr Model movement={"480-128",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=3;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,43,"RT REVERB TIME"), Graph, Normal, {
        {79, AmbienceRT, {}},
        {86, AmbienceRT, {}},
    }},
    {dial(3,0,127,48,"RTL REVERB LEVL"), Graph, AmbienceLevel480, {}},
    {dial(0,0,44,11,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,22,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,88,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,16,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(6,0,255,32,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,0,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,0,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-128",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-128","13.8 ANNOUNCER",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
