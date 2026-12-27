#pragma once
// PCM70 · 70-2-18 · 2-18 BOUNCING BPM
// Preset definition. Shared DSP code in algorithms/PCM70/delay.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_delay(Dsp &,uint32_t,int,int);
namespace p70_2_18 {

static constexpr Patch dsp{kernel_PCM70_delay, "PCM70/delay", R"DSP(PCM70 · 2-18 BOUNCING BPM
33854 Hz · 1 input · 2 outputs · 1057 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ No separate modulation generator

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     462 … 561      462   DIFFUSION  0            Graph · DelayGain
   4     462 … 561      507   V1 FDBK 45 %            Graph · DelayGain
   5     462 … 561      477   V2 FDBK 15 %            Graph · DelayGain
  10     477 … 547      512   LVL MST     0           Graph · VoiceLevel
  11     495 … 530      530   V1 LVL FULL             Graph · VoiceLevel
  12     495 … 530      530   V2 LVL FULL             Graph · VoiceLevel
  13     495 … 530      530   V3 LVL FULL             Graph · VoiceLevel
  14     495 … 530      530   V4 LVL FULL             Graph · VoiceLevel
  15     495 … 530      530   V5 LVL FULL             Graph · VoiceLevel
  16     495 … 530      530   V6 LVL FULL             Graph · VoiceLevel
  20     448 … 575      484   RATE 100 BPM            Graph · DelayBeat
  21     500 … 524      524   V1 DLY 24/24            Graph · DelayBeat
  22     500 … 524      506   V2 DLY  6/24            Graph · DelayBeat
  23     500 … 524      512   V3 DLY 12/24            Graph · DelayBeat
  24     500 … 524      500   V4 DLY  0/24            Graph · DelayBeat
  25     500 … 524      501   V5 DLY  1/24            Graph · DelayBeat
  26     500 … 524      502   V6 DLY  2/24            Graph · DelayBeat
  30     482 … 542      512   LC MST      0           Graph · DelayCut70
  31     497 … 527      497   V1 LC   0 HZ            Graph · DelayCut70
  32     497 … 527      496   V2 LC<  0 HZ            Graph · DelayCut70
  33     497 … 527      497   V3 LC   0 HZ            Graph · DelayCut70
  34     497 … 527      497   V4 LC   0 HZ            Graph · DelayCut70
  35     497 … 527      499   V5 LC 350 HZ            Graph · DelayCut70
  36     497 … 527      502   V6 LC 920 HZ            Graph · DelayCut70
  40     482 … 542      512   HC MST      0           Graph · DelayCut70
  41     497 … 527      527   V1 HC 15.0 KHZ          Graph · DelayCut70
  42     497 … 527      527   V2 HC 15.0 KHZ          Graph · DelayCut70
  43     497 … 527      527   V3 HC 15.0 KHZ          Graph · DelayCut70
  44     497 … 527      500   V4 HC 720 HZ            Graph · DelayCut70
  45     497 … 527      505   V5 HC 1.78 KHZ          Graph · DelayCut70
  46     497 … 527      527   V6 HC 15.0 KHZ          Graph · DelayCut70
  50     412 … 612      512   PAN MST     0           Graph · DelayPan70
  51     462 … 562      562   V1 PAN 50 RT            Graph · DelayPan70
  52     462 … 562      512   V2 PAN CENTER           Graph · DelayPan70
  53     462 … 562      462   V3 PAN 50 LT            Graph · DelayPan70
  54     462 … 562      462   V4 PAN 50 LT            Graph · DelayPan70
  55     462 … 562      512   V5 PAN CENTER           Graph · DelayPan70
  56     462 … 562      562   V6 PAN 50 RT            Graph · DelayPan70

Signal tree at factory settings · from outputs to sources
Six delay voices with independent pan controls. The master level offset applies before quantization of each voice.
Memory writes · A = 37, B = 0. Delays are in samples.
Output L
├─ tap p[470] · 0 ← A13 · p[317]
│  └─ tap p[245] · 1 ← A11 · p[268]
│     └─ tap p[166] · 1 ← A9 · p[229] · sum
│        ├─ tap p[166] · 1 ← ↩ A9
│        └─ tap p[149] · 20304 ← A1 · p[64] · sum
│           ├─ input L
│           ├─ tap p[14] · 2 ← ↩ A9
│           └─ tap p[31] · 2 ← A15 · p[390] · sum
│              ├─ tap p[327] · 1 ← ↩ A15
│              └─ tap p[310] · 5076 ← ↩ A1
├─ tap p[487] · 0 ← A18 · p[477]
│  └─ tap p[406] · 3 ← A16 · p[422] · sum
│     ├─ tap p[358] · 1 ← ↩ A16
│     └─ tap p[327] · 1 ← see A15
├─ tap p[495] · 1 ← A24 · p[693]
│  └─ tap p[627] · 1 ← A22 · p[650]
│     └─ tap p[548] · 1 ← A20 · p[611] · sum
│        ├─ tap p[548] · 1 ← ↩ A20
│        └─ tap p[531] · 10152 ← see A1
├─ tap p[504] · 1 ← A29 · p[810]
│  └─ tap p[758] · 1 ← A27 · p[774]
│     └─ tap p[733] · 1 ← A26 · p[766] · sum
│        ├─ tap p[709] · 1 ← A25 · p[741] · sum
│        │  ├─ tap p[676] · 0 ← see A1
│        │  └─ tap p[709] · 1 ← ↩ A25
│        └─ tap p[733] · 1 ← ↩ A26
└─ tap p[513] · 1 ← A34 · p[927]
   └─ tap p[875] · 1 ← A32 · p[891]
      └─ tap p[850] · 1 ← A31 · p[883] · sum
         ├─ tap p[826] · 1 ← A30 · p[858] · sum
         │  ├─ tap p[792] · 846 ← see A1
         │  └─ tap p[826] · 1 ← ↩ A30
         └─ tap p[850] · 1 ← ↩ A31
Output R
└─ frame −1 ← Z8 · sum
   ├─ tap p[976] · 0 ← see A13
   ├─ tap p[1002] · 0 ← see A18
   ├─ tap p[1029] · 1 ← see A34
   └─ tap p[1038] · 1 ← A37 · p[994] · sum
      ├─ tap p[943] · 1 ← A35 · p[958]
      │  └─ tap p[909] · 1692 ← see A1
      └─ tap p[968] · 1 ← A36 · p[984] · sum
         ├─ tap p[943] · 1 ← see A35
         └─ tap p[968] · 1 ← ↩ A36
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-18",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    {dial(3,462,561,462,"DIFFUSION  0"), Graph, DelayGain, {}},
    {dial(4,462,561,507,"V1 FDBK 45 %"), Graph, DelayGain, {}},
    {dial(5,462,561,477,"V2 FDBK 15 %"), Graph, DelayGain, {}},
    {dial(10,477,547,512,"LVL MST     0"), Graph, VoiceLevel, {}},
    {dial(11,495,530,530,"V1 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(12,495,530,530,"V2 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(13,495,530,530,"V3 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(14,495,530,530,"V4 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(15,495,530,530,"V5 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(16,495,530,530,"V6 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(20,448,575,484,"RATE 100 BPM"), Graph, DelayBeat, {}},
    {dial(21,500,524,524,"V1 DLY 24/24"), Graph, DelayBeat, {}},
    {dial(22,500,524,506,"V2 DLY  6/24"), Graph, DelayBeat, {}},
    {dial(23,500,524,512,"V3 DLY 12/24"), Graph, DelayBeat, {}},
    {dial(24,500,524,500,"V4 DLY  0/24"), Graph, DelayBeat, {}},
    {dial(25,500,524,501,"V5 DLY  1/24"), Graph, DelayBeat, {}},
    {dial(26,500,524,502,"V6 DLY  2/24"), Graph, DelayBeat, {}},
    {dial(30,482,542,512,"LC MST      0"), Graph, DelayCut70, {}},
    {dial(31,497,527,497,"V1 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(32,497,527,496,"V2 LC<  0 HZ"), Graph, DelayCut70, {}},
    {dial(33,497,527,497,"V3 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(34,497,527,497,"V4 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(35,497,527,499,"V5 LC 350 HZ"), Graph, DelayCut70, {}},
    {dial(36,497,527,502,"V6 LC 920 HZ"), Graph, DelayCut70, {}},
    {dial(40,482,542,512,"HC MST      0"), Graph, DelayCut70, {}},
    {dial(41,497,527,527,"V1 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(42,497,527,527,"V2 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(43,497,527,527,"V3 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(44,497,527,500,"V4 HC 720 HZ"), Graph, DelayCut70, {}},
    {dial(45,497,527,505,"V5 HC 1.78 KHZ"), Graph, DelayCut70, {}},
    {dial(46,497,527,527,"V6 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(50,412,612,512,"PAN MST     0"), Graph, DelayPan70, {}},
    {dial(51,462,562,562,"V1 PAN 50 RT"), Graph, DelayPan70, {}},
    {dial(52,462,562,512,"V2 PAN CENTER"), Graph, DelayPan70, {}},
    {dial(53,462,562,462,"V3 PAN 50 LT"), Graph, DelayPan70, {}},
    {dial(54,462,562,462,"V4 PAN 50 LT"), Graph, DelayPan70, {}},
    {dial(55,462,562,512,"V5 PAN CENTER"), Graph, DelayPan70, {}},
    {dial(56,462,562,562,"V6 PAN 50 RT"), Graph, DelayPan70, {}},
};

// Voice (zero based), extra serial latch delay, nine gain edges.
static constexpr VoiceRoute voices[]={
{0,0,{296,297,298,299,301,302,305,306,308}},
{1,0,{456,457,458,459,461,462,465,466,468}},
{2,0,{535,536,537,538,539,540,543,544,546}},
{3,0,{679,680,681,682,684,685,688,689,691}},
{4,0,{796,797,798,799,801,802,805,806,808}},
{5,0,{913,914,915,916,918,919,922,923,925}},
};
static constexpr PanelSpec panel={"70-2-18",41,fields,voices,std::size(voices),563,2457};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-18","2-18 BOUNCING BPM",70,33854,1,1057,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_delay, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
