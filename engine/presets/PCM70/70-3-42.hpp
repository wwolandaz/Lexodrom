#pragma once
// PCM70 · 70-3-42 · 3-42 SNARE CHAMBER
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_42 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-42 SNARE CHAMBER
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Peak detector → envelope → feedback gains

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      554   FX ADJ + 3 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      520   SIZE 24.8 M             Graph · ChamberSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 495      385   PDELAY   0 MS           Graph
   6     497 … 527      516   HC 5.28 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      504   RT LOW   .51 S          Graph · RoomRT
  11     496 … 527      499   RT MID   .31 S          Graph · RoomRT
  12     497 … 527      523   XOVER 10.0 KHZ          Controller
  13     496 … 527      521   RT HC 8.19 KHZ          Controller
  14     496 … 527      518   RTL STOP 1.9 S          Controller
  15     496 … 527      518   RTM STOP 1.9 S          Controller
  20     462 … 561      499   DIFFUSION 37            Graph · RoomFilter
  21     462 … 561      473   ATTACK 11               Controller
  22     462 … 561      553   DEFINITION 91           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      525   L1 RFL -2.5 DB          Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      511   R1 RFL -9.5 DB          Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 603      484   L1 RFL 37.0 MS          Graph · ReflectTime70
  42     400 … 603      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 603      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 603      459   R1 RFL 18.4 MS          Graph · ReflectTime70
  45     400 … 603      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 603      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Chamber. The envelope and DECAY OPT setting determine the feedback coefficients.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap p[912] · 1 ← A13 · p[1008] · sum
│  ├─ tap p[912] · 1 ← ↩ A13
│  ├─ tap p[673] · 109 ← A6 · p[362] · sum
│  │  ├─ tap p[272] · 564 ← A5 · p[324] · sum
│  │  │  ├─ tap p[100] · 324 ← A4 · p[154] · sum
│  │  │  │  ├─ tap p[118] · 5 ← A3 · p[139] · sum
│  │  │  │  │  ├─ tap p[48] · 196 ← see A2
│  │  │  │  │  └─ tap p[14] · 1 ← see A1
│  │  │  │  └─ tap p[100] · 324 ← ↩ A4
│  │  │  ├─ tap p[118] · 5 ← see A3
│  │  │  ├─ tap p[173] · 1846 ← A23 · p[1629] · sum
│  │  │  │  ├─ tap p[1543] · 1873 ← A22 · p[1593] · sum
│  │  │  │  │  ├─ tap p[1505] · 2730 ← see A21
│  │  │  │  │  └─ tap p[1543] · 1873 ← ↩ A22
│  │  │  │  └─ tap p[1505] · 2730 ← A21 · p[1524] · sum
│  │  │  │     ├─ tap p[1431] · 984 ← see A20
│  │  │  │     └─ tap p[1393] · 3741 ← see A19
│  │  │  └─ tap p[272] · 564 ← ↩ A5
│  │  ├─ tap p[100] · 324 ← see A4
│  │  ├─ tap p[118] · 5 ← see A3
│  │  └─ tap p[173] · 1846 ← see A23
│  ├─ tap p[709] · 1431 ← see A6
│  ├─ tap p[723] · 2691 ← see A6
│  ├─ tap p[734] · 954 ← A9 · p[542] · sum
│  │  ├─ tap p[381] · 1 ← A7 · p[410] · sum
│  │  │  ├─ tap p[343] · 3154 ← see A6
│  │  │  └─ tap p[381] · 1 ← ↩ A7
│  │  ├─ tap p[429] · 1 ← A8 · p[478] · sum
│  │  │  ├─ tap p[381] · 1 ← see A7
│  │  │  └─ tap p[429] · 1 ← ↩ A8
│  │  └─ tap p[490] · 998 ← ↩ A9
│  ├─ tap p[745] · 1697 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 998 ← see A9
│  │  ├─ tap p[381] · 1 ← see A7
│  │  └─ tap p[429] · 1 ← see A8
│  ├─ tap p[756] · 267 ← A11 · p[654] · sum
│  │  ├─ tap p[561] · 2721 ← see A10
│  │  └─ tap p[599] · 1247 ← ↩ A11
│  ├─ tap p[767] · 766 ← A12 · p[690] · sum
│  │  ├─ tap p[599] · 1247 ← see A11
│  │  └─ tap p[561] · 2721 ← see A10
│  ├─ tap p[778] · 293 ← A18 · p[1374] · sum
│  │  ├─ tap p[1199] · 1938 ← see A12
│  │  ├─ tap p[1125] · 271 ← A16 · p[1180] · sum
│  │  │  ├─ tap p[1144] · 4 ← A15 · p[1165] · sum
│  │  │  │  ├─ tap p[1051] · 171 ← A14 · p[1106] · sum
│  │  │  │  │  ├─ tap p[1017] · 1 ← see A1
│  │  │  │  │  └─ tap p[1051] · 171 ← ↩ A14
│  │  │  │  └─ tap p[1017] · 1 ← A1 · p[26]
│  │  │  │     └─ input L
│  │  │  └─ tap p[1125] · 271 ← ↩ A16
│  │  ├─ tap p[1144] · 4 ← see A15
│  │  ├─ tap p[1309] · 1 ← A17 · p[1339] · sum
│  │  │  ├─ tap p[1199] · 1938 ← see A12
│  │  │  ├─ tap p[1125] · 271 ← see A16
│  │  │  ├─ tap p[1144] · 4 ← see A15
│  │  │  └─ tap p[1309] · 1 ← ↩ A17
│  │  └─ tap p[1323] · 512 ← ↩ A18
│  ├─ tap p[789] · 1291 ← A19 · p[1412] · sum
│  │  ├─ tap p[1323] · 512 ← see A18
│  │  ├─ tap p[1199] · 1938 ← see A12
│  │  ├─ tap p[1125] · 271 ← see A16
│  │  ├─ tap p[1144] · 4 ← see A15
│  │  └─ tap p[1309] · 1 ← see A17
│  ├─ tap p[800] · 2839 ← see A19
│  ├─ tap p[811] · 332 ← A20 · p[1486] · sum
│  │  ├─ tap p[1393] · 3741 ← see A19
│  │  └─ tap p[1431] · 984 ← ↩ A20
│  ├─ tap p[822] · 880 ← see A21
│  ├─ tap p[833] · 2450 ← see A21
│  ├─ tap p[844] · 1063 ← see A22
│  ├─ tap p[855] · 774 ← see A23
│  ├─ tap p[866] · 1252 ← see A1
│  ├─ tap p[100] · 324 ← see A4
│  └─ tap p[118] · 5 ← see A3
├─ tap p[673] · 109 ← see A6
├─ tap p[709] · 1431 ← see A6
├─ tap p[723] · 2691 ← see A6
├─ tap p[734] · 954 ← see A9
├─ tap p[745] · 1697 ← see A10
├─ tap p[756] · 267 ← see A11
├─ tap p[767] · 766 ← see A12
├─ tap p[778] · 293 ← see A18
├─ tap p[789] · 1291 ← see A19
├─ tap p[800] · 2839 ← see A19
├─ tap p[811] · 332 ← see A20
├─ tap p[822] · 880 ← see A21
├─ tap p[833] · 2450 ← see A21
├─ tap p[844] · 1063 ← see A22
├─ tap p[855] · 774 ← see A23
├─ tap p[866] · 1252 ← see A1
├─ tap p[100] · 324 ← see A4
└─ tap p[118] · 5 ← see A3
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1830] · 1 ← A24 · p[1911] · sum
   │  ├─ tap p[1830] · 1 ← ↩ A24
   │  ├─ tap p[1613] · 906 ← see A6
   │  ├─ tap p[1649] · 2065 ← see A6
   │  ├─ tap p[1662] · 285 ← see A9
   │  ├─ tap p[1672] · 630 ← see A10
   │  ├─ tap p[1682] · 2647 ← see A10
   │  ├─ tap p[1692] · 1186 ← see A11
   │  ├─ tap p[1702] · 1549 ← see A12
   │  ├─ tap p[1712] · 385 ← see A19
   │  ├─ tap p[1722] · 1969 ← see A19
   │  ├─ tap p[1732] · 3618 ← see A19
   │  ├─ tap p[1742] · 127 ← see A21
   │  ├─ tap p[1752] · 1698 ← see A21
   │  ├─ tap p[1762] · 337 ← see A22
   │  ├─ tap p[1772] · 0 ← see A23
   │  ├─ tap p[1782] · 1417 ← see A23
   │  ├─ tap p[1792] · 630 ← see A1
   │  ├─ tap p[1125] · 271 ← see A16
   │  └─ tap p[1144] · 4 ← see A15
   ├─ tap p[1613] · 906 ← see A6
   ├─ tap p[1649] · 2065 ← see A6
   ├─ tap p[1662] · 285 ← see A9
   ├─ tap p[1672] · 630 ← see A10
   ├─ tap p[1682] · 2647 ← see A10
   ├─ tap p[1692] · 1186 ← see A11
   ├─ tap p[1702] · 1549 ← see A12
   ├─ tap p[1712] · 385 ← see A19
   ├─ tap p[1722] · 1969 ← see A19
   ├─ tap p[1732] · 3618 ← see A19
   ├─ tap p[1742] · 127 ← see A21
   ├─ tap p[1752] · 1698 ← see A21
   ├─ tap p[1762] · 337 ← see A22
   ├─ tap p[1772] · 0 ← see A23
   ├─ tap p[1782] · 1417 ← see A23
   ├─ tap p[1792] · 630 ← see A1
   ├─ tap p[1125] · 271 ← see A16
   └─ tap p[1144] · 4 ← see A15
Branch A2 · p[81]
├─ tap p[14] · 1 ← see A1
└─ tap p[48] · 196 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-42",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={426,562132,{14,21,36,44,53,60,74,82,97,104,113,120},{{464,4,562936,558345},{272,4,562495,558644}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-42",
        {},
        {2,6,16384,5888,2,6},
        {2,2,1,1,1,1,2,2,1,1,1,1},12,0,0,roomGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {85628,6,2,1},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {484,16,false,true},
        // Factory duration calculation in controller cycles.
        1790};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,554,"FX ADJ + 3 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,520,"SIZE 24.8 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,495,385,"PDELAY   0 MS"), Graph, Normal, {
        {14, Predelay70, {{385,40599}}},
        {1017, Predelay70, {{385,40599}}},
    }},
    {dial(6,497,527,516,"HC 5.28 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,504,"RT LOW   .51 S"), Graph, RoomRT, {}},
    {dial(11,496,527,499,"RT MID   .31 S"), Graph, RoomRT, {}},
    {dial(12,497,527,523,"XOVER 10.0 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,521,"RT HC 8.19 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,518,"RTL STOP 1.9 S"), Controller, Normal, {}},
    {dial(15,496,527,518,"RTM STOP 1.9 S"), Controller, Normal, {}},
    {dial(20,462,561,499,"DIFFUSION 37"), Graph, RoomFilter, {}},
    {dial(21,462,561,473,"ATTACK 11"), Controller, Normal, {}},
    {dial(22,462,561,553,"DEFINITION 91"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,525,"L1 RFL -2.5 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,511,"R1 RFL -9.5 DB"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,603,484,"L1 RFL 37.0 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,603,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,603,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,603,459,"R1 RFL 18.4 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,603,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,603,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-42",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-42","3-42 SNARE CHAMBER",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
