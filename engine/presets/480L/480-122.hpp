#pragma once
// 480L · 480-122 · 13.2 LG AMBIENCE
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_122 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 13.2 LG AMBIENCE
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 34, WANDER 76, SIZE 36.

Key    Range         Default  Panel label             Handler
   2       0 … 63        47   RT REVERB TIME          Graph
   3       0 … 127       71   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44        36   SIZ SIZE METERS         Graph · AmbienceSize480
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
         │  ├─ tap p[63] · 21392 ← A2 · p[93] · sum
         │  │  ├─ tap p[65] · 21606 ← see B5
         │  │  ├─ tap p[76] · 5743 ← see A10
         │  │  └─ tap p[80] · 1 ← see A3
         │  ├─ tap p[41] · 19577 ← B5 · p[107] · sum
         │  │  ├─ tap p[67] · 21606 ← see A2
         │  │  ├─ tap p[83] · 6261 ← see B1
         │  │  └─ tap p[91] · 1 ← see B6
         │  ├─ tap p[37] · 16887 ← see B5
         │  ├─ tap p[35] · 13785 ← see B5
         │  ├─ tap p[31] · 11079 ← see B5
         │  ├─ tap p[24] · 7986 ← see B5
         │  ├─ tap p[20] · 4917 ← see B5
         │  ├─ tap p[17] · 2103 ← see B5
         │  ├─ frame −1 ← Z2
         │  │  └─ tap p[238] · 0 ← see B4
         │  ├─ frame −1 ← Z1 · sum
         │  │  ├─ tap p[184] · 8423 ← see A6
         │  │  ├─ tap p[180] · 7110 ← see A6
         │  │  ├─ tap p[176] · 7237 ← see A6
         │  │  ├─ tap p[172] · 6545 ← see A6
         │  │  ├─ tap p[168] · 6616 ← see A6
         │  │  ├─ tap p[164] · 4939 ← see A6
         │  │  ├─ tap p[150] · 3919 ← see A6
         │  │  ├─ tap p[222] · 10394 ← see B9
         │  │  ├─ tap p[219] · 9890 ← see B9
         │  │  ├─ tap p[213] · 8942 ← see B9
         │  │  ├─ tap p[210] · 8389 ← see B9
         │  │  ├─ tap p[206] · 5246 ← see B9
         │  │  ├─ tap p[202] · 4472 ← see B9
         │  │  ├─ tap p[198] · 3430 ← see B9
         │  │  ├─ tap p[194] · 2893 ← see B9
         │  │  └─ tap p[230] · 0 ← see B2
         │  ├─ tap p[56] · 17828 ← see A2
         │  ├─ tap p[53] · 14643 ← see A2
         │  ├─ tap p[49] · 12185 ← see A2
         │  ├─ tap p[47] · 9669 ← see A2
         │  ├─ tap p[43] · 6839 ← see A2
         │  ├─ tap p[39] · 3720 ← see A2
         │  └─ tap p[33] · 618 ← see A2
         ├─ tap p[215] · 9841 ← A6 · p[123] · sum
         │  ├─ tap p[105] · 503 ← A5 · p[115] · sum
         │  │  ├─ tap p[105] · 503 ← ↩ A5
         │  │  ├─ tap p[85] · 322 ← see A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  ├─ tap p[85] · 322 ← A4 · p[101] · sum
         │  │  ├─ tap p[85] · 322 ← ↩ A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  └─ tap p[89] · 1 ← A8 · p[147]
         │     └─ tap p[134] · 2 ← see A9
         ├─ tap p[190] · 7102 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 611 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 611 ← ↩ B8
         │  │  ├─ tap p[100] · 371 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 371 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 371 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 1 ← see B12
         ├─ tap p[186] · 6623 ← see B9
         ├─ tap p[182] · 6458 ← see B9
         ├─ tap p[178] · 6211 ← see B9
         ├─ tap p[174] · 5930 ← see B9
         ├─ tap p[170] · 4140 ← see B9
         ├─ tap p[166] · 3794 ← see B9
         ├─ tap p[160] · 3261 ← see B9
         ├─ tap p[208] · 9717 ← see A6
         ├─ tap p[204] · 8752 ← see A6
         ├─ tap p[200] · 8191 ← see A6
         ├─ tap p[196] · 4215 ← see A6
         ├─ tap p[192] · 3140 ← see A6
         ├─ tap p[188] · 3142 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 9841 ← see A6
            ├─ tap p[190] · 7102 ← see B9
            ├─ tap p[186] · 6623 ← see B9
            ├─ tap p[182] · 6458 ← see B9
            ├─ tap p[178] · 6211 ← see B9
            ├─ tap p[174] · 5930 ← see B9
            ├─ tap p[170] · 4140 ← see B9
            ├─ tap p[166] · 3794 ← see B9
            ├─ tap p[160] · 3261 ← see B9
            ├─ tap p[208] · 9717 ← see A6
            ├─ tap p[204] · 8752 ← see A6
            ├─ tap p[200] · 8191 ← see A6
            ├─ tap p[196] · 4215 ← see A6
            ├─ tap p[192] · 3140 ← see A6
            ├─ tap p[188] · 3142 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 9841 ← see A6
├─ tap p[190] · 7102 ← see B9
├─ tap p[186] · 6623 ← see B9
├─ tap p[182] · 6458 ← see B9
├─ tap p[178] · 6211 ← see B9
├─ tap p[174] · 5930 ← see B9
├─ tap p[170] · 4140 ← see B9
├─ tap p[166] · 3794 ← see B9
├─ tap p[160] · 3261 ← see B9
├─ tap p[208] · 9717 ← see A6
├─ tap p[204] · 8752 ← see A6
├─ tap p[200] · 8191 ← see A6
├─ tap p[196] · 4215 ← see A6
├─ tap p[192] · 3140 ← see A6
├─ tap p[188] · 3142 ← see A6
└─ tap p[217] · 1 ← see A11
Branch A3 · p[97]
├─ tap p[65] · 21606 ← see B5
├─ tap p[76] · 5743 ← see A10
└─ tap p[80] · 1 ← ↩ A3
Branch B1 · p[2]
└─ frame −1 ← see Z1
Branch B6 · p[110]
├─ tap p[67] · 21606 ← see A2
├─ tap p[83] · 6261 ← see B1
└─ tap p[91] · 1 ← ↩ B6
Branch B4 · p[87]
├─ tap p[78] · 20460 ← see B5
├─ tap p[75] · 17894 ← see B5
├─ tap p[73] · 15526 ← see B5
├─ tap p[69] · 12003 ← see B5
├─ tap p[61] · 8967 ← see B5
├─ tap p[58] · 5923 ← see B5
├─ tap p[29] · 17985 ← see A2
├─ tap p[26] · 16615 ← see A2
├─ tap p[22] · 13620 ← see A2
├─ tap p[15] · 10873 ← see A2
├─ tap p[10] · 7458 ← see A2
├─ tap p[5] · 5296 ← see A2
├─ tap p[0] · 1872 ← see A2
├─ tap p[51] · 3514 ← see B5
└─ tap p[45] · 635 ← see B5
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
    {2897951,2895695},
    {2897962,2895706},
    {2897927,2895717},
    {2897927,2895728},
    {2897927,2895693},
    {2897846,2895877},
    {2897853,2895873},
    {2897969,2895700},
    {2897849,2895880},
    {2897856,2895876},
    {2897880,2895865}
},{spinClockBand(34),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {-63,163}, {-238,-229}, {-214,-218}, {-63,163},
    {-97,173}, {-214,-218}, {-214,-218}, {-63,163},
    {6,-11}, {-74,163}, {-63,163}, {-74,163}
}
},{2897938,2895715},{
    {2897833,2895809},
    {2897812,2895567},
    {2897812,2895567},
    {2897927,2895693}
}};
static constexpr Spin480Spec spin=ambience480::rotation(34,76,36,ambienceClock);
static constexpr Model movement={"480-122",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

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
    {dial(0,0,44,36,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,23,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,75,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,34,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(6,0,255,76,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,0,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,0,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-122",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-122","13.2 LG AMBIENCE",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
