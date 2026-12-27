#pragma once
// 480L · 480-11 · 2.1 MUSIC CLUB
// Preset definition. Shared DSP code in algorithms/480L/room_plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_480L_room_plate(Dsp &,uint32_t,int,int);
namespace p480_11 {

static constexpr Patch dsp{kernel_480L_room_plate, "480L/room_plate", R"DSP(480L · 2.1 MUSIC CLUB
48000 Hz · 2 inputs · 2 outputs · 233 coefficients and addresses
Stereo → 16-sample buffer → processing → L/R

Modulation and controllers
└─ Level detector → DECAY OPT and scanning

Key    Range         Default  Panel label             Handler
   2       0 … 63        34   RTM RT MID SEC          Graph · DecayTime
   6       0 … 255       40   SHP SHAPE               Graph · RoomShape480
   5       0 … 255       88   SPR SPREAD              Graph · ReverbSpread480
   0       0 … 31        19   SIZ SIZE METERS         Graph · RoomSize480
  19       0 … 63        39   HFC HF CUTOFF HZ        Graph · ReverbCutoff480
   4       0 … 255        0   PDL PREDELAY MSEC       Graph · Predelay480
   3       0 … 9          4   BAS BASS MULTPLY        Graph · ReverbBass480
  20       0 … 63         6   XOV CROSSOVER HZ        Graph · ReverbCrossover480
  21       0 … 63        25   RTC RT HF CUT HZ        Graph · RtHfCut480
  22       0 … 99        78   DIF DIFFUSION           Graph · Network480
  23       0 … 19         7   DCO DECAY OPT           Graph · Optimizer
   1       0 … 255      255   MIX WET/DRY MIX         Graph · ReverbMix480
   8       0 … 26         0   [PDE ECHO LEVEL 1 L>L   Graph · PreEchoLevel480
  10       0 … 26         0   PDE ECHO LEVEL 2 R>R    Graph · PreEchoLevel480
   7       0 … 255        0   [PDL ECHO DELAY 1 MS    Graph · PreEchoDelay480
   9       0 … 255        0   PDL ECHO DELAY 2 MS     Graph · PreEchoDelay480

Signal tree at factory settings · from outputs to sources
Rooms and plates share this graph. SIZE and RT MID set the decay time in the DCO model.
Memory writes · A = 15, B = 16. Delays are in samples.
Output L
└─ frame −1 ← Z4
   └─ tap p[104] · 1 ← A6 · p[119] · sum
      ├─ tap p[84] · 2796 ← A1 · p[0]
      │  └─ frame −1 ← Z0 · sum
      │     ├─ tap p[218] · 1799 ← A15 · p[225] · sum
      │     │  ├─ tap p[218] · 1799 ← ↩ A15
      │     │  └─ tap p[212] · 3926 ← see A4
      │     └─ tap p[212] · 3926 ← A4 · p[96] · sum
      │        ├─ tap p[43] · 1439 ← see A3
      │        └─ tap p[27] · 4552 ← see A14
      ├─ tap p[79] · 1104 ← see A1
      ├─ tap p[75] · 386 ← see A15
      ├─ tap p[71] · 2450 ← see A4
      ├─ tap p[67] · 1376 ← A3 · p[50] · sum
      │  ├─ tap p[43] · 1439 ← ↩ A3
      │  └─ tap p[27] · 4552 ← A14 · p[215] · sum
      │     ├─ tap p[198] · 815 ← A13 · p[207] · sum
      │     │  ├─ tap p[198] · 815 ← ↩ A13
      │     │  ├─ tap p[194] · 1 ← see A12
      │     │  ├─ tap p[182] · 4806 ← see A11
      │     │  ├─ tap p[179] · 2384 ← see A11
      │     │  ├─ tap p[175] · 699 ← see A11
      │     │  ├─ tap p[167] · 1 ← see A11
      │     │  └─ tap p[145] · 2663 ← see B16
      │     ├─ tap p[194] · 1 ← A12 · p[200] · sum
      │     │  ├─ tap p[194] · 1 ← ↩ A12
      │     │  ├─ tap p[182] · 4806 ← see A11
      │     │  ├─ tap p[179] · 2384 ← see A11
      │     │  ├─ tap p[175] · 699 ← see A11
      │     │  ├─ tap p[167] · 1 ← see A11
      │     │  └─ tap p[145] · 2663 ← see B16
      │     ├─ tap p[182] · 4806 ← A11 · p[170] · sum
      │     │  ├─ tap p[155] · 44 ← see A10
      │     │  ├─ tap p[143] · 467 ← see A9
      │     │  ├─ tap p[128] · 284 ← see A8
      │     │  └─ input L
      │     ├─ tap p[179] · 2384 ← see A11
      │     ├─ tap p[175] · 699 ← see A11
      │     ├─ tap p[167] · 1 ← see A11
      │     └─ tap p[145] · 2663 ← B16 · p[227] · sum
      │        ├─ tap p[214] · 2702 ← see B15
      │        └─ tap p[206] · 3938 ← see B3
      ├─ tap p[63] · 3883 ← see A14
      ├─ tap p[59] · 2065 ← see A14
      ├─ tap p[53] · 159 ← see A14
      ├─ tap p[19] · 1118 ← see B16
      ├─ tap p[15] · 1535 ← B15 · p[220] · sum
      │  ├─ tap p[214] · 2702 ← ↩ B15
      │  └─ tap p[206] · 3938 ← B3 · p[81] · sum
      │     ├─ tap p[41] · 1427 ← B2 · p[45] · sum
      │     │  ├─ tap p[41] · 1427 ← ↩ B2
      │     │  └─ tap p[23] · 5398 ← see B14
      │     └─ tap p[23] · 5398 ← B14 · p[209] · sum
      │        ├─ tap p[192] · 739 ← see B13
      │        ├─ tap p[190] · 1 ← see B12
      │        ├─ tap p[173] · 3942 ← see B7
      │        ├─ tap p[169] · 1315 ← see B7
      │        ├─ tap p[161] · 257 ← see B7
      │        └─ tap p[149] · 2795 ← see A1
      ├─ tap p[11] · 3535 ← see B3
      ├─ tap p[7] · 1269 ← see B3
      ├─ tap p[3] · 486 ← see B2
      ├─ frame −1 ← Z3
      │  └─ tap p[232] · 4097 ← see B14
      ├─ frame −1 ← Z2
      │  └─ tap p[224] · 1862 ← see B14
      └─ tap p[99] · 1 ← A5 · p[110] · sum
         ├─ tap p[84] · 2796 ← see A1
         ├─ tap p[79] · 1104 ← see A1
         ├─ tap p[75] · 386 ← see A15
         ├─ tap p[71] · 2450 ← see A4
         ├─ tap p[67] · 1376 ← see A3
         ├─ tap p[63] · 3883 ← see A14
         ├─ tap p[59] · 2065 ← see A14
         ├─ tap p[53] · 159 ← see A14
         ├─ tap p[19] · 1118 ← see B16
         ├─ tap p[15] · 1535 ← see B15
         ├─ tap p[11] · 3535 ← see B3
         ├─ tap p[7] · 1269 ← see B3
         ├─ tap p[3] · 486 ← see B2
         ├─ frame −1 ← see Z3
         ├─ frame −1 ← see Z2
         └─ tap p[99] · 1 ← ↩ A5
Output R
└─ frame −1 ← Z5
   └─ tap p[112] · 1 ← B5 · p[115] · sum
      ├─ tap p[77] · 2046 ← see B16
      ├─ tap p[73] · 1 ← see B16
      ├─ tap p[69] · 487 ← see B15
      ├─ tap p[65] · 2449 ← see B3
      ├─ tap p[61] · 183 ← see B3
      ├─ tap p[57] · 5221 ← see B14
      ├─ tap p[55] · 2842 ← see B14
      ├─ tap p[49] · 556 ← see B14
      ├─ tap p[25] · 2234 ← see A1
      ├─ tap p[21] · 1711 ← see A15
      ├─ tap p[17] · 3819 ← see A4
      ├─ tap p[13] · 909 ← see A4
      ├─ tap p[9] · 410 ← see A3
      ├─ tap p[5] · 2980 ← see A14
      ├─ frame −1 ← Z1
      │  └─ tap p[230] · 1306 ← see A14
      └─ tap p[94] · 1 ← B4 · p[105] · sum
         ├─ tap p[77] · 2046 ← see B16
         ├─ tap p[73] · 1 ← see B16
         ├─ tap p[69] · 487 ← see B15
         ├─ tap p[65] · 2449 ← see B3
         ├─ tap p[61] · 183 ← see B3
         ├─ tap p[57] · 5221 ← see B14
         ├─ tap p[55] · 2842 ← see B14
         ├─ tap p[49] · 556 ← see B14
         ├─ tap p[25] · 2234 ← see A1
         ├─ tap p[21] · 1711 ← see A15
         ├─ tap p[17] · 3819 ← see A4
         ├─ tap p[13] · 909 ← see A4
         ├─ tap p[9] · 410 ← see A3
         ├─ tap p[5] · 2980 ← see A14
         ├─ frame −1 ← see Z1
         └─ tap p[94] · 1 ← ↩ B4
Branch A10 · p[162]
├─ tap p[155] · 44 ← ↩ A10
├─ tap p[143] · 467 ← A9 · p[152] · sum
│  ├─ tap p[143] · 467 ← ↩ A9
│  ├─ tap p[128] · 284 ← A8 · p[138] · sum
│  │  ├─ tap p[128] · 284 ← ↩ A8
│  │  └─ input L
│  └─ input L
├─ tap p[128] · 284 ← see A8
└─ input L
Branch B13 · p[202]
├─ tap p[192] · 739 ← ↩ B13
├─ tap p[190] · 1 ← B12 · p[195] · sum
│  ├─ tap p[190] · 1 ← ↩ B12
│  ├─ tap p[173] · 3942 ← B7 · p[131] · sum
│  │  ├─ tap p[118] · 386 ← B6 · p[125] · sum
│  │  │  ├─ tap p[118] · 386 ← ↩ B6
│  │  │  └─ tap p[121] · 1 ← B11 · p[164] · sum
│  │  │     ├─ tap p[151] · 63 ← B10 · p[157] · sum
│  │  │     │  ├─ tap p[151] · 63 ← ↩ B10
│  │  │     │  ├─ tap p[137] · 246 ← see B9
│  │  │     │  └─ input R
│  │  │     ├─ tap p[137] · 246 ← B9 · p[146] · sum
│  │  │     │  ├─ tap p[137] · 246 ← ↩ B9
│  │  │     │  └─ input R
│  │  │     └─ input R
│  │  └─ tap p[121] · 1 ← see B11
│  ├─ tap p[169] · 1315 ← see B7
│  ├─ tap p[161] · 257 ← see B7
│  └─ tap p[149] · 2795 ← see A1
├─ tap p[173] · 3942 ← see B7
├─ tap p[169] · 1315 ← see B7
├─ tap p[161] · 257 ← see B7
└─ tap p[149] · 2795 ← see A1
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"480-11",nullptr,0,nullptr,0,nullptr,0,nullptr,0,6,{204,211,47,52,222,229}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(2,0,63,34,"RTM RT MID SEC"), Graph, DecayTime, {
        {44, HalfGain, {}, 1},
        {48, FullGain, {}, -1},
        {199, HalfGain, {}, 1},
        {205, FullGain, {}, -1},
        {219, HalfGain, {}, 1},
        {223, FullGain, {}, -1},
    }},
    {dial(6,0,255,40,"SHP SHAPE"), Graph, RoomShape480, {}},
    {dial(5,0,255,88,"SPR SPREAD"), Graph, ReverbSpread480, {}},
    {dial(0,0,31,19,"SIZ SIZE METERS"), Graph, RoomSize480, {}},
    {dial(19,0,63,39,"HFC HF CUTOFF HZ"), Graph, ReverbCutoff480, {}},
    {dial(4,0,255,0,"PDL PREDELAY MSEC"), Graph, Predelay480, {}, {
        {86,40962,0}, {88,40962,0}, {161,41217,0}, {167,40961,0}, {169,42275,0}, {173,44902,0}, {175,41659,0}, {177,47021,0}, {179,43344,0}, {182,45766,0}
    }},
    {dial(3,0,9,4,"BAS BASS MULTPLY"), Graph, ReverbBass480, {}},
    {dial(20,0,63,6,"XOV CROSSOVER HZ"), Graph, ReverbCrossover480, {}},
    {dial(21,0,63,25,"RTC RT HF CUT HZ"), Graph, RtHfCut480, {}},
    {dial(22,0,99,78,"DIF DIFFUSION"), Graph, Network480, {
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
    {dial(23,0,19,7,"DCO DECAY OPT"), Graph, Optimizer, {}},
    {dial(1,0,255,255,"MIX WET/DRY MIX"), Graph, ReverbMix480, {}},
    {dial(8,0,26,0,"[PDE ECHO LEVEL 1 L>L"), Graph, Normal, {
        {95, PreEchoLevel480, {}},
    }},
    {dial(10,0,26,0,"PDE ECHO LEVEL 2 R>R"), Graph, Normal, {
        {93, PreEchoLevel480, {}},
    }},
    {dial(7,0,255,0,"[PDL ECHO DELAY 1 MS"), Graph, Normal, {
        {92, PreEchoDelay480, {}, 40960},
    }},
    {dial(9,0,255,0,"PDL ECHO DELAY 2 MS"), Graph, Normal, {
        {90, PreEchoDelay480, {}, 40960},
    }},
};

static constexpr PanelSpec panel={"480-11",16,fields,nullptr,0,0,0,995};

static_assert(std::size(fields)<=64);
// origin, deadline, fraction, idle phase, scan offset, first poll,
// idle scans, scans to service, decay divider, transfer skew, early display
static constexpr ClockPhase detector={16,2246,4,0,14,71,5,4,3,0,true,93,11,5,3};

static constexpr Preset description{
    {"480-11","2.1 MUSIC CLUB",480,48000,2,233,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,&detector,options
};
static const auto initial = factory::recall(description, factory::layout480L_room_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
