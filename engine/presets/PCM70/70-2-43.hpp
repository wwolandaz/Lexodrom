#pragma once
// PCM70 · 70-2-43 · 2-43 GATED CHAMBER
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_2_43 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 2-43 GATED CHAMBER
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
├─ Peak detector → envelope → feedback gains
└─ GATE → separate LOW and MID bands → STOP
GATE · levels 29 → 0, position 388, period 178, step 7, groups 6.

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      505   SIZE 14.2 M             Graph · ChamberSize70
   4     384 … 639      388   GATE  72 MS             Graph · GateTime
   5     385 … 638      398   PDELAY  26 MS           Graph
   6     497 … 527      523   HC 10.0 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      525   RT LOW   4.4 S          Graph · RoomRT
  11     496 … 527      525   RT MID   4.4 S          Graph · RoomRT
  12     497 … 527      504   XOVER 1.55 KHZ          Controller
  13     496 … 527      525   RT HC 12.3 KHZ          Controller
  14     496 … 527      496   RTL STOP .10 S          Controller
  15     496 … 527      496   RTM STOP .10 S          Controller
  20     462 … 561      527   DIFFUSION 65            Graph · RoomFilter
  21     462 … 561      532   ATTACK 70               Controller
  22     462 … 561      482   DEFINITION 20           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 661      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 661      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 661      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 661      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 661      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 661      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Chamber. The envelope and DECAY OPT setting determine the feedback coefficients.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap p[912] · 1 ← A13 · p[1008] · sum
│  ├─ tap p[912] · 1 ← ↩ A13
│  ├─ tap p[673] · 63 ← A6 · p[362] · sum
│  │  ├─ tap p[272] · 322 ← A5 · p[324] · sum
│  │  │  ├─ tap p[100] · 185 ← A4 · p[154] · sum
│  │  │  │  ├─ tap p[118] · 3 ← A3 · p[139] · sum
│  │  │  │  │  ├─ tap p[48] · 112 ← see A2
│  │  │  │  │  └─ tap p[14] · 885 ← see A1
│  │  │  │  └─ tap p[100] · 185 ← ↩ A4
│  │  │  ├─ tap p[118] · 3 ← see A3
│  │  │  ├─ tap p[173] · 1055 ← A23 · p[1629] · sum
│  │  │  │  ├─ tap p[1543] · 1070 ← A22 · p[1593] · sum
│  │  │  │  │  ├─ tap p[1505] · 1560 ← see A21
│  │  │  │  │  └─ tap p[1543] · 1070 ← ↩ A22
│  │  │  │  └─ tap p[1505] · 1560 ← A21 · p[1524] · sum
│  │  │  │     ├─ tap p[1431] · 563 ← see A20
│  │  │  │     └─ tap p[1393] · 2138 ← see A19
│  │  │  └─ tap p[272] · 322 ← ↩ A5
│  │  ├─ tap p[100] · 185 ← see A4
│  │  ├─ tap p[118] · 3 ← see A3
│  │  └─ tap p[173] · 1055 ← see A23
│  ├─ tap p[709] · 818 ← see A6
│  ├─ tap p[723] · 1538 ← see A6
│  ├─ tap p[734] · 545 ← A9 · p[542] · sum
│  │  ├─ tap p[381] · 1 ← A7 · p[410]
│  │  │  └─ tap p[343] · 1803 ← see A6
│  │  └─ tap p[490] · 570 ← ↩ A9
│  ├─ tap p[745] · 970 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 570 ← see A9
│  │  └─ tap p[381] · 1 ← see A7
│  ├─ tap p[756] · 152 ← A11 · p[654] · sum
│  │  ├─ tap p[561] · 1555 ← see A10
│  │  └─ tap p[599] · 712 ← ↩ A11
│  ├─ tap p[767] · 438 ← A12 · p[690] · sum
│  │  ├─ tap p[599] · 712 ← see A11
│  │  └─ tap p[561] · 1555 ← see A10
│  ├─ tap p[778] · 167 ← A18 · p[1374] · sum
│  │  ├─ tap p[1199] · 1108 ← see A12
│  │  ├─ tap p[1125] · 155 ← A16 · p[1180] · sum
│  │  │  ├─ tap p[1144] · 2 ← A15 · p[1165] · sum
│  │  │  │  ├─ tap p[1051] · 98 ← A14 · p[1106] · sum
│  │  │  │  │  ├─ tap p[1017] · 885 ← see A1
│  │  │  │  │  └─ tap p[1051] · 98 ← ↩ A14
│  │  │  │  └─ tap p[1017] · 885 ← A1 · p[26]
│  │  │  │     └─ input L
│  │  │  └─ tap p[1125] · 155 ← ↩ A16
│  │  ├─ tap p[1144] · 2 ← see A15
│  │  └─ tap p[1323] · 292 ← ↩ A18
│  ├─ tap p[789] · 738 ← A19 · p[1412] · sum
│  │  ├─ tap p[1323] · 292 ← see A18
│  │  ├─ tap p[1199] · 1108 ← see A12
│  │  ├─ tap p[1125] · 155 ← see A16
│  │  └─ tap p[1144] · 2 ← see A15
│  ├─ tap p[800] · 1623 ← see A19
│  ├─ tap p[811] · 190 ← A20 · p[1486] · sum
│  │  ├─ tap p[1393] · 2138 ← see A19
│  │  └─ tap p[1431] · 563 ← ↩ A20
│  ├─ tap p[822] · 502 ← see A21
│  ├─ tap p[833] · 1400 ← see A21
│  ├─ tap p[844] · 607 ← see A22
│  ├─ tap p[855] · 442 ← see A23
│  ├─ tap p[100] · 185 ← see A4
│  └─ tap p[118] · 3 ← see A3
├─ tap p[673] · 63 ← see A6
├─ tap p[709] · 818 ← see A6
├─ tap p[723] · 1538 ← see A6
├─ tap p[734] · 545 ← see A9
├─ tap p[745] · 970 ← see A10
├─ tap p[756] · 152 ← see A11
├─ tap p[767] · 438 ← see A12
├─ tap p[778] · 167 ← see A18
├─ tap p[789] · 738 ← see A19
├─ tap p[800] · 1623 ← see A19
├─ tap p[811] · 190 ← see A20
├─ tap p[822] · 502 ← see A21
├─ tap p[833] · 1400 ← see A21
├─ tap p[844] · 607 ← see A22
├─ tap p[855] · 442 ← see A23
├─ tap p[100] · 185 ← see A4
└─ tap p[118] · 3 ← see A3
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1830] · 1 ← A24 · p[1911] · sum
   │  ├─ tap p[1830] · 1 ← ↩ A24
   │  ├─ tap p[1613] · 518 ← see A6
   │  ├─ tap p[1649] · 1180 ← see A6
   │  ├─ tap p[1662] · 162 ← see A9
   │  ├─ tap p[1672] · 360 ← see A10
   │  ├─ tap p[1682] · 1512 ← see A10
   │  ├─ tap p[1692] · 677 ← see A11
   │  ├─ tap p[1702] · 885 ← see A12
   │  ├─ tap p[1712] · 220 ← see A19
   │  ├─ tap p[1722] · 1125 ← see A19
   │  ├─ tap p[1732] · 2068 ← see A19
   │  ├─ tap p[1742] · 72 ← see A21
   │  ├─ tap p[1752] · 970 ← see A21
   │  ├─ tap p[1762] · 192 ← see A22
   │  ├─ tap p[1772] · 0 ← see A23
   │  ├─ tap p[1782] · 810 ← see A23
   │  ├─ tap p[1125] · 155 ← see A16
   │  └─ tap p[1144] · 2 ← see A15
   ├─ tap p[1613] · 518 ← see A6
   ├─ tap p[1649] · 1180 ← see A6
   ├─ tap p[1662] · 162 ← see A9
   ├─ tap p[1672] · 360 ← see A10
   ├─ tap p[1682] · 1512 ← see A10
   ├─ tap p[1692] · 677 ← see A11
   ├─ tap p[1702] · 885 ← see A12
   ├─ tap p[1712] · 220 ← see A19
   ├─ tap p[1722] · 1125 ← see A19
   ├─ tap p[1732] · 2068 ← see A19
   ├─ tap p[1742] · 72 ← see A21
   ├─ tap p[1752] · 970 ← see A21
   ├─ tap p[1762] · 192 ← see A22
   ├─ tap p[1772] · 0 ← see A23
   ├─ tap p[1782] · 810 ← see A23
   ├─ tap p[1125] · 155 ← see A16
   └─ tap p[1144] · 2 ← see A15
Branch A2 · p[81]
├─ tap p[14] · 885 ← see A1
└─ tap p[48] · 112 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-43",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Gain when signal is high, gain on release, hold position, period, lane spacing.
static constexpr GateSpec gate={29,0,388,178,7,6,{
    {184,185,189,190,195,196,201,202,208,218},
    {450,451,455,456,461,462,467,468,474,481},
    {572,573,577,578,582,583,588,589,595,607},
    {1210,1211,1215,1216,1221,1222,1227,1228,1234,1244},
    {1404,1405,1409,1410,1414,1415,1420,1421,1427,1439},
    {1516,1517,1521,1522,1526,1527,1532,1533,1539,1550},
}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={353,559236,{14,21,35,42,50,57,71,78,92,99,107,114},{{352,1,560734,561627},{512,1,563229,558069},{512,1,563229,558069},{192,3,563376,560542},{208,3,561164,558897},{512,1,563229,558069},{336,3,560734,557559,40},{512,1,563229,558069},{416,2,562642,557017},{144,3,562036,560276}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-43",
        {},
        {4,3,1092,5888,2,3},
        {16,16,16,16,16,16,16,16,16,16,16,16},12,0,0,roomGains,&service,&gate,
        // RT MID scale Q8, short decay period and two feedback limits.
        {49020,3,16,16}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,505,"SIZE 14.2 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,388,"GATE  72 MS"), Graph, GateTime, {}},
    {dial(5,385,638,398,"PDELAY  26 MS"), Graph, Normal, {
        {14, Predelay70, {{398,49279}}},
        {1017, Predelay70, {{398,49279}}},
    }},
    {dial(6,497,527,523,"HC 10.0 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,525,"RT LOW   4.4 S"), Graph, RoomRT, {}},
    {dial(11,496,527,525,"RT MID   4.4 S"), Graph, RoomRT, {}},
    {dial(12,497,527,504,"XOVER 1.55 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,525,"RT HC 12.3 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .10 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .10 S"), Controller, Normal, {}},
    {dial(20,462,561,527,"DIFFUSION 65"), Graph, RoomFilter, {}},
    {dial(21,462,561,532,"ATTACK 70"), Controller, Normal, {}},
    {dial(22,462,561,482,"DEFINITION 20"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,661,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,661,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,661,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,661,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,661,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,661,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-43",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-43","2-43 GATED CHAMBER",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
