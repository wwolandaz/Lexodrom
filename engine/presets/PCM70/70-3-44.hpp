#pragma once
// PCM70 · 70-3-44 · 3-44 MEDIUM ROOM
// Preset definition. Shared DSP code in algorithms/PCM70/chamber.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_chamber(Dsp &,uint32_t,int,int);
namespace p70_3_44 {

static constexpr Patch dsp{kernel_PCM70_chamber, "PCM70/chamber", R"DSP(PCM70 · 3-44 MEDIUM ROOM
33854 Hz · 1 input · 2 outputs · 1945 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Peak detector → envelope → feedback gains

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      552   FX ADJ + 1 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     493 … 531      506   SIZE 14.9 M             Graph · ChamberSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 631      385   PDELAY   0 MS           Graph
   6     497 … 527      519   HC 6.83 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      519   RT LOW   1.3 S          Graph · RoomRT
  11     496 … 527      515   RT MID   .84 S          Graph · RoomRT
  12     497 … 527      510   XOVER 3.10 KHZ          Controller
  13     496 … 527      514   RT HC 4.45 KHZ          Controller
  14     496 … 527      518   RTL STOP 1.1 S          Controller
  15     496 … 527      518   RTM STOP 1.1 S          Controller
  20     462 … 561      561   DIFFUSION 99            Graph · RoomFilter
  21     462 … 561      462   ATTACK  0               Controller
  22     462 … 561      479   DEFINITION 17           Controller
  30     477 … 547      492   LVL MST  - 20           Graph
  31     495 … 530      510   L1 RFL -10 DB           Graph · ReflectLevel70
  32     495 … 530      505   L2 RFL -15 DB           Graph · ReflectLevel70
  33     495 … 530      475   L3 RFL<OFF              Graph · ReflectLevel70
  34     495 … 530      510   R1 RFL -10 DB           Graph · ReflectLevel70
  35     495 … 530      503   R2 RFL -17 DB           Graph · ReflectLevel70
  36     495 … 530      475   R3 RFL<OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 659      452   L1 RFL 14.5 MS          Graph · ReflectTime70
  42     400 … 659      557   L2 RFL 118 MS           Graph · ReflectTime70
  43     400 … 659      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 659      462   R1 RFL 20.4 MS          Graph · ReflectTime70
  45     400 … 659      551   R2 RFL 106 MS           Graph · ReflectTime70
  46     400 … 659      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Chamber. The envelope and DECAY OPT setting determine the feedback coefficients.
Memory writes · A = 24, B = 0. Delays are in samples.
Output L
├─ tap p[912] · 1 ← A13 · p[1008] · sum
│  ├─ tap p[912] · 1 ← ↩ A13
│  ├─ tap p[673] · 66 ← A6 · p[362] · sum
│  │  ├─ tap p[272] · 338 ← A5 · p[324] · sum
│  │  │  ├─ tap p[100] · 195 ← A4 · p[154] · sum
│  │  │  │  ├─ tap p[118] · 2 ← A3 · p[139] · sum
│  │  │  │  │  ├─ tap p[48] · 118 ← see A2
│  │  │  │  │  └─ tap p[14] · 1 ← see A1
│  │  │  │  └─ tap p[100] · 195 ← ↩ A4
│  │  │  ├─ tap p[118] · 2 ← see A3
│  │  │  ├─ tap p[173] · 1108 ← A23 · p[1629] · sum
│  │  │  │  ├─ tap p[1543] · 1123 ← A22 · p[1593] · sum
│  │  │  │  │  ├─ tap p[1505] · 1638 ← see A21
│  │  │  │  │  └─ tap p[1543] · 1123 ← ↩ A22
│  │  │  │  └─ tap p[1505] · 1638 ← A21 · p[1524] · sum
│  │  │  │     ├─ tap p[1431] · 591 ← see A20
│  │  │  │     └─ tap p[1393] · 2245 ← see A19
│  │  │  └─ tap p[272] · 338 ← ↩ A5
│  │  ├─ tap p[100] · 195 ← see A4
│  │  ├─ tap p[118] · 2 ← see A3
│  │  └─ tap p[173] · 1108 ← see A23
│  ├─ tap p[709] · 859 ← see A6
│  ├─ tap p[723] · 1615 ← see A6
│  ├─ tap p[734] · 572 ← A9 · p[542] · sum
│  │  ├─ tap p[381] · 1 ← A7 · p[410] · sum
│  │  │  ├─ tap p[343] · 1893 ← see A6
│  │  │  └─ tap p[381] · 1 ← ↩ A7
│  │  ├─ tap p[429] · 1 ← A8 · p[478] · sum
│  │  │  ├─ tap p[381] · 1 ← see A7
│  │  │  └─ tap p[429] · 1 ← ↩ A8
│  │  └─ tap p[490] · 598 ← ↩ A9
│  ├─ tap p[745] · 1019 ← A10 · p[580] · sum
│  │  ├─ tap p[490] · 598 ← see A9
│  │  ├─ tap p[381] · 1 ← see A7
│  │  └─ tap p[429] · 1 ← see A8
│  ├─ tap p[756] · 160 ← A11 · p[654] · sum
│  │  ├─ tap p[561] · 1633 ← see A10
│  │  └─ tap p[599] · 748 ← ↩ A11
│  ├─ tap p[767] · 460 ← A12 · p[690] · sum
│  │  ├─ tap p[599] · 748 ← see A11
│  │  └─ tap p[561] · 1633 ← see A10
│  ├─ tap p[778] · 176 ← A18 · p[1374] · sum
│  │  ├─ tap p[1199] · 1163 ← see A12
│  │  ├─ tap p[1125] · 163 ← A16 · p[1180] · sum
│  │  │  ├─ tap p[1144] · 2 ← A15 · p[1165] · sum
│  │  │  │  ├─ tap p[1051] · 103 ← A14 · p[1106] · sum
│  │  │  │  │  ├─ tap p[1017] · 1 ← see A1
│  │  │  │  │  └─ tap p[1051] · 103 ← ↩ A14
│  │  │  │  └─ tap p[1017] · 1 ← A1 · p[26]
│  │  │  │     └─ input L
│  │  │  └─ tap p[1125] · 163 ← ↩ A16
│  │  ├─ tap p[1144] · 2 ← see A15
│  │  ├─ tap p[1309] · 1 ← A17 · p[1339] · sum
│  │  │  ├─ tap p[1199] · 1163 ← see A12
│  │  │  ├─ tap p[1125] · 163 ← see A16
│  │  │  ├─ tap p[1144] · 2 ← see A15
│  │  │  └─ tap p[1309] · 1 ← ↩ A17
│  │  └─ tap p[1323] · 307 ← ↩ A18
│  ├─ tap p[789] · 775 ← A19 · p[1412] · sum
│  │  ├─ tap p[1323] · 307 ← see A18
│  │  ├─ tap p[1199] · 1163 ← see A12
│  │  ├─ tap p[1125] · 163 ← see A16
│  │  ├─ tap p[1144] · 2 ← see A15
│  │  └─ tap p[1309] · 1 ← see A17
│  ├─ tap p[800] · 1704 ← see A19
│  ├─ tap p[811] · 200 ← A20 · p[1486] · sum
│  │  ├─ tap p[1393] · 2245 ← see A19
│  │  └─ tap p[1431] · 591 ← ↩ A20
│  ├─ tap p[822] · 527 ← see A21
│  ├─ tap p[833] · 1470 ← see A21
│  ├─ tap p[844] · 638 ← see A22
│  ├─ tap p[855] · 465 ← see A23
│  ├─ tap p[866] · 494 ← see A1
│  ├─ tap p[877] · 3996 ← see A1
│  ├─ tap p[100] · 195 ← see A4
│  └─ tap p[118] · 2 ← see A3
├─ tap p[673] · 66 ← see A6
├─ tap p[709] · 859 ← see A6
├─ tap p[723] · 1615 ← see A6
├─ tap p[734] · 572 ← see A9
├─ tap p[745] · 1019 ← see A10
├─ tap p[756] · 160 ← see A11
├─ tap p[767] · 460 ← see A12
├─ tap p[778] · 176 ← see A18
├─ tap p[789] · 775 ← see A19
├─ tap p[800] · 1704 ← see A19
├─ tap p[811] · 200 ← see A20
├─ tap p[822] · 527 ← see A21
├─ tap p[833] · 1470 ← see A21
├─ tap p[844] · 638 ← see A22
├─ tap p[855] · 465 ← see A23
├─ tap p[866] · 494 ← see A1
├─ tap p[877] · 3996 ← see A1
├─ tap p[100] · 195 ← see A4
└─ tap p[118] · 2 ← see A3
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1830] · 1 ← A24 · p[1911] · sum
   │  ├─ tap p[1830] · 1 ← ↩ A24
   │  ├─ tap p[1613] · 544 ← see A6
   │  ├─ tap p[1649] · 1239 ← see A6
   │  ├─ tap p[1662] · 170 ← see A9
   │  ├─ tap p[1672] · 378 ← see A10
   │  ├─ tap p[1682] · 1588 ← see A10
   │  ├─ tap p[1692] · 711 ← see A11
   │  ├─ tap p[1702] · 929 ← see A12
   │  ├─ tap p[1712] · 231 ← see A19
   │  ├─ tap p[1722] · 1181 ← see A19
   │  ├─ tap p[1732] · 2171 ← see A19
   │  ├─ tap p[1742] · 76 ← see A21
   │  ├─ tap p[1752] · 1018 ← see A21
   │  ├─ tap p[1762] · 202 ← see A22
   │  ├─ tap p[1772] · 0 ← see A23
   │  ├─ tap p[1782] · 851 ← see A23
   │  ├─ tap p[1792] · 694 ← see A1
   │  ├─ tap p[1802] · 3589 ← see A1
   │  ├─ tap p[1125] · 163 ← see A16
   │  └─ tap p[1144] · 2 ← see A15
   ├─ tap p[1613] · 544 ← see A6
   ├─ tap p[1649] · 1239 ← see A6
   ├─ tap p[1662] · 170 ← see A9
   ├─ tap p[1672] · 378 ← see A10
   ├─ tap p[1682] · 1588 ← see A10
   ├─ tap p[1692] · 711 ← see A11
   ├─ tap p[1702] · 929 ← see A12
   ├─ tap p[1712] · 231 ← see A19
   ├─ tap p[1722] · 1181 ← see A19
   ├─ tap p[1732] · 2171 ← see A19
   ├─ tap p[1742] · 76 ← see A21
   ├─ tap p[1752] · 1018 ← see A21
   ├─ tap p[1762] · 202 ← see A22
   ├─ tap p[1772] · 0 ← see A23
   ├─ tap p[1782] · 851 ← see A23
   ├─ tap p[1792] · 694 ← see A1
   ├─ tap p[1802] · 3589 ← see A1
   ├─ tap p[1125] · 163 ← see A16
   └─ tap p[1144] · 2 ← see A15
Branch A2 · p[81]
├─ tap p[14] · 1 ← see A1
└─ tap p[48] · 118 ← ↩ A2
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-44",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={92,564344,{14,21,36,44,53,60,74,82,97,104,113,120},{{512,3,561028,558644},{48,1,563523,557559,56}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-44",
        {},
        {6,3,5461,5888,1,3},
        {16,16,14,14,14,14,16,16,14,14,14,14},12,0,0,roomGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {50481,3,16,16},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {499,55,false,false},
        // Factory duration calculation in controller cycles.
        1767};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,552,"FX ADJ + 1 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,493,531,506,"SIZE 14.9 M"), Graph, ChamberSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,631,385,"PDELAY   0 MS"), Graph, Normal, {
        {14, Predelay70, {{385,49525}}},
        {1017, Predelay70, {{385,49525}}},
    }},
    {dial(6,497,527,519,"HC 6.83 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,519,"RT LOW   1.3 S"), Graph, RoomRT, {}},
    {dial(11,496,527,515,"RT MID   .84 S"), Graph, RoomRT, {}},
    {dial(12,497,527,510,"XOVER 3.10 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,514,"RT HC 4.45 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,518,"RTL STOP 1.1 S"), Controller, Normal, {}},
    {dial(15,496,527,518,"RTM STOP 1.1 S"), Controller, Normal, {}},
    {dial(20,462,561,561,"DIFFUSION 99"), Graph, RoomFilter, {}},
    {dial(21,462,561,462,"ATTACK  0"), Controller, Normal, {}},
    {dial(22,462,561,479,"DEFINITION 17"), Controller, Normal, {}},
    {dial(30,477,547,492,"LVL MST  - 20"), Graph, Normal, {}},
    {dial(31,495,530,510,"L1 RFL -10 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,505,"L2 RFL -15 DB"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,475,"L3 RFL<OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,510,"R1 RFL -10 DB"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,503,"R2 RFL -17 DB"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,475,"R3 RFL<OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,659,452,"L1 RFL 14.5 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,659,557,"L2 RFL 118 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,659,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,659,462,"R1 RFL 20.4 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,659,551,"R2 RFL 106 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,659,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-44",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-44","3-44 MEDIUM ROOM",70,33854,1,1945,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_chamber, factory::layoutPCM70_chamberChamberDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
