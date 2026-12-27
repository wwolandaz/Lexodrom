#pragma once
// PCM70 · 70-3-47 · 3-47 INFINITE A T
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_47 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-47 INFINITE A T
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ No separate modulation generator

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      550   FX ADJ - 1 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      527   SIZE 29.8 M             Graph · ChamberSize70
   4     496 … 528      528   REV TIME INF            Controller
   5     385 … 428      385   PDELAY   0 MS           Graph
   6     497 … 527      521   HC 8.19 KHZ             Graph · HighCut70
  10     462 … 561      534   DIFFUSION 72            Controller
  11     462 … 561      487   ATTACK 25               Controller
  12     462 … 561      491   DEFINITION 29           Controller
  20     477 … 547      512   LVL MST     0           Graph
  21     495 … 530      527   L1 RFL -1.5 DB          Graph · ReflectLevel70
  22     495 … 530      525   L2 RFL -2.5 DB          Graph · ReflectLevel70
  23     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  24     495 … 530      526   R1 RFL -2.0 DB          Graph · ReflectLevel70
  25     495 … 530      525   R2 RFL -2.5 DB          Graph · ReflectLevel70
  26     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  30     206 … 818      512   DLY MST     0           Graph
  31     400 … 537      481   L1 RFL 34.3 MS          Graph · ReflectTime70
  32     400 … 537      515   L2 RFL  67 MS           Graph · ReflectTime70
  33     400 … 537      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  34     400 … 537      495   R1 RFL 47.1 MS          Graph · ReflectTime70
  35     400 … 537      535   R2 RFL  87 MS           Graph · ReflectTime70
  36     400 … 537      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Chamber. The envelope and DECAY OPT setting determine the feedback coefficients.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap p[912] · 1 ← A13 · p[1008] · sum
│  ├─ tap p[912] · 1 ← ↩ A13
│  ├─ tap p[673] · 131 ← A6 · p[362] · sum
│  │  ├─ tap p[272] · 677 ← A5 · p[324] · sum
│  │  │  ├─ tap p[100] · 389 ← A4 · p[154] · sum
│  │  │  │  ├─ tap p[118] · 5 ← A3 · p[139]
│  │  │  │  │  └─ tap p[48] · 236 ← see A2
│  │  │  │  └─ tap p[100] · 389 ← ↩ A4
│  │  │  ├─ tap p[118] · 5 ← see A3
│  │  │  ├─ tap p[173] · 2216 ← A23 · p[1629] · sum
│  │  │  │  ├─ tap p[1543] · 2247 ← A22 · p[1593] · sum
│  │  │  │  │  ├─ tap p[1505] · 3276 ← see A21
│  │  │  │  │  └─ tap p[1543] · 2247 ← ↩ A22
│  │  │  │  └─ tap p[1505] · 3276 ← A21 · p[1524] · sum
│  │  │  │     ├─ tap p[1431] · 1181 ← see A20
│  │  │  │     └─ tap p[1393] · 4489 ← see A19
│  │  │  └─ tap p[272] · 677 ← ↩ A5
│  │  ├─ tap p[100] · 389 ← see A4
│  │  ├─ tap p[118] · 5 ← see A3
│  │  └─ tap p[173] · 2216 ← see A23
│  ├─ tap p[709] · 1717 ← see A6
│  ├─ tap p[723] · 3229 ← see A6
│  ├─ tap p[734] · 1145 ← A9 · p[542] · sum
│  │  ├─ tap p[381] · 1 ← A7 · p[410]
│  │  │  └─ tap p[343] · 3785 ← see A6
│  │  └─ tap p[490] · 1197 ← ↩ A9
│  ├─ tap p[745] · 2037 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 1197 ← see A9
│  │  └─ tap p[381] · 1 ← see A7
│  ├─ tap p[756] · 320 ← A11 · p[654] · sum
│  │  ├─ tap p[561] · 3266 ← see A10
│  │  └─ tap p[599] · 1496 ← ↩ A11
│  ├─ tap p[767] · 919 ← A12 · p[690] · sum
│  │  ├─ tap p[599] · 1496 ← see A11
│  │  └─ tap p[561] · 3266 ← see A10
│  ├─ tap p[778] · 351 ← A18 · p[1374] · sum
│  │  ├─ tap p[1199] · 2326 ← see A12
│  │  ├─ tap p[1125] · 325 ← A16 · p[1180] · sum
│  │  │  ├─ tap p[1144] · 5 ← A15 · p[1165]
│  │  │  │  └─ tap p[1051] · 205 ← A14 · p[1106]
│  │  │  │     └─ tap p[1051] · 205 ← ↩ A14
│  │  │  └─ tap p[1125] · 325 ← ↩ A16
│  │  ├─ tap p[1144] · 5 ← see A15
│  │  └─ tap p[1323] · 614 ← ↩ A18
│  ├─ tap p[789] · 1549 ← A19 · p[1412] · sum
│  │  ├─ tap p[1323] · 614 ← see A18
│  │  ├─ tap p[1199] · 2326 ← see A12
│  │  ├─ tap p[1125] · 325 ← see A16
│  │  └─ tap p[1144] · 5 ← see A15
│  ├─ tap p[800] · 3407 ← see A19
│  ├─ tap p[811] · 399 ← A20 · p[1486] · sum
│  │  ├─ tap p[1393] · 4489 ← see A19
│  │  └─ tap p[1431] · 1181 ← ↩ A20
│  ├─ tap p[822] · 1055 ← see A21
│  ├─ tap p[833] · 2940 ← see A21
│  ├─ tap p[844] · 1276 ← see A22
│  ├─ tap p[855] · 929 ← see A23
│  ├─ tap p[866] · 1167 ← A1 · p[26]
│  │  └─ input L
│  ├─ tap p[877] · 2269 ← see A1
│  ├─ tap p[100] · 389 ← see A4
│  └─ tap p[118] · 5 ← see A3
├─ tap p[673] · 131 ← see A6
├─ tap p[709] · 1717 ← see A6
├─ tap p[723] · 3229 ← see A6
├─ tap p[734] · 1145 ← see A9
├─ tap p[745] · 2037 ← see A10
├─ tap p[756] · 320 ← see A11
├─ tap p[767] · 919 ← see A12
├─ tap p[778] · 351 ← see A18
├─ tap p[789] · 1549 ← see A19
├─ tap p[800] · 3407 ← see A19
├─ tap p[811] · 399 ← see A20
├─ tap p[822] · 1055 ← see A21
├─ tap p[833] · 2940 ← see A21
├─ tap p[844] · 1276 ← see A22
├─ tap p[855] · 929 ← see A23
├─ tap p[866] · 1167 ← see A1
├─ tap p[877] · 2269 ← see A1
├─ tap p[100] · 389 ← see A4
└─ tap p[118] · 5 ← see A3
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1830] · 1 ← A24 · p[1911] · sum
   │  ├─ tap p[1830] · 1 ← ↩ A24
   │  ├─ tap p[1613] · 1087 ← see A6
   │  ├─ tap p[1649] · 2478 ← see A6
   │  ├─ tap p[1662] · 341 ← see A9
   │  ├─ tap p[1672] · 756 ← see A10
   │  ├─ tap p[1682] · 3176 ← see A10
   │  ├─ tap p[1692] · 1422 ← see A11
   │  ├─ tap p[1702] · 1858 ← see A12
   │  ├─ tap p[1712] · 462 ← see A19
   │  ├─ tap p[1722] · 2362 ← see A19
   │  ├─ tap p[1732] · 4342 ← see A19
   │  ├─ tap p[1742] · 152 ← see A21
   │  ├─ tap p[1752] · 2037 ← see A21
   │  ├─ tap p[1762] · 404 ← see A22
   │  ├─ tap p[1772] · 0 ← see A23
   │  ├─ tap p[1782] · 1701 ← see A23
   │  ├─ tap p[1792] · 1593 ← see A1
   │  ├─ tap p[1802] · 2946 ← see A1
   │  ├─ tap p[1125] · 325 ← see A16
   │  └─ tap p[1144] · 5 ← see A15
   ├─ tap p[1613] · 1087 ← see A6
   ├─ tap p[1649] · 2478 ← see A6
   ├─ tap p[1662] · 341 ← see A9
   ├─ tap p[1672] · 756 ← see A10
   ├─ tap p[1682] · 3176 ← see A10
   ├─ tap p[1692] · 1422 ← see A11
   ├─ tap p[1702] · 1858 ← see A12
   ├─ tap p[1712] · 462 ← see A19
   ├─ tap p[1722] · 2362 ← see A19
   ├─ tap p[1732] · 4342 ← see A19
   ├─ tap p[1742] · 152 ← see A21
   ├─ tap p[1752] · 2037 ← see A21
   ├─ tap p[1762] · 404 ← see A22
   ├─ tap p[1772] · 0 ← see A23
   ├─ tap p[1782] · 1701 ← see A23
   ├─ tap p[1792] · 1593 ← see A1
   ├─ tap p[1802] · 2946 ← see A1
   ├─ tap p[1125] · 325 ← see A16
   └─ tap p[1144] · 5 ← see A15
Branch A2 · p[81]
└─ tap p[48] · 236 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-47",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,550,"FX ADJ - 1 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,527,"SIZE 29.8 M"), Graph, ChamberSize70, {}},
    {dial(4,496,528,528,"REV TIME INF"), Controller, Normal, {}},
    {dial(5,385,428,385,"PDELAY   0 MS"), Graph, Normal, {
        {14, Predelay70, {{385,36135}}},
        {1017, Predelay70, {{385,36135}}},
    }},
    {dial(6,497,527,521,"HC 8.19 KHZ"), Graph, HighCut70, {}},
    {dial(10,462,561,534,"DIFFUSION 72"), Controller, Normal, {}},
    {dial(11,462,561,487,"ATTACK 25"), Controller, Normal, {}},
    {dial(12,462,561,491,"DEFINITION 29"), Controller, Normal, {}},
    {dial(20,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(21,495,530,527,"L1 RFL -1.5 DB"), Graph, ReflectLevel70, {}},
    {dial(22,495,530,525,"L2 RFL -2.5 DB"), Graph, ReflectLevel70, {}},
    {dial(23,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(24,495,530,526,"R1 RFL -2.0 DB"), Graph, ReflectLevel70, {}},
    {dial(25,495,530,525,"R2 RFL -2.5 DB"), Graph, ReflectLevel70, {}},
    {dial(26,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(30,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(31,400,537,481,"L1 RFL 34.3 MS"), Graph, ReflectTime70, {}},
    {dial(32,400,537,515,"L2 RFL  67 MS"), Graph, ReflectTime70, {}},
    {dial(33,400,537,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(34,400,537,495,"R1 RFL 47.1 MS"), Graph, ReflectTime70, {}},
    {dial(35,400,537,535,"R2 RFL  87 MS"), Graph, ReflectTime70, {}},
    {dial(36,400,537,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-47",24,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-47","3-47 INFINITE A T",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberInfiniteDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
