#pragma once
// 480L · 480-136 · 14.6 SMALL FOLEY
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_136 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 14.6 SMALL FOLEY
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 10, WANDER 21, SIZE 1.

Key    Range         Default  Panel label             Handler
   2       0 … 63        50   RT REVERB TIME          Graph
   3       0 … 127       87   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44         1   SIZ SIZE METERS         Graph · AmbienceSize480
   4       0 … 63        39   ROL ROLLOFF HZ          Graph · AmbienceRolloff480
   7       0 … 99        17   DIF DIFFUSION           Graph · AmbienceDiffusion480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · AmbienceMix480
   5       0 … 48        10   SPN SPIN RATE           Graph · Rate
   6       0 … 255       21   WAN WANDER              Graph · Depth
   9       0 … 1199      56   PDL PREDELAY MS         Graph · AmbiencePredelay480
  10       0 … 1199     240   IND DRY DELAY MS        Graph · AmbienceDryDelay480

Signal tree at factory settings · from outputs to sources
Ambience. The graph reads delays from two memory banks and sums them in stereo.
Memory writes · A = 12, B = 12. Delays are in samples.
Output L
└─ frame −1 ← Z3
   └─ tap p[130] · 1 ← A7 · p[136]
      └─ frame −1 ← Z0 · sum
         ├─ tap p[224] · 0 ← A1 · p[70] · sum
         │  ├─ tap p[63] · 1134 ← A2 · p[93] · sum
         │  │  ├─ tap p[65] · 0 ← see B1
         │  │  ├─ tap p[76] · 306 ← see A10
         │  │  └─ tap p[80] · 1 ← see A3
         │  ├─ tap p[41] · 1038 ← B5 · p[107] · sum
         │  │  ├─ tap p[67] · 1 ← see A10
         │  │  ├─ tap p[83] · 332 ← see B1
         │  │  └─ tap p[91] · 1 ← see B6
         │  ├─ tap p[37] · 895 ← see B5
         │  ├─ tap p[35] · 731 ← see B5
         │  ├─ tap p[31] · 587 ← see B5
         │  ├─ tap p[24] · 423 ← see B5
         │  ├─ tap p[20] · 261 ← see B5
         │  ├─ tap p[17] · 111 ← see B5
         │  ├─ frame −1 ← Z2
         │  │  └─ tap p[238] · 0 ← see B4
         │  ├─ frame −1 ← Z1 · sum
         │  │  ├─ tap p[184] · 432 ← see A6
         │  │  ├─ tap p[180] · 394 ← see A6
         │  │  ├─ tap p[176] · 370 ← see A6
         │  │  ├─ tap p[172] · 393 ← see A6
         │  │  ├─ tap p[168] · 336 ← see A6
         │  │  ├─ tap p[164] · 260 ← see A6
         │  │  ├─ tap p[158] · 217 ← see A6
         │  │  ├─ tap p[150] · 215 ← see A6
         │  │  ├─ tap p[222] · 550 ← see B9
         │  │  ├─ tap p[219] · 523 ← see B9
         │  │  ├─ tap p[213] · 473 ← see B9
         │  │  ├─ tap p[210] · 443 ← see B9
         │  │  ├─ tap p[206] · 277 ← see B9
         │  │  ├─ tap p[202] · 244 ← see B9
         │  │  ├─ tap p[198] · 163 ← see B9
         │  │  ├─ tap p[194] · 152 ← see B9
         │  │  └─ tap p[230] · 0 ← see B2
         │  ├─ tap p[56] · 945 ← see A2
         │  ├─ tap p[53] · 776 ← see A2
         │  ├─ tap p[49] · 646 ← see A2
         │  ├─ tap p[47] · 513 ← see A2
         │  ├─ tap p[43] · 362 ← see A2
         │  ├─ tap p[39] · 197 ← see A2
         │  └─ tap p[33] · 33 ← see A2
         ├─ tap p[215] · 520 ← A6 · p[123] · sum
         │  ├─ tap p[105] · 27 ← A5 · p[115] · sum
         │  │  ├─ tap p[105] · 27 ← ↩ A5
         │  │  ├─ tap p[85] · 17 ← see A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  ├─ tap p[85] · 17 ← A4 · p[101] · sum
         │  │  ├─ tap p[85] · 17 ← ↩ A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  └─ tap p[89] · 1 ← A8 · p[147]
         │     └─ tap p[134] · 226 ← see A9
         ├─ tap p[190] · 375 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 32 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 32 ← ↩ B8
         │  │  ├─ tap p[100] · 19 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 19 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 19 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 225 ← see B12
         ├─ tap p[186] · 350 ← see B9
         ├─ tap p[182] · 341 ← see B9
         ├─ tap p[178] · 328 ← see B9
         ├─ tap p[174] · 313 ← see B9
         ├─ tap p[170] · 236 ← see B9
         ├─ tap p[166] · 200 ← see B9
         ├─ tap p[160] · 187 ← see B9
         ├─ tap p[208] · 514 ← see A6
         ├─ tap p[204] · 463 ← see A6
         ├─ tap p[200] · 433 ← see A6
         ├─ tap p[196] · 230 ← see A6
         ├─ tap p[192] · 152 ← see A6
         ├─ tap p[188] · 147 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 520 ← see A6
            ├─ tap p[190] · 375 ← see B9
            ├─ tap p[186] · 350 ← see B9
            ├─ tap p[182] · 341 ← see B9
            ├─ tap p[178] · 328 ← see B9
            ├─ tap p[174] · 313 ← see B9
            ├─ tap p[170] · 236 ← see B9
            ├─ tap p[166] · 200 ← see B9
            ├─ tap p[160] · 187 ← see B9
            ├─ tap p[208] · 514 ← see A6
            ├─ tap p[204] · 463 ← see A6
            ├─ tap p[200] · 433 ← see A6
            ├─ tap p[196] · 230 ← see A6
            ├─ tap p[192] · 152 ← see A6
            ├─ tap p[188] · 147 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch B1 · p[2]
└─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 520 ← see A6
├─ tap p[190] · 375 ← see B9
├─ tap p[186] · 350 ← see B9
├─ tap p[182] · 341 ← see B9
├─ tap p[178] · 328 ← see B9
├─ tap p[174] · 313 ← see B9
├─ tap p[170] · 236 ← see B9
├─ tap p[166] · 200 ← see B9
├─ tap p[160] · 187 ← see B9
├─ tap p[208] · 514 ← see A6
├─ tap p[204] · 463 ← see A6
├─ tap p[200] · 433 ← see A6
├─ tap p[196] · 230 ← see A6
├─ tap p[192] · 152 ← see A6
├─ tap p[188] · 147 ← see A6
└─ tap p[217] · 1 ← see A11
Branch A3 · p[97]
├─ tap p[65] · 0 ← see B1
├─ tap p[76] · 306 ← see A10
└─ tap p[80] · 1 ← ↩ A3
Branch B6 · p[110]
├─ tap p[67] · 1 ← see A10
├─ tap p[83] · 332 ← see B1
└─ tap p[91] · 1 ← ↩ B6
Branch B4 · p[87]
├─ tap p[78] · 1085 ← see B5
├─ tap p[75] · 949 ← see B5
├─ tap p[73] · 823 ← see B5
├─ tap p[69] · 636 ← see B5
├─ tap p[61] · 475 ← see B5
├─ tap p[58] · 314 ← see B5
├─ tap p[29] · 954 ← see A2
├─ tap p[26] · 881 ← see A2
├─ tap p[22] · 722 ← see A2
├─ tap p[15] · 576 ← see A2
├─ tap p[10] · 395 ← see A2
├─ tap p[5] · 281 ← see A2
├─ tap p[0] · 99 ← see A2
├─ tap p[51] · 186 ← see B5
└─ tap p[45] · 33 ← see B5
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
    {2901589,2898385},
    {2901589,2898385},
    {2901552,2898335},
    {2901368,2898164},
    {2901587,2898361},
    {2901355,2898103},
    {2901213,2897950},
    {2901386,2898171},
    {2901371,2898130},
    {2901216,2897953},
    {2901229,2897955}
},{spinClockBand(10),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {-195,-234}, {-206,-258}, {-241,-234}, {-219,-234},
    {82,56}, {-230,-256}, {-241,-245}, {-195,-234},
    {-208,-234}, {-206,-258}, {-195,-234}, {-206,-258}
}
},{2901392,2898153},{
    {2901381,2898164},
    {2901589,2898385},
    {2901381,2898164},
    {2901381,2898153}
},2,{2901600,2898339}};
static constexpr Spin480Spec spin=ambience480::rotation(10,21,1,ambienceClock);
static constexpr Model movement={"480-136",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=2;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,50,"RT REVERB TIME"), Graph, Normal, {
        {79, AmbienceRT, {}},
        {86, AmbienceRT, {}},
    }},
    {dial(3,0,127,87,"RTL REVERB LEVL"), Graph, AmbienceLevel480, {}},
    {dial(0,0,44,1,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,39,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,17,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,10,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(6,0,255,21,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,56,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,240,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-136",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-136","14.6 SMALL FOLEY",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
