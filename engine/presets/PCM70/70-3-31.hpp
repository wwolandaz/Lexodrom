#pragma once
// PCM70 · 70-3-31 · 3-31 CONCERT WAVE
// Preset definition. Shared DSP code in algorithms/PCM70/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_hall(Dsp &,uint32_t,int,int);
namespace p70_3_31 {

static constexpr Patch dsp{kernel_PCM70_hall, "PCM70/hall", R"DSP(PCM70 · 3-31 CONCERT WAVE
33854 Hz · 1 input · 2 outputs · 2079 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
├─ Peak detector → envelope → feedback gains
└─ CHORUSING → interval and rate of the two Hall heads
Hall · depth 5, interval 1. Heads (base, phase, rate, rising) · (34,0,4,0) and (174,5,5,1).

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      556   FX ADJ + 5 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     488 … 537      537   SIZE 38.3 M             Graph · HallSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 583      397   PDELAY  24 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · HighCut70
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
   8     462 … 561      526   CHORUSING 64            Graph · HallDepth
  10     496 … 527      517   RT LOW   5.0 S          Controller
  11     496 … 527      496   RT MID   .48 S          Controller
  12     497 … 527      527   XOVER 15.0 KHZ          Controller
  13     496 … 527      518   RT HC 6.27 KHZ          Controller
  14     496 … 527      496   RTL STOP .48 S          Controller
  15     496 … 527      496   RTM STOP .48 S          Controller
  20     462 … 561      510   DIFFUSION 48            Controller
  21     462 … 561      539   ATTACK 77               Controller
  22     462 … 561      515   DEFINITION 53           Controller
  30     477 … 547      469   LVL MST <- 35           Controller
  31     495 … 530      481   L1 RFL<OFF              Graph · ReflectLevel70
  32     495 … 530      463   L2 RFL<OFF              Graph · ReflectLevel70
  33     495 … 530      464   R1 RFL<OFF              Graph · ReflectLevel70
  34     495 … 530      481   R2 RFL<OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 647      564   L1 RFL 132 MS           Graph · ReflectTime70
  42     400 … 647      614   L2 RFL 264 MS           Graph · ReflectTime70
  43     400 … 647      647   R1 RFL 396 MS           Graph · ReflectTime70
  44     400 … 647      548   R2 RFL 100 MS           Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Hall. Phase 0…32 controls the crossfade of each of two tap pairs. The envelope adjusts feedback gains.
Memory writes · A = 36, B = 0. Delays are in samples.
Output L
├─ tap p[924] · 97 ← A8 · p[331]
│  └─ tap p[217] · 1354 ← A10 · p[405] · sum
│     ├─ tap p[291] · 925 ← A12 · p[481] · sum
│     │  ├─ tap p[365] · 1376 ← A13 · p[590] · sum
│     │  │  ├─ tap p[439] · 35 ← A11 · p[420] · sum
│     │  │  │  ├─ tap p[384] · 10 ← see A9
│     │  │  │  └─ tap p[365] · 1376 ← ↩ A13
│     │  │  └─ tap p[458] · 34 ← see A11
│     │  └─ tap p[384] · 10 ← A9 · p[346] · sum
│     │     ├─ tap p[310] · 11 ← A7 · p[272]
│     │     │  └─ tap p[236] · 333 ← see A6
│     │     └─ tap p[291] · 925 ← ↩ A12
│     └─ tap p[310] · 11 ← see A7
├─ tap p[973] · 10 ← A17 · p[715] · sum
│  ├─ tap p[624] · 371 ← A16 · p[679] · sum
│  │  ├─ tap p[643] · 3 ← A15 · p[664] · sum
│  │  │  ├─ tap p[550] · 225 ← A14 · p[605] · sum
│  │  │  │  ├─ tap p[569] · 2 ← A36 · p[1865] · sum
│  │  │  │  │  ├─ tap p[1765] · 817 ← see A4
│  │  │  │  │  ├─ tap p[1685] · 1 ← see A35
│  │  │  │  │  ├─ tap p[1721] · 0 ← see A26
│  │  │  │  │  └─ tap p[1839] · 1 ← ↩ A36
│  │  │  │  └─ tap p[550] · 225 ← ↩ A14
│  │  │  └─ tap p[569] · 2 ← see A36
│  │  └─ tap p[624] · 371 ← ↩ A16
│  └─ tap p[643] · 3 ← see A15
├─ tap p[984] · 10 ← A6 · p[257]
│  └─ tap p[143] · 11 ← A3 · p[87] · sum
│     ├─ tap p[14] · 1838 ← A2 · p[63] · sum
│     │  ├─ tap p[28] · 742 ← A5 · p[198]
│     │  │  └─ tap p[162] · 1279 ← see A17
│     │  └─ tap p[14] · 1838 ← ↩ A2
│     └─ tap p[28] · 742 ← see A5
└─ tap p[995] · 10 ← A23 · p[1246]
   └─ tap p[1130] · 11 ← A21 · p[1170] · sum
      ├─ tap p[1061] · 1914 ← A20 · p[1111] · sum
      │  ├─ tap p[1076] · 505 ← A22 · p[1185]
      │  │  └─ tap p[1149] · 1526 ← A34 · p[1701] · sum
      │  │     ├─ tap p[1611] · 311 ← see A33
      │  │     └─ tap p[1630] · 3 ← see A32
      │  └─ tap p[1061] · 1914 ← ↩ A20
      └─ tap p[1076] · 505 ← see A22
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1852] · 0 ← A26 · p[1429]
   │  └─ tap p[1315] · 1430 ← A28 · p[1503] · sum
   │     ├─ tap p[1389] · 817 ← A30 · p[1577] · sum
   │     │  ├─ tap p[1463] · 1591 ← A24 · p[1355] · sum
   │     │  │  ├─ tap p[1204] · 46 ← see A29
   │     │  │  └─ tap p[1223] · 47 ← see A29
   │     │  └─ tap p[1482] · 11 ← A27 · p[1444] · sum
   │     │     ├─ tap p[1408] · 10 ← see A25
   │     │     └─ tap p[1389] · 817 ← ↩ A30
   │     └─ tap p[1408] · 10 ← A25 · p[1370]
   │        └─ tap p[1334] · 344 ← see A23
   ├─ tap p[1885] · 129 ← see A34
   ├─ tap p[1898] · 333 ← see A23
   └─ tap p[1908] · 322 ← see A6
Branch A4 · p[183]
├─ tap p[74] · 0 ← A1 · p[50]
│  └─ input L
└─ tap p[106] · 1 ← ↩ A4
Branch A35 · p[1778]
├─ tap p[1685] · 1 ← ↩ A35
└─ tap p[1721] · 0 ← see A26
Branch A33 · p[1666]
├─ tap p[1630] · 3 ← A32 · p[1651] · sum
│  ├─ tap p[1537] · 193 ← A31 · p[1592] · sum
│  │  ├─ tap p[1556] · 1 ← A19 · p[941] · sum
│  │  │  ├─ tap p[808] · 817 ← see A4
│  │  │  ├─ tap p[698] · 1 ← A18 · p[822] · sum
│  │  │  │  ├─ tap p[698] · 1 ← ↩ A18
│  │  │  │  └─ tap p[734] · 1344 ← see A8
│  │  │  └─ tap p[734] · 1344 ← see A8
│  │  └─ tap p[1537] · 193 ← ↩ A31
│  └─ tap p[1556] · 1 ← see A19
└─ tap p[1611] · 311 ← ↩ A33
Branch A29 · p[1518]
├─ tap p[1482] · 11 ← see A27
└─ tap p[1463] · 1591 ← see A24
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-31",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={320,547911,{14,21,29,36,43,50,58,65,73,80,88,95},{{304,13,555099,551051},{496,13,556364,549867}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-31",
        {{{34,0,4,0},{174,5,5,1}},3,5,1,1,14,4,1,0,1,0},
        {1,14,8192,5888,9,14},
        {0,0,0,0,0,0,0,0},8,1,28195,hallGains,&service};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,556,"FX ADJ + 5 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,488,537,537,"SIZE 38.3 M"), Graph, HallSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,583,397,"PDELAY  24 MS"), Graph, Normal, {
        {808, Predelay70, {{397,45756}}},
        {1765, Predelay70, {{397,45756}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, HighCut70, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(8,462,561,526,"CHORUSING 64"), Graph, HallDepth, {}},
    {dial(10,496,527,517,"RT LOW   5.0 S"), Controller, Normal, {}},
    {dial(11,496,527,496,"RT MID   .48 S"), Controller, Normal, {}},
    {dial(12,497,527,527,"XOVER 15.0 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,518,"RT HC 6.27 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .48 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .48 S"), Controller, Normal, {}},
    {dial(20,462,561,510,"DIFFUSION 48"), Controller, Normal, {}},
    {dial(21,462,561,539,"ATTACK 77"), Controller, Normal, {}},
    {dial(22,462,561,515,"DEFINITION 53"), Controller, Normal, {}},
    {dial(30,477,547,469,"LVL MST <- 35"), Controller, Normal, {}},
    {dial(31,495,530,481,"L1 RFL<OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,463,"L2 RFL<OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,464,"R1 RFL<OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,481,"R2 RFL<OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,647,564,"L1 RFL 132 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,647,614,"L2 RFL 264 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,647,647,"R1 RFL 396 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,647,548,"R2 RFL 100 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-31",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-31","3-31 CONCERT WAVE",70,33854,1,2079,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layoutPCM70_hall, factory::layoutPCM70_hallDefaults, {
    {527, 1}, {534, 1}, {540, 1},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
