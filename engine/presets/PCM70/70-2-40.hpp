#pragma once
// PCM70 · 70-2-40 · 2-40 RICH CHAMBER
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_2_40 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 2-40 RICH CHAMBER
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Peak detector → envelope → feedback gains

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      552   FX ADJ + 1 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      510   SIZE 17.7 M             Graph · ChamberSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 593      385   PDELAY   0 MS           Graph
   6     497 … 527      512   HC 3.73 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      525   RT LOW   5.3 S          Graph · RoomRT
  11     496 … 527      519   RT MID   1.6 S          Graph · RoomRT
  12     497 … 527      504   XOVER 1.55 KHZ          Controller
  13     496 … 527      517   RT HC 5.75 KHZ          Controller
  14     496 … 527      518   RTL STOP 1.4 S          Controller
  15     496 … 527      518   RTM STOP 1.4 S          Controller
  20     462 … 561      511   DIFFUSION 49            Graph · RoomFilter
  21     462 … 561      512   ATTACK 50               Controller
  22     462 … 561      512   DEFINITION 50           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 649      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 649      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 649      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 649      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 649      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 649      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Chamber. The envelope and DECAY OPT setting determine the feedback coefficients.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap p[912] · 1 ← A13 · p[1008] · sum
│  ├─ tap p[912] · 1 ← ↩ A13
│  ├─ tap p[673] · 78 ← A6 · p[362] · sum
│  │  ├─ tap p[272] · 403 ← A5 · p[324] · sum
│  │  │  ├─ tap p[100] · 232 ← A4 · p[154] · sum
│  │  │  │  ├─ tap p[118] · 3 ← A3 · p[139] · sum
│  │  │  │  │  ├─ tap p[48] · 140 ← see A2
│  │  │  │  │  └─ tap p[14] · 1 ← see A1
│  │  │  │  └─ tap p[100] · 232 ← ↩ A4
│  │  │  ├─ tap p[118] · 3 ← see A3
│  │  │  ├─ tap p[173] · 1319 ← A23 · p[1629] · sum
│  │  │  │  ├─ tap p[1543] · 1337 ← A22 · p[1593] · sum
│  │  │  │  │  ├─ tap p[1505] · 1950 ← see A21
│  │  │  │  │  └─ tap p[1543] · 1337 ← ↩ A22
│  │  │  │  └─ tap p[1505] · 1950 ← A21 · p[1524] · sum
│  │  │  │     ├─ tap p[1431] · 703 ← see A20
│  │  │  │     └─ tap p[1393] · 2672 ← see A19
│  │  │  └─ tap p[272] · 403 ← ↩ A5
│  │  ├─ tap p[100] · 232 ← see A4
│  │  ├─ tap p[118] · 3 ← see A3
│  │  └─ tap p[173] · 1319 ← see A23
│  ├─ tap p[709] · 1022 ← see A6
│  ├─ tap p[723] · 1922 ← see A6
│  ├─ tap p[734] · 681 ← A9 · p[542] · sum
│  │  ├─ tap p[381] · 1 ← A7 · p[410] · sum
│  │  │  ├─ tap p[343] · 2253 ← see A6
│  │  │  └─ tap p[381] · 1 ← ↩ A7
│  │  ├─ tap p[429] · 1 ← A8 · p[478] · sum
│  │  │  ├─ tap p[381] · 1 ← see A7
│  │  │  └─ tap p[429] · 1 ← ↩ A8
│  │  └─ tap p[490] · 712 ← ↩ A9
│  ├─ tap p[745] · 1213 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 712 ← see A9
│  │  ├─ tap p[381] · 1 ← see A7
│  │  └─ tap p[429] · 1 ← see A8
│  ├─ tap p[756] · 191 ← A11 · p[654] · sum
│  │  ├─ tap p[561] · 1944 ← see A10
│  │  └─ tap p[599] · 891 ← ↩ A11
│  ├─ tap p[767] · 547 ← A12 · p[690] · sum
│  │  ├─ tap p[599] · 891 ← see A11
│  │  └─ tap p[561] · 1944 ← see A10
│  ├─ tap p[778] · 209 ← A18 · p[1374] · sum
│  │  ├─ tap p[1199] · 1384 ← see A12
│  │  ├─ tap p[1125] · 193 ← A16 · p[1180] · sum
│  │  │  ├─ tap p[1144] · 3 ← A15 · p[1165] · sum
│  │  │  │  ├─ tap p[1051] · 122 ← A14 · p[1106] · sum
│  │  │  │  │  ├─ tap p[1017] · 1 ← see A1
│  │  │  │  │  └─ tap p[1051] · 122 ← ↩ A14
│  │  │  │  └─ tap p[1017] · 1 ← A1 · p[26]
│  │  │  │     └─ input L
│  │  │  └─ tap p[1125] · 193 ← ↩ A16
│  │  ├─ tap p[1144] · 3 ← see A15
│  │  ├─ tap p[1309] · 1 ← A17 · p[1339] · sum
│  │  │  ├─ tap p[1199] · 1384 ← see A12
│  │  │  ├─ tap p[1125] · 193 ← see A16
│  │  │  ├─ tap p[1144] · 3 ← see A15
│  │  │  └─ tap p[1309] · 1 ← ↩ A17
│  │  └─ tap p[1323] · 366 ← ↩ A18
│  ├─ tap p[789] · 922 ← A19 · p[1412] · sum
│  │  ├─ tap p[1323] · 366 ← see A18
│  │  ├─ tap p[1199] · 1384 ← see A12
│  │  ├─ tap p[1125] · 193 ← see A16
│  │  ├─ tap p[1144] · 3 ← see A15
│  │  └─ tap p[1309] · 1 ← see A17
│  ├─ tap p[800] · 2028 ← see A19
│  ├─ tap p[811] · 237 ← A20 · p[1486] · sum
│  │  ├─ tap p[1393] · 2672 ← see A19
│  │  └─ tap p[1431] · 703 ← ↩ A20
│  ├─ tap p[822] · 628 ← see A21
│  ├─ tap p[833] · 1750 ← see A21
│  ├─ tap p[844] · 759 ← see A22
│  ├─ tap p[855] · 553 ← see A23
│  ├─ tap p[100] · 232 ← see A4
│  └─ tap p[118] · 3 ← see A3
├─ tap p[673] · 78 ← see A6
├─ tap p[709] · 1022 ← see A6
├─ tap p[723] · 1922 ← see A6
├─ tap p[734] · 681 ← see A9
├─ tap p[745] · 1213 ← see A10
├─ tap p[756] · 191 ← see A11
├─ tap p[767] · 547 ← see A12
├─ tap p[778] · 209 ← see A18
├─ tap p[789] · 922 ← see A19
├─ tap p[800] · 2028 ← see A19
├─ tap p[811] · 237 ← see A20
├─ tap p[822] · 628 ← see A21
├─ tap p[833] · 1750 ← see A21
├─ tap p[844] · 759 ← see A22
├─ tap p[855] · 553 ← see A23
├─ tap p[100] · 232 ← see A4
└─ tap p[118] · 3 ← see A3
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1830] · 1 ← A24 · p[1911] · sum
   │  ├─ tap p[1830] · 1 ← ↩ A24
   │  ├─ tap p[1613] · 647 ← see A6
   │  ├─ tap p[1649] · 1475 ← see A6
   │  ├─ tap p[1662] · 203 ← see A9
   │  ├─ tap p[1672] · 450 ← see A10
   │  ├─ tap p[1682] · 1891 ← see A10
   │  ├─ tap p[1692] · 847 ← see A11
   │  ├─ tap p[1702] · 1106 ← see A12
   │  ├─ tap p[1712] · 275 ← see A19
   │  ├─ tap p[1722] · 1406 ← see A19
   │  ├─ tap p[1732] · 2584 ← see A19
   │  ├─ tap p[1742] · 90 ← see A21
   │  ├─ tap p[1752] · 1212 ← see A21
   │  ├─ tap p[1762] · 240 ← see A22
   │  ├─ tap p[1772] · 0 ← see A23
   │  ├─ tap p[1782] · 1013 ← see A23
   │  ├─ tap p[1125] · 193 ← see A16
   │  └─ tap p[1144] · 3 ← see A15
   ├─ tap p[1613] · 647 ← see A6
   ├─ tap p[1649] · 1475 ← see A6
   ├─ tap p[1662] · 203 ← see A9
   ├─ tap p[1672] · 450 ← see A10
   ├─ tap p[1682] · 1891 ← see A10
   ├─ tap p[1692] · 847 ← see A11
   ├─ tap p[1702] · 1106 ← see A12
   ├─ tap p[1712] · 275 ← see A19
   ├─ tap p[1722] · 1406 ← see A19
   ├─ tap p[1732] · 2584 ← see A19
   ├─ tap p[1742] · 90 ← see A21
   ├─ tap p[1752] · 1212 ← see A21
   ├─ tap p[1762] · 240 ← see A22
   ├─ tap p[1772] · 0 ← see A23
   ├─ tap p[1782] · 1013 ← see A23
   ├─ tap p[1125] · 193 ← see A16
   └─ tap p[1144] · 3 ← see A15
Branch A2 · p[81]
├─ tap p[14] · 1 ← see A1
└─ tap p[48] · 140 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-40",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={75,558274,{14,21,35,42,50,57,71,78,92,99,107,114},{{496,2,563670,556966},{480,2,563376,558345}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-40",
        {},
        {4,4,2978,5888,4,4},
        {16,16,11,11,11,11,16,16,11,11,11,11},12,0,0,roomGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {60284,4,16,11},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {442,56,false,true},
        // Factory duration calculation in controller cycles.
        1785};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,552,"FX ADJ + 1 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,510,"SIZE 17.7 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,593,385,"PDELAY   0 MS"), Graph, Normal, {
        {14, Predelay70, {{385,46975}}},
        {1017, Predelay70, {{385,46975}}},
    }},
    {dial(6,497,527,512,"HC 3.73 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,525,"RT LOW   5.3 S"), Graph, RoomRT, {}},
    {dial(11,496,527,519,"RT MID   1.6 S"), Graph, RoomRT, {}},
    {dial(12,497,527,504,"XOVER 1.55 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,517,"RT HC 5.75 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,518,"RTL STOP 1.4 S"), Controller, Normal, {}},
    {dial(15,496,527,518,"RTM STOP 1.4 S"), Controller, Normal, {}},
    {dial(20,462,561,511,"DIFFUSION 49"), Graph, RoomFilter, {}},
    {dial(21,462,561,512,"ATTACK 50"), Controller, Normal, {}},
    {dial(22,462,561,512,"DEFINITION 50"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,649,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,649,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,649,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,649,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,649,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,649,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-40",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-40","2-40 RICH CHAMBER",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
