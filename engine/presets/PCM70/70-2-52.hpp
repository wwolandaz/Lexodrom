#pragma once
// PCM70 · 70-2-52 · 2-52 GATED PLATE
// Preset definition. Shared DSP code in algorithms/PCM70/plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_plate(Dsp &,uint32_t,int,int);
namespace p70_2_52 {

static constexpr Patch dsp{kernel_PCM70_plate, "PCM70/plate", R"DSP(PCM70 · 2-52 GATED PLATE
33854 Hz · 1 input · 2 outputs · 1947 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
├─ Peak detector → envelope → feedback gains
└─ GATE → separate LOW and MID bands → STOP
GATE · levels 30 → 0, position 386, period 167, step 7, groups 5.

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     491 … 532      497   SIZE  9.9 M             Graph · PlateSize70
   4     384 … 639      386   GATE  36 MS             Graph · GateTime
   5     385 … 638      397   PDELAY  24 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      526   RT LOW   5.6 S          Graph · RoomRT
  11     496 … 527      526   RT MID   5.6 S          Graph · RoomRT
  12     497 … 527      499   XOVER 530 HZ            Controller
  13     496 … 527      527   RT HC 15.0 KHZ          Controller
  14     496 … 527      498   RTL STOP .13 S          Controller
  15     496 … 527      496   RTM STOP .08 S          Controller
  20     462 … 561      561   DIFFUSION 99            Graph · RoomFilter
  21     462 … 561      504   ATTACK 42               Controller
  22     462 … 561      462   DEFINITION  0           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Controller
  41     400 … 682      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 682      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 682      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 682      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 682      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 682      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Plate. An input peak detector controls feedback attenuation.
Memory writes · A = 27, B = 0. Delays are in samples.
Output L
├─ tap p[872] · 1 ← A14 · p[960] · sum
│  ├─ tap p[872] · 1 ← ↩ A14
│  ├─ tap p[635] · 82 ← A9 · p[436] · sum
│  │  ├─ tap p[346] · 194 ← A8 · p[398] · sum
│  │  │  ├─ tap p[174] · 96 ← A7 · p[228] · sum
│  │  │  │  ├─ tap p[102] · 38 ← A5 · p[155] · sum
│  │  │  │  │  ├─ tap p[48] · 12 ← see A3
│  │  │  │  │  ├─ tap p[14] · 817 ← see A1
│  │  │  │  │  └─ tap p[102] · 38 ← ↩ A5
│  │  │  │  ├─ tap p[48] · 12 ← A3 · p[83] · sum
│  │  │  │  │  ├─ tap p[14] · 817 ← see A1
│  │  │  │  │  └─ tap p[48] · 12 ← ↩ A3
│  │  │  │  ├─ tap p[14] · 817 ← A1 · p[26]
│  │  │  │  │  └─ input L
│  │  │  │  └─ tap p[174] · 96 ← ↩ A7
│  │  │  ├─ tap p[102] · 38 ← see A5
│  │  │  ├─ tap p[48] · 12 ← see A3
│  │  │  ├─ tap p[14] · 817 ← see A1
│  │  │  ├─ tap p[247] · 704 ← A24 · p[1535] · sum
│  │  │  │  ├─ tap p[1446] · 772 ← A23 · p[1497] · sum
│  │  │  │  │  ├─ tap p[1358] · 1488 ← see A21
│  │  │  │  │  └─ tap p[1446] · 772 ← ↩ A23
│  │  │  │  └─ tap p[1358] · 1488 ← A21 · p[1377] · sum
│  │  │  │     ├─ tap p[1287] · 213 ← see A20
│  │  │  │     ├─ tap p[1234] · 594 ← see A26
│  │  │  │     ├─ tap p[1161] · 80 ← see A19
│  │  │  │     ├─ tap p[1088] · 47 ← see A17
│  │  │  │     ├─ tap p[1014] · 14 ← see A15
│  │  │  │     └─ tap p[980] · 817 ← see A1
│  │  │  └─ tap p[346] · 194 ← ↩ A8
│  │  ├─ tap p[174] · 96 ← see A7
│  │  ├─ tap p[102] · 38 ← see A5
│  │  ├─ tap p[48] · 12 ← see A3
│  │  ├─ tap p[14] · 817 ← see A1
│  │  └─ tap p[247] · 704 ← see A24
│  ├─ tap p[671] · 558 ← see A9
│  ├─ tap p[685] · 1036 ← see A9
│  ├─ tap p[696] · 205 ← A12 · p[616] · sum
│  │  ├─ tap p[455] · 1 ← A10 · p[484]
│  │  │  └─ tap p[417] · 1293 ← see A9
│  │  └─ tap p[564] · 406 ← ↩ A12
│  ├─ tap p[707] · 308 ← A13 · p[652] · sum
│  │  ├─ tap p[564] · 406 ← see A12
│  │  └─ tap p[455] · 1 ← see A10
│  ├─ tap p[718] · 849 ← see A13
│  ├─ tap p[729] · 206 ← A25 · p[1605] · sum
│  │  ├─ tap p[1516] · 1082 ← see A13
│  │  └─ tap p[1555] · 680 ← ↩ A25
│  ├─ tap p[740] · 65 ← A26 · p[1641] · sum
│  │  ├─ tap p[1555] · 680 ← see A25
│  │  └─ tap p[1516] · 1082 ← see A13
│  ├─ tap p[751] · 569 ← see A26
│  ├─ tap p[762] · 289 ← see A21
│  ├─ tap p[773] · 718 ← see A21
│  ├─ tap p[784] · 1201 ← see A21
│  ├─ tap p[795] · 287 ← see A23
│  ├─ tap p[806] · 739 ← see A23
│  ├─ tap p[817] · 452 ← see A24
│  ├─ tap p[174] · 96 ← see A7
│  ├─ tap p[102] · 38 ← see A5
│  ├─ tap p[48] · 12 ← see A3
│  └─ tap p[14] · 817 ← see A1
├─ tap p[635] · 82 ← see A9
├─ tap p[671] · 558 ← see A9
├─ tap p[685] · 1036 ← see A9
├─ tap p[696] · 205 ← see A12
├─ tap p[707] · 308 ← see A13
├─ tap p[718] · 849 ← see A13
├─ tap p[729] · 206 ← see A25
├─ tap p[740] · 65 ← see A26
├─ tap p[751] · 569 ← see A26
├─ tap p[762] · 289 ← see A21
├─ tap p[773] · 718 ← see A21
├─ tap p[784] · 1201 ← see A21
├─ tap p[795] · 287 ← see A23
├─ tap p[806] · 739 ← see A23
├─ tap p[817] · 452 ← see A24
├─ tap p[174] · 96 ← see A7
├─ tap p[102] · 38 ← see A5
├─ tap p[48] · 12 ← see A3
└─ tap p[14] · 817 ← see A1
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1843] · 1 ← A27 · p[1931] · sum
   │  ├─ tap p[1843] · 1 ← ↩ A27
   │  ├─ tap p[1625] · 338 ← see A9
   │  ├─ tap p[1661] · 758 ← see A9
   │  ├─ tap p[1674] · 1262 ← see A9
   │  ├─ tap p[1684] · 53 ← see A13
   │  ├─ tap p[1694] · 586 ← see A13
   │  ├─ tap p[1704] · 1064 ← see A13
   │  ├─ tap p[1714] · 516 ← see A25
   │  ├─ tap p[1724] · 335 ← see A26
   │  ├─ tap p[1734] · 175 ← A20 · p[1339] · sum
   │  │  ├─ tap p[1234] · 594 ← see A26
   │  │  ├─ tap p[1161] · 80 ← A19 · p[1215] · sum
   │  │  │  ├─ tap p[1088] · 47 ← A17 · p[1142] · sum
   │  │  │  │  ├─ tap p[1014] · 14 ← see A15
   │  │  │  │  ├─ tap p[980] · 817 ← see A1
   │  │  │  │  └─ tap p[1088] · 47 ← ↩ A17
   │  │  │  ├─ tap p[1014] · 14 ← A15 · p[1069] · sum
   │  │  │  │  ├─ tap p[980] · 817 ← see A1
   │  │  │  │  └─ tap p[1014] · 14 ← ↩ A15
   │  │  │  ├─ tap p[980] · 817 ← see A1
   │  │  │  └─ tap p[1161] · 80 ← ↩ A19
   │  │  ├─ tap p[1088] · 47 ← see A17
   │  │  ├─ tap p[1014] · 14 ← see A15
   │  │  ├─ tap p[980] · 817 ← see A1
   │  │  └─ tap p[1287] · 213 ← ↩ A20
   │  ├─ tap p[1744] · 537 ← see A21
   │  ├─ tap p[1754] · 1022 ← see A21
   │  ├─ tap p[1764] · 1472 ← see A21
   │  ├─ tap p[1774] · 483 ← see A23
   │  ├─ tap p[1784] · 184 ← see A24
   │  ├─ tap p[1794] · 688 ← see A24
   │  ├─ tap p[1161] · 80 ← see A19
   │  ├─ tap p[1088] · 47 ← see A17
   │  ├─ tap p[1014] · 14 ← see A15
   │  └─ tap p[980] · 817 ← see A1
   ├─ tap p[1625] · 338 ← see A9
   ├─ tap p[1661] · 758 ← see A9
   ├─ tap p[1674] · 1262 ← see A9
   ├─ tap p[1684] · 53 ← see A13
   ├─ tap p[1694] · 586 ← see A13
   ├─ tap p[1704] · 1064 ← see A13
   ├─ tap p[1714] · 516 ← see A25
   ├─ tap p[1724] · 335 ← see A26
   ├─ tap p[1734] · 175 ← see A20
   ├─ tap p[1744] · 537 ← see A21
   ├─ tap p[1754] · 1022 ← see A21
   ├─ tap p[1764] · 1472 ← see A21
   ├─ tap p[1774] · 483 ← see A23
   ├─ tap p[1784] · 184 ← see A24
   ├─ tap p[1794] · 688 ← see A24
   ├─ tap p[1161] · 80 ← see A19
   ├─ tap p[1088] · 47 ← see A17
   ├─ tap p[1014] · 14 ← see A15
   └─ tap p[980] · 817 ← see A1
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-52",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Gain when signal is high, gain on release, hold position, period, lane spacing.
static constexpr GateSpec gate={30,0,386,167,7,5,{
    {258,259,263,264,269,270,275,276,282,292},
    {524,525,529,530,535,536,541,542,548,555},
    {1245,1246,1250,1251,1256,1257,1262,1263,1269,1278},
    {1369,1370,1374,1375,1379,1380,1385,1386,1392,1402},
    {1527,1528,1532,1533,1538,1539,1544,1545,1551,1562},
}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={462,557332,{14,21,29,36,43,50,58,65,73,80,88,95},{{400,2,563229,557559},{256,2,564404,557831},{224,2,562642,555932},{176,2,563523,557831},{224,2,562642,555932},{256,2,564404,557831},{224,2,563376,557559},{256,2,564404,557831},{304,2,561908,554305,200},{480,2,562642,560276}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-52",
        {},
        {4,7,829,5888,1,7},
        {16,16,16,16,16,16,16,16,16,16},10,0,0,plateGains,&service,&gate,
        // RT MID scale Q8, short decay period and two feedback limits.
        {40742,7,16,16}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,491,532,497,"SIZE  9.9 M"), Graph, PlateSize70, {}},
    {dial(4,384,639,386,"GATE  36 MS"), Graph, GateTime, {}},
    {dial(5,385,638,397,"PDELAY  24 MS"), Graph, Normal, {
        {14, Predelay70, {{397,55414}}},
        {980, Predelay70, {{397,55414}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,526,"RT LOW   5.6 S"), Graph, RoomRT, {}},
    {dial(11,496,527,526,"RT MID   5.6 S"), Graph, RoomRT, {}},
    {dial(12,497,527,499,"XOVER 530 HZ"), Controller, Normal, {}},
    {dial(13,496,527,527,"RT HC 15.0 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,498,"RTL STOP .13 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .08 S"), Controller, Normal, {}},
    {dial(20,462,561,561,"DIFFUSION 99"), Graph, RoomFilter, {}},
    {dial(21,462,561,504,"ATTACK 42"), Controller, Normal, {}},
    {dial(22,462,561,462,"DEFINITION  0"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Controller, Normal, {}},
    {dial(41,400,682,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,682,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,682,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,682,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,682,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,682,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-52",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-52","2-52 GATED PLATE",70,33854,1,1947,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
