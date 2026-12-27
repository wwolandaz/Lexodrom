#pragma once
// 480L · 480-35 · 4.5 FAT PLATE
// Preset definition. Shared DSP code in algorithms/480L/room_plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_room_plate(Dsp &,uint32_t,int,int);
namespace p480_35 {

static constexpr Patch dsp{kernel_480L_room_plate, "480L/room_plate", R"DSP(480L · 4.5 FAT PLATE
48000 Hz · 2 inputs · 2 outputs · 233 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ Level detector → DECAY OPT and scanning

Key    Range         Default  Panel label             Handler
   2       0 … 63        41   RTM RT MID SEC          Graph · DecayTime
   6       0 … 255       97   SHP SHAPE               Graph · RoomShape480
   5       0 … 255      152   SPR SPREAD              Graph · ReverbSpread480
   0       0 … 31        27   SIZ SIZE METERS         Graph · RoomSize480
  19       0 … 63        45   HFC HF CUTOFF HZ        Graph · ReverbCutoff480
   4       0 … 255        1   PDL PREDELAY MSEC       Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY        Graph · ReverbBass480
  20       0 … 63        12   XOV CROSSOVER HZ        Graph · ReverbCrossover480
  21       0 … 63        60   RTC RT HF CUT HZ        Graph · RtHfCut480
  22       0 … 99        75   DIF DIFFUSION           Graph · Network480
  23       0 … 19         0   DCO DECAY OPT           Graph · Optimizer
   1       0 … 255      254   MIX WET/DRY MIX         Graph · ReverbMix480
   8       0 … 26        19   [PDE ECHO LEVEL 1 L>L   Graph · PreEchoLevel480
  10       0 … 26        16   PDE ECHO LEVEL 2 R>R    Graph · PreEchoLevel480
   7       0 … 255       15   [PDL ECHO DELAY 1 MS    Graph · PreEchoDelay480
   9       0 … 255       15   PDL ECHO DELAY 2 MS     Graph · PreEchoDelay480

Signal tree at factory settings · from outputs to sources
Rooms and plates share this graph. SIZE and RT MID set the decay time in the DCO model.
Memory writes · A = 15, B = 16. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[104] · 1 ← A6 · p[119] · sum
      ├─ tap p[92] · 1442 ← A11 · p[170] · sum
      │  ├─ tap p[155] · 59 ← A10 · p[162] · sum
      │  │  ├─ tap p[155] · 59 ← ↩ A10
      │  │  ├─ tap p[143] · 633 ← A9 · p[152] · sum
      │  │  │  ├─ tap p[143] · 633 ← ↩ A9
      │  │  │  ├─ tap p[128] · 385 ← see A8
      │  │  │  └─ input L
      │  │  ├─ tap p[128] · 385 ← A8 · p[138] · sum
      │  │  │  ├─ tap p[128] · 385 ← ↩ A8
      │  │  │  └─ input L
      │  │  └─ input L
      │  ├─ tap p[143] · 633 ← see A9
      │  ├─ tap p[128] · 385 ← see A8
      │  └─ input L
      ├─ tap p[84] · 3794 ← A1 · p[0]
      │  └─ frame −1 ← Z0 · sum
      │     ├─ tap p[218] · 2440 ← A15 · p[225] · sum
      │     │  ├─ tap p[218] · 2440 ← ↩ A15
      │     │  └─ tap p[212] · 5325 ← see A4
      │     └─ tap p[212] · 5325 ← A4 · p[96] · sum
      │        ├─ tap p[43] · 1952 ← see A3
      │        └─ tap p[27] · 6175 ← see A14
      ├─ tap p[79] · 1499 ← see A1
      ├─ tap p[75] · 523 ← see A15
      ├─ tap p[71] · 3323 ← see A4
      ├─ tap p[67] · 1867 ← A3 · p[50] · sum
      │  ├─ tap p[43] · 1952 ← ↩ A3
      │  └─ tap p[27] · 6175 ← A14 · p[215] · sum
      │     ├─ tap p[198] · 1104 ← A13 · p[207] · sum
      │     │  ├─ tap p[198] · 1104 ← ↩ A13
      │     │  ├─ tap p[194] · 1 ← see A12
      │     │  ├─ tap p[182] · 9245 ← see A11
      │     │  ├─ tap p[179] · 4633 ← see A11
      │     │  ├─ tap p[175] · 1426 ← see A11
      │     │  ├─ tap p[167] · 97 ← see A11
      │     │  └─ tap p[145] · 3613 ← see B16
      │     ├─ tap p[194] · 1 ← A12 · p[200] · sum
      │     │  ├─ tap p[194] · 1 ← ↩ A12
      │     │  ├─ tap p[182] · 9245 ← see A11
      │     │  ├─ tap p[179] · 4633 ← see A11
      │     │  ├─ tap p[175] · 1426 ← see A11
      │     │  ├─ tap p[167] · 97 ← see A11
      │     │  └─ tap p[145] · 3613 ← see B16
      │     ├─ tap p[182] · 9245 ← see A11
      │     ├─ tap p[179] · 4633 ← see A11
      │     ├─ tap p[175] · 1426 ← see A11
      │     ├─ tap p[167] · 97 ← see A11
      │     └─ tap p[145] · 3613 ← B16 · p[227] · sum
      │        ├─ tap p[214] · 3665 ← see B15
      │        └─ tap p[206] · 5342 ← see B3
      ├─ tap p[63] · 5267 ← see A14
      ├─ tap p[59] · 2801 ← see A14
      ├─ tap p[53] · 216 ← see A14
      ├─ tap p[19] · 1516 ← see B16
      ├─ tap p[15] · 2081 ← B15 · p[220] · sum
      │  ├─ tap p[214] · 3665 ← ↩ B15
      │  └─ tap p[206] · 5342 ← B3 · p[81] · sum
      │     ├─ tap p[41] · 1935 ← B2 · p[45] · sum
      │     │  ├─ tap p[41] · 1935 ← ↩ B2
      │     │  └─ tap p[23] · 7322 ← see B14
      │     └─ tap p[23] · 7322 ← B14 · p[209] · sum
      │        ├─ tap p[192] · 1002 ← see B13
      │        ├─ tap p[190] · 1 ← see B12
      │        ├─ tap p[177] · 11633 ← see B7
      │        ├─ tap p[173] · 7600 ← see B7
      │        ├─ tap p[169] · 2598 ← see B7
      │        ├─ tap p[161] · 585 ← see B7
      │        └─ tap p[149] · 3793 ← see A1
      ├─ tap p[11] · 4795 ← see B3
      ├─ tap p[7] · 1721 ← see B3
      ├─ tap p[3] · 659 ← see B2
      ├─ frame −1 ← Z3
      │  └─ tap p[232] · 5557 ← see B14
      ├─ frame −1 ← Z2
      │  └─ tap p[224] · 2526 ← see B14
      ├─ tap p[99] · 1 ← A5 · p[110] · sum
      │  ├─ tap p[92] · 1442 ← see A11
      │  ├─ tap p[84] · 3794 ← see A1
      │  ├─ tap p[79] · 1499 ← see A1
      │  ├─ tap p[75] · 523 ← see A15
      │  ├─ tap p[71] · 3323 ← see A4
      │  ├─ tap p[67] · 1867 ← see A3
      │  ├─ tap p[63] · 5267 ← see A14
      │  ├─ tap p[59] · 2801 ← see A14
      │  ├─ tap p[53] · 216 ← see A14
      │  ├─ tap p[19] · 1516 ← see B16
      │  ├─ tap p[15] · 2081 ← see B15
      │  ├─ tap p[11] · 4795 ← see B3
      │  ├─ tap p[7] · 1721 ← see B3
      │  ├─ tap p[3] · 659 ← see B2
      │  ├─ frame −1 ← see Z3
      │  ├─ frame −1 ← see Z2
      │  └─ tap p[99] · 1 ← ↩ A5
      └─ tap p[108] · 1 ← A7 · p[134]
         └─ input L
Output R
└─ frame −1 ← Z5
   └─ tap p[112] · 1 ← B5 · p[115] · sum
      ├─ tap p[90] · 1442 ← B7 · p[131] · sum
      │  ├─ tap p[118] · 524 ← B6 · p[125] · sum
      │  │  ├─ tap p[118] · 524 ← ↩ B6
      │  │  └─ tap p[121] · 1 ← B11 · p[164] · sum
      │  │     ├─ tap p[151] · 85 ← see B10
      │  │     ├─ tap p[137] · 334 ← see B9
      │  │     └─ input R
      │  └─ tap p[121] · 1 ← see B11
      ├─ tap p[77] · 2775 ← see B16
      ├─ tap p[73] · 1 ← see B16
      ├─ tap p[69] · 660 ← see B15
      ├─ tap p[65] · 3322 ← see B3
      ├─ tap p[61] · 248 ← see B3
      ├─ tap p[57] · 7082 ← see B14
      ├─ tap p[55] · 3854 ← see B14
      ├─ tap p[49] · 754 ← see B14
      ├─ tap p[25] · 3032 ← see A1
      ├─ tap p[21] · 2322 ← see A15
      ├─ tap p[17] · 5181 ← see A4
      ├─ tap p[13] · 1233 ← see A4
      ├─ tap p[9] · 557 ← see A3
      ├─ tap p[5] · 4043 ← see A14
      ├─ frame −1 ← Z1
      │  └─ tap p[230] · 1773 ← see A14
      ├─ tap p[94] · 1 ← B4 · p[105] · sum
      │  ├─ tap p[90] · 1442 ← see B7
      │  ├─ tap p[77] · 2775 ← see B16
      │  ├─ tap p[73] · 1 ← see B16
      │  ├─ tap p[69] · 660 ← see B15
      │  ├─ tap p[65] · 3322 ← see B3
      │  ├─ tap p[61] · 248 ← see B3
      │  ├─ tap p[57] · 7082 ← see B14
      │  ├─ tap p[55] · 3854 ← see B14
      │  ├─ tap p[49] · 754 ← see B14
      │  ├─ tap p[25] · 3032 ← see A1
      │  ├─ tap p[21] · 2322 ← see A15
      │  ├─ tap p[17] · 5181 ← see A4
      │  ├─ tap p[13] · 1233 ← see A4
      │  ├─ tap p[9] · 557 ← see A3
      │  ├─ tap p[5] · 4043 ← see A14
      │  ├─ frame −1 ← see Z1
      │  └─ tap p[94] · 1 ← ↩ B4
      └─ tap p[103] · 1 ← B8 · p[140]
         └─ input R
Branch B13 · p[202]
├─ tap p[192] · 1002 ← ↩ B13
├─ tap p[190] · 1 ← B12 · p[195] · sum
│  ├─ tap p[190] · 1 ← ↩ B12
│  ├─ tap p[177] · 11633 ← see B7
│  ├─ tap p[173] · 7600 ← see B7
│  ├─ tap p[169] · 2598 ← see B7
│  ├─ tap p[161] · 585 ← see B7
│  └─ tap p[149] · 3793 ← see A1
├─ tap p[177] · 11633 ← see B7
├─ tap p[173] · 7600 ← see B7
├─ tap p[169] · 2598 ← see B7
├─ tap p[161] · 585 ← see B7
└─ tap p[149] · 3793 ← see A1
Branch B10 · p[157]
├─ tap p[151] · 85 ← ↩ B10
├─ tap p[137] · 334 ← B9 · p[146] · sum
│  ├─ tap p[137] · 334 ← ↩ B9
│  └─ input R
└─ input R
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-35",nullptr,0,nullptr,0,nullptr,0,nullptr,0,6,{204,211,47,52,222,229}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,41,"RTM RT MID SEC"), Graph, DecayTime, {
        {44, HalfGain, {}, 1},
        {48, FullGain, {}, -1},
        {199, HalfGain, {}, 1},
        {205, FullGain, {}, -1},
        {219, HalfGain, {}, 1},
        {223, FullGain, {}, -1},
    }},
    {dial(6,0,255,97,"SHP SHAPE"), Graph, RoomShape480, {}},
    {dial(5,0,255,152,"SPR SPREAD"), Graph, ReverbSpread480, {}},
    {dial(0,0,31,27,"SIZ SIZE METERS"), Graph, RoomSize480, {}},
    {dial(19,0,63,45,"HFC HF CUTOFF HZ"), Graph, ReverbCutoff480, {}},
    {dial(4,0,255,1,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {86,40962,0}, {88,40962,0}, {161,41449,0}, {167,40961,0}, {169,43462,0}, {173,48464,0}, {175,42290,0}, {177,52497,0}, {179,45497,0}, {182,50109,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, ReverbBass480, {}},
    {dial(20,0,63,12,"XOV CROSSOVER HZ"), Graph, ReverbCrossover480, {}},
    {dial(21,0,63,60,"RTC RT HF CUT HZ"), Graph, RtHfCut480, {}},
    {dial(22,0,99,75,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(10,0,26,16,"PDE ECHO LEVEL 2 R>R"), Graph, Normal, {
        {93, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,15,"[PDL ECHO DELAY 1 MS"), Graph, Normal, {
        {92, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,15,"PDL ECHO DELAY 2 MS"), Graph, Normal, {
        {90, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-35",16,fields,nullptr,0,0,0,995};

static_assert(std::size(fields)<=64);
// origin, deadline, fraction, idle phase, scan offset, first poll,
// idle scans, scans to service, decay divider, transfer skew, early display
static constexpr ClockPhase detector={20,2238,0,0,14,69,3,2,3,0,true};

static constexpr Preset description{
    {"480-35","4.5 FAT PLATE",480,48000,2,233,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,&detector,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layout480L_room_plate, {}, {
    {124, 4},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
