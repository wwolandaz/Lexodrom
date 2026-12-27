#pragma once
// PCM70 · 70-3-65 · 3-65 GATED ROOM
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_65 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-65 GATED ROOM
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ No separate modulation generator

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      556   FX ADJ + 5 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Graph · SoftKnob70
   3     493 … 531      502   DURATION 233            Graph
   4     385 … 638      385   PDELAY   0 MS           Graph
   5     497 … 527      527   HC 15.0 KHZ             Graph · HighCut70
  10     496 … 527      512   LO SLOPE + 0%           Controller
  11     496 … 527      511   MD SLOPE - 4%           Controller
  12     497 … 527      521   XOVER 8.19 KHZ          Controller
  13     496 … 527      522   RT HC 9.02 KHZ          Controller
  20     462 … 561      524   DIFFUSION 62            Controller
  21     462 … 561      512   ATTACK 50               Controller
  22     462 … 561      519   DEFINITION 57           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 668      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 668      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 668      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 668      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 668      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 668      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Chamber. The envelope and DECAY OPT setting determine the feedback coefficients.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap p[912] · 1 ← A13 · p[1008] · sum
│  ├─ tap p[912] · 1 ← ↩ A13
│  ├─ tap p[673] · 53 ← A6 · p[362] · sum
│  │  ├─ tap p[272] · 274 ← A5 · p[324] · sum
│  │  │  ├─ tap p[100] · 158 ← A4 · p[154] · sum
│  │  │  │  ├─ tap p[118] · 2 ← A3 · p[139] · sum
│  │  │  │  │  ├─ tap p[48] · 95 ← see A2
│  │  │  │  │  └─ tap p[14] · 1 ← see A1
│  │  │  │  └─ tap p[100] · 158 ← ↩ A4
│  │  │  ├─ tap p[118] · 2 ← see A3
│  │  │  └─ tap p[272] · 274 ← ↩ A5
│  │  ├─ tap p[100] · 158 ← see A4
│  │  └─ tap p[118] · 2 ← see A3
│  ├─ tap p[709] · 695 ← see A6
│  ├─ tap p[723] · 1307 ← see A6
│  ├─ tap p[734] · 463 ← A9 · p[542] · sum
│  │  ├─ tap p[381] · 1 ← A7 · p[410] · sum
│  │  │  ├─ tap p[343] · 1532 ← see A6
│  │  │  └─ tap p[381] · 1 ← ↩ A7
│  │  ├─ tap p[429] · 1 ← A8 · p[478] · sum
│  │  │  ├─ tap p[381] · 1 ← see A7
│  │  │  └─ tap p[429] · 1 ← ↩ A8
│  │  └─ tap p[490] · 484 ← ↩ A9
│  ├─ tap p[745] · 825 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 484 ← see A9
│  │  ├─ tap p[381] · 1 ← see A7
│  │  └─ tap p[429] · 1 ← see A8
│  ├─ tap p[756] · 130 ← A11 · p[654] · sum
│  │  ├─ tap p[561] · 1322 ← see A10
│  │  └─ tap p[599] · 606 ← ↩ A11
│  ├─ tap p[767] · 372 ← A12 · p[690] · sum
│  │  ├─ tap p[599] · 606 ← see A11
│  │  └─ tap p[561] · 1322 ← see A10
│  ├─ tap p[778] · 142 ← A18 · p[1374] · sum
│  │  ├─ tap p[1125] · 131 ← A16 · p[1180] · sum
│  │  │  ├─ tap p[1144] · 2 ← A15 · p[1165] · sum
│  │  │  │  ├─ tap p[1051] · 83 ← A14 · p[1106] · sum
│  │  │  │  │  ├─ tap p[1017] · 1 ← see A1
│  │  │  │  │  └─ tap p[1051] · 83 ← ↩ A14
│  │  │  │  └─ tap p[1017] · 1 ← A1 · p[26]
│  │  │  │     └─ input L
│  │  │  └─ tap p[1125] · 131 ← ↩ A16
│  │  ├─ tap p[1144] · 2 ← see A15
│  │  ├─ tap p[1309] · 1 ← A17 · p[1339] · sum
│  │  │  ├─ tap p[1125] · 131 ← see A16
│  │  │  ├─ tap p[1144] · 2 ← see A15
│  │  │  └─ tap p[1309] · 1 ← ↩ A17
│  │  └─ tap p[1323] · 249 ← ↩ A18
│  ├─ tap p[789] · 627 ← A19 · p[1412] · sum
│  │  ├─ tap p[1323] · 249 ← see A18
│  │  ├─ tap p[1125] · 131 ← see A16
│  │  ├─ tap p[1144] · 2 ← see A15
│  │  └─ tap p[1309] · 1 ← see A17
│  ├─ tap p[800] · 1379 ← see A19
│  ├─ tap p[811] · 161 ← A20 · p[1486] · sum
│  │  ├─ tap p[1393] · 1817 ← see A19
│  │  └─ tap p[1431] · 478 ← ↩ A20
│  ├─ tap p[822] · 427 ← A21 · p[1524] · sum
│  │  ├─ tap p[1431] · 478 ← see A20
│  │  └─ tap p[1393] · 1817 ← see A19
│  ├─ tap p[833] · 1190 ← see A21
│  ├─ tap p[844] · 516 ← A22 · p[1593] · sum
│  │  ├─ tap p[1505] · 1326 ← see A21
│  │  └─ tap p[1543] · 909 ← ↩ A22
│  ├─ tap p[855] · 376 ← A23 · p[1629] · sum
│  │  ├─ tap p[1543] · 909 ← see A22
│  │  └─ tap p[1505] · 1326 ← see A21
│  ├─ tap p[100] · 158 ← see A4
│  └─ tap p[118] · 2 ← see A3
├─ tap p[673] · 53 ← see A6
├─ tap p[709] · 695 ← see A6
├─ tap p[723] · 1307 ← see A6
├─ tap p[734] · 463 ← see A9
├─ tap p[745] · 825 ← see A10
├─ tap p[756] · 130 ← see A11
├─ tap p[767] · 372 ← see A12
├─ tap p[778] · 142 ← see A18
├─ tap p[789] · 627 ← see A19
├─ tap p[800] · 1379 ← see A19
├─ tap p[811] · 161 ← see A20
├─ tap p[822] · 427 ← see A21
├─ tap p[833] · 1190 ← see A21
├─ tap p[844] · 516 ← see A22
├─ tap p[855] · 376 ← see A23
├─ tap p[100] · 158 ← see A4
└─ tap p[118] · 2 ← see A3
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1830] · 1 ← A24 · p[1911] · sum
   │  ├─ tap p[1830] · 1 ← ↩ A24
   │  ├─ tap p[1613] · 440 ← see A6
   │  ├─ tap p[1649] · 1003 ← see A6
   │  ├─ tap p[1662] · 138 ← see A9
   │  ├─ tap p[1672] · 306 ← see A10
   │  ├─ tap p[1682] · 1286 ← see A10
   │  ├─ tap p[1692] · 576 ← see A11
   │  ├─ tap p[1702] · 752 ← see A12
   │  ├─ tap p[1712] · 187 ← see A19
   │  ├─ tap p[1722] · 956 ← see A19
   │  ├─ tap p[1732] · 1757 ← see A19
   │  ├─ tap p[1742] · 61 ← see A21
   │  ├─ tap p[1752] · 824 ← see A21
   │  ├─ tap p[1762] · 163 ← see A22
   │  ├─ tap p[1772] · 0 ← see A23
   │  ├─ tap p[1782] · 689 ← see A23
   │  ├─ tap p[1125] · 131 ← see A16
   │  └─ tap p[1144] · 2 ← see A15
   ├─ tap p[1613] · 440 ← see A6
   ├─ tap p[1649] · 1003 ← see A6
   ├─ tap p[1662] · 138 ← see A9
   ├─ tap p[1672] · 306 ← see A10
   ├─ tap p[1682] · 1286 ← see A10
   ├─ tap p[1692] · 576 ← see A11
   ├─ tap p[1702] · 752 ← see A12
   ├─ tap p[1712] · 187 ← see A19
   ├─ tap p[1722] · 956 ← see A19
   ├─ tap p[1732] · 1757 ← see A19
   ├─ tap p[1742] · 61 ← see A21
   ├─ tap p[1752] · 824 ← see A21
   ├─ tap p[1762] · 163 ← see A22
   ├─ tap p[1772] · 0 ← see A23
   ├─ tap p[1782] · 689 ← see A23
   ├─ tap p[1125] · 131 ← see A16
   └─ tap p[1144] · 2 ← see A15
Branch A2 · p[81]
├─ tap p[14] · 1 ← see A1
└─ tap p[48] · 95 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-65",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// SOFT KNOB → LO SLOPE, MD SLOPE, XOVER (signed Q8).
static constexpr SoftRoute70 soft[]={{10,80},{11,128},{12,-82}};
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
    {dial(3,493,531,502,"DURATION 233"), Graph, Normal, {
        {14, Duration, {}, 7720},
        {26, Duration, {}, 7719},
        {48, Duration, {}, 184},
        {100, Duration, {}, 259},
        {118, Duration, {}, 185},
        {139, Duration, {}, 184},
        {154, Duration, {}, 185},
        {173, Duration, {}, 7717},
        {272, Duration, {}, 2746},
        {343, Duration, {}, 3467},
        {362, Duration, {}, 2746},
        {490, Duration, {}, 3695},
        {542, Duration, {}, 3467},
        {561, Duration, {}, 4317},
        {580, Duration, {}, 3695},
        {599, Duration, {}, 4602},
        {654, Duration, {}, 4317},
        {673, Duration, {}, 2771},
        {690, Duration, {}, 4602},
        {709, Duration, {}, 3073},
        {723, Duration, {}, 3361},
        {734, Duration, {}, 3685},
        {745, Duration, {}, 4083},
        {756, Duration, {}, 4378},
        {767, Duration, {}, 4777},
        {778, Duration, {}, 5112},
        {789, Duration, {}, 5457},
        {800, Duration, {}, 5811},
        {811, Duration, {}, 6094},
        {822, Duration, {}, 6444},
        {833, Duration, {}, 6803},
        {844, Duration, {}, 7110},
        {855, Duration, {}, 7472},
        {866, Duration, {}, 7720},
        {877, Duration, {}, 7720},
        {888, Duration, {}, 7720},
        {1017, Duration, {}, 7720},
        {1051, Duration, {}, 299},
        {1106, Duration, {}, 260},
        {1125, Duration, {}, 362},
        {1144, Duration, {}, 300},
        {1165, Duration, {}, 299},
        {1180, Duration, {}, 300},
        {1199, Duration, {}, 5045},
        {1323, Duration, {}, 5162},
        {1374, Duration, {}, 5045},
        {1393, Duration, {}, 6017},
        {1412, Duration, {}, 5162},
        {1431, Duration, {}, 6243},
        {1486, Duration, {}, 6018},
        {1505, Duration, {}, 6867},
        {1524, Duration, {}, 6243},
        {1543, Duration, {}, 7295},
        {1593, Duration, {}, 6867},
        {1613, Duration, {}, 2953},
        {1629, Duration, {}, 7295},
        {1649, Duration, {}, 3218},
        {1662, Duration, {}, 3532},
        {1672, Duration, {}, 3839},
        {1682, Duration, {}, 4300},
        {1692, Duration, {}, 4588},
        {1702, Duration, {}, 4956},
        {1712, Duration, {}, 5250},
        {1722, Duration, {}, 5612},
        {1732, Duration, {}, 5989},
        {1742, Duration, {}, 6272},
        {1752, Duration, {}, 6631},
        {1762, Duration, {}, 6944},
        {1772, Duration, {}, 7295},
        {1782, Duration, {}, 7619},
        {1792, Duration, {}, 7720},
        {1802, Duration, {}, 7720},
        {1812, Duration, {}, 7720},
    }},
    {dial(4,385,638,385,"PDELAY   0 MS"), Graph, Normal, {
        {14, Predelay70, {{385,52076}}},
        {1017, Predelay70, {{385,52076}}},
    }},
    {dial(5,497,527,527,"HC 15.0 KHZ"), Graph, HighCut70, {}},
    {dial(10,496,527,512,"LO SLOPE + 0%"), Controller, Normal, {}},
    {dial(11,496,527,511,"MD SLOPE - 4%"), Controller, Normal, {}},
    {dial(12,497,527,521,"XOVER 8.19 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,522,"RT HC 9.02 KHZ"), Controller, Normal, {}},
    {dial(20,462,561,524,"DIFFUSION 62"), Controller, Normal, {}},
    {dial(21,462,561,512,"ATTACK 50"), Controller, Normal, {}},
    {dial(22,462,561,519,"DEFINITION 57"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,668,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,668,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,668,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,668,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,668,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,668,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-65",27,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-65","3-65 GATED ROOM",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberInverseDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
