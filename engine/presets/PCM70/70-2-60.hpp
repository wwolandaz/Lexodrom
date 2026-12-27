#pragma once
// PCM70 · 70-2-60 · 2-60 MIDI ECHO BPM
// Preset definition. Shared DSP code in algorithms/PCM70/six_voice.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_six_voice(Dsp &,uint32_t,int,int);
namespace p70_2_60 {

static constexpr Patch dsp{kernel_PCM70_six_voice, "PCM70/six_voice", R"DSP(PCM70 · 2-60 MIDI ECHO BPM
33854 Hz · 1 input · 2 outputs · 1065 coefficients and addresses
Mono → processing → MIX with dry signal → L/R

Modulation and controllers
└─ Chorus → adjacent tap pairs → crossfade
At startup, 4 of the 6 chorus heads move. CHORUS activates the rest.

Key    Range         Default  Panel label             Handler
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     462 … 561      517   CHORUSING 55            Graph · Depth
   4     506 … 518      516   CHORUS 4 VC T           Controller
   5     497 … 527      523   HC 10.0 KHZ             Graph · HighCut70
   6     462 … 561      474   DIFFUSION 12            Graph · VoiceDiffusion
  10     477 … 547      512   LVL MST     0           Graph · VoiceLevel
  11     495 … 530      524   V1 LVL -3.0 DB          Graph · VoiceLevel
  12     495 … 530      522   V2 LVL -4.0 DB          Graph · VoiceLevel
  13     495 … 530      530   V3 LVL FULL             Graph · VoiceLevel
  14     495 … 530      518   V4 LVL -6.0 DB          Graph · VoiceLevel
  15     495 … 530      518   V5 LVL -6.0 DB          Graph · VoiceLevel
  16     495 … 530      518   V6 LVL -6.0 DB          Graph · VoiceLevel
  20     448 … 575      484   RATE 100 BPM            Graph · VoiceBeat
  21     500 … 524      506   V1 DLY  6/24            Graph · VoiceBeat
  22     500 … 524      506   V2 DLY  6/24            Graph · VoiceBeat
  23     500 … 524      500   V3 DLY  0/24            Graph · VoiceBeat
  24     500 … 524      506   V4 DLY  6/24            Graph · VoiceBeat
  25     500 … 524      506   V5 DLY  6/24            Graph · VoiceBeat
  26     500 … 524      512   V6 DLY 12/24            Graph · VoiceBeat
  30     318 … 706      512   FDBK MST    0           Graph · VoiceFeedback
  31     415 … 609      540   V1 FDBK +28 %           Graph · VoiceFeedback
  32     415 … 609      542   V2 FDBK +30 %           Graph · VoiceFeedback
  33     415 … 609      498   V3 FDBK -14 %           Graph · VoiceFeedback
  34     415 … 609      523   V4 FDBK +11 %           Graph · VoiceFeedback
  35     415 … 609      535   V5 FDBK +23 %           Graph · VoiceFeedback
  36     415 … 609      497   V6 FDBK -15 %           Graph · VoiceFeedback
  40     412 … 612      512   PAN MST     0           Graph · SixPan70
  41     462 … 562      462   V1 PAN 50 LT            Graph · SixPan70
  42     462 … 562      562   V2 PAN 50 RT            Graph · SixPan70
  43     462 … 562      512   V3 PAN CENTER           Graph · SixPan70
  44     462 … 562      512   V4 PAN CENTER           Graph · SixPan70
  45     462 … 562      462   V5 PAN 50 LT            Graph · SixPan70
  46     462 … 562      562   V6 PAN 50 RT            Graph · SixPan70

Signal tree at factory settings · from outputs to sources
Chorus with two, four or six voices. Each voice has two adjacent taps that share a phase.
Memory writes · A = 33, B = 0. Delays are in samples.
Output L
├─ tap p[432] · 1 ← A28 · p[900]
│  └─ tap p[876] · 1 ← A9 · p[257] · sum
│     ├─ tap p[192] · 1 ← A3 · p[114]
│     │  └─ tap p[90] · 5077 ← A2 · p[97] · sum
│     │     ├─ tap p[58] · 1 ← ↩ A2
│     │     ├─ tap p[14] · 1 ← A27 · p[883] · sum
│     │     │  ├─ tap p[842] · 503 ← see A26
│     │     │  └─ tap p[849] · 1 ← see A25
│     │     ├─ tap p[32] · 1 ← ↩ A9
│     │     ├─ tap p[40] · 1 ← A10 · p[305] · sum
│     │     │  ├─ tap p[240] · 7 ← see A4
│     │     │  └─ tap p[247] · 8 ← see A4
│     │     └─ tap p[49] · 1 ← A11 · p[353] · sum
│     │        ├─ tap p[288] · 31 ← see A5
│     │        └─ tap p[295] · 30 ← see A5
│     └─ tap p[199] · 2 ← see A3
├─ tap p[457] · 1 ← A30 · p[934]
│  └─ tap p[910] · 1 ← see A11
├─ tap p[466] · 1 ← A31 · p[951]
│  └─ tap p[927] · 1 ← A12 · p[401] · sum
│     ├─ tap p[336] · 7 ← A6 · p[165]
│     │  └─ tap p[141] · 5077 ← A21 · p[791] · sum
│     │     ├─ tap p[742] · 1 ← ↩ A21
│     │     ├─ tap p[699] · 0 ← A20 · p[690] · sum
│     │     │  ├─ tap p[649] · 408 ← see A19
│     │     │  └─ tap p[656] · 1 ← see A18
│     │     ├─ tap p[724] · 1 ← A13 · p[439]
│     │     │  └─ tap p[384] · 1 ← see A7
│     │     └─ tap p[733] · 1 ← A14 · p[598]
│     │        └─ tap p[533] · 1 ← see A8
│     └─ tap p[343] · 6 ← see A6
└─ tap p[475] · 1 ← A32 · p[968]
   └─ tap p[944] · 1 ← see A13
Output R
└─ frame −1 ← Z7 · sum
   ├─ tap p[995] · 1 ← A29 · p[917]
   │  └─ tap p[893] · 1 ← see A10
   ├─ tap p[1003] · 1 ← see A30
   ├─ tap p[1012] · 1 ← see A31
   └─ tap p[1030] · 1 ← A33 · p[985]
      └─ tap p[961] · 1 ← see A14
Branch A26 · p[866]
├─ tap p[849] · 1 ← A25 · p[859] · sum
│  ├─ tap p[808] · 188 ← A24 · p[832] · sum
│  │  ├─ tap p[815] · 1 ← A23 · p[825] · sum
│  │  │  ├─ tap p[774] · 59 ← A22 · p[798] · sum
│  │  │  │  ├─ tap p[781] · 2 ← A1 · p[22]
│  │  │  │  │  └─ input L
│  │  │  │  └─ tap p[774] · 59 ← ↩ A22
│  │  │  └─ tap p[781] · 2 ← see A1
│  │  └─ tap p[808] · 188 ← ↩ A24
│  └─ tap p[815] · 1 ← see A23
└─ tap p[842] · 503 ← ↩ A26
Branch A4 · p[131]
└─ tap p[107] · 5077 ← see A2
Branch A5 · p[148]
└─ tap p[124] · 1 ← see A2
Branch A19 · p[673]
├─ tap p[656] · 1 ← A18 · p[666] · sum
│  ├─ tap p[615] · 159 ← A17 · p[639] · sum
│  │  ├─ tap p[622] · 1 ← A16 · p[632] · sum
│  │  │  ├─ tap p[581] · 50 ← A15 · p[605] · sum
│  │  │  │  ├─ tap p[588] · 1 ← see A1
│  │  │  │  └─ tap p[581] · 50 ← ↩ A15
│  │  │  └─ tap p[588] · 1 ← see A1
│  │  └─ tap p[615] · 159 ← ↩ A17
│  └─ tap p[622] · 1 ← see A16
└─ tap p[649] · 408 ← ↩ A19
Branch A7 · p[182]
└─ tap p[158] · 5077 ← see A21
Branch A8 · p[209]
└─ tap p[175] · 10153 ← see A21
)DSP"};

// Modulation sources and their initial states.
// Motion parameters in audio graph coordinates.

// Tap indices, multiplier, two launch addresses, mix, signed step, first scan frame.
static constexpr ChorusHead chorus[]={
    {192,199,227,63962,63963,2,2,12},
    {240,247,275,63712,63711,10,2,19},
    {288,295,323,63418,63419,4,2,26},
    {336,343,371,63230,63231,18,-2,32},
    // Dormant at recall. The first update starts from phase 6 + voice.
    {384,391,419,62974,62973,10,2,0},
    {533,541,568,62718,62717,11,-2,0},
};

// First selection: direction clock, ticks remaining, voice-one onset,
// signed positions in 1/32 samples. The heads above describe recall.
// First pending reader and final voice-one grant before a depth edit (frames).
static constexpr FactoryChorus firstSelection={-14,69,35,{8114,7932,-7188,7938},1,656};
// Recall with edited CHORUSING. Signed initial positions (1/32),
// direction clock and remaining controller run in native frames.
static constexpr RecallChorus recall={-13,203,102523,{-7964,-8144,7154,-8138},true};
static constexpr Model movement={"70-2-60",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},chorus,4,
    nullptr,nullptr,nullptr,nullptr,nullptr,
    41295,1,34,-4,&firstSelection,nullptr,&recall,std::size(chorus)-4}; // period × 1000, divider, ticks left, epoch, launch

static constexpr Options options{};

// Control fields — key, range, default, name, route, role and curves.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    {dial(3,462,561,517,"CHORUSING 55"), Graph, Depth, {}},
    {dial(4,506,518,516,"CHORUS 4 VC T"), Controller, Normal, {}},
    {dial(5,497,527,523,"HC 10.0 KHZ"), Graph, HighCut70, {}},
    {dial(6,462,561,474,"DIFFUSION 12"), Graph, VoiceDiffusion, {}},
    {dial(10,477,547,512,"LVL MST     0"), Graph, VoiceLevel, {}},
    {dial(11,495,530,524,"V1 LVL -3.0 DB"), Graph, VoiceLevel, {}},
    {dial(12,495,530,522,"V2 LVL -4.0 DB"), Graph, VoiceLevel, {}},
    {dial(13,495,530,530,"V3 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(14,495,530,518,"V4 LVL -6.0 DB"), Graph, VoiceLevel, {}},
    {dial(15,495,530,518,"V5 LVL -6.0 DB"), Graph, VoiceLevel, {}},
    {dial(16,495,530,518,"V6 LVL -6.0 DB"), Graph, VoiceLevel, {}},
    {dial(20,448,575,484,"RATE 100 BPM"), Graph, VoiceBeat, {}},
    {dial(21,500,524,506,"V1 DLY  6/24"), Graph, VoiceBeat, {}},
    {dial(22,500,524,506,"V2 DLY  6/24"), Graph, VoiceBeat, {}},
    {dial(23,500,524,500,"V3 DLY  0/24"), Graph, VoiceBeat, {}},
    {dial(24,500,524,506,"V4 DLY  6/24"), Graph, VoiceBeat, {}},
    {dial(25,500,524,506,"V5 DLY  6/24"), Graph, VoiceBeat, {}},
    {dial(26,500,524,512,"V6 DLY 12/24"), Graph, VoiceBeat, {}},
    {dial(30,318,706,512,"FDBK MST    0"), Graph, VoiceFeedback, {}},
    {dial(31,415,609,540,"V1 FDBK +28 %"), Graph, VoiceFeedback, {}},
    {dial(32,415,609,542,"V2 FDBK +30 %"), Graph, VoiceFeedback, {}},
    {dial(33,415,609,498,"V3 FDBK -14 %"), Graph, VoiceFeedback, {}},
    {dial(34,415,609,523,"V4 FDBK +11 %"), Graph, VoiceFeedback, {}},
    {dial(35,415,609,535,"V5 FDBK +23 %"), Graph, VoiceFeedback, {}},
    {dial(36,415,609,497,"V6 FDBK -15 %"), Graph, VoiceFeedback, {}},
    {dial(40,412,612,512,"PAN MST     0"), Graph, SixPan70, {}},
    {dial(41,462,562,462,"V1 PAN 50 LT"), Graph, SixPan70, {}},
    {dial(42,462,562,562,"V2 PAN 50 RT"), Graph, SixPan70, {}},
    {dial(43,462,562,512,"V3 PAN CENTER"), Graph, SixPan70, {}},
    {dial(44,462,562,512,"V4 PAN CENTER"), Graph, SixPan70, {}},
    {dial(45,462,562,462,"V5 PAN 50 LT"), Graph, SixPan70, {}},
    {dial(46,462,562,562,"V6 PAN 50 RT"), Graph, SixPan70, {}},
};

// Voice (zero based), extra serial latch delay, nine gain edges.
static constexpr VoiceRoute voices[]={
{0,0,{879,880,881,882,884,885,888,889,891}},
{1,0,{896,897,898,899,901,902,905,906,908}},
{2,0,{913,914,915,916,918,919,922,923,925}},
{3,0,{930,931,932,933,935,936,939,940,942}},
{4,0,{947,948,949,950,952,953,956,957,959}},
{5,0,{964,965,966,967,969,970,973,974,976}},
};
static constexpr PanelSpec panel={"70-2-60",35,fields,voices,std::size(voices),544,2544};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-60","2-60 MIDI ECHO BPM",70,33854,1,1065,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_six_voice, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
