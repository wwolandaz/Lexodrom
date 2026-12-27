#pragma once
// PCM70 · 70-2-42 · 2-42 TILED ROOM
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_2_42 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 2-42 TILED ROOM
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Peak detector → envelope → feedback gains

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      497   SIZE  8.5 M             Graph · ChamberSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 638      387   PDELAY   4 MS           Graph
   6     497 … 527      523   HC 10.0 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      519   RT LOW   .78 S          Graph · RoomRT
  11     496 … 527      517   RT MID   .62 S          Graph · RoomRT
  12     497 … 527      511   XOVER 3.41 KHZ          Controller
  13     496 … 527      522   RT HC 9.02 KHZ          Controller
  14     496 … 527      496   RTL STOP .06 S          Controller
  15     496 … 527      496   RTM STOP .06 S          Controller
  20     462 … 561      497   DIFFUSION 35            Graph · RoomFilter
  21     462 … 561      462   ATTACK  0               Controller
  22     462 … 561      513   DEFINITION 51           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      522   L1 RFL -4.0 DB          Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      522   R1 RFL -4.0 DB          Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 680      414   L1 RFL 1.27 MS          Graph · ReflectTime70
  42     400 … 680      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 680      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 680      425   R1 RFL 3.64 MS          Graph · ReflectTime70
  45     400 … 680      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 680      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Chamber. The envelope and DECAY OPT setting determine the feedback coefficients.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap p[912] · 1 ← A13 · p[1008] · sum
│  ├─ tap p[912] · 1 ← ↩ A13
│  ├─ tap p[673] · 38 ← A6 · p[362] · sum
│  │  ├─ tap p[272] · 193 ← A5 · p[324] · sum
│  │  │  ├─ tap p[100] · 111 ← A4 · p[154] · sum
│  │  │  │  ├─ tap p[118] · 2 ← A3 · p[139] · sum
│  │  │  │  │  ├─ tap p[48] · 67 ← see A2
│  │  │  │  │  └─ tap p[14] · 137 ← see A1
│  │  │  │  └─ tap p[100] · 111 ← ↩ A4
│  │  │  ├─ tap p[118] · 2 ← see A3
│  │  │  ├─ tap p[173] · 633 ← A23 · p[1629] · sum
│  │  │  │  ├─ tap p[1543] · 642 ← A22 · p[1593] · sum
│  │  │  │  │  ├─ tap p[1505] · 936 ← see A21
│  │  │  │  │  └─ tap p[1543] · 642 ← ↩ A22
│  │  │  │  └─ tap p[1505] · 936 ← A21 · p[1524] · sum
│  │  │  │     ├─ tap p[1431] · 338 ← see A20
│  │  │  │     └─ tap p[1393] · 1283 ← see A19
│  │  │  └─ tap p[272] · 193 ← ↩ A5
│  │  ├─ tap p[100] · 111 ← see A4
│  │  ├─ tap p[118] · 2 ← see A3
│  │  └─ tap p[173] · 633 ← see A23
│  ├─ tap p[709] · 491 ← see A6
│  ├─ tap p[723] · 923 ← see A6
│  ├─ tap p[734] · 327 ← A9 · p[542] · sum
│  │  ├─ tap p[381] · 1 ← A7 · p[410] · sum
│  │  │  ├─ tap p[343] · 1082 ← see A6
│  │  │  └─ tap p[381] · 1 ← ↩ A7
│  │  ├─ tap p[429] · 1 ← A8 · p[478] · sum
│  │  │  ├─ tap p[381] · 1 ← see A7
│  │  │  └─ tap p[429] · 1 ← ↩ A8
│  │  └─ tap p[490] · 342 ← ↩ A9
│  ├─ tap p[745] · 582 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 342 ← see A9
│  │  ├─ tap p[381] · 1 ← see A7
│  │  └─ tap p[429] · 1 ← see A8
│  ├─ tap p[756] · 91 ← A11 · p[654] · sum
│  │  ├─ tap p[561] · 933 ← see A10
│  │  └─ tap p[599] · 427 ← ↩ A11
│  ├─ tap p[767] · 263 ← A12 · p[690] · sum
│  │  ├─ tap p[599] · 427 ← see A11
│  │  └─ tap p[561] · 933 ← see A10
│  ├─ tap p[778] · 100 ← A18 · p[1374] · sum
│  │  ├─ tap p[1199] · 665 ← see A12
│  │  ├─ tap p[1125] · 93 ← A16 · p[1180] · sum
│  │  │  ├─ tap p[1144] · 1 ← A15 · p[1165] · sum
│  │  │  │  ├─ tap p[1051] · 59 ← A14 · p[1106] · sum
│  │  │  │  │  ├─ tap p[1017] · 137 ← see A1
│  │  │  │  │  └─ tap p[1051] · 59 ← ↩ A14
│  │  │  │  └─ tap p[1017] · 137 ← A1 · p[26]
│  │  │  │     └─ input L
│  │  │  └─ tap p[1125] · 93 ← ↩ A16
│  │  ├─ tap p[1144] · 1 ← see A15
│  │  ├─ tap p[1309] · 1 ← A17 · p[1339] · sum
│  │  │  ├─ tap p[1199] · 665 ← see A12
│  │  │  ├─ tap p[1125] · 93 ← see A16
│  │  │  ├─ tap p[1144] · 1 ← see A15
│  │  │  └─ tap p[1309] · 1 ← ↩ A17
│  │  └─ tap p[1323] · 175 ← ↩ A18
│  ├─ tap p[789] · 443 ← A19 · p[1412] · sum
│  │  ├─ tap p[1323] · 175 ← see A18
│  │  ├─ tap p[1199] · 665 ← see A12
│  │  ├─ tap p[1125] · 93 ← see A16
│  │  ├─ tap p[1144] · 1 ← see A15
│  │  └─ tap p[1309] · 1 ← see A17
│  ├─ tap p[800] · 974 ← see A19
│  ├─ tap p[811] · 114 ← A20 · p[1486] · sum
│  │  ├─ tap p[1393] · 1283 ← see A19
│  │  └─ tap p[1431] · 338 ← ↩ A20
│  ├─ tap p[822] · 301 ← see A21
│  ├─ tap p[833] · 840 ← see A21
│  ├─ tap p[844] · 364 ← see A22
│  ├─ tap p[855] · 265 ← see A23
│  ├─ tap p[866] · 44 ← see A1
│  ├─ tap p[100] · 111 ← see A4
│  └─ tap p[118] · 2 ← see A3
├─ tap p[673] · 38 ← see A6
├─ tap p[709] · 491 ← see A6
├─ tap p[723] · 923 ← see A6
├─ tap p[734] · 327 ← see A9
├─ tap p[745] · 582 ← see A10
├─ tap p[756] · 91 ← see A11
├─ tap p[767] · 263 ← see A12
├─ tap p[778] · 100 ← see A18
├─ tap p[789] · 443 ← see A19
├─ tap p[800] · 974 ← see A19
├─ tap p[811] · 114 ← see A20
├─ tap p[822] · 301 ← see A21
├─ tap p[833] · 840 ← see A21
├─ tap p[844] · 364 ← see A22
├─ tap p[855] · 265 ← see A23
├─ tap p[866] · 44 ← see A1
├─ tap p[100] · 111 ← see A4
└─ tap p[118] · 2 ← see A3
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1830] · 1 ← A24 · p[1911] · sum
   │  ├─ tap p[1830] · 1 ← ↩ A24
   │  ├─ tap p[1613] · 311 ← see A6
   │  ├─ tap p[1649] · 708 ← see A6
   │  ├─ tap p[1662] · 97 ← see A9
   │  ├─ tap p[1672] · 216 ← see A10
   │  ├─ tap p[1682] · 907 ← see A10
   │  ├─ tap p[1692] · 406 ← see A11
   │  ├─ tap p[1702] · 531 ← see A12
   │  ├─ tap p[1712] · 132 ← see A19
   │  ├─ tap p[1722] · 675 ← see A19
   │  ├─ tap p[1732] · 1241 ← see A19
   │  ├─ tap p[1742] · 43 ← see A21
   │  ├─ tap p[1752] · 582 ← see A21
   │  ├─ tap p[1762] · 115 ← see A22
   │  ├─ tap p[1772] · 0 ← see A23
   │  ├─ tap p[1782] · 486 ← see A23
   │  ├─ tap p[1792] · 124 ← see A1
   │  ├─ tap p[1125] · 93 ← see A16
   │  └─ tap p[1144] · 1 ← see A15
   ├─ tap p[1613] · 311 ← see A6
   ├─ tap p[1649] · 708 ← see A6
   ├─ tap p[1662] · 97 ← see A9
   ├─ tap p[1672] · 216 ← see A10
   ├─ tap p[1682] · 907 ← see A10
   ├─ tap p[1692] · 406 ← see A11
   ├─ tap p[1702] · 531 ← see A12
   ├─ tap p[1712] · 132 ← see A19
   ├─ tap p[1722] · 675 ← see A19
   ├─ tap p[1732] · 1241 ← see A19
   ├─ tap p[1742] · 43 ← see A21
   ├─ tap p[1752] · 582 ← see A21
   ├─ tap p[1762] · 115 ← see A22
   ├─ tap p[1772] · 0 ← see A23
   ├─ tap p[1782] · 486 ← see A23
   ├─ tap p[1792] · 124 ← see A1
   ├─ tap p[1125] · 93 ← see A16
   └─ tap p[1144] · 1 ← see A15
Branch A2 · p[81]
├─ tap p[14] · 137 ← see A1
└─ tap p[48] · 67 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-42",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={156,554496,{14,21,35,42,50,57,71,78,92,99,107,114},{{32,2,563817,557559,16},{544,1,563523,556414}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-42",
        {},
        {4,2,7281,5888,2,2},
        {16,16,11,11,11,11,16,16,11,11,11,11},12,0,0,roomGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {29466,2,16,11},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {513,50,false,false},
        // Factory duration calculation in controller cycles.
        1763};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,497,"SIZE  8.5 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,638,387,"PDELAY   4 MS"), Graph, Normal, {
        {14, Predelay70, {{387,55128}}},
        {1017, Predelay70, {{387,55128}}},
    }},
    {dial(6,497,527,523,"HC 10.0 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,519,"RT LOW   .78 S"), Graph, RoomRT, {}},
    {dial(11,496,527,517,"RT MID   .62 S"), Graph, RoomRT, {}},
    {dial(12,497,527,511,"XOVER 3.41 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,522,"RT HC 9.02 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .06 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .06 S"), Controller, Normal, {}},
    {dial(20,462,561,497,"DIFFUSION 35"), Graph, RoomFilter, {}},
    {dial(21,462,561,462,"ATTACK  0"), Controller, Normal, {}},
    {dial(22,462,561,513,"DEFINITION 51"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,522,"L1 RFL -4.0 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,522,"R1 RFL -4.0 DB"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,680,414,"L1 RFL 1.27 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,680,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,680,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,680,425,"R1 RFL 3.64 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,680,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,680,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-42",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-42","2-42 TILED ROOM",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
