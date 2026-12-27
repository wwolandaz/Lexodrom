#pragma once
// PCM70 · 70-2-51 · 2-51 SMALL PLATE
// Preset definition. Shared DSP code in algorithms/PCM70/plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_plate(Dsp &,uint32_t,int,int);
namespace p70_2_51 {

static constexpr Patch dsp{kernel_PCM70_plate, "PCM70/plate", R"DSP(PCM70 · 2-51 SMALL PLATE
33854 Hz · 1 input · 2 outputs · 1947 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Peak detector → envelope → feedback gains

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     491 … 532      502   SIZE 13.4 M             Graph · PlateSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 638      389   PDELAY   8 MS           Graph
   6     497 … 527      522   HC 9.02 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      523   RT LOW   2.6 S          Graph · RoomRT
  11     496 … 527      522   RT MID   2.2 S          Graph · RoomRT
  12     497 … 527      500   XOVER 720 HZ            Controller
  13     496 … 527      525   RT HC 12.3 KHZ          Controller
  14     496 … 527      496   RTL STOP .11 S          Controller
  15     496 … 527      496   RTM STOP .11 S          Controller
  20     462 … 561      520   DIFFUSION 58            Graph · RoomFilter
  21     462 … 561      462   ATTACK  0               Controller
  22     462 … 561      474   DEFINITION 12           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 673      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 673      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 673      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 673      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 673      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 673      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Plate. An input peak detector controls feedback attenuation.
Memory writes · A = 27, B = 0. Delays are in samples.
Output L
├─ tap p[872] · 1 ← A14 · p[960] · sum
│  ├─ tap p[872] · 1 ← ↩ A14
│  ├─ tap p[635] · 112 ← A9 · p[436] · sum
│  │  ├─ tap p[346] · 263 ← A8 · p[398] · sum
│  │  │  ├─ tap p[174] · 130 ← A7 · p[228] · sum
│  │  │  │  ├─ tap p[102] · 52 ← A5 · p[155] · sum
│  │  │  │  │  ├─ tap p[48] · 16 ← see A3
│  │  │  │  │  ├─ tap p[14] · 273 ← see A1
│  │  │  │  │  └─ tap p[102] · 52 ← ↩ A5
│  │  │  │  ├─ tap p[48] · 16 ← A3 · p[83] · sum
│  │  │  │  │  ├─ tap p[14] · 273 ← see A1
│  │  │  │  │  └─ tap p[48] · 16 ← ↩ A3
│  │  │  │  ├─ tap p[14] · 273 ← A1 · p[26]
│  │  │  │  │  └─ input L
│  │  │  │  └─ tap p[174] · 130 ← ↩ A7
│  │  │  ├─ tap p[102] · 52 ← see A5
│  │  │  ├─ tap p[48] · 16 ← see A3
│  │  │  ├─ tap p[14] · 273 ← see A1
│  │  │  ├─ tap p[247] · 950 ← A24 · p[1535] · sum
│  │  │  │  ├─ tap p[1446] · 1047 ← A23 · p[1497] · sum
│  │  │  │  │  ├─ tap p[1358] · 2019 ← see A21
│  │  │  │  │  └─ tap p[1446] · 1047 ← ↩ A23
│  │  │  │  └─ tap p[1358] · 2019 ← A21 · p[1377] · sum
│  │  │  │     ├─ tap p[1287] · 290 ← see A20
│  │  │  │     ├─ tap p[1234] · 805 ← see A26
│  │  │  │     ├─ tap p[1161] · 109 ← see A19
│  │  │  │     ├─ tap p[1088] · 64 ← see A17
│  │  │  │     ├─ tap p[1014] · 19 ← see A15
│  │  │  │     └─ tap p[980] · 273 ← see A1
│  │  │  └─ tap p[346] · 263 ← ↩ A8
│  │  ├─ tap p[174] · 130 ← see A7
│  │  ├─ tap p[102] · 52 ← see A5
│  │  ├─ tap p[48] · 16 ← see A3
│  │  ├─ tap p[14] · 273 ← see A1
│  │  └─ tap p[247] · 950 ← see A24
│  ├─ tap p[671] · 758 ← see A9
│  ├─ tap p[685] · 1406 ← see A9
│  ├─ tap p[696] · 278 ← A12 · p[616] · sum
│  │  ├─ tap p[455] · 1 ← A10 · p[484]
│  │  │  └─ tap p[417] · 1755 ← see A9
│  │  └─ tap p[564] · 551 ← ↩ A12
│  ├─ tap p[707] · 418 ← A13 · p[652] · sum
│  │  ├─ tap p[564] · 551 ← see A12
│  │  └─ tap p[455] · 1 ← see A10
│  ├─ tap p[718] · 1152 ← see A13
│  ├─ tap p[729] · 280 ← A25 · p[1605] · sum
│  │  ├─ tap p[1516] · 1468 ← see A13
│  │  └─ tap p[1555] · 924 ← ↩ A25
│  ├─ tap p[740] · 88 ← A26 · p[1641] · sum
│  │  ├─ tap p[1555] · 924 ← see A25
│  │  └─ tap p[1516] · 1468 ← see A13
│  ├─ tap p[751] · 772 ← see A26
│  ├─ tap p[762] · 392 ← see A21
│  ├─ tap p[773] · 974 ← see A21
│  ├─ tap p[784] · 1629 ← see A21
│  ├─ tap p[795] · 389 ← see A23
│  ├─ tap p[806] · 1002 ← see A23
│  ├─ tap p[817] · 613 ← see A24
│  ├─ tap p[174] · 130 ← see A7
│  ├─ tap p[102] · 52 ← see A5
│  ├─ tap p[48] · 16 ← see A3
│  └─ tap p[14] · 273 ← see A1
├─ tap p[635] · 112 ← see A9
├─ tap p[671] · 758 ← see A9
├─ tap p[685] · 1406 ← see A9
├─ tap p[696] · 278 ← see A12
├─ tap p[707] · 418 ← see A13
├─ tap p[718] · 1152 ← see A13
├─ tap p[729] · 280 ← see A25
├─ tap p[740] · 88 ← see A26
├─ tap p[751] · 772 ← see A26
├─ tap p[762] · 392 ← see A21
├─ tap p[773] · 974 ← see A21
├─ tap p[784] · 1629 ← see A21
├─ tap p[795] · 389 ← see A23
├─ tap p[806] · 1002 ← see A23
├─ tap p[817] · 613 ← see A24
├─ tap p[174] · 130 ← see A7
├─ tap p[102] · 52 ← see A5
├─ tap p[48] · 16 ← see A3
└─ tap p[14] · 273 ← see A1
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1843] · 1 ← A27 · p[1931] · sum
   │  ├─ tap p[1843] · 1 ← ↩ A27
   │  ├─ tap p[1625] · 459 ← see A9
   │  ├─ tap p[1661] · 1029 ← see A9
   │  ├─ tap p[1674] · 1713 ← see A9
   │  ├─ tap p[1684] · 72 ← see A13
   │  ├─ tap p[1694] · 796 ← see A13
   │  ├─ tap p[1704] · 1444 ← see A13
   │  ├─ tap p[1714] · 701 ← see A25
   │  ├─ tap p[1724] · 454 ← see A26
   │  ├─ tap p[1734] · 238 ← A20 · p[1339] · sum
   │  │  ├─ tap p[1234] · 805 ← see A26
   │  │  ├─ tap p[1161] · 109 ← A19 · p[1215] · sum
   │  │  │  ├─ tap p[1088] · 64 ← A17 · p[1142] · sum
   │  │  │  │  ├─ tap p[1014] · 19 ← see A15
   │  │  │  │  ├─ tap p[980] · 273 ← see A1
   │  │  │  │  └─ tap p[1088] · 64 ← ↩ A17
   │  │  │  ├─ tap p[1014] · 19 ← A15 · p[1069] · sum
   │  │  │  │  ├─ tap p[980] · 273 ← see A1
   │  │  │  │  └─ tap p[1014] · 19 ← ↩ A15
   │  │  │  ├─ tap p[980] · 273 ← see A1
   │  │  │  └─ tap p[1161] · 109 ← ↩ A19
   │  │  ├─ tap p[1088] · 64 ← see A17
   │  │  ├─ tap p[1014] · 19 ← see A15
   │  │  ├─ tap p[980] · 273 ← see A1
   │  │  └─ tap p[1287] · 290 ← ↩ A20
   │  ├─ tap p[1744] · 729 ← see A21
   │  ├─ tap p[1754] · 1387 ← see A21
   │  ├─ tap p[1764] · 1997 ← see A21
   │  ├─ tap p[1774] · 655 ← see A23
   │  ├─ tap p[1784] · 250 ← see A24
   │  ├─ tap p[1794] · 934 ← see A24
   │  ├─ tap p[1161] · 109 ← see A19
   │  ├─ tap p[1088] · 64 ← see A17
   │  ├─ tap p[1014] · 19 ← see A15
   │  └─ tap p[980] · 273 ← see A1
   ├─ tap p[1625] · 459 ← see A9
   ├─ tap p[1661] · 1029 ← see A9
   ├─ tap p[1674] · 1713 ← see A9
   ├─ tap p[1684] · 72 ← see A13
   ├─ tap p[1694] · 796 ← see A13
   ├─ tap p[1704] · 1444 ← see A13
   ├─ tap p[1714] · 701 ← see A25
   ├─ tap p[1724] · 454 ← see A26
   ├─ tap p[1734] · 238 ← see A20
   ├─ tap p[1744] · 729 ← see A21
   ├─ tap p[1754] · 1387 ← see A21
   ├─ tap p[1764] · 1997 ← see A21
   ├─ tap p[1774] · 655 ← see A23
   ├─ tap p[1784] · 250 ← see A24
   ├─ tap p[1794] · 934 ← see A24
   ├─ tap p[1161] · 109 ← see A19
   ├─ tap p[1088] · 64 ← see A17
   ├─ tap p[1014] · 19 ← see A15
   └─ tap p[980] · 273 ← see A1
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-51",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={475,557065,{14,21,29,36,43,50,58,65,73,80,88,95},{{368,5,561908,556203},{160,5,561455,560000}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-51",
        {},
        {4,9,2114,5888,5,9},
        {16,16,16,16,16,16,16,16,16,16},10,0,0,plateGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {56115,9,16,16},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {318,11,false,false},
        // Factory duration calculation in controller cycles.
        1821};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,491,532,502,"SIZE 13.4 M"), Graph, PlateSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,638,389,"PDELAY   8 MS"), Graph, Normal, {
        {14, Predelay70, {{389,53311}}},
        {980, Predelay70, {{389,53311}}},
    }},
    {dial(6,497,527,522,"HC 9.02 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,523,"RT LOW   2.6 S"), Graph, RoomRT, {}},
    {dial(11,496,527,522,"RT MID   2.2 S"), Graph, RoomRT, {}},
    {dial(12,497,527,500,"XOVER 720 HZ"), Controller, Normal, {}},
    {dial(13,496,527,525,"RT HC 12.3 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .11 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .11 S"), Controller, Normal, {}},
    {dial(20,462,561,520,"DIFFUSION 58"), Graph, RoomFilter, {}},
    {dial(21,462,561,462,"ATTACK  0"), Controller, Normal, {}},
    {dial(22,462,561,474,"DEFINITION 12"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,673,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,673,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,673,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,673,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,673,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,673,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-51",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-51","2-51 SMALL PLATE",70,33854,1,1947,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
