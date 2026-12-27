#pragma once
// PCM70 · 70-2-32 · 2-32 GYMNASIUM
// Preset definition. Shared DSP code in algorithms/PCM70/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_hall(Dsp &,uint32_t,int,int);
namespace p70_2_32 {

static constexpr Patch dsp{kernel_PCM70_hall, "PCM70/hall", R"DSP(PCM70 · 2-32 GYMNASIUM
33854 Hz · 1 input · 2 outputs · 2079 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
├─ Peak detector → envelope → feedback gains
└─ CHORUSING → interval and rate of the two Hall heads
Hall · depth 2, interval 1. Heads (base, phase, rate, rising) · (18,8,2,1) and (140,6,2,1).

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      557   FX ADJ + 6 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     488 … 537      515   SIZE 22.7 M             Graph · HallSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 638      427   PDELAY  84 MS           Graph
   6     497 … 527      511   HC 3.41 KHZ             Graph · HighCut70
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
   8     462 … 561      518   CHORUSING 56            Graph · HallDepth
  10     496 … 527      518   RT LOW   3.2 S          Controller
  11     496 … 527      524   RT MID   9.0 S          Controller
  12     497 … 527      502   XOVER 1.12 KHZ          Controller
  13     496 … 527      512   RT HC 3.73 KHZ          Controller
  14     496 … 527      511   RTL STOP 1.6 S          Controller
  15     496 … 527      511   RTM STOP 1.6 S          Controller
  20     462 … 561      510   DIFFUSION 48            Controller
  21     462 … 561      520   ATTACK 58               Controller
  22     462 … 561      551   DEFINITION 89           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      519   L1 RFL -5.5 DB          Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      519   R1 RFL -5.5 DB          Graph · ReflectLevel70
  34     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 674      482   L1 RFL 35.2 MS          Graph · ReflectTime70
  42     400 … 674      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 674      489   R1 RFL 41.4 MS          Graph · ReflectTime70
  44     400 … 674      400   R2 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Hall. Phase 0…32 controls the crossfade of each of two tap pairs. The envelope adjusts feedback gains.
Memory writes · A = 36, B = 0. Delays are in samples.
Output L
├─ tap p[924] · 57 ← A8 · p[331] · sum
│  ├─ tap p[217] · 803 ← A10 · p[405] · sum
│  │  ├─ tap p[291] · 549 ← A12 · p[481] · sum
│  │  │  ├─ tap p[365] · 816 ← A13 · p[590] · sum
│  │  │  │  ├─ tap p[439] · 17 ← A11 · p[420] · sum
│  │  │  │  │  ├─ tap p[384] · 6 ← see A9
│  │  │  │  │  └─ tap p[365] · 816 ← ↩ A13
│  │  │  │  └─ tap p[458] · 18 ← see A11
│  │  │  └─ tap p[384] · 6 ← A9 · p[346] · sum
│  │  │     ├─ tap p[310] · 7 ← A7 · p[272] · sum
│  │  │     │  ├─ tap p[236] · 197 ← see A6
│  │  │     │  └─ tap p[217] · 803 ← ↩ A10
│  │  │     └─ tap p[291] · 549 ← ↩ A12
│  │  └─ tap p[310] · 7 ← see A7
│  └─ tap p[236] · 197 ← A6 · p[257] · sum
│     ├─ tap p[143] · 7 ← A3 · p[87] · sum
│     │  ├─ tap p[14] · 1090 ← A2 · p[63] · sum
│     │  │  ├─ tap p[28] · 440 ← A5 · p[198] · sum
│     │  │  │  ├─ tap p[162] · 758 ← see A17
│     │  │  │  └─ tap p[143] · 7 ← ↩ A3
│     │  │  └─ tap p[14] · 1090 ← ↩ A2
│     │  └─ tap p[28] · 440 ← see A5
│     └─ tap p[162] · 758 ← A17 · p[715] · sum
│        ├─ tap p[624] · 371 ← A16 · p[679] · sum
│        │  ├─ tap p[643] · 3 ← A15 · p[664] · sum
│        │  │  ├─ tap p[550] · 225 ← see A14
│        │  │  └─ tap p[569] · 2 ← see A36
│        │  └─ tap p[624] · 371 ← ↩ A16
│        └─ tap p[643] · 3 ← see A15
├─ tap p[973] · 6 ← see A17
├─ tap p[984] · 6 ← see A6
├─ tap p[995] · 6 ← A23 · p[1246] · sum
│  ├─ tap p[1130] · 7 ← A21 · p[1170] · sum
│  │  ├─ tap p[1061] · 1135 ← A20 · p[1111] · sum
│  │  │  ├─ tap p[1076] · 299 ← A22 · p[1185] · sum
│  │  │  │  ├─ tap p[1149] · 905 ← A34 · p[1701] · sum
│  │  │  │  │  ├─ tap p[1611] · 311 ← see A33
│  │  │  │  │  └─ tap p[1630] · 3 ← see A32
│  │  │  │  └─ tap p[1130] · 7 ← ↩ A21
│  │  │  └─ tap p[1061] · 1135 ← ↩ A20
│  │  └─ tap p[1076] · 299 ← see A22
│  └─ tap p[1149] · 905 ← see A34
└─ tap p[1006] · 1195 ← A4 · p[183] · sum
   ├─ tap p[74] · 0 ← A1 · p[50]
   │  └─ input L
   └─ tap p[106] · 1 ← ↩ A4
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1852] · 0 ← A26 · p[1429] · sum
   │  ├─ tap p[1315] · 848 ← A28 · p[1503] · sum
   │  │  ├─ tap p[1389] · 485 ← A30 · p[1577] · sum
   │  │  │  ├─ tap p[1463] · 943 ← A24 · p[1355] · sum
   │  │  │  │  ├─ tap p[1204] · 12 ← see A29
   │  │  │  │  └─ tap p[1223] · 13 ← see A29
   │  │  │  └─ tap p[1482] · 6 ← A27 · p[1444] · sum
   │  │  │     ├─ tap p[1408] · 6 ← see A25
   │  │  │     └─ tap p[1389] · 485 ← ↩ A30
   │  │  └─ tap p[1408] · 6 ← A25 · p[1370] · sum
   │  │     ├─ tap p[1334] · 204 ← see A23
   │  │     └─ tap p[1315] · 848 ← ↩ A28
   │  └─ tap p[1334] · 204 ← see A23
   ├─ tap p[1885] · 76 ← see A34
   ├─ tap p[1898] · 197 ← see A23
   ├─ tap p[1908] · 191 ← see A6
   └─ tap p[1938] · 1402 ← see A4
Branch A14 · p[605]
├─ tap p[569] · 2 ← A36 · p[1865] · sum
│  ├─ tap p[1721] · 0 ← see A26
│  ├─ tap p[1765] · 2857 ← see A4
│  ├─ tap p[1685] · 1 ← A35 · p[1778] · sum
│  │  ├─ tap p[1685] · 1 ← ↩ A35
│  │  └─ tap p[1721] · 0 ← see A26
│  └─ tap p[1839] · 1 ← ↩ A36
└─ tap p[550] · 225 ← ↩ A14
Branch A33 · p[1666]
├─ tap p[1630] · 3 ← A32 · p[1651] · sum
│  ├─ tap p[1537] · 193 ← A31 · p[1592] · sum
│  │  ├─ tap p[1556] · 1 ← A19 · p[941] · sum
│  │  │  ├─ tap p[734] · 797 ← see A8
│  │  │  ├─ tap p[808] · 2857 ← see A4
│  │  │  └─ tap p[698] · 1 ← A18 · p[822] · sum
│  │  │     ├─ tap p[698] · 1 ← ↩ A18
│  │  │     └─ tap p[734] · 797 ← see A8
│  │  └─ tap p[1537] · 193 ← ↩ A31
│  └─ tap p[1556] · 1 ← see A19
└─ tap p[1611] · 311 ← ↩ A33
Branch A29 · p[1518]
├─ tap p[1482] · 6 ← see A27
└─ tap p[1463] · 943 ← see A24
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-32",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={259,554341,{14,21,29,36,43,50,58,65,73,80,88,95},{{192,8,552216,548000},{112,8,553081,550133}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-32",
        {{{18,8,2,1},{140,6,2,1}},3,2,1,1,29,1,-1,-1,0,2047},
        {8,20,512,5376,20,20},
        {3,3,3,3,3,3,3,3},8,15,27426,hallGains,&service};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,557,"FX ADJ + 6 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,488,537,515,"SIZE 22.7 M"), Graph, HallSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,638,427,"PDELAY  84 MS"), Graph, Normal, {
        {808, Predelay70, {{427,50860}}},
        {1765, Predelay70, {{427,50860}}},
    }},
    {dial(6,497,527,511,"HC 3.41 KHZ"), Graph, HighCut70, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(8,462,561,518,"CHORUSING 56"), Graph, HallDepth, {}},
    {dial(10,496,527,518,"RT LOW   3.2 S"), Controller, Normal, {}},
    {dial(11,496,527,524,"RT MID   9.0 S"), Controller, Normal, {}},
    {dial(12,497,527,502,"XOVER 1.12 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,512,"RT HC 3.73 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,511,"RTL STOP 1.6 S"), Controller, Normal, {}},
    {dial(15,496,527,511,"RTM STOP 1.6 S"), Controller, Normal, {}},
    {dial(20,462,561,510,"DIFFUSION 48"), Controller, Normal, {}},
    {dial(21,462,561,520,"ATTACK 58"), Controller, Normal, {}},
    {dial(22,462,561,551,"DEFINITION 89"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,519,"L1 RFL -5.5 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,519,"R1 RFL -5.5 DB"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,674,482,"L1 RFL 35.2 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,674,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,674,489,"R1 RFL 41.4 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,674,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-32",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-32","2-32 GYMNASIUM",70,33854,1,2079,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};

// Preset-specific initial values by graph index.
static const auto initial = factory::recall(description, factory::layoutPCM70_hall, factory::layoutPCM70_hallDefaults, {
    {1288, 0}, {1293, 0},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
