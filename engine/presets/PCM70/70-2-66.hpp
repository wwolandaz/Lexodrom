#pragma once
// PCM70 · 70-2-66 · 2-66 MIDI INF RVB
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_2_66 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 2-66 MIDI INF RVB
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Peak detector → envelope → feedback gains

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      549   FX ADJ - 2 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      529   SIZE 31.2 M             Graph · ChamberSize70
   4     496 … 528      513   REV TIME 1.4 S          Controller
   5     385 … 413      385   PDELAY   0 MS           Graph
   6     497 … 527      524   HC 11.1 KHZ             Graph · RoomFilter
  10     462 … 561      512   DIFFUSION 50            Graph · RoomFilter
  11     462 … 561      482   ATTACK 20               Controller
  12     462 … 561      472   DEFINITION 10           Controller
  20     477 … 547      512   LVL MST     0           Graph
  21     495 … 530      530   L1 RFL FULL             Graph · ReflectLevel70
  22     495 … 530      524   L2 RFL -3.0 DB          Graph · ReflectLevel70
  23     495 … 530      518   L3 RFL -6.0 DB          Graph · ReflectLevel70
  24     495 … 530      530   R1 RFL FULL             Graph · ReflectLevel70
  25     495 … 530      524   R2 RFL -3.0 DB          Graph · ReflectLevel70
  26     495 … 530      518   R3 RFL -6.0 DB          Graph · ReflectLevel70
  30     206 … 818      512   DLY MST     0           Graph
  31     400 … 507      452   L1 RFL 14.5 MS          Graph · ReflectTime70
  32     400 … 507      473   L2 RFL 28.1 MS          Graph · ReflectTime70
  33     400 … 507      504   L3 RFL  56 MS           Graph · ReflectTime70
  34     400 … 507      438   R1 RFL 7.99 MS          Graph · ReflectTime70
  35     400 … 507      463   R2 RFL 21.0 MS          Graph · ReflectTime70
  36     400 … 507      427   R3 RFL 4.20 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Chamber. The envelope and DECAY OPT setting determine the feedback coefficients.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap p[912] · 1 ← A13 · p[1008] · sum
│  ├─ tap p[912] · 1 ← ↩ A13
│  ├─ tap p[673] · 138 ← A6 · p[362] · sum
│  │  ├─ tap p[272] · 709 ← A5 · p[324] · sum
│  │  │  ├─ tap p[100] · 407 ← A4 · p[154] · sum
│  │  │  │  ├─ tap p[118] · 6 ← A3 · p[139] · sum
│  │  │  │  │  ├─ tap p[48] · 247 ← see A2
│  │  │  │  │  └─ tap p[14] · 1 ← see A1
│  │  │  │  └─ tap p[100] · 407 ← ↩ A4
│  │  │  ├─ tap p[118] · 6 ← see A3
│  │  │  ├─ tap p[173] · 2321 ← A23 · p[1629] · sum
│  │  │  │  ├─ tap p[1543] · 2354 ← A22 · p[1593] · sum
│  │  │  │  │  ├─ tap p[1505] · 3432 ← see A21
│  │  │  │  │  └─ tap p[1543] · 2354 ← ↩ A22
│  │  │  │  └─ tap p[1505] · 3432 ← A21 · p[1524] · sum
│  │  │  │     ├─ tap p[1431] · 1238 ← see A20
│  │  │  │     └─ tap p[1393] · 4703 ← see A19
│  │  │  └─ tap p[272] · 709 ← ↩ A5
│  │  ├─ tap p[100] · 407 ← see A4
│  │  ├─ tap p[118] · 6 ← see A3
│  │  └─ tap p[173] · 2321 ← see A23
│  ├─ tap p[709] · 1799 ← see A6
│  ├─ tap p[723] · 3383 ← see A6
│  ├─ tap p[734] · 1199 ← A9 · p[542] · sum
│  │  ├─ tap p[381] · 1 ← A7 · p[410]
│  │  │  └─ tap p[343] · 3966 ← see A6
│  │  ├─ tap p[429] · 1 ← A8 · p[478]
│  │  │  └─ tap p[429] · 1 ← ↩ A8
│  │  └─ tap p[490] · 1254 ← ↩ A9
│  ├─ tap p[745] · 2134 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 1254 ← see A9
│  │  ├─ tap p[381] · 1 ← see A7
│  │  └─ tap p[429] · 1 ← see A8
│  ├─ tap p[756] · 335 ← A11 · p[654] · sum
│  │  ├─ tap p[561] · 3421 ← see A10
│  │  └─ tap p[599] · 1567 ← ↩ A11
│  ├─ tap p[767] · 963 ← A12 · p[690] · sum
│  │  ├─ tap p[599] · 1567 ← see A11
│  │  └─ tap p[561] · 3421 ← see A10
│  ├─ tap p[778] · 368 ← A18 · p[1374] · sum
│  │  ├─ tap p[1199] · 2437 ← see A12
│  │  ├─ tap p[1125] · 341 ← A16 · p[1180] · sum
│  │  │  ├─ tap p[1144] · 5 ← A15 · p[1165] · sum
│  │  │  │  ├─ tap p[1051] · 215 ← A14 · p[1106] · sum
│  │  │  │  │  ├─ tap p[1017] · 1 ← see A1
│  │  │  │  │  └─ tap p[1051] · 215 ← ↩ A14
│  │  │  │  └─ tap p[1017] · 1 ← A1 · p[26]
│  │  │  │     └─ input L
│  │  │  └─ tap p[1125] · 341 ← ↩ A16
│  │  ├─ tap p[1144] · 5 ← see A15
│  │  └─ tap p[1323] · 643 ← ↩ A18
│  ├─ tap p[789] · 1623 ← A19 · p[1412] · sum
│  │  ├─ tap p[1323] · 643 ← see A18
│  │  ├─ tap p[1199] · 2437 ← see A12
│  │  ├─ tap p[1125] · 341 ← see A16
│  │  └─ tap p[1144] · 5 ← see A15
│  ├─ tap p[800] · 3570 ← see A19
│  ├─ tap p[811] · 418 ← A20 · p[1486] · sum
│  │  ├─ tap p[1393] · 4703 ← see A19
│  │  └─ tap p[1431] · 1238 ← ↩ A20
│  ├─ tap p[822] · 1105 ← see A21
│  ├─ tap p[833] · 3080 ← see A21
│  ├─ tap p[844] · 1336 ← see A22
│  ├─ tap p[855] · 973 ← see A23
│  ├─ tap p[866] · 494 ← see A1
│  ├─ tap p[877] · 953 ← see A1
│  ├─ tap p[888] · 1896 ← see A1
│  ├─ tap p[100] · 407 ← see A4
│  └─ tap p[118] · 6 ← see A3
├─ tap p[673] · 138 ← see A6
├─ tap p[709] · 1799 ← see A6
├─ tap p[723] · 3383 ← see A6
├─ tap p[734] · 1199 ← see A9
├─ tap p[745] · 2134 ← see A10
├─ tap p[756] · 335 ← see A11
├─ tap p[767] · 963 ← see A12
├─ tap p[778] · 368 ← see A18
├─ tap p[789] · 1623 ← see A19
├─ tap p[800] · 3570 ← see A19
├─ tap p[811] · 418 ← see A20
├─ tap p[822] · 1105 ← see A21
├─ tap p[833] · 3080 ← see A21
├─ tap p[844] · 1336 ← see A22
├─ tap p[855] · 973 ← see A23
├─ tap p[866] · 494 ← see A1
├─ tap p[877] · 953 ← see A1
├─ tap p[888] · 1896 ← see A1
├─ tap p[100] · 407 ← see A4
└─ tap p[118] · 6 ← see A3
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1830] · 1 ← A24 · p[1911] · sum
   │  ├─ tap p[1830] · 1 ← ↩ A24
   │  ├─ tap p[1613] · 1139 ← see A6
   │  ├─ tap p[1649] · 2596 ← see A6
   │  ├─ tap p[1662] · 357 ← see A9
   │  ├─ tap p[1672] · 792 ← see A10
   │  ├─ tap p[1682] · 3327 ← see A10
   │  ├─ tap p[1692] · 1490 ← see A11
   │  ├─ tap p[1702] · 1947 ← see A12
   │  ├─ tap p[1712] · 484 ← see A19
   │  ├─ tap p[1722] · 2475 ← see A19
   │  ├─ tap p[1732] · 4549 ← see A19
   │  ├─ tap p[1742] · 159 ← see A21
   │  ├─ tap p[1752] · 2134 ← see A21
   │  ├─ tap p[1762] · 423 ← see A22
   │  ├─ tap p[1772] · 0 ← see A23
   │  ├─ tap p[1782] · 1782 ← see A23
   │  ├─ tap p[1792] · 271 ← see A1
   │  ├─ tap p[1802] · 716 ← see A1
   │  ├─ tap p[1812] · 143 ← see A1
   │  ├─ tap p[1125] · 341 ← see A16
   │  └─ tap p[1144] · 5 ← see A15
   ├─ tap p[1613] · 1139 ← see A6
   ├─ tap p[1649] · 2596 ← see A6
   ├─ tap p[1662] · 357 ← see A9
   ├─ tap p[1672] · 792 ← see A10
   ├─ tap p[1682] · 3327 ← see A10
   ├─ tap p[1692] · 1490 ← see A11
   ├─ tap p[1702] · 1947 ← see A12
   ├─ tap p[1712] · 484 ← see A19
   ├─ tap p[1722] · 2475 ← see A19
   ├─ tap p[1732] · 4549 ← see A19
   ├─ tap p[1742] · 159 ← see A21
   ├─ tap p[1752] · 2134 ← see A21
   ├─ tap p[1762] · 423 ← see A22
   ├─ tap p[1772] · 0 ← see A23
   ├─ tap p[1782] · 1782 ← see A23
   ├─ tap p[1792] · 271 ← see A1
   ├─ tap p[1802] · 716 ← see A1
   ├─ tap p[1812] · 143 ← see A1
   ├─ tap p[1125] · 341 ← see A16
   └─ tap p[1144] · 5 ← see A15
Branch A2 · p[81]
├─ tap p[14] · 1 ← see A1
└─ tap p[48] · 247 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-66",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={517,554278,{14,21,35,42,50,57,71,78,92,99,107,114}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-66",
        {},
        {4,7,3276,5888,7,7},
        {16,16,12,12,12,12,16,16,12,12,12,12},12,0,0,roomGains,&service,nullptr,{},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {2265,3,true,false,true},
        // Factory duration calculation in controller cycles.
        1783};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,549,"FX ADJ - 2 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,529,"SIZE 31.2 M"), Graph, ChamberSize70, {}},
    {dial(4,496,528,513,"REV TIME 1.4 S"), Controller, Normal, {}},
    {dial(5,385,413,385,"PDELAY   0 MS"), Graph, Normal, {
        {14, Predelay70, {{385,34860}}},
        {1017, Predelay70, {{385,34860}}},
    }},
    {dial(6,497,527,524,"HC 11.1 KHZ"), Graph, RoomFilter, {}},
    {dial(10,462,561,512,"DIFFUSION 50"), Graph, RoomFilter, {}},
    {dial(11,462,561,482,"ATTACK 20"), Controller, Normal, {}},
    {dial(12,462,561,472,"DEFINITION 10"), Controller, Normal, {}},
    {dial(20,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(21,495,530,530,"L1 RFL FULL"), Graph, ReflectLevel70, {}},
    {dial(22,495,530,524,"L2 RFL -3.0 DB"), Graph, ReflectLevel70, {}},
    {dial(23,495,530,518,"L3 RFL -6.0 DB"), Graph, ReflectLevel70, {}},
    {dial(24,495,530,530,"R1 RFL FULL"), Graph, ReflectLevel70, {}},
    {dial(25,495,530,524,"R2 RFL -3.0 DB"), Graph, ReflectLevel70, {}},
    {dial(26,495,530,518,"R3 RFL -6.0 DB"), Graph, ReflectLevel70, {}},
    {dial(30,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(31,400,507,452,"L1 RFL 14.5 MS"), Graph, ReflectTime70, {}},
    {dial(32,400,507,473,"L2 RFL 28.1 MS"), Graph, ReflectTime70, {}},
    {dial(33,400,507,504,"L3 RFL  56 MS"), Graph, ReflectTime70, {}},
    {dial(34,400,507,438,"R1 RFL 7.99 MS"), Graph, ReflectTime70, {}},
    {dial(35,400,507,463,"R2 RFL 21.0 MS"), Graph, ReflectTime70, {}},
    {dial(36,400,507,427,"R3 RFL 4.20 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-66",24,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-66","2-66 MIDI INF RVB",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberInfiniteDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
