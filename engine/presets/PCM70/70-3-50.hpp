#pragma once
// PCM70 · 70-3-50 · 3-50 VOX PLATE
// Preset definition. Shared DSP code in algorithms/PCM70/plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_plate(Dsp &,uint32_t,int,int);
namespace p70_3_50 {

static constexpr Patch dsp{kernel_PCM70_plate, "PCM70/plate", R"DSP(PCM70 · 3-50 VOX PLATE
33854 Hz · 1 input · 2 outputs · 1947 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Peak detector → envelope → feedback gains

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      553   FX ADJ + 2 DB           Graph · Trim
   2     448 … 575      458   SOFT KNOB  10           Graph · SoftKnob70 → RT LOW, RT MID
   3     491 … 532      520   SIZE 26.2 M             Graph · PlateSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 550      388   PDELAY   6 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     486 … 517      509   RT LOW   2.9 S          Graph · RoomRT
  11     486 … 517      507   RT MID   2.3 S          Graph · RoomRT
  12     497 … 527      504   XOVER 1.55 KHZ          Controller
  13     496 … 527      521   RT HC 8.19 KHZ          Controller
  14     496 … 527      496   RTL STOP .22 S          Controller
  15     496 … 527      496   RTM STOP .22 S          Controller
  20     462 … 561      544   DIFFUSION 82            Graph · RoomFilter
  21     462 … 561      506   ATTACK 44               Controller
  22     462 … 561      504   DEFINITION 42           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 631      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 631      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 631      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 631      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 631      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 631      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Plate. An input peak detector controls feedback attenuation.
Memory writes · A = 27, B = 0. Delays are in samples.
Output L
├─ tap p[872] · 1 ← A14 · p[960] · sum
│  ├─ tap p[872] · 1 ← ↩ A14
│  ├─ tap p[635] · 217 ← A9 · p[436] · sum
│  │  ├─ tap p[346] · 513 ← A8 · p[398] · sum
│  │  │  ├─ tap p[174] · 255 ← A7 · p[228] · sum
│  │  │  │  ├─ tap p[102] · 101 ← A5 · p[155] · sum
│  │  │  │  │  ├─ tap p[48] · 32 ← see A3
│  │  │  │  │  ├─ tap p[14] · 205 ← see A1
│  │  │  │  │  └─ tap p[102] · 101 ← ↩ A5
│  │  │  │  ├─ tap p[48] · 32 ← A3 · p[83] · sum
│  │  │  │  │  ├─ tap p[14] · 205 ← see A1
│  │  │  │  │  └─ tap p[48] · 32 ← ↩ A3
│  │  │  │  ├─ tap p[14] · 205 ← A1 · p[26]
│  │  │  │  │  └─ input L
│  │  │  │  └─ tap p[174] · 255 ← ↩ A7
│  │  │  ├─ tap p[102] · 101 ← see A5
│  │  │  ├─ tap p[48] · 32 ← see A3
│  │  │  ├─ tap p[14] · 205 ← see A1
│  │  │  ├─ tap p[247] · 1833 ← A24 · p[1535] · sum
│  │  │  │  ├─ tap p[1446] · 2040 ← A23 · p[1497] · sum
│  │  │  │  │  ├─ tap p[1358] · 3932 ← see A21
│  │  │  │  │  ├─ tap p[1432] · 1 ← see A22
│  │  │  │  │  └─ tap p[1446] · 2040 ← ↩ A23
│  │  │  │  ├─ tap p[1358] · 3932 ← A21 · p[1377] · sum
│  │  │  │  │  ├─ tap p[1287] · 564 ← see A20
│  │  │  │  │  ├─ tap p[1234] · 1568 ← see A26
│  │  │  │  │  ├─ tap p[1161] · 213 ← see A19
│  │  │  │  │  ├─ tap p[1088] · 125 ← see A17
│  │  │  │  │  ├─ tap p[1014] · 37 ← see A15
│  │  │  │  │  └─ tap p[980] · 205 ← see A1
│  │  │  │  └─ tap p[1432] · 1 ← A22 · p[1462] · sum
│  │  │  │     ├─ tap p[1358] · 3932 ← see A21
│  │  │  │     └─ tap p[1432] · 1 ← ↩ A22
│  │  │  └─ tap p[346] · 513 ← ↩ A8
│  │  ├─ tap p[174] · 255 ← see A7
│  │  ├─ tap p[102] · 101 ← see A5
│  │  ├─ tap p[48] · 32 ← see A3
│  │  ├─ tap p[14] · 205 ← see A1
│  │  └─ tap p[247] · 1833 ← see A24
│  ├─ tap p[671] · 1475 ← see A9
│  ├─ tap p[685] · 2738 ← see A9
│  ├─ tap p[696] · 541 ← A12 · p[616] · sum
│  │  ├─ tap p[455] · 1 ← A10 · p[484] · sum
│  │  │  ├─ tap p[417] · 3418 ← see A9
│  │  │  └─ tap p[455] · 1 ← ↩ A10
│  │  ├─ tap p[503] · 1 ← A11 · p[552] · sum
│  │  │  ├─ tap p[455] · 1 ← see A10
│  │  │  └─ tap p[503] · 1 ← ↩ A11
│  │  └─ tap p[564] · 1073 ← ↩ A12
│  ├─ tap p[707] · 814 ← A13 · p[652] · sum
│  │  ├─ tap p[564] · 1073 ← see A12
│  │  ├─ tap p[455] · 1 ← see A10
│  │  └─ tap p[503] · 1 ← see A11
│  ├─ tap p[718] · 2243 ← see A13
│  ├─ tap p[729] · 546 ← A25 · p[1605] · sum
│  │  ├─ tap p[1516] · 2858 ← see A13
│  │  └─ tap p[1555] · 1799 ← ↩ A25
│  ├─ tap p[740] · 171 ← A26 · p[1641] · sum
│  │  ├─ tap p[1555] · 1799 ← see A25
│  │  └─ tap p[1516] · 2858 ← see A13
│  ├─ tap p[751] · 1503 ← see A26
│  ├─ tap p[762] · 763 ← see A21
│  ├─ tap p[773] · 1897 ← see A21
│  ├─ tap p[784] · 3173 ← see A21
│  ├─ tap p[795] · 759 ← see A23
│  ├─ tap p[806] · 1952 ← see A23
│  ├─ tap p[817] · 1193 ← see A24
│  ├─ tap p[174] · 255 ← see A7
│  ├─ tap p[102] · 101 ← see A5
│  ├─ tap p[48] · 32 ← see A3
│  └─ tap p[14] · 205 ← see A1
├─ tap p[635] · 217 ← see A9
├─ tap p[671] · 1475 ← see A9
├─ tap p[685] · 2738 ← see A9
├─ tap p[696] · 541 ← see A12
├─ tap p[707] · 814 ← see A13
├─ tap p[718] · 2243 ← see A13
├─ tap p[729] · 546 ← see A25
├─ tap p[740] · 171 ← see A26
├─ tap p[751] · 1503 ← see A26
├─ tap p[762] · 763 ← see A21
├─ tap p[773] · 1897 ← see A21
├─ tap p[784] · 3173 ← see A21
├─ tap p[795] · 759 ← see A23
├─ tap p[806] · 1952 ← see A23
├─ tap p[817] · 1193 ← see A24
├─ tap p[174] · 255 ← see A7
├─ tap p[102] · 101 ← see A5
├─ tap p[48] · 32 ← see A3
└─ tap p[14] · 205 ← see A1
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1843] · 1 ← A27 · p[1931] · sum
   │  ├─ tap p[1843] · 1 ← ↩ A27
   │  ├─ tap p[1625] · 893 ← see A9
   │  ├─ tap p[1661] · 2003 ← see A9
   │  ├─ tap p[1674] · 3335 ← see A9
   │  ├─ tap p[1684] · 139 ← see A13
   │  ├─ tap p[1694] · 1549 ← see A13
   │  ├─ tap p[1704] · 2812 ← see A13
   │  ├─ tap p[1714] · 1364 ← see A25
   │  ├─ tap p[1724] · 884 ← see A26
   │  ├─ tap p[1734] · 463 ← A20 · p[1339] · sum
   │  │  ├─ tap p[1234] · 1568 ← see A26
   │  │  ├─ tap p[1161] · 213 ← A19 · p[1215] · sum
   │  │  │  ├─ tap p[1088] · 125 ← A17 · p[1142] · sum
   │  │  │  │  ├─ tap p[1014] · 37 ← see A15
   │  │  │  │  ├─ tap p[980] · 205 ← see A1
   │  │  │  │  └─ tap p[1088] · 125 ← ↩ A17
   │  │  │  ├─ tap p[1014] · 37 ← A15 · p[1069] · sum
   │  │  │  │  ├─ tap p[980] · 205 ← see A1
   │  │  │  │  └─ tap p[1014] · 37 ← ↩ A15
   │  │  │  ├─ tap p[980] · 205 ← see A1
   │  │  │  └─ tap p[1161] · 213 ← ↩ A19
   │  │  ├─ tap p[1088] · 125 ← see A17
   │  │  ├─ tap p[1014] · 37 ← see A15
   │  │  ├─ tap p[980] · 205 ← see A1
   │  │  └─ tap p[1287] · 564 ← ↩ A20
   │  ├─ tap p[1744] · 1420 ← see A21
   │  ├─ tap p[1754] · 2701 ← see A21
   │  ├─ tap p[1764] · 3890 ← see A21
   │  ├─ tap p[1774] · 1277 ← see A23
   │  ├─ tap p[1784] · 485 ← see A24
   │  ├─ tap p[1794] · 1817 ← see A24
   │  ├─ tap p[1161] · 213 ← see A19
   │  ├─ tap p[1088] · 125 ← see A17
   │  ├─ tap p[1014] · 37 ← see A15
   │  └─ tap p[980] · 205 ← see A1
   ├─ tap p[1625] · 893 ← see A9
   ├─ tap p[1661] · 2003 ← see A9
   ├─ tap p[1674] · 3335 ← see A9
   ├─ tap p[1684] · 139 ← see A13
   ├─ tap p[1694] · 1549 ← see A13
   ├─ tap p[1704] · 2812 ← see A13
   ├─ tap p[1714] · 1364 ← see A25
   ├─ tap p[1724] · 884 ← see A26
   ├─ tap p[1734] · 463 ← see A20
   ├─ tap p[1744] · 1420 ← see A21
   ├─ tap p[1754] · 2701 ← see A21
   ├─ tap p[1764] · 3890 ← see A21
   ├─ tap p[1774] · 1277 ← see A23
   ├─ tap p[1784] · 485 ← see A24
   ├─ tap p[1794] · 1817 ← see A24
   ├─ tap p[1161] · 213 ← see A19
   ├─ tap p[1088] · 125 ← see A17
   ├─ tap p[1014] · 37 ← see A15
   └─ tap p[980] · 205 ← see A1
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-50",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={446,558481,{14,21,29,36,43,50,58,65,73,80,88,95},{{480,9,559413,557831},{176,9,560291,561931}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-50",
        {},
        {8,18,2048,3840,2,18},
        {16,16,16,16,16,16,16,16,16,16},10,0,0,plateGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {109230,18,16,16},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {417,10,false,false},
        // Factory duration calculation in controller cycles.
        1845};

// SOFT KNOB → RT LOW, RT MID. Slopes in 1/256 step from knob zero.
static constexpr SoftRoute70 soft[]={{10,256},{11,256}};
static constexpr Options options=[]{
    Options o{};
    o.soft=soft;
    o.softCount=std::size(soft);
    return o;
}();

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,553,"FX ADJ + 2 DB"), Graph, Trim, {}},
    {dial(2,448,575,458,"SOFT KNOB  10"), Graph, SoftKnob70, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,491,532,520,"SIZE 26.2 M"), Graph, PlateSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,550,388,"PDELAY   6 MS"), Graph, Normal, {
        {14, Predelay70, {{388,43851}}},
        {980, Predelay70, {{388,43851}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,486,517,509,"RT LOW   2.9 S"), Graph, RoomRT, {}},
    {dial(11,486,517,507,"RT MID   2.3 S"), Graph, RoomRT, {}},
    {dial(12,497,527,504,"XOVER 1.55 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,521,"RT HC 8.19 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .22 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .22 S"), Controller, Normal, {}},
    {dial(20,462,561,544,"DIFFUSION 82"), Graph, RoomFilter, {}},
    {dial(21,462,561,506,"ATTACK 44"), Controller, Normal, {}},
    {dial(22,462,561,504,"DEFINITION 42"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,631,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,631,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,631,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,631,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,631,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,631,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-50",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-50","3-50 VOX PLATE",70,33854,1,1947,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
