#pragma once
// PCM70 · 70-3-40 · 3-40 SOFT AMBIENCE
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_40 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-40 SOFT AMBIENCE
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Peak detector → envelope → feedback gains

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Graph · SoftKnob70
   3     493 … 531      514   SIZE 20.5 M             Graph · ChamberSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 555      387   PDELAY   4 MS           Graph
   6     497 … 527      522   HC 9.02 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      518   RT LOW   1.6 S          Graph · RoomRT
  11     496 … 527      502   RT MID   .36 S          Graph · RoomRT
  12     497 … 527      515   XOVER 4.85 KHZ          Controller
  13     496 … 527      518   RT HC 6.27 KHZ          Controller
  14     496 … 527      518   RTL STOP 1.6 S          Controller
  15     496 … 527      518   RTM STOP 1.6 S          Controller
  20     462 … 561      518   DIFFUSION 56            Graph · RoomFilter
  21     462 … 561      555   ATTACK 93               Controller
  22     462 … 561      522   DEFINITION 60           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      508   L1 RFL -12 DB           Graph · ReflectLevel70
  32     495 … 530      505   L2 RFL -15 DB           Graph · ReflectLevel70
  33     495 … 530      512   L3 RFL -9.0 DB          Graph · ReflectLevel70
  34     495 … 530      505   R1 RFL -15 DB           Graph · ReflectLevel70
  35     495 … 530      506   R2 RFL -14 DB           Graph · ReflectLevel70
  36     495 … 530      517   R3 RFL -6.5 DB          Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 633      549   L1 RFL 102 MS           Graph · ReflectTime70
  42     400 … 633      551   L2 RFL 106 MS           Graph · ReflectTime70
  43     400 … 633      472   L3 RFL 27.2 MS          Graph · ReflectTime70
  44     400 … 633      552   R1 RFL 108 MS           Graph · ReflectTime70
  45     400 … 633      550   R2 RFL 104 MS           Graph · ReflectTime70
  46     400 … 633      412   R3 RFL 0.98 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Chamber. The envelope and DECAY OPT setting determine the feedback coefficients.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap p[912] · 1 ← A13 · p[1008] · sum
│  ├─ tap p[912] · 1 ← ↩ A13
│  ├─ tap p[673] · 91 ← A6 · p[362] · sum
│  │  ├─ tap p[272] · 467 ← A5 · p[324] · sum
│  │  │  ├─ tap p[100] · 269 ← A4 · p[154] · sum
│  │  │  │  ├─ tap p[118] · 3 ← A3 · p[139] · sum
│  │  │  │  │  ├─ tap p[48] · 163 ← see A2
│  │  │  │  │  └─ tap p[14] · 137 ← see A1
│  │  │  │  └─ tap p[100] · 269 ← ↩ A4
│  │  │  ├─ tap p[118] · 3 ← see A3
│  │  │  ├─ tap p[173] · 1530 ← A23 · p[1629] · sum
│  │  │  │  ├─ tap p[1543] · 1551 ← A22 · p[1593] · sum
│  │  │  │  │  ├─ tap p[1505] · 2262 ← see A21
│  │  │  │  │  └─ tap p[1543] · 1551 ← ↩ A22
│  │  │  │  └─ tap p[1505] · 2262 ← A21 · p[1524] · sum
│  │  │  │     ├─ tap p[1431] · 816 ← see A20
│  │  │  │     └─ tap p[1393] · 3100 ← see A19
│  │  │  └─ tap p[272] · 467 ← ↩ A5
│  │  ├─ tap p[100] · 269 ← see A4
│  │  ├─ tap p[118] · 3 ← see A3
│  │  └─ tap p[173] · 1530 ← see A23
│  ├─ tap p[709] · 1186 ← see A6
│  ├─ tap p[723] · 2230 ← see A6
│  ├─ tap p[734] · 790 ← A9 · p[542] · sum
│  │  ├─ tap p[381] · 1 ← A7 · p[410] · sum
│  │  │  ├─ tap p[343] · 2614 ← see A6
│  │  │  └─ tap p[381] · 1 ← ↩ A7
│  │  ├─ tap p[429] · 1 ← A8 · p[478] · sum
│  │  │  ├─ tap p[381] · 1 ← see A7
│  │  │  └─ tap p[429] · 1 ← ↩ A8
│  │  └─ tap p[490] · 826 ← ↩ A9
│  ├─ tap p[745] · 1407 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 826 ← see A9
│  │  ├─ tap p[381] · 1 ← see A7
│  │  └─ tap p[429] · 1 ← see A8
│  ├─ tap p[756] · 221 ← A11 · p[654] · sum
│  │  ├─ tap p[561] · 2255 ← see A10
│  │  └─ tap p[599] · 1033 ← ↩ A11
│  ├─ tap p[767] · 635 ← A12 · p[690] · sum
│  │  ├─ tap p[599] · 1033 ← see A11
│  │  └─ tap p[561] · 2255 ← see A10
│  ├─ tap p[778] · 243 ← A18 · p[1374] · sum
│  │  ├─ tap p[1199] · 1606 ← see A12
│  │  ├─ tap p[1125] · 225 ← A16 · p[1180] · sum
│  │  │  ├─ tap p[1144] · 3 ← A15 · p[1165] · sum
│  │  │  │  ├─ tap p[1051] · 142 ← A14 · p[1106] · sum
│  │  │  │  │  ├─ tap p[1017] · 137 ← see A1
│  │  │  │  │  └─ tap p[1051] · 142 ← ↩ A14
│  │  │  │  └─ tap p[1017] · 137 ← A1 · p[26]
│  │  │  │     └─ input L
│  │  │  └─ tap p[1125] · 225 ← ↩ A16
│  │  ├─ tap p[1144] · 3 ← see A15
│  │  ├─ tap p[1309] · 1 ← A17 · p[1339] · sum
│  │  │  ├─ tap p[1199] · 1606 ← see A12
│  │  │  ├─ tap p[1125] · 225 ← see A16
│  │  │  ├─ tap p[1144] · 3 ← see A15
│  │  │  └─ tap p[1309] · 1 ← ↩ A17
│  │  └─ tap p[1323] · 424 ← ↩ A18
│  ├─ tap p[789] · 1070 ← A19 · p[1412] · sum
│  │  ├─ tap p[1323] · 424 ← see A18
│  │  ├─ tap p[1199] · 1606 ← see A12
│  │  ├─ tap p[1125] · 225 ← see A16
│  │  ├─ tap p[1144] · 3 ← see A15
│  │  └─ tap p[1309] · 1 ← see A17
│  ├─ tap p[800] · 2353 ← see A19
│  ├─ tap p[811] · 276 ← A20 · p[1486] · sum
│  │  ├─ tap p[1393] · 3100 ← see A19
│  │  └─ tap p[1431] · 816 ← ↩ A20
│  ├─ tap p[822] · 728 ← see A21
│  ├─ tap p[833] · 2030 ← see A21
│  ├─ tap p[844] · 881 ← see A22
│  ├─ tap p[855] · 642 ← see A23
│  ├─ tap p[866] · 3454 ← see A1
│  ├─ tap p[877] · 3589 ← see A1
│  ├─ tap p[888] · 928 ← see A1
│  ├─ tap p[100] · 269 ← see A4
│  └─ tap p[118] · 3 ← see A3
├─ tap p[673] · 91 ← see A6
├─ tap p[709] · 1186 ← see A6
├─ tap p[723] · 2230 ← see A6
├─ tap p[734] · 790 ← see A9
├─ tap p[745] · 1407 ← see A10
├─ tap p[756] · 221 ← see A11
├─ tap p[767] · 635 ← see A12
├─ tap p[778] · 243 ← see A18
├─ tap p[789] · 1070 ← see A19
├─ tap p[800] · 2353 ← see A19
├─ tap p[811] · 276 ← see A20
├─ tap p[822] · 728 ← see A21
├─ tap p[833] · 2030 ← see A21
├─ tap p[844] · 881 ← see A22
├─ tap p[855] · 642 ← see A23
├─ tap p[866] · 3454 ← see A1
├─ tap p[877] · 3589 ← see A1
├─ tap p[888] · 928 ← see A1
├─ tap p[100] · 269 ← see A4
└─ tap p[118] · 3 ← see A3
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1830] · 1 ← A24 · p[1911] · sum
   │  ├─ tap p[1830] · 1 ← ↩ A24
   │  ├─ tap p[1613] · 751 ← see A6
   │  ├─ tap p[1649] · 1711 ← see A6
   │  ├─ tap p[1662] · 235 ← see A9
   │  ├─ tap p[1672] · 522 ← see A10
   │  ├─ tap p[1682] · 2193 ← see A10
   │  ├─ tap p[1692] · 982 ← see A11
   │  ├─ tap p[1702] · 1283 ← see A12
   │  ├─ tap p[1712] · 319 ← see A19
   │  ├─ tap p[1722] · 1631 ← see A19
   │  ├─ tap p[1732] · 2998 ← see A19
   │  ├─ tap p[1742] · 105 ← see A21
   │  ├─ tap p[1752] · 1406 ← see A21
   │  ├─ tap p[1762] · 279 ← see A22
   │  ├─ tap p[1772] · 0 ← see A23
   │  ├─ tap p[1782] · 1175 ← see A23
   │  ├─ tap p[1792] · 3657 ← see A1
   │  ├─ tap p[1802] · 3522 ← see A1
   │  ├─ tap p[1812] · 34 ← see A1
   │  ├─ tap p[1125] · 225 ← see A16
   │  └─ tap p[1144] · 3 ← see A15
   ├─ tap p[1613] · 751 ← see A6
   ├─ tap p[1649] · 1711 ← see A6
   ├─ tap p[1662] · 235 ← see A9
   ├─ tap p[1672] · 522 ← see A10
   ├─ tap p[1682] · 2193 ← see A10
   ├─ tap p[1692] · 982 ← see A11
   ├─ tap p[1702] · 1283 ← see A12
   ├─ tap p[1712] · 319 ← see A19
   ├─ tap p[1722] · 1631 ← see A19
   ├─ tap p[1732] · 2998 ← see A19
   ├─ tap p[1742] · 105 ← see A21
   ├─ tap p[1752] · 1406 ← see A21
   ├─ tap p[1762] · 279 ← see A22
   ├─ tap p[1772] · 0 ← see A23
   ├─ tap p[1782] · 1175 ← see A23
   ├─ tap p[1792] · 3657 ← see A1
   ├─ tap p[1802] · 3522 ← see A1
   ├─ tap p[1812] · 34 ← see A1
   ├─ tap p[1125] · 225 ← see A16
   └─ tap p[1144] · 3 ← see A15
Branch A2 · p[81]
├─ tap p[14] · 137 ← see A1
└─ tap p[48] · 163 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-40",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={198,564374,{14,21,36,44,53,60,74,82,97,104,113,120},{{32,4,562764,556690},{528,3,561908,560000}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-40",
        {},
        {7,4,13107,5888,1,4},
        {7,7,4,4,4,4,7,7,4,4,4,4},12,0,0,roomGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {70012,4,15,9},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {1064,43,false,false},
        // Factory duration calculation in controller cycles.
        1783};

// SOFT KNOB → RT LOW, RT MID, RT HC (signed Q8).
static constexpr SoftRoute70 soft[]={{10,36},{11,80},{13,64}};
static constexpr Options options=[]{
    Options o{};
    o.soft=soft;
    o.softCount=std::size(soft);
    return o;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Graph, SoftKnob70, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,514,"SIZE 20.5 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,555,387,"PDELAY   4 MS"), Graph, Normal, {
        {14, Predelay70, {{387,44288}}},
        {1017, Predelay70, {{387,44288}}},
    }},
    {dial(6,497,527,522,"HC 9.02 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,518,"RT LOW   1.6 S"), Graph, RoomRT, {}},
    {dial(11,496,527,502,"RT MID   .36 S"), Graph, RoomRT, {}},
    {dial(12,497,527,515,"XOVER 4.85 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,518,"RT HC 6.27 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,518,"RTL STOP 1.6 S"), Controller, Normal, {}},
    {dial(15,496,527,518,"RTM STOP 1.6 S"), Controller, Normal, {}},
    {dial(20,462,561,518,"DIFFUSION 56"), Graph, RoomFilter, {}},
    {dial(21,462,561,555,"ATTACK 93"), Controller, Normal, {}},
    {dial(22,462,561,522,"DEFINITION 60"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,508,"L1 RFL -12 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,505,"L2 RFL -15 DB"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,512,"L3 RFL -9.0 DB"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,505,"R1 RFL -15 DB"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,506,"R2 RFL -14 DB"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,517,"R3 RFL -6.5 DB"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,633,549,"L1 RFL 102 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,633,551,"L2 RFL 106 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,633,472,"L3 RFL 27.2 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,633,552,"R1 RFL 108 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,633,550,"R2 RFL 104 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,633,412,"R3 RFL 0.98 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-40",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-40","3-40 SOFT AMBIENCE",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
