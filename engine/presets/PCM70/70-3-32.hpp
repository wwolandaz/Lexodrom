#pragma once
// PCM70 · 70-3-32 · 3-32 SOFT SPACE
// Preset definition. Shared DSP code in algorithms/PCM70/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_hall(Dsp &,uint32_t,int,int);
namespace p70_3_32 {

static constexpr Patch dsp{kernel_PCM70_hall, "PCM70/hall", R"DSP(PCM70 · 3-32 SOFT SPACE
33854 Hz · 1 input · 2 outputs · 2079 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
├─ Peak detector → envelope → feedback gains
└─ CHORUSING → interval and rate of the two Hall heads
Hall · depth 1, interval 2. Heads (base, phase, rate, rising) · (10,28,1,0) and (132,29,1,0).

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      556   FX ADJ + 5 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Graph · SoftKnob70
   3     488 … 537      532   SIZE 34.7 M             Graph · HallSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 607      394   PDELAY  18 MS           Graph
   6     497 … 527      516   HC 5.28 KHZ             Graph · HighCut70
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
   8     462 … 561      511   CHORUSING 49            Graph · HallDepth
  10     496 … 527      500   RT LOW   .97 S          Controller
  11     496 … 527      499   RT MID   .79 S          Controller
  12     497 … 527      512   XOVER 3.73 KHZ          Controller
  13     496 … 527      509   RT HC 2.81 KHZ          Controller
  14     496 … 527      511   RTL STOP 2.5 S          Controller
  15     496 … 527      511   RTM STOP 2.5 S          Controller
  20     462 … 561      487   DIFFUSION 25            Controller
  21     462 … 561      529   ATTACK 67               Controller
  22     462 … 561      535   DEFINITION 73           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      516   L1 RFL -7.0 DB          Graph · ReflectLevel70
  32     495 … 530      507   L2 RFL -13 DB           Graph · ReflectLevel70
  33     495 … 530      518   R1 RFL -6.0 DB          Graph · ReflectLevel70
  34     495 … 530      501   R2 RFL -19 DB           Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 653      479   L1 RFL 32.9 MS          Graph · ReflectTime70
  42     400 … 653      574   L2 RFL 152 MS           Graph · ReflectTime70
  43     400 … 653      491   R1 RFL 43.2 MS          Graph · ReflectTime70
  44     400 … 653      609   R2 RFL 244 MS           Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Hall. Phase 0…32 controls the crossfade of each of two tap pairs. The envelope adjusts feedback gains.
Memory writes · A = 36, B = 0. Delays are in samples.
Output L
├─ tap p[924] · 88 ← A8 · p[331] · sum
│  ├─ tap p[217] · 1228 ← A10 · p[405] · sum
│  │  ├─ tap p[291] · 839 ← A12 · p[481] · sum
│  │  │  ├─ tap p[365] · 1248 ← A13 · p[590] · sum
│  │  │  │  ├─ tap p[439] · 11 ← A11 · p[420] · sum
│  │  │  │  │  ├─ tap p[384] · 9 ← see A9
│  │  │  │  │  └─ tap p[365] · 1248 ← ↩ A13
│  │  │  │  └─ tap p[458] · 10 ← see A11
│  │  │  └─ tap p[384] · 9 ← A9 · p[346] · sum
│  │  │     ├─ tap p[310] · 10 ← A7 · p[272] · sum
│  │  │     │  ├─ tap p[236] · 302 ← see A6
│  │  │     │  └─ tap p[217] · 1228 ← ↩ A10
│  │  │     └─ tap p[291] · 839 ← ↩ A12
│  │  └─ tap p[310] · 10 ← see A7
│  └─ tap p[236] · 302 ← A6 · p[257] · sum
│     ├─ tap p[143] · 10 ← A3 · p[87] · sum
│     │  ├─ tap p[14] · 1667 ← A2 · p[63] · sum
│     │  │  ├─ tap p[28] · 673 ← A5 · p[198] · sum
│     │  │  │  ├─ tap p[162] · 1160 ← see A17
│     │  │  │  └─ tap p[143] · 10 ← ↩ A3
│     │  │  └─ tap p[14] · 1667 ← ↩ A2
│     │  └─ tap p[28] · 673 ← see A5
│     └─ tap p[162] · 1160 ← A17 · p[715] · sum
│        ├─ tap p[624] · 371 ← A16 · p[679] · sum
│        │  ├─ tap p[643] · 3 ← A15 · p[664] · sum
│        │  │  ├─ tap p[550] · 225 ← see A14
│        │  │  └─ tap p[569] · 2 ← see A36
│        │  └─ tap p[624] · 371 ← ↩ A16
│        └─ tap p[643] · 3 ← see A15
├─ tap p[973] · 9 ← see A17
├─ tap p[984] · 9 ← see A6
├─ tap p[995] · 9 ← A23 · p[1246] · sum
│  ├─ tap p[1130] · 10 ← A21 · p[1170] · sum
│  │  ├─ tap p[1061] · 1736 ← A20 · p[1111] · sum
│  │  │  ├─ tap p[1076] · 458 ← A22 · p[1185] · sum
│  │  │  │  ├─ tap p[1149] · 1384 ← A34 · p[1701] · sum
│  │  │  │  │  ├─ tap p[1611] · 311 ← see A33
│  │  │  │  │  └─ tap p[1630] · 3 ← see A32
│  │  │  │  └─ tap p[1130] · 10 ← ↩ A21
│  │  │  └─ tap p[1061] · 1736 ← ↩ A20
│  │  └─ tap p[1076] · 458 ← see A22
│  └─ tap p[1149] · 1384 ← see A34
├─ tap p[1006] · 1111 ← A4 · p[183] · sum
│  ├─ tap p[74] · 0 ← A1 · p[50]
│  │  └─ input L
│  └─ tap p[106] · 1 ← ↩ A4
└─ tap p[1017] · 5147 ← see A4
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1852] · 0 ← A26 · p[1429] · sum
   │  ├─ tap p[1315] · 1297 ← A28 · p[1503] · sum
   │  │  ├─ tap p[1389] · 741 ← A30 · p[1577] · sum
   │  │  │  ├─ tap p[1463] · 1443 ← A24 · p[1355] · sum
   │  │  │  │  ├─ tap p[1204] · 6 ← see A29
   │  │  │  │  └─ tap p[1223] · 5 ← see A29
   │  │  │  └─ tap p[1482] · 10 ← A27 · p[1444] · sum
   │  │  │     ├─ tap p[1408] · 9 ← see A25
   │  │  │     └─ tap p[1389] · 741 ← ↩ A30
   │  │  └─ tap p[1408] · 9 ← A25 · p[1370] · sum
   │  │     ├─ tap p[1334] · 312 ← see A23
   │  │     └─ tap p[1315] · 1297 ← ↩ A28
   │  └─ tap p[1334] · 312 ← see A23
   ├─ tap p[1885] · 117 ← see A34
   ├─ tap p[1898] · 302 ← see A23
   ├─ tap p[1908] · 292 ← see A6
   └─ tap p[1938] · 1464 ← see A4
Branch A14 · p[605]
├─ tap p[569] · 2 ← A36 · p[1865] · sum
│  ├─ tap p[1721] · 0 ← see A26
│  ├─ tap p[1765] · 613 ← see A4
│  ├─ tap p[1685] · 1 ← A35 · p[1778] · sum
│  │  ├─ tap p[1685] · 1 ← ↩ A35
│  │  └─ tap p[1721] · 0 ← see A26
│  └─ tap p[1839] · 1 ← ↩ A36
└─ tap p[550] · 225 ← ↩ A14
Branch A33 · p[1666]
├─ tap p[1630] · 3 ← A32 · p[1651] · sum
│  ├─ tap p[1537] · 193 ← A31 · p[1592] · sum
│  │  ├─ tap p[1556] · 1 ← A19 · p[941] · sum
│  │  │  ├─ tap p[734] · 1219 ← see A8
│  │  │  ├─ tap p[808] · 613 ← see A4
│  │  │  └─ tap p[698] · 1 ← A18 · p[822] · sum
│  │  │     ├─ tap p[698] · 1 ← ↩ A18
│  │  │     └─ tap p[734] · 1219 ← see A8
│  │  └─ tap p[1537] · 193 ← ↩ A31
│  └─ tap p[1556] · 1 ← see A19
└─ tap p[1611] · 311 ← ↩ A33
Branch A29 · p[1518]
├─ tap p[1482] · 10 ← see A27
└─ tap p[1463] · 1443 ← see A24
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-32",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={438,549683,{14,21,29,36,43,50,58,65,73,80,88,95},{{96,12,555243,550400},{96,12,554523,548267}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-32",
        {{{10,28,1,0},{132,29,1,0}},3,1,2,1,56,1,-1,-1,1,0},
        {6,13,5957,5888,9,13},
        {3,3,3,3,3,3,3,3},8,13,22986,hallGains,&service};

// SOFT KNOB → RT LOW, RT MID (signed Q8).
static constexpr SoftRoute70 soft[]={{10,256},{11,128}};
static constexpr Options options=[]{
    Options o{};
    o.soft=soft;
    o.softCount=std::size(soft);
    return o;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,556,"FX ADJ + 5 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Graph, SoftKnob70, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,488,537,532,"SIZE 34.7 M"), Graph, HallSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,607,394,"PDELAY  18 MS"), Graph, Normal, {
        {808, Predelay70, {{394,47593}}},
        {1765, Predelay70, {{394,47593}}},
    }},
    {dial(6,497,527,516,"HC 5.28 KHZ"), Graph, HighCut70, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(8,462,561,511,"CHORUSING 49"), Graph, HallDepth, {}},
    {dial(10,496,527,500,"RT LOW   .97 S"), Controller, Normal, {}},
    {dial(11,496,527,499,"RT MID   .79 S"), Controller, Normal, {}},
    {dial(12,497,527,512,"XOVER 3.73 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,509,"RT HC 2.81 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,511,"RTL STOP 2.5 S"), Controller, Normal, {}},
    {dial(15,496,527,511,"RTM STOP 2.5 S"), Controller, Normal, {}},
    {dial(20,462,561,487,"DIFFUSION 25"), Controller, Normal, {}},
    {dial(21,462,561,529,"ATTACK 67"), Controller, Normal, {}},
    {dial(22,462,561,535,"DEFINITION 73"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,516,"L1 RFL -7.0 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,507,"L2 RFL -13 DB"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,518,"R1 RFL -6.0 DB"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,501,"R2 RFL -19 DB"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,653,479,"L1 RFL 32.9 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,653,574,"L2 RFL 152 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,653,491,"R1 RFL 43.2 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,653,609,"R2 RFL 244 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-32",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-32","3-32 SOFT SPACE",70,33854,1,2079,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_hall, factory::layoutPCM70_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
