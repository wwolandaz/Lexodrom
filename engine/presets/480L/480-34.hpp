#pragma once
// 480L · 480-34 · 4.4 THIN PLATE
// Preset definition. Shared DSP code in algorithms/480L/room_plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_room_plate(Dsp &,uint32_t,int,int);
namespace p480_34 {

static constexpr Patch dsp{kernel_480L_room_plate, "480L/room_plate", R"DSP(480L · 4.4 THIN PLATE
48000 Hz · 2 inputs · 2 outputs · 233 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ Level detector → DECAY OPT and scanning

Key    Range         Default  Panel label             Handler
   2       0 … 63        50   RTM RT MID SEC          Graph · DecayTime
   6       0 … 255        0   SHP SHAPE               Graph · RoomShape480
   5       0 … 255        0   SPR SPREAD              Graph · ReverbSpread480
   0       0 … 31        10   SIZ SIZE METERS         Graph · RoomSize480
  19       0 … 63        63   HFC HF CUTOFF HZ        Graph · ReverbCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC       Graph · Predelay480
   3       0 … 9          2   BAS BASS MULTPLY        Graph · ReverbBass480
  20       0 … 63         6   XOV CROSSOVER HZ        Graph · ReverbCrossover480
  21       0 … 63        56   RTC RT HF CUT HZ        Graph · RtHfCut480
  22       0 … 99        85   DIF DIFFUSION           Graph · Network480
  23       0 … 19         0   DCO DECAY OPT           Graph · Optimizer
   1       0 … 255      254   MIX WET/DRY MIX         Graph · ReverbMix480
   8       0 … 26        19   [PDE ECHO LEVEL 1 L>L   Graph · PreEchoLevel480
  10       0 … 26        19   PDE ECHO LEVEL 2 R>R    Graph · PreEchoLevel480
   7       0 … 255        7   [PDL ECHO DELAY 1 MS    Graph · PreEchoDelay480
   9       0 … 255        9   PDL ECHO DELAY 2 MS     Graph · PreEchoDelay480

Signal tree at factory settings · from outputs to sources
Rooms and plates share this graph. SIZE and RT MID set the decay time in the DCO model.
Memory writes · A = 15, B = 16. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[104] · 1 ← A6 · p[119] · sum
      ├─ tap p[92] · 674 ← A11 · p[170] · sum
      │  ├─ tap p[155] · 26 ← A10 · p[162] · sum
      │  │  ├─ tap p[155] · 26 ← ↩ A10
      │  │  ├─ tap p[143] · 282 ← A9 · p[152] · sum
      │  │  │  ├─ tap p[143] · 282 ← ↩ A9
      │  │  │  ├─ tap p[128] · 171 ← see A8
      │  │  │  └─ input L
      │  │  ├─ tap p[128] · 171 ← A8 · p[138] · sum
      │  │  │  ├─ tap p[128] · 171 ← ↩ A8
      │  │  │  └─ input L
      │  │  └─ input L
      │  ├─ tap p[143] · 282 ← see A9
      │  ├─ tap p[128] · 171 ← see A8
      │  └─ input L
      ├─ tap p[88] · 2 ← see A11
      ├─ tap p[84] · 1689 ← A1 · p[0]
      │  └─ frame −1 ← Z0 · sum
      │     ├─ tap p[218] · 1086 ← A15 · p[225] · sum
      │     │  ├─ tap p[218] · 1086 ← ↩ A15
      │     │  └─ tap p[212] · 2371 ← see A4
      │     └─ tap p[212] · 2371 ← A4 · p[96] · sum
      │        ├─ tap p[43] · 869 ← see A3
      │        ├─ tap p[31] · 1 ← see A2
      │        └─ tap p[27] · 2750 ← see A14
      ├─ tap p[79] · 667 ← see A1
      ├─ tap p[75] · 233 ← see A15
      ├─ tap p[71] · 1480 ← see A4
      ├─ tap p[67] · 831 ← A3 · p[50] · sum
      │  ├─ tap p[43] · 869 ← ↩ A3
      │  ├─ tap p[31] · 1 ← A2 · p[38] · sum
      │  │  ├─ tap p[31] · 1 ← ↩ A2
      │  │  └─ tap p[27] · 2750 ← A14 · p[215] · sum
      │  │     ├─ tap p[198] · 492 ← see A13
      │  │     ├─ tap p[194] · 1 ← see A12
      │  │     ├─ tap p[167] · 1 ← see A11
      │  │     └─ tap p[145] · 1608 ← see B16
      │  └─ tap p[27] · 2750 ← see A14
      ├─ tap p[63] · 2346 ← see A14
      ├─ tap p[59] · 1248 ← see A14
      ├─ tap p[53] · 97 ← see A14
      ├─ tap p[19] · 675 ← B16 · p[227] · sum
      │  ├─ tap p[214] · 1632 ← B15 · p[220] · sum
      │  │  ├─ tap p[214] · 1632 ← ↩ B15
      │  │  └─ tap p[206] · 2378 ← B3 · p[81] · sum
      │  │     ├─ tap p[41] · 862 ← see B2
      │  │     ├─ tap p[29] · 1 ← see B1
      │  │     └─ tap p[23] · 3261 ← see B14
      │  └─ tap p[206] · 2378 ← see B3
      ├─ tap p[15] · 927 ← see B15
      ├─ tap p[11] · 2135 ← see B3
      ├─ tap p[7] · 766 ← see B3
      ├─ tap p[3] · 294 ← B2 · p[45] · sum
      │  ├─ tap p[41] · 862 ← ↩ B2
      │  ├─ tap p[29] · 1 ← B1 · p[35] · sum
      │  │  ├─ tap p[29] · 1 ← ↩ B1
      │  │  └─ tap p[23] · 3261 ← B14 · p[209] · sum
      │  │     ├─ tap p[192] · 446 ← see B13
      │  │     ├─ tap p[190] · 1 ← see B12
      │  │     ├─ tap p[161] · 87 ← see B7
      │  │     └─ tap p[149] · 1688 ← see A1
      │  └─ tap p[23] · 3261 ← see B14
      ├─ frame −1 ← Z3
      │  └─ tap p[232] · 2475 ← see B14
      ├─ frame −1 ← Z2
      │  └─ tap p[224] · 1125 ← see B14
      ├─ tap p[99] · 1 ← A5 · p[110] · sum
      │  ├─ tap p[92] · 674 ← see A11
      │  ├─ tap p[88] · 2 ← see A11
      │  ├─ tap p[84] · 1689 ← see A1
      │  ├─ tap p[79] · 667 ← see A1
      │  ├─ tap p[75] · 233 ← see A15
      │  ├─ tap p[71] · 1480 ← see A4
      │  ├─ tap p[67] · 831 ← see A3
      │  ├─ tap p[63] · 2346 ← see A14
      │  ├─ tap p[59] · 1248 ← see A14
      │  ├─ tap p[53] · 97 ← see A14
      │  ├─ tap p[19] · 675 ← see B16
      │  ├─ tap p[15] · 927 ← see B15
      │  ├─ tap p[11] · 2135 ← see B3
      │  ├─ tap p[7] · 766 ← see B3
      │  ├─ tap p[3] · 294 ← see B2
      │  ├─ frame −1 ← see Z3
      │  ├─ frame −1 ← see Z2
      │  └─ tap p[99] · 1 ← ↩ A5
      └─ tap p[108] · 1 ← A7 · p[134]
         └─ input L
Output R
└─ frame −1 ← Z5
   └─ tap p[112] · 1 ← B5 · p[115] · sum
      ├─ tap p[90] · 866 ← B7 · p[131] · sum
      │  ├─ tap p[118] · 234 ← B6 · p[125] · sum
      │  │  ├─ tap p[118] · 234 ← ↩ B6
      │  │  └─ tap p[121] · 1 ← B11 · p[164] · sum
      │  │     ├─ tap p[151] · 38 ← see B10
      │  │     ├─ tap p[137] · 148 ← see B9
      │  │     └─ input R
      │  └─ tap p[121] · 1 ← see B11
      ├─ tap p[86] · 2 ← see B7
      ├─ tap p[77] · 1236 ← see B16
      ├─ tap p[73] · 1 ← see B16
      ├─ tap p[69] · 294 ← see B15
      ├─ tap p[65] · 1479 ← see B3
      ├─ tap p[61] · 110 ← see B3
      ├─ tap p[57] · 3154 ← see B14
      ├─ tap p[55] · 1717 ← see B14
      ├─ tap p[49] · 337 ← see B14
      ├─ tap p[25] · 1350 ← see A1
      ├─ tap p[21] · 1034 ← see A15
      ├─ tap p[17] · 2307 ← see A4
      ├─ tap p[13] · 549 ← see A4
      ├─ tap p[9] · 248 ← see A3
      ├─ tap p[5] · 1801 ← see A14
      ├─ frame −1 ← Z1
      │  └─ tap p[230] · 789 ← see A14
      ├─ tap p[94] · 1 ← B4 · p[105] · sum
      │  ├─ tap p[90] · 866 ← see B7
      │  ├─ tap p[86] · 2 ← see B7
      │  ├─ tap p[77] · 1236 ← see B16
      │  ├─ tap p[73] · 1 ← see B16
      │  ├─ tap p[69] · 294 ← see B15
      │  ├─ tap p[65] · 1479 ← see B3
      │  ├─ tap p[61] · 110 ← see B3
      │  ├─ tap p[57] · 3154 ← see B14
      │  ├─ tap p[55] · 1717 ← see B14
      │  ├─ tap p[49] · 337 ← see B14
      │  ├─ tap p[25] · 1350 ← see A1
      │  ├─ tap p[21] · 1034 ← see A15
      │  ├─ tap p[17] · 2307 ← see A4
      │  ├─ tap p[13] · 549 ← see A4
      │  ├─ tap p[9] · 248 ← see A3
      │  ├─ tap p[5] · 1801 ← see A14
      │  ├─ frame −1 ← see Z1
      │  └─ tap p[94] · 1 ← ↩ B4
      └─ tap p[103] · 1 ← B8 · p[140]
         └─ input R
Branch A13 · p[207]
├─ tap p[198] · 492 ← ↩ A13
├─ tap p[194] · 1 ← A12 · p[200] · sum
│  ├─ tap p[194] · 1 ← ↩ A12
│  ├─ tap p[167] · 1 ← see A11
│  └─ tap p[145] · 1608 ← see B16
├─ tap p[167] · 1 ← see A11
└─ tap p[145] · 1608 ← see B16
Branch B13 · p[202]
├─ tap p[192] · 446 ← ↩ B13
├─ tap p[190] · 1 ← B12 · p[195] · sum
│  ├─ tap p[190] · 1 ← ↩ B12
│  ├─ tap p[161] · 87 ← see B7
│  └─ tap p[149] · 1688 ← see A1
├─ tap p[161] · 87 ← see B7
└─ tap p[149] · 1688 ← see A1
Branch B10 · p[157]
├─ tap p[151] · 38 ← ↩ B10
├─ tap p[137] · 148 ← B9 · p[146] · sum
│  ├─ tap p[137] · 148 ← ↩ B9
│  └─ input R
└─ input R
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-34",nullptr,0,nullptr,0,nullptr,0,nullptr,0,6,{204,211,47,52,222,229}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
// Signed diffuser ratios use the common law in src/control/diffusion480.hpp.

static constexpr Field fields[]={
    {dial(2,0,63,50,"RTM RT MID SEC"), Graph, DecayTime, {
        {44, HalfGain, {}, 1},
        {48, FullGain, {}, -1},
        {199, HalfGain, {}, 1},
        {205, FullGain, {}, -1},
        {219, HalfGain, {}, 1},
        {223, FullGain, {}, -1},
    }},
    {dial(6,0,255,0,"SHP SHAPE"), Graph, RoomShape480, {}},
    {dial(5,0,255,0,"SPR SPREAD"), Graph, ReverbSpread480, {}},
    {dial(0,0,31,10,"SIZ SIZE METERS"), Graph, RoomSize480, {}},
    {dial(19,0,63,63,"HFC HF CUTOFF HZ"), Graph, ReverbCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {86,40962,0}, {88,40962,0}, {161,41047,0}, {167,40961,0}, {169,41404,0}, {173,42290,0}, {175,41196,0}, {177,43005,0}, {179,41764,0}, {182,42582,0}
    }},
    {dial(3,0,9,2,"BAS BASS MULTPLY"), Graph, ReverbBass480, {}},
    {dial(20,0,63,6,"XOV CROSSOVER HZ"), Graph, ReverbCrossover480, {}},
    {dial(21,0,63,56,"RTC RT HF CUT HZ"), Graph, RtHfCut480, {}},
    {dial(22,0,99,85,"DIF DIFFUSION"), Graph, Network480, {
        {122, DiffuserGain, {}, -160},
        {129, DiffuserGain, {}, 160},
        {133, DiffuserGain, {}, -96},
        {142, DiffuserGain, {}, 192},
        {144, DiffuserGain, {}, -96},
        {148, DiffuserGain, {}, -80},
        {150, DiffuserGain, {}, 192},
        {154, DiffuserGain, {}, 160},
        {156, DiffuserGain, {}, -100},
        {159, DiffuserGain, {}, -100},
        {160, DiffuserGain, {}, 200},
        {166, DiffuserGain, {}, 200},
    }},
    {dial(23,0,19,0,"DCO DECAY OPT"), Graph, Optimizer, {}},
    {dial(1,0,255,254,"MIX WET/DRY MIX"), Graph, ReverbMix480, {}},
    {dial(8,0,26,19,"[PDE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {95, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,19,"PDE ECHO LEVEL 2 R>R"), Graph, Normal, {
        {93, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,7,"[PDL ECHO DELAY 1 MS"), Graph, Normal, {
        {92, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,9,"PDL ECHO DELAY 2 MS"), Graph, Normal, {
        {90, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-34",16,fields,nullptr,0,0,0,995};

static_assert(std::size(fields)<=64);
// origin, deadline, fraction, idle phase, scan offset, first poll,
// idle scans, scans to service, decay divider, transfer skew, early display
static constexpr ClockPhase detector={9,2260,11,3,19,126,8,2,3,0,false};

static constexpr Preset description{
    {"480-34","4.4 THIN PLATE",480,48000,2,233,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,&detector,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout480L_room_plate, {}, {
    {124, 3},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
