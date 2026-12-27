#pragma once
// PCM70 · 70-3-33 · 3-33 5 OCLOCK HALL
// Preset definition. Shared DSP code in algorithms/PCM70/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_hall(Dsp &,uint32_t,int,int);
namespace p70_3_33 {

static constexpr Patch dsp{kernel_PCM70_hall, "PCM70/hall", R"DSP(PCM70 · 3-33 5 OCLOCK HALL
33854 Hz · 1 input · 2 outputs · 2079 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
├─ Peak detector → envelope → feedback gains
└─ CHORUSING → interval and rate of the two Hall heads
Hall · depth 1, interval 1. Heads (base, phase, rate, rising) · (14,19,1,0) and (136,20,1,0).

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      557   FX ADJ + 6 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     488 … 537      523   SIZE 28.4 M             Graph · HallSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 638      402   PDELAY  34 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · HighCut70
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
   8     462 … 561      512   CHORUSING 50            Graph · HallDepth
  10     496 … 527      524   RT LOW   12 S           Controller
  11     496 … 527      496   RT MID   .36 S          Controller
  12     497 … 527      499   XOVER 530 HZ            Controller
  13     496 … 527      520   RT HC 7.47 KHZ          Controller
  14     496 … 527      496   RTL STOP .36 S          Controller
  15     496 … 527      496   RTM STOP .36 S          Controller
  20     462 … 561      530   DIFFUSION 68            Controller
  21     462 … 561      493   ATTACK 31               Controller
  22     462 … 561      545   DEFINITION 83           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 664      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 664      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 664      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 664      400   R2 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Hall. Phase 0…32 controls the crossfade of each of two tap pairs. The envelope adjusts feedback gains.
Memory writes · A = 36, B = 0. Delays are in samples.
Output L
├─ tap p[924] · 72 ← A8 · p[331]
│  └─ tap p[217] · 1008 ← A10 · p[405] · sum
│     ├─ tap p[291] · 688 ← A12 · p[481] · sum
│     │  ├─ tap p[365] · 1024 ← A13 · p[590] · sum
│     │  │  ├─ tap p[439] · 15 ← A11 · p[420] · sum
│     │  │  │  ├─ tap p[384] · 8 ← see A9
│     │  │  │  └─ tap p[365] · 1024 ← ↩ A13
│     │  │  └─ tap p[458] · 14 ← see A11
│     │  └─ tap p[384] · 8 ← A9 · p[346] · sum
│     │     ├─ tap p[310] · 8 ← A7 · p[272]
│     │     │  └─ tap p[236] · 248 ← see A6
│     │     └─ tap p[291] · 688 ← ↩ A12
│     └─ tap p[310] · 8 ← see A7
├─ tap p[973] · 8 ← A17 · p[715] · sum
│  ├─ tap p[624] · 371 ← A16 · p[679] · sum
│  │  ├─ tap p[643] · 3 ← A15 · p[664] · sum
│  │  │  ├─ tap p[550] · 225 ← A14 · p[605] · sum
│  │  │  │  ├─ tap p[569] · 2 ← A36 · p[1865] · sum
│  │  │  │  │  ├─ tap p[1765] · 1157 ← see A4
│  │  │  │  │  ├─ tap p[1685] · 1 ← see A35
│  │  │  │  │  └─ tap p[1839] · 1 ← ↩ A36
│  │  │  │  └─ tap p[550] · 225 ← ↩ A14
│  │  │  └─ tap p[569] · 2 ← see A36
│  │  └─ tap p[624] · 371 ← ↩ A16
│  └─ tap p[643] · 3 ← see A15
├─ tap p[984] · 8 ← A6 · p[257]
│  └─ tap p[143] · 8 ← A3 · p[87] · sum
│     ├─ tap p[14] · 1368 ← A2 · p[63] · sum
│     │  ├─ tap p[28] · 552 ← A5 · p[198]
│     │  │  └─ tap p[162] · 952 ← see A17
│     │  └─ tap p[14] · 1368 ← ↩ A2
│     └─ tap p[28] · 552 ← see A5
└─ tap p[995] · 8 ← A23 · p[1246]
   └─ tap p[1130] · 8 ← A21 · p[1170] · sum
      ├─ tap p[1061] · 1424 ← A20 · p[1111] · sum
      │  ├─ tap p[1076] · 376 ← A22 · p[1185]
      │  │  └─ tap p[1149] · 1136 ← A34 · p[1701] · sum
      │  │     ├─ tap p[1611] · 311 ← see A33
      │  │     └─ tap p[1630] · 3 ← see A32
      │  └─ tap p[1061] · 1424 ← ↩ A20
      └─ tap p[1076] · 376 ← see A22
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1852] · 0 ← A26 · p[1429]
   │  └─ tap p[1315] · 1064 ← A28 · p[1503] · sum
   │     ├─ tap p[1389] · 608 ← A30 · p[1577] · sum
   │     │  ├─ tap p[1463] · 1184 ← A24 · p[1355] · sum
   │     │  │  ├─ tap p[1204] · 10 ← see A29
   │     │  │  └─ tap p[1223] · 9 ← see A29
   │     │  └─ tap p[1482] · 8 ← A27 · p[1444] · sum
   │     │     ├─ tap p[1408] · 8 ← see A25
   │     │     └─ tap p[1389] · 608 ← ↩ A30
   │     └─ tap p[1408] · 8 ← A25 · p[1370]
   │        └─ tap p[1334] · 256 ← see A23
   ├─ tap p[1885] · 96 ← see A34
   ├─ tap p[1898] · 248 ← see A23
   └─ tap p[1908] · 240 ← see A6
Branch A4 · p[183]
├─ tap p[74] · 0 ← A1 · p[50]
│  └─ input L
└─ tap p[106] · 1 ← ↩ A4
Branch A35 · p[1778]
└─ tap p[1685] · 1 ← ↩ A35
Branch A33 · p[1666]
├─ tap p[1630] · 3 ← A32 · p[1651] · sum
│  ├─ tap p[1537] · 193 ← A31 · p[1592] · sum
│  │  ├─ tap p[1556] · 1 ← A19 · p[941] · sum
│  │  │  ├─ tap p[808] · 1157 ← see A4
│  │  │  ├─ tap p[698] · 1 ← A18 · p[822] · sum
│  │  │  │  ├─ tap p[698] · 1 ← ↩ A18
│  │  │  │  └─ tap p[734] · 1000 ← see A8
│  │  │  └─ tap p[734] · 1000 ← see A8
│  │  └─ tap p[1537] · 193 ← ↩ A31
│  └─ tap p[1556] · 1 ← see A19
└─ tap p[1611] · 311 ← ↩ A33
Branch A29 · p[1518]
├─ tap p[1482] · 8 ← see A27
└─ tap p[1463] · 1184 ← see A24
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-33",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={239,547349,{14,21,29,36,43,50,58,65,73,80,88,95},{{48,1,555820,551864},{352,11,554667,549424}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-33",
        {{{14,19,1,0},{136,20,1,0}},3,1,1,1,20,3,2,1,1,0},
        {1,11,10922,5888,5,11},
        {0,0,0,0,0,0,0,0},8,0,26806,hallGains,&service};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,557,"FX ADJ + 6 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,488,537,523,"SIZE 28.4 M"), Graph, HallSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,638,402,"PDELAY  34 MS"), Graph, Normal, {
        {808, Predelay70, {{402,49906}}},
        {1765, Predelay70, {{402,49906}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, HighCut70, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(8,462,561,512,"CHORUSING 50"), Graph, HallDepth, {}},
    {dial(10,496,527,524,"RT LOW   12 S"), Controller, Normal, {}},
    {dial(11,496,527,496,"RT MID   .36 S"), Controller, Normal, {}},
    {dial(12,497,527,499,"XOVER 530 HZ"), Controller, Normal, {}},
    {dial(13,496,527,520,"RT HC 7.47 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .36 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .36 S"), Controller, Normal, {}},
    {dial(20,462,561,530,"DIFFUSION 68"), Controller, Normal, {}},
    {dial(21,462,561,493,"ATTACK 31"), Controller, Normal, {}},
    {dial(22,462,561,545,"DEFINITION 83"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,664,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,664,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,664,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,664,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-33",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-33","3-33 5 OCLOCK HALL",70,33854,1,2079,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layoutPCM70_hall, factory::layoutPCM70_hallDefaults, {
    {1289, 1}, {1293, 1},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
