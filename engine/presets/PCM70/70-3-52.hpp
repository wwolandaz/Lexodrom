#pragma once
// PCM70 · 70-3-52 · 3-52 BRASS PLATE
// Preset definition. Shared DSP code in algorithms/PCM70/plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_plate(Dsp &,uint32_t,int,int);
namespace p70_3_52 {

static constexpr Patch dsp{kernel_PCM70_plate, "PCM70/plate", R"DSP(PCM70 · 3-52 BRASS PLATE
33854 Hz · 1 input · 2 outputs · 1947 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Peak detector → envelope → feedback gains

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      552   FX ADJ + 1 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Graph · SoftKnob70
   3     491 … 532      528   SIZE 31.9 M             Graph · PlateSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 488      393   PDELAY  16 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      517   RT LOW   2.7 S          Graph · RoomRT
  11     496 … 527      510   RT MID   1.4 S          Graph · RoomRT
  12     497 … 527      511   XOVER 3.41 KHZ          Controller
  13     496 … 527      520   RT HC 7.47 KHZ          Controller
  14     496 … 527      496   RTL STOP .26 S          Controller
  15     496 … 527      496   RTM STOP .26 S          Controller
  20     462 … 561      549   DIFFUSION 87            Graph · RoomFilter
  21     462 … 561      489   ATTACK 27               Controller
  22     462 … 561      498   DEFINITION 36           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 599      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 599      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 599      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 599      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 599      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 599      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Signal tree at factory settings · from outputs to sources
Plate. An input peak detector controls feedback attenuation.
Memory writes · A = 27, B = 0. Delays are in samples.
Output L
├─ tap p[872] · 1 ← A14 · p[960] · sum
│  ├─ tap p[872] · 1 ← ↩ A14
│  ├─ tap p[635] · 264 ← A9 · p[436] · sum
│  │  ├─ tap p[346] · 624 ← A8 · p[398] · sum
│  │  │  ├─ tap p[174] · 310 ← A7 · p[228] · sum
│  │  │  │  ├─ tap p[102] · 123 ← A5 · p[155] · sum
│  │  │  │  │  ├─ tap p[48] · 39 ← see A3
│  │  │  │  │  ├─ tap p[14] · 545 ← see A1
│  │  │  │  │  └─ tap p[102] · 123 ← ↩ A5
│  │  │  │  ├─ tap p[48] · 39 ← A3 · p[83] · sum
│  │  │  │  │  ├─ tap p[14] · 545 ← see A1
│  │  │  │  │  └─ tap p[48] · 39 ← ↩ A3
│  │  │  │  ├─ tap p[14] · 545 ← A1 · p[26]
│  │  │  │  │  └─ input L
│  │  │  │  └─ tap p[174] · 310 ← ↩ A7
│  │  │  ├─ tap p[102] · 123 ← see A5
│  │  │  ├─ tap p[48] · 39 ← see A3
│  │  │  ├─ tap p[14] · 545 ← see A1
│  │  │  ├─ tap p[247] · 2226 ← A24 · p[1535] · sum
│  │  │  │  ├─ tap p[1446] · 2481 ← A23 · p[1497] · sum
│  │  │  │  │  ├─ tap p[1358] · 4782 ← see A21
│  │  │  │  │  ├─ tap p[1432] · 1 ← see A22
│  │  │  │  │  └─ tap p[1446] · 2481 ← ↩ A23
│  │  │  │  ├─ tap p[1358] · 4782 ← A21 · p[1377] · sum
│  │  │  │  │  ├─ tap p[1287] · 686 ← see A20
│  │  │  │  │  ├─ tap p[1234] · 1907 ← see A26
│  │  │  │  │  ├─ tap p[1161] · 259 ← see A19
│  │  │  │  │  ├─ tap p[1088] · 152 ← see A17
│  │  │  │  │  ├─ tap p[1014] · 45 ← see A15
│  │  │  │  │  └─ tap p[980] · 545 ← see A1
│  │  │  │  └─ tap p[1432] · 1 ← A22 · p[1462] · sum
│  │  │  │     ├─ tap p[1358] · 4782 ← see A21
│  │  │  │     └─ tap p[1432] · 1 ← ↩ A22
│  │  │  └─ tap p[346] · 624 ← ↩ A8
│  │  ├─ tap p[174] · 310 ← see A7
│  │  ├─ tap p[102] · 123 ← see A5
│  │  ├─ tap p[48] · 39 ← see A3
│  │  ├─ tap p[14] · 545 ← see A1
│  │  └─ tap p[247] · 2226 ← see A24
│  ├─ tap p[671] · 1794 ← see A9
│  ├─ tap p[685] · 3330 ← see A9
│  ├─ tap p[696] · 658 ← A12 · p[616] · sum
│  │  ├─ tap p[455] · 1 ← A10 · p[484] · sum
│  │  │  ├─ tap p[417] · 4157 ← see A9
│  │  │  └─ tap p[455] · 1 ← ↩ A10
│  │  ├─ tap p[503] · 1 ← A11 · p[552] · sum
│  │  │  ├─ tap p[455] · 1 ← see A10
│  │  │  └─ tap p[503] · 1 ← ↩ A11
│  │  └─ tap p[564] · 1305 ← ↩ A12
│  ├─ tap p[707] · 990 ← A13 · p[652] · sum
│  │  ├─ tap p[564] · 1305 ← see A12
│  │  ├─ tap p[455] · 1 ← see A10
│  │  └─ tap p[503] · 1 ← see A11
│  ├─ tap p[718] · 2728 ← see A13
│  ├─ tap p[729] · 664 ← A25 · p[1605] · sum
│  │  ├─ tap p[1516] · 3476 ← see A13
│  │  └─ tap p[1555] · 2188 ← ↩ A25
│  ├─ tap p[740] · 208 ← A26 · p[1641] · sum
│  │  ├─ tap p[1555] · 2188 ← see A25
│  │  └─ tap p[1516] · 3476 ← see A13
│  ├─ tap p[751] · 1828 ← see A26
│  ├─ tap p[762] · 928 ← see A21
│  ├─ tap p[773] · 2307 ← see A21
│  ├─ tap p[784] · 3859 ← see A21
│  ├─ tap p[795] · 923 ← see A23
│  ├─ tap p[806] · 2374 ← see A23
│  ├─ tap p[817] · 1451 ← see A24
│  ├─ tap p[174] · 310 ← see A7
│  ├─ tap p[102] · 123 ← see A5
│  ├─ tap p[48] · 39 ← see A3
│  └─ tap p[14] · 545 ← see A1
├─ tap p[635] · 264 ← see A9
├─ tap p[671] · 1794 ← see A9
├─ tap p[685] · 3330 ← see A9
├─ tap p[696] · 658 ← see A12
├─ tap p[707] · 990 ← see A13
├─ tap p[718] · 2728 ← see A13
├─ tap p[729] · 664 ← see A25
├─ tap p[740] · 208 ← see A26
├─ tap p[751] · 1828 ← see A26
├─ tap p[762] · 928 ← see A21
├─ tap p[773] · 2307 ← see A21
├─ tap p[784] · 3859 ← see A21
├─ tap p[795] · 923 ← see A23
├─ tap p[806] · 2374 ← see A23
├─ tap p[817] · 1451 ← see A24
├─ tap p[174] · 310 ← see A7
├─ tap p[102] · 123 ← see A5
├─ tap p[48] · 39 ← see A3
└─ tap p[14] · 545 ← see A1
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[1843] · 1 ← A27 · p[1931] · sum
   │  ├─ tap p[1843] · 1 ← ↩ A27
   │  ├─ tap p[1625] · 1086 ← see A9
   │  ├─ tap p[1661] · 2436 ← see A9
   │  ├─ tap p[1674] · 4056 ← see A9
   │  ├─ tap p[1684] · 169 ← see A13
   │  ├─ tap p[1694] · 1884 ← see A13
   │  ├─ tap p[1704] · 3420 ← see A13
   │  ├─ tap p[1714] · 1659 ← see A25
   │  ├─ tap p[1724] · 1075 ← see A26
   │  ├─ tap p[1734] · 563 ← A20 · p[1339] · sum
   │  │  ├─ tap p[1234] · 1907 ← see A26
   │  │  ├─ tap p[1161] · 259 ← A19 · p[1215] · sum
   │  │  │  ├─ tap p[1088] · 152 ← A17 · p[1142] · sum
   │  │  │  │  ├─ tap p[1014] · 45 ← see A15
   │  │  │  │  ├─ tap p[980] · 545 ← see A1
   │  │  │  │  └─ tap p[1088] · 152 ← ↩ A17
   │  │  │  ├─ tap p[1014] · 45 ← A15 · p[1069] · sum
   │  │  │  │  ├─ tap p[980] · 545 ← see A1
   │  │  │  │  └─ tap p[1014] · 45 ← ↩ A15
   │  │  │  ├─ tap p[980] · 545 ← see A1
   │  │  │  └─ tap p[1161] · 259 ← ↩ A19
   │  │  ├─ tap p[1088] · 152 ← see A17
   │  │  ├─ tap p[1014] · 45 ← see A15
   │  │  ├─ tap p[980] · 545 ← see A1
   │  │  └─ tap p[1287] · 686 ← ↩ A20
   │  ├─ tap p[1744] · 1727 ← see A21
   │  ├─ tap p[1754] · 3285 ← see A21
   │  ├─ tap p[1764] · 4731 ← see A21
   │  ├─ tap p[1774] · 1553 ← see A23
   │  ├─ tap p[1784] · 590 ← see A24
   │  ├─ tap p[1794] · 2210 ← see A24
   │  ├─ tap p[1161] · 259 ← see A19
   │  ├─ tap p[1088] · 152 ← see A17
   │  ├─ tap p[1014] · 45 ← see A15
   │  └─ tap p[980] · 545 ← see A1
   ├─ tap p[1625] · 1086 ← see A9
   ├─ tap p[1661] · 2436 ← see A9
   ├─ tap p[1674] · 4056 ← see A9
   ├─ tap p[1684] · 169 ← see A13
   ├─ tap p[1694] · 1884 ← see A13
   ├─ tap p[1704] · 3420 ← see A13
   ├─ tap p[1714] · 1659 ← see A25
   ├─ tap p[1724] · 1075 ← see A26
   ├─ tap p[1734] · 563 ← see A20
   ├─ tap p[1744] · 1727 ← see A21
   ├─ tap p[1754] · 3285 ← see A21
   ├─ tap p[1764] · 4731 ← see A21
   ├─ tap p[1774] · 1553 ← see A23
   ├─ tap p[1784] · 590 ← see A24
   ├─ tap p[1794] · 2210 ← see A24
   ├─ tap p[1161] · 259 ← see A19
   ├─ tap p[1088] · 152 ← see A17
   ├─ tap p[1014] · 45 ← see A15
   └─ tap p[980] · 545 ← see A1
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-52",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={121,559312,{14,21,29,36,43,50,58,65,73,80,88,95},{{128,9,562036,559448},{352,9,562055,557831}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-52",
        {},
        {7,22,3449,5888,3,22},
        {16,16,16,16,16,16,16,16,16,16},10,0,0,plateGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {133244,22,16,16},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {80,49,true,false},
        // Factory duration calculation in controller cycles.
        1876};

// SOFT KNOB → RT LOW, RT MID (signed Q8).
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
    {dial(1,461,563,552,"FX ADJ + 1 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Graph, SoftKnob70, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,491,532,528,"SIZE 31.9 M"), Graph, PlateSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,488,393,"PDELAY  16 MS"), Graph, Normal, {
        {14, Predelay70, {{393,39276}}},
        {980, Predelay70, {{393,39276}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,517,"RT LOW   2.7 S"), Graph, RoomRT, {}},
    {dial(11,496,527,510,"RT MID   1.4 S"), Graph, RoomRT, {}},
    {dial(12,497,527,511,"XOVER 3.41 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,520,"RT HC 7.47 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .26 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .26 S"), Controller, Normal, {}},
    {dial(20,462,561,549,"DIFFUSION 87"), Graph, RoomFilter, {}},
    {dial(21,462,561,489,"ATTACK 27"), Controller, Normal, {}},
    {dial(22,462,561,498,"DEFINITION 36"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,599,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,599,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,599,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,599,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,599,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,599,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-52",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-52","3-52 BRASS PLATE",70,33854,1,1947,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
