#pragma once
// PCM70 · 70-3-46 · 3-46 OPEN GATE
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_46 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-46 OPEN GATE
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
├─ Peak detector → envelope → feedback gains
└─ GATE → separate LOW and MID bands → STOP
GATE · levels 18 → 29, position 390, period 181, step 8, groups 6.

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      553   FX ADJ + 2 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      510   SIZE 17.7 M             Graph · ChamberSize70
   4     384 … 639      390   GATE 108 MS             Graph · GateTime
   5     385 … 593      407   PDELAY  44 MS           Graph
   6     497 … 527      522   HC 9.02 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      514   RT LOW   .91 S          Graph · RoomRT
  11     496 … 527      514   RT MID   .91 S          Graph · RoomRT
  12     497 … 527      503   XOVER 1.33 KHZ          Controller
  13     496 … 527      521   RT HC 8.19 KHZ          Controller
  14     496 … 527      525   RTL STOP 5.3 S          Controller
  15     496 … 527      525   RTM STOP 5.3 S          Controller
  20     462 … 561      546   DIFFUSION 84            Graph · RoomFilter
  21     462 … 561      545   ATTACK 83               Controller
  22     462 … 561      480   DEFINITION 18           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Controller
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
│  │  │  │  │  └─ tap p[14] · 1497 ← see A1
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
│  │  └─ tap p[490] · 712 ← ↩ A9
│  ├─ tap p[745] · 1213 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 712 ← see A9
│  │  └─ tap p[381] · 1 ← see A7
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
│  │  │  │  │  ├─ tap p[1017] · 1497 ← see A1
│  │  │  │  │  └─ tap p[1051] · 122 ← ↩ A14
│  │  │  │  └─ tap p[1017] · 1497 ← A1 · p[26]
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
├─ tap p[14] · 1497 ← see A1
└─ tap p[48] · 140 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-46",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Gain when signal is high, gain on release, hold position, period, lane spacing.
static constexpr GateSpec gate={18,29,390,181,8,6,{
    {184,185,189,190,195,196,201,202,208,218},
    {450,451,455,456,461,462,467,468,474,481},
    {572,573,577,578,582,583,588,589,595,607},
    {1210,1211,1215,1216,1221,1222,1227,1228,1234,1244},
    {1404,1405,1409,1410,1414,1415,1420,1421,1427,1439},
    {1516,1517,1521,1522,1526,1527,1532,1533,1539,1550},
}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={302,552733,{14,21,36,44,53,60,74,82,97,104,113,120},{{272,2,562349,558373},{304,2,563963,556203},{480,2,561321,556203},{528,2,562642,556746},{480,2,561321,556203},{272,2,562349,558373},{304,2,563963,556203},{272,2,562349,558373},{224,3,563083,553492},{224,3,564697,554034}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-46",
        {},
        {8,4,5041,847,2,4},
        {16,16,13,13,13,13,16,16,13,13,13,13},12,0,0,roomGains,&service,&gate,
        // RT MID scale Q8, short decay period and two feedback limits.
        {60284,4,16,16}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,553,"FX ADJ + 2 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,510,"SIZE 17.7 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,390,"GATE 108 MS"), Graph, GateTime, {}},
    {dial(5,385,593,407,"PDELAY  44 MS"), Graph, Normal, {
        {14, Predelay70, {{407,45479}}},
        {1017, Predelay70, {{407,45479}}},
    }},
    {dial(6,497,527,522,"HC 9.02 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,514,"RT LOW   .91 S"), Graph, RoomRT, {}},
    {dial(11,496,527,514,"RT MID   .91 S"), Graph, RoomRT, {}},
    {dial(12,497,527,503,"XOVER 1.33 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,521,"RT HC 8.19 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,525,"RTL STOP 5.3 S"), Controller, Normal, {}},
    {dial(15,496,527,525,"RTM STOP 5.3 S"), Controller, Normal, {}},
    {dial(20,462,561,546,"DIFFUSION 84"), Graph, RoomFilter, {}},
    {dial(21,462,561,545,"ATTACK 83"), Controller, Normal, {}},
    {dial(22,462,561,480,"DEFINITION 18"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Controller, Normal, {}},
    {dial(41,400,649,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,649,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,649,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,649,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,649,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,649,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-46",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-46","3-46 OPEN GATE",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
