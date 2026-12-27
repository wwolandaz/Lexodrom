#pragma once
// PCM70 · 70-3-16 · 3-16 AUTO BOUNCE
// Preset definition. Shared DSP code in algorithms/PCM70/mod_delay.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_mod_delay(Dsp &,uint32_t,int,int);
namespace p70_3_16 {

static constexpr Patch dsp{kernel_PCM70_mod_delay, "PCM70/mod_delay", R"DSP(PCM70 · 3-16 AUTO BOUNCE
33854 Hz · 1 input · 2 outputs · 1062 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ No separate modulation generator

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Graph · SoftKnob70
   3     462 … 561      462   DIFFUSION  0            Graph · DelayGain
   4     462 … 561      462   V1 FDBK  0 %            Graph · DelayGain
   5     462 … 561      481   V2 FDBK 19 %            Graph · DelayGain
  10     477 … 547      512   LVL MST     0           Graph · VoiceLevel
  11     495 … 530      530   V1 LVL FULL             Graph · VoiceLevel
  12     495 … 530      530   V2 LVL FULL             Graph · VoiceLevel
  13     495 … 530      495   V3 LVL OFF              Graph · VoiceLevel
  14     495 … 530      530   V4 LVL FULL             Graph · VoiceLevel
  15     495 … 530      530   V5 LVL FULL             Graph · VoiceLevel
  16     495 … 530      495   V6 LVL OFF              Graph · VoiceLevel
  20     448 … 575      448   RATE  64 BPM            Graph · ModBeat
  21     500 … 524      512   V1 DLY 12/24            Graph · ModBeat
  22     500 … 524      524   V2 DLY 24/24            Graph · ModBeat
  23     500 … 524      500   V3 DLY  0/24            Graph · ModBeat
  24     500 … 524      506   V4 DLY  6/24            Graph · ModBeat
  25     500 … 524      518   V5 DLY 18/24            Graph · ModBeat
  26     500 … 524      500   V6 DLY  0/24            Graph · ModBeat
  30     482 … 542      512   LC MST      0           Graph · DelayCut70
  31     497 … 527      497   V1 LC   0 HZ            Graph · DelayCut70
  32     497 … 527      497   V2 LC   0 HZ            Graph · DelayCut70
  33     497 … 527      497   V3 LC   0 HZ            Graph · DelayCut70
  34     497 … 527      497   V4 LC   0 HZ            Graph · DelayCut70
  35     497 … 527      497   V5 LC   0 HZ            Graph · DelayCut70
  36     497 … 527      497   V6 LC   0 HZ            Graph · DelayCut70
  40     482 … 542      512   HC MST      0           Graph · DelayCut70
  41     497 … 527      527   V1 HC 15.0 KHZ          Graph · DelayCut70
  42     497 … 527      527   V2 HC 15.0 KHZ          Graph · DelayCut70
  43     497 … 527      527   V3 HC 15.0 KHZ          Graph · DelayCut70
  44     497 … 527      527   V4 HC 15.0 KHZ          Graph · DelayCut70
  45     497 … 527      527   V5 HC 15.0 KHZ          Graph · DelayCut70
  46     497 … 527      527   V6 HC 15.0 KHZ          Graph · DelayCut70
  50     412 … 612      512   PAN MST     0           Graph · ModPan70
  51     462 … 562      562   V1 PAN 50 RT            Graph · ModPan70
  52     462 … 562      462   V2 PAN 50 LT            Graph · ModPan70
  53     462 … 562      512   V3 PAN CENTER           Graph · ModPan70
  54     462 … 562      512   V4 PAN CENTER           Graph · ModPan70
  55     462 … 562      512   V5 PAN CENTER           Graph · ModPan70
  56     462 … 562      512   V6 PAN CENTER           Graph · ModPan70

Signal tree at factory settings · from outputs to sources
Delay with paired outputs for the first voices. The two multipliers latch at different times.
Memory writes · A = 35, B = 0. Delays are in samples.
Output L
├─ tap p[443] · 0 ← A12 · p[303] · sum
│  ├─ tap p[205] · 1 ← A9 · p[221]
│  │  └─ tap p[181] · 1 ← A8 · p[213]
│  │     └─ tap p[149] · 15864 ← A1 · p[64] · sum
│  │        ├─ input L
│  │        └─ tap p[31] · 2 ← A13 · p[360]
│  │           └─ tap p[296] · 30326 ← ↩ A1
│  └─ tap p[256] · 1 ← A11 · p[286]
│     └─ tap p[256] · 1 ← ↩ A11
├─ tap p[460] · 0 ← A17 · p[450] · sum
│  ├─ tap p[352] · 1 ← A14 · p[368]
│  │  └─ tap p[328] · 1 ← see A13
│  └─ tap p[403] · 1 ← A16 · p[433]
│     └─ tap p[403] · 1 ← ↩ A16
├─ tap p[468] · 1 ← A22 · p[652] · sum
│  ├─ tap p[611] · 1 ← A21 · p[626]
│  │  └─ tap p[611] · 1 ← ↩ A21
│  └─ tap p[560] · 1 ← A19 · p[576]
│     └─ tap p[536] · 1 ← A18 · p[568]
│        └─ 0
├─ tap p[477] · 1 ← A27 · p[784] · sum
│  ├─ tap p[743] · 1 ← A26 · p[758]
│  │  └─ tap p[743] · 1 ← ↩ A26
│  └─ tap p[692] · 1 ← A24 · p[708]
│     └─ tap p[668] · 1 ← A23 · p[700]
│        └─ tap p[636] · 7932 ← see A1
├─ tap p[486] · 1 ← A32 · p[916] · sum
│  ├─ tap p[875] · 1 ← A31 · p[890]
│  │  └─ tap p[875] · 1 ← ↩ A31
│  └─ tap p[824] · 1 ← A29 · p[840]
│     └─ tap p[800] · 1 ← A28 · p[832]
│        └─ tap p[768] · 23796 ← see A1
└─ tap p[495] · 1 ← A35 · p[990] · sum
   ├─ tap p[957] · 1 ← A34 · p[973]
   │  └─ tap p[957] · 1 ← ↩ A34
   └─ tap p[965] · 1 ← A33 · p[947]
      └─ 0
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[983] · 0 ← see A12
   ├─ tap p[1008] · 0 ← see A22
   ├─ tap p[1017] · 1 ← see A27
   ├─ tap p[1026] · 1 ← see A32
   └─ tap p[1035] · 1 ← see A35
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-16",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// SOFT KNOB → V1 PAN, V2 PAN (signed Q8).
static constexpr SoftRoute70 soft[]={{51,-202},{52,202}};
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
    {dial(3,462,561,462,"DIFFUSION  0"), Graph, DelayGain, {}},
    {dial(4,462,561,462,"V1 FDBK  0 %"), Graph, DelayGain, {}},
    {dial(5,462,561,481,"V2 FDBK 19 %"), Graph, DelayGain, {}},
    {dial(10,477,547,512,"LVL MST     0"), Graph, VoiceLevel, {}},
    {dial(11,495,530,530,"V1 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(12,495,530,530,"V2 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(13,495,530,495,"V3 LVL OFF"), Graph, VoiceLevel, {}},
    {dial(14,495,530,530,"V4 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(15,495,530,530,"V5 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(16,495,530,495,"V6 LVL OFF"), Graph, VoiceLevel, {}},
    {dial(20,448,575,448,"RATE  64 BPM"), Graph, ModBeat, {}},
    {dial(21,500,524,512,"V1 DLY 12/24"), Graph, ModBeat, {}},
    {dial(22,500,524,524,"V2 DLY 24/24"), Graph, ModBeat, {}},
    {dial(23,500,524,500,"V3 DLY  0/24"), Graph, ModBeat, {}},
    {dial(24,500,524,506,"V4 DLY  6/24"), Graph, ModBeat, {}},
    {dial(25,500,524,518,"V5 DLY 18/24"), Graph, ModBeat, {}},
    {dial(26,500,524,500,"V6 DLY  0/24"), Graph, ModBeat, {}},
    {dial(30,482,542,512,"LC MST      0"), Graph, DelayCut70, {}},
    {dial(31,497,527,497,"V1 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(32,497,527,497,"V2 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(33,497,527,497,"V3 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(34,497,527,497,"V4 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(35,497,527,497,"V5 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(36,497,527,497,"V6 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(40,482,542,512,"HC MST      0"), Graph, DelayCut70, {}},
    {dial(41,497,527,527,"V1 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(42,497,527,527,"V2 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(43,497,527,527,"V3 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(44,497,527,527,"V4 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(45,497,527,527,"V5 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(46,497,527,527,"V6 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(50,412,612,512,"PAN MST     0"), Graph, ModPan70, {}},
    {dial(51,462,562,562,"V1 PAN 50 RT"), Graph, ModPan70, {}},
    {dial(52,462,562,462,"V2 PAN 50 LT"), Graph, ModPan70, {}},
    {dial(53,462,562,512,"V3 PAN CENTER"), Graph, ModPan70, {}},
    {dial(54,462,562,512,"V4 PAN CENTER"), Graph, ModPan70, {}},
    {dial(55,462,562,512,"V5 PAN CENTER"), Graph, ModPan70, {}},
    {dial(56,462,562,512,"V6 PAN CENTER"), Graph, ModPan70, {}},
};

// Voice (zero based), extra serial latch delay, nine gain edges.
static constexpr VoiceRoute voices[]={
{0,0,{267,268,269,270,271,272,275,276,278}},
{0,8,{282,283,284,285,287,288,291,292,294}},
{1,0,{414,415,416,417,418,419,422,423,425}},
{1,8,{429,430,431,432,434,435,438,439,441}},
{2,0,{508,509,510,511,512,513,516,517,519}},
{3,0,{639,640,641,642,643,644,647,648,650}},
{4,0,{771,772,773,774,775,776,779,780,782}},
{5,0,{903,904,905,906,907,908,911,912,914}},
};
static constexpr PanelSpec panel={"70-3-16",41,fields,voices,std::size(voices),508,2559};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-16","3-16 AUTO BOUNCE",70,33854,1,1062,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_mod_delay, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
