#pragma once
// 480L · 480-126 · 13.6 HEAVY AMB.
// Preset definition. Shared DSP code in algorithms/480L/ambience.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"
#include "ambience480.hpp"

namespace rg {
Stereo kernel_480L_ambience(Dsp &,uint32_t,int,int);
namespace p480_126 {

static constexpr Patch dsp{kernel_480L_ambience, "480L/ambience", R"DSP(480L · 13.6 HEAVY AMB.
48000 Hz · 2 inputs · 2 outputs · 239 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ SPIN / WANDER rotating tap pairs
Codes SPIN 34, WANDER 76, SIZE 25.

Key    Range         Default  Panel label             Handler
   2       0 … 63        45   RT REVERB TIME          Graph
   3       0 … 127      100   RTL REVERB LEVL         Graph · AmbienceLevel480
   0       0 … 44        25   SIZ SIZE METERS         Graph · AmbienceSize480
   4       0 … 63        26   ROL ROLLOFF HZ          Graph · AmbienceRolloff480
   7       0 … 99        99   DIF DIFFUSION           Graph · AmbienceDiffusion480
   1       0 … 255      255   MIX WET/DRY MIX         Graph · AmbienceMix480
   5       0 … 48        34   SPN SPIN RATE           Graph · Rate
   6       0 … 255       76   WAN WANDER              Graph · Depth
   9       0 … 1199     240   PDL PREDELAY MS         Graph · AmbiencePredelay480
  10       0 … 1199       0   IND DRY DELAY MS        Graph · AmbienceDryDelay480

Signal tree at factory settings · from outputs to sources
Ambience. The graph reads delays from two memory banks and sums them in stereo.
Memory writes · A = 12, B = 12. Delays are in samples.
Output L
└─ frame −1 ← Z3
   └─ tap p[130] · 1 ← A7 · p[136]
      └─ frame −1 ← Z0 · sum
         ├─ tap p[224] · 0 ← A1 · p[70] · sum
         │  ├─ tap p[63] · 14909 ← A2 · p[93] · sum
         │  │  ├─ tap p[65] · 15059 ← see B5
         │  │  ├─ tap p[76] · 4003 ← see A10
         │  │  └─ tap p[80] · 1 ← see A3
         │  ├─ tap p[41] · 13644 ← B5 · p[107] · sum
         │  │  ├─ tap p[67] · 15059 ← see A2
         │  │  ├─ tap p[83] · 4364 ← see B1
         │  │  └─ tap p[91] · 1 ← see B6
         │  ├─ tap p[37] · 11770 ← see B5
         │  ├─ tap p[35] · 9608 ← see B5
         │  ├─ tap p[31] · 7722 ← see B5
         │  ├─ tap p[24] · 5566 ← see B5
         │  ├─ tap p[20] · 3427 ← see B5
         │  ├─ tap p[17] · 1466 ← see B5
         │  ├─ frame −1 ← Z2
         │  │  └─ tap p[238] · 0 ← see B4
         │  ├─ frame −1 ← Z1 · sum
         │  │  ├─ tap p[184] · 5948 ← see A6
         │  │  ├─ tap p[180] · 4853 ← see A6
         │  │  ├─ tap p[176] · 5117 ← see A6
         │  │  ├─ tap p[172] · 4475 ← see A6
         │  │  ├─ tap p[168] · 4689 ← see A6
         │  │  ├─ tap p[164] · 3442 ← see A6
         │  │  ├─ tap p[150] · 2684 ← see A6
         │  │  ├─ tap p[222] · 7244 ← see B9
         │  │  ├─ tap p[219] · 6893 ← see B9
         │  │  ├─ tap p[213] · 6232 ← see B9
         │  │  ├─ tap p[210] · 5846 ← see B9
         │  │  ├─ tap p[206] · 3656 ← see B9
         │  │  ├─ tap p[202] · 3069 ← see B9
         │  │  ├─ tap p[198] · 2493 ← see B9
         │  │  ├─ tap p[194] · 2016 ← see B9
         │  │  └─ tap p[230] · 0 ← see B2
         │  ├─ tap p[56] · 12425 ← see A2
         │  ├─ tap p[53] · 10206 ← see A2
         │  ├─ tap p[49] · 8492 ← see A2
         │  ├─ tap p[47] · 6739 ← see A2
         │  ├─ tap p[43] · 4766 ← see A2
         │  ├─ tap p[39] · 2593 ← see A2
         │  └─ tap p[33] · 431 ← see A2
         ├─ tap p[215] · 6858 ← A6 · p[123] · sum
         │  ├─ tap p[105] · 351 ← A5 · p[115] · sum
         │  │  ├─ tap p[105] · 351 ← ↩ A5
         │  │  ├─ tap p[85] · 224 ← see A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  ├─ tap p[85] · 224 ← A4 · p[101] · sum
         │  │  ├─ tap p[85] · 224 ← ↩ A4
         │  │  └─ tap p[89] · 1 ← see A8
         │  └─ tap p[89] · 1 ← A8 · p[147]
         │     └─ tap p[134] · 962 ← see A9
         ├─ tap p[190] · 4949 ← B9 · p[131] · sum
         │  ├─ tap p[118] · 426 ← B8 · p[125] · sum
         │  │  ├─ tap p[118] · 426 ← ↩ B8
         │  │  ├─ tap p[100] · 258 ← see B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  ├─ tap p[100] · 258 ← B7 · p[113] · sum
         │  │  ├─ tap p[100] · 258 ← ↩ B7
         │  │  └─ tap p[103] · 1 ← see B11
         │  └─ tap p[103] · 1 ← B11 · p[155]
         │     └─ tap p[145] · 961 ← see B12
         ├─ tap p[186] · 4616 ← see B9
         ├─ tap p[182] · 4501 ← see B9
         ├─ tap p[178] · 4328 ← see B9
         ├─ tap p[174] · 4133 ← see B9
         ├─ tap p[170] · 2783 ← see B9
         ├─ tap p[166] · 2644 ← see B9
         ├─ tap p[160] · 2186 ← see B9
         ├─ tap p[208] · 6772 ← see A6
         ├─ tap p[204] · 6099 ← see A6
         ├─ tap p[200] · 5708 ← see A6
         ├─ tap p[196] · 2892 ← see A6
         ├─ tap p[192] · 2265 ← see A6
         ├─ tap p[188] · 2292 ← see A6
         └─ tap p[217] · 1 ← A11 · p[232] · sum
            ├─ tap p[215] · 6858 ← see A6
            ├─ tap p[190] · 4949 ← see B9
            ├─ tap p[186] · 4616 ← see B9
            ├─ tap p[182] · 4501 ← see B9
            ├─ tap p[178] · 4328 ← see B9
            ├─ tap p[174] · 4133 ← see B9
            ├─ tap p[170] · 2783 ← see B9
            ├─ tap p[166] · 2644 ← see B9
            ├─ tap p[160] · 2186 ← see B9
            ├─ tap p[208] · 6772 ← see A6
            ├─ tap p[204] · 6099 ← see A6
            ├─ tap p[200] · 5708 ← see A6
            ├─ tap p[196] · 2892 ← see A6
            ├─ tap p[192] · 2265 ← see A6
            ├─ tap p[188] · 2292 ← see A6
            └─ tap p[217] · 1 ← ↩ A11
Output R
└─ frame −1 ← Z4
   └─ tap p[138] · 1 ← B10 · p[142] · sum
      ├─ frame −1 ← see Z2
      └─ frame −1 ← see Z1
Branch A10 · p[227]
├─ tap p[215] · 6858 ← see A6
├─ tap p[190] · 4949 ← see B9
├─ tap p[186] · 4616 ← see B9
├─ tap p[182] · 4501 ← see B9
├─ tap p[178] · 4328 ← see B9
├─ tap p[174] · 4133 ← see B9
├─ tap p[170] · 2783 ← see B9
├─ tap p[166] · 2644 ← see B9
├─ tap p[160] · 2186 ← see B9
├─ tap p[208] · 6772 ← see A6
├─ tap p[204] · 6099 ← see A6
├─ tap p[200] · 5708 ← see A6
├─ tap p[196] · 2892 ← see A6
├─ tap p[192] · 2265 ← see A6
├─ tap p[188] · 2292 ← see A6
└─ tap p[217] · 1 ← see A11
Branch A3 · p[97]
├─ tap p[65] · 15059 ← see B5
├─ tap p[76] · 4003 ← see A10
└─ tap p[80] · 1 ← ↩ A3
Branch B1 · p[2]
└─ frame −1 ← see Z1
Branch B6 · p[110]
├─ tap p[67] · 15059 ← see A2
├─ tap p[83] · 4364 ← see B1
└─ tap p[91] · 1 ← ↩ B6
Branch B4 · p[87]
├─ tap p[78] · 14260 ← see B5
├─ tap p[75] · 12471 ← see B5
├─ tap p[73] · 10821 ← see B5
├─ tap p[69] · 8366 ← see B5
├─ tap p[61] · 6250 ← see B5
├─ tap p[58] · 4128 ← see B5
├─ tap p[29] · 12535 ← see A2
├─ tap p[26] · 11580 ← see A2
├─ tap p[22] · 9493 ← see A2
├─ tap p[15] · 7578 ← see A2
├─ tap p[10] · 5198 ← see A2
├─ tap p[5] · 3691 ← see A2
├─ tap p[0] · 1305 ← see A2
├─ tap p[51] · 2449 ← see B5
└─ tap p[45] · 442 ← see B5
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
    {2900527,2897281},
    {2900527,2897292},
    {2900503,2897303},
    {2900514,2897314},
    {2900525,2897314},
    {2900525,2897279},
    {2900095,2896884},
    {2900521,2897310},
    {2900528,2897282},
    {2900098,2896876},
    {2900076,2896889}
},{spinClockBand(34),{
    // MIX clock offsets from full wet. Boundary and interior for each group.
    {396,369}, {350,369}, {5,20}, {396,369},
    {-64,-60}, {5,9}, {16,20}, {396,369},
    {396,369}, {282,266}, {396,369}, {350,369}
}
},{2900514,2897268},{
    {2900272,2897280},
    {2900525,2897314},
    {2900272,2897280},
    {2900525,2897314}
}};
static constexpr Spin480Spec spin=ambience480::rotation(34,76,25,ambienceClock);
static constexpr Model movement={"480-126",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},nullptr,0,nullptr,nullptr,nullptr,&spin};

static constexpr Options options=[] {
    Options opts{};
    opts.laneLead=5;
    return opts;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,45,"RT REVERB TIME"), Graph, Normal, {
        {79, AmbienceRT, {}},
        {86, AmbienceRT, {}},
    }},
    {dial(3,0,127,100,"RTL REVERB LEVL"), Graph, AmbienceLevel480, {}},
    {dial(0,0,44,25,"SIZ SIZE METERS"), Graph, AmbienceSize480, {}},
    {dial(4,0,63,26,"ROL ROLLOFF HZ"), Graph, AmbienceRolloff480, {}},
    {dial(7,0,99,99,"DIF DIFFUSION"), Graph, AmbienceDiffusion480, ambience480::diffusion},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, AmbienceMix480, {}},
    {dial(5,0,48,34,"SPN SPIN RATE"), Graph, Rate, {}},
    {dial(6,0,255,76,"WAN WANDER"), Graph, Depth, {}},
    {dial(9,0,1199,240,"PDL PREDELAY MS"), Graph, AmbiencePredelay480, {}},
    {dial(10,0,1199,0,"IND DRY DELAY MS"), Graph, AmbienceDryDelay480, {}},
};

static constexpr PanelSpec panel={"480-126",10,fields,nullptr,0,0,0,671};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"480-126","13.6 HEAVY AMB.",480,48000,2,239,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layout480L_ambience, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
