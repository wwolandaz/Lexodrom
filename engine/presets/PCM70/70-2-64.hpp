#pragma once
// PCM70 · 70-2-64 · 2-64 MIDI SLAP BPM
// Один пресет. Общая арифметика в algorithms/PCM70/six_voice.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_six_voice(Dsp &,uint32_t,int,int);
namespace p70_2_64 {

static constexpr Patch dsp{kernel_PCM70_six_voice, "PCM70/six_voice", R"DSP(PCM70 · 2-64 MIDI SLAP BPM
33854 Гц · входов 1 · выходов 2 · 1065 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Хорус → пары соседних отводов → перекрёстное затухание
На старте движутся 2 из 6 головок хоруса. CHORUS включает остальные.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      553   FX ADJ + 2 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     462 … 561      517   CHORUSING 55            Graph · Depth
   4     506 … 518      508   CHORUS 2 VC S           Controller
   5     497 … 527      523   HC 10.0 KHZ             Graph · HighCut70
   6     462 … 561      462   DIFFUSION  0            Graph · VoiceDiffusion
  10     477 … 547      512   LVL MST     0           Graph · VoiceLevel
  11     495 … 530      524   V1 LVL -3.0 DB          Graph · VoiceLevel
  12     495 … 530      518   V2 LVL -6.0 DB          Graph · VoiceLevel
  13     495 … 530      495   V3 LVL OFF              Graph · VoiceLevel
  14     495 … 530      524   V4 LVL -3.0 DB          Graph · VoiceLevel
  15     495 … 530      518   V5 LVL -6.0 DB          Graph · VoiceLevel
  16     495 … 530      495   V6 LVL OFF              Graph · VoiceLevel
  20     448 … 575      484   RATE 100 BPM            Graph · VoiceBeat
  21     500 … 524      501   V1 DLY  1/24            Graph · VoiceBeat
  22     500 … 524      501   V2 DLY  1/24            Graph · VoiceBeat
  23     500 … 524      516   V3 DLY 16/24            Graph · VoiceBeat
  24     500 … 524      501   V4 DLY  1/24            Graph · VoiceBeat
  25     500 … 524      501   V5 DLY  1/24            Graph · VoiceBeat
  26     500 … 524      512   V6 DLY 12/24            Graph · VoiceBeat
  30     318 … 706      512   FDBK MST    0           Graph · VoiceFeedback
  31     415 … 609      512   V1 FDBK   0 %           Graph · VoiceFeedback
  32     415 … 609      512   V2 FDBK   0 %           Graph · VoiceFeedback
  33     415 … 609      512   V3 FDBK   0 %           Graph · VoiceFeedback
  34     415 … 609      512   V4 FDBK   0 %           Graph · VoiceFeedback
  35     415 … 609      512   V5 FDBK   0 %           Graph · VoiceFeedback
  36     415 … 609      512   V6 FDBK   0 %           Graph · VoiceFeedback
  40     412 … 612      512   PAN MST     0           Graph · SixPan70
  41     462 … 562      462   V1 PAN 50 LT            Graph · SixPan70
  42     462 … 562      562   V2 PAN 50 RT            Graph · SixPan70
  43     462 … 562      512   V3 PAN CENTER           Graph · SixPan70
  44     462 … 562      462   V4 PAN 50 LT            Graph · SixPan70
  45     462 … 562      562   V5 PAN 50 RT            Graph · SixPan70
  46     462 … 562      512   V6 PAN CENTER           Graph · SixPan70

Дерево сигнала при заводских настройках · от выхода к источникам
Хорус с двумя, четырьмя или шестью голосами. В каждом голосе два соседних отвода делят одну фазу.
Память · записей A = 33, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[432] · 1 ← A28 · p[900]
│  └─ отвод p[876] · 1 ← A9 · p[257] · сумма
│     ├─ отвод p[192] · 31 ← A3 · p[114]
│     │  └─ отвод p[90] · 847 ← A2 · p[97] · сумма
│     │     ├─ отвод p[58] · 1 ← ↩ A2
│     │     └─ отвод p[14] · 1 ← A1 · p[22]
│     │        └─ вход L
│     └─ отвод p[199] · 32 ← см. A3
├─ отвод p[457] · 1 ← A30 · p[934]
│  └─ 0
├─ отвод p[466] · 1 ← A31 · p[951]
│  └─ отвод p[927] · 1 ← A12 · p[401]
│     └─ отвод p[336] · 1 ← A6 · p[165]
│        └─ отвод p[141] · 847 ← A21 · p[791] · сумма
│           ├─ отвод p[742] · 1 ← ↩ A21
│           └─ отвод p[699] · 0 ← см. A1
└─ отвод p[484] · 1 ← A33 · p[985]
   └─ 0
Выход R
└─ кадр −1 ← Z7 · сумма
   ├─ отвод p[995] · 1 ← A29 · p[917]
   │  └─ отвод p[893] · 1 ← A10 · p[305] · сумма
   │     ├─ отвод p[240] · 25 ← A4 · p[131]
   │     │  └─ отвод p[107] · 847 ← см. A2
   │     └─ отвод p[247] · 26 ← см. A4
   ├─ отвод p[1003] · 1 ← см. A30
   ├─ отвод p[1021] · 1 ← A32 · p[968]
   │  └─ отвод p[944] · 1 ← A13 · p[439]
   │     └─ отвод p[384] · 1 ← A7 · p[182]
   │        └─ отвод p[158] · 847 ← см. A21
   └─ отвод p[1030] · 1 ← см. A33
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Tap indices, multiplier, two launch addresses, mix, signed step, first scan frame.
static constexpr ChorusHead chorus[]={
    {192,199,227,63996,63997,28,2,14},
    {240,247,275,63740,63741,26,2,21},
    // Dormant at recall. The first update starts from phase 6 + voice.
    {288,295,323,63486,63485,8,-2,0},
    {336,343,371,63230,63229,9,2,0},
    {384,391,419,62974,62973,10,2,0},
    {533,541,568,62718,62717,11,-2,0},
};

// First selection: direction clock, ticks remaining, voice-one onset,
// signed positions in 1/32 samples. The heads above describe recall.
// First pending reader and final voice-one grant before a depth edit (frames).
static constexpr FactoryChorus firstSelection={-12,58,17,{-7162,-7344},1,486};
// Recall with edited CHORUSING. Signed initial positions (1/32),
// direction clock and remaining controller run in native frames.
static constexpr RecallChorus recall={-11,127,102561,{-6788,-6968}};
static constexpr Model movement={"70-2-64",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},chorus,2,
    nullptr,nullptr,nullptr,nullptr,nullptr,
    26347,1,80,4,&firstSelection,nullptr,&recall,std::size(chorus)-2}; // period × 1000, divider, ticks left, epoch, launch

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,553,"FX ADJ + 2 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    {dial(3,462,561,517,"CHORUSING 55"), Graph, Depth, {}},
    {dial(4,506,518,508,"CHORUS 2 VC S"), Controller, Normal, {}},
    {dial(5,497,527,523,"HC 10.0 KHZ"), Graph, HighCut70, {}},
    {dial(6,462,561,462,"DIFFUSION  0"), Graph, VoiceDiffusion, {}},
    {dial(10,477,547,512,"LVL MST     0"), Graph, VoiceLevel, {}},
    {dial(11,495,530,524,"V1 LVL -3.0 DB"), Graph, VoiceLevel, {}},
    {dial(12,495,530,518,"V2 LVL -6.0 DB"), Graph, VoiceLevel, {}},
    {dial(13,495,530,495,"V3 LVL OFF"), Graph, VoiceLevel, {}},
    {dial(14,495,530,524,"V4 LVL -3.0 DB"), Graph, VoiceLevel, {}},
    {dial(15,495,530,518,"V5 LVL -6.0 DB"), Graph, VoiceLevel, {}},
    {dial(16,495,530,495,"V6 LVL OFF"), Graph, VoiceLevel, {}},
    {dial(20,448,575,484,"RATE 100 BPM"), Graph, VoiceBeat, {}},
    {dial(21,500,524,501,"V1 DLY  1/24"), Graph, VoiceBeat, {}},
    {dial(22,500,524,501,"V2 DLY  1/24"), Graph, VoiceBeat, {}},
    {dial(23,500,524,516,"V3 DLY 16/24"), Graph, VoiceBeat, {}},
    {dial(24,500,524,501,"V4 DLY  1/24"), Graph, VoiceBeat, {}},
    {dial(25,500,524,501,"V5 DLY  1/24"), Graph, VoiceBeat, {}},
    {dial(26,500,524,512,"V6 DLY 12/24"), Graph, VoiceBeat, {}},
    {dial(30,318,706,512,"FDBK MST    0"), Graph, VoiceFeedback, {}},
    {dial(31,415,609,512,"V1 FDBK   0 %"), Graph, VoiceFeedback, {}},
    {dial(32,415,609,512,"V2 FDBK   0 %"), Graph, VoiceFeedback, {}},
    {dial(33,415,609,512,"V3 FDBK   0 %"), Graph, VoiceFeedback, {}},
    {dial(34,415,609,512,"V4 FDBK   0 %"), Graph, VoiceFeedback, {}},
    {dial(35,415,609,512,"V5 FDBK   0 %"), Graph, VoiceFeedback, {}},
    {dial(36,415,609,512,"V6 FDBK   0 %"), Graph, VoiceFeedback, {}},
    {dial(40,412,612,512,"PAN MST     0"), Graph, SixPan70, {}},
    {dial(41,462,562,462,"V1 PAN 50 LT"), Graph, SixPan70, {}},
    {dial(42,462,562,562,"V2 PAN 50 RT"), Graph, SixPan70, {}},
    {dial(43,462,562,512,"V3 PAN CENTER"), Graph, SixPan70, {}},
    {dial(44,462,562,462,"V4 PAN 50 LT"), Graph, SixPan70, {}},
    {dial(45,462,562,562,"V5 PAN 50 RT"), Graph, SixPan70, {}},
    {dial(46,462,562,512,"V6 PAN CENTER"), Graph, SixPan70, {}},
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
static constexpr PanelSpec panel={"70-2-64",35,fields,voices,std::size(voices),682,2488};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-64","2-64 MIDI SLAP BPM",70,33854,1,1065,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_six_voice, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
