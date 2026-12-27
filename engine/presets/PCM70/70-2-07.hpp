#pragma once
// PCM70 · 70-2-07 · 2-07 PSYCHO ECHOES
// Один пресет. Общая арифметика в algorithms/PCM70/six_voice.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_six_voice(Dsp &,uint32_t,int,int);
namespace p70_2_07 {

static constexpr Patch dsp{kernel_PCM70_six_voice, "PCM70/six_voice", R"DSP(PCM70 · 2-07 PSYCHO ECHOES
33854 Гц · входов 1 · выходов 2 · 1065 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Хорус → пары соседних отводов → перекрёстное затухание
Головок хоруса · 6.

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      545   FX ADJ - 6 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     462 … 561      524   CHORUSING 62            Graph · Depth
   4     506 … 518      518   CHORUS 6 VC T           Controller
   5     497 … 527      527   HC 15.0 KHZ             Graph · HighCut70
   6     462 … 561      552   DIFFUSION 90            Graph · VoiceDiffusion
  10     477 … 547      512   LVL MST     0           Graph · VoiceLevel
  11     495 … 530      530   V1 LVL FULL             Graph · VoiceLevel
  12     495 … 530      530   V2 LVL FULL             Graph · VoiceLevel
  13     495 … 530      530   V3 LVL FULL             Graph · VoiceLevel
  14     495 … 530      530   V4 LVL FULL             Graph · VoiceLevel
  15     495 … 530      530   V5 LVL FULL             Graph · VoiceLevel
  16     495 … 530      530   V6 LVL FULL             Graph · VoiceLevel
  20     260 … 764      512   DLY MST     0           Graph · VoiceTime
  21     386 … 638      635   V1 DLY 408 MS           Graph · VoiceTime
  22     386 … 638      632   V2 DLY 392 MS           Graph · VoiceTime
  23     386 … 638      635   V3 DLY 408 MS           Graph · VoiceTime
  24     386 … 638      636   V4 DLY 416 MS           Graph · VoiceTime
  25     386 … 638      636   V5 DLY 416 MS           Graph · VoiceTime
  26     386 … 638      638   V6 DLY 432 MS           Graph · VoiceTime
  30     318 … 706      512   FDBK MST    0           Graph · VoiceFeedback
  31     415 … 609      418   V1 FDBK -94 %           Graph · VoiceFeedback
  32     415 … 609      512   V2 FDBK   0 %           Graph · VoiceFeedback
  33     415 … 609      527   V3 FDBK +15 %           Graph · VoiceFeedback
  34     415 … 609      424   V4 FDBK -88 %           Graph · VoiceFeedback
  35     415 … 609      512   V5 FDBK   0 %           Graph · VoiceFeedback
  36     415 … 609      530   V6 FDBK +18 %           Graph · VoiceFeedback
  40     412 … 612      512   PAN MST     0           Graph · SixPan70
  41     462 … 562      485   V1 PAN 27 LT            Graph · SixPan70
  42     462 … 562      545   V2 PAN 33 RT            Graph · SixPan70
  43     462 … 562      462   V3 PAN 50 LT            Graph · SixPan70
  44     462 … 562      562   V4 PAN 50 RT            Graph · SixPan70
  45     462 … 562      512   V5 PAN CENTER           Graph · SixPan70
  46     462 … 562      512   V6 PAN CENTER           Graph · SixPan70

Дерево сигнала при заводских настройках · от выхода к источникам
Хорус с двумя, четырьмя или шестью голосами. В каждом голосе два соседних отвода делят одну фазу.
Память · записей A = 33, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[432] · 1 ← A28 · p[900]
│  └─ отвод p[876] · 1 ← A9 · p[257] · сумма
│     ├─ отвод p[192] · 5 ← A3 · p[114]
│     │  └─ отвод p[90] · 13813 ← A2 · p[97] · сумма
│     │     ├─ отвод p[58] · 1 ← ↩ A2
│     │     ├─ отвод p[14] · 1 ← A27 · p[883] · сумма
│     │     │  ├─ отвод p[842] · 503 ← см. A26
│     │     │  └─ отвод p[849] · 1 ← см. A25
│     │     ├─ отвод p[32] · 1 ← ↩ A9
│     │     └─ отвод p[49] · 1 ← A11 · p[353] · сумма
│     │        ├─ отвод p[288] · 11 ← см. A5
│     │        └─ отвод p[295] · 10 ← см. A5
│     └─ отвод p[199] · 6 ← см. A3
├─ отвод p[449] · 1 ← A29 · p[917]
│  └─ отвод p[893] · 1 ← A10 · p[305] · сумма
│     ├─ отвод p[240] · 59 ← A4 · p[131]
│     │  └─ отвод p[107] · 13272 ← см. A2
│     └─ отвод p[247] · 58 ← см. A4
├─ отвод p[457] · 1 ← A30 · p[934]
│  └─ отвод p[910] · 1 ← см. A11
├─ отвод p[475] · 1 ← A32 · p[968]
│  └─ отвод p[944] · 1 ← A13 · p[439] · сумма
│     ├─ отвод p[384] · 5 ← A7 · p[182]
│     │  └─ отвод p[158] · 14084 ← A21 · p[791] · сумма
│     │     ├─ отвод p[742] · 1 ← ↩ A21
│     │     ├─ отвод p[699] · 0 ← A20 · p[690] · сумма
│     │     │  ├─ отвод p[649] · 408 ← см. A19
│     │     │  └─ отвод p[656] · 1 ← см. A18
│     │     ├─ отвод p[716] · 1 ← A12 · p[401] · сумма
│     │     │  ├─ отвод p[336] · 5 ← см. A6
│     │     │  └─ отвод p[343] · 6 ← см. A6
│     │     └─ отвод p[733] · 1 ← A14 · p[598] · сумма
│     │        ├─ отвод p[533] · 59 ← см. A8
│     │        └─ отвод p[541] · 58 ← см. A8
│     └─ отвод p[391] · 6 ← см. A7
└─ отвод p[484] · 1 ← A33 · p[985]
   └─ отвод p[961] · 1 ← см. A14
Выход R
└─ кадр −1 ← Z7 · сумма
   ├─ отвод p[978] · 1 ← см. A28
   ├─ отвод p[995] · 1 ← см. A29
   ├─ отвод p[1012] · 1 ← A31 · p[951]
   │  └─ отвод p[927] · 1 ← см. A12
   ├─ отвод p[1021] · 1 ← см. A32
   └─ отвод p[1030] · 1 ← см. A33
Ветвь A26 · p[866]
├─ отвод p[849] · 1 ← A25 · p[859] · сумма
│  ├─ отвод p[808] · 188 ← A24 · p[832] · сумма
│  │  ├─ отвод p[815] · 1 ← A23 · p[825] · сумма
│  │  │  ├─ отвод p[774] · 59 ← A22 · p[798] · сумма
│  │  │  │  ├─ отвод p[781] · 2 ← A1 · p[22]
│  │  │  │  │  └─ вход L
│  │  │  │  └─ отвод p[774] · 59 ← ↩ A22
│  │  │  └─ отвод p[781] · 2 ← см. A1
│  │  └─ отвод p[808] · 188 ← ↩ A24
│  └─ отвод p[815] · 1 ← см. A23
└─ отвод p[842] · 503 ← ↩ A26
Ветвь A5 · p[148]
└─ отвод p[124] · 13813 ← см. A2
Ветвь A19 · p[673]
├─ отвод p[656] · 1 ← A18 · p[666] · сумма
│  ├─ отвод p[615] · 159 ← A17 · p[639] · сумма
│  │  ├─ отвод p[622] · 1 ← A16 · p[632] · сумма
│  │  │  ├─ отвод p[581] · 50 ← A15 · p[605] · сумма
│  │  │  │  ├─ отвод p[588] · 1 ← см. A1
│  │  │  │  └─ отвод p[581] · 50 ← ↩ A15
│  │  │  └─ отвод p[588] · 1 ← см. A1
│  │  └─ отвод p[615] · 159 ← ↩ A17
│  └─ отвод p[622] · 1 ← см. A16
└─ отвод p[649] · 408 ← ↩ A19
Ветвь A6 · p[165]
└─ отвод p[141] · 14084 ← см. A21
Ветвь A8 · p[209]
└─ отвод p[175] · 14626 ← см. A21
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

// Tap indices, multiplier, two launch addresses, mix, signed step, first scan frame.
static constexpr ChorusHead chorus[]={
    {192,199,227,63960,63959,16,4,14},
    {240,247,275,63644,63645,28,4,21},
    {288,295,323,63384,63383,24,4,27},
    {336,343,371,63206,63207,16,-4,34},
    {384,391,419,62886,62887,16,-4,41},
    {533,541,568,62552,62551,20,4,47},
};

// First selection: direction clock, ticks remaining, voice-one onset,
// signed positions in 1/32 samples. The heads above describe recall.
// First pending reader and final voice-one grant before a depth edit (frames).
static constexpr FactoryChorus firstSelection={-16,64,48,{7988,-6280,7812,7980,7980,-6288},2,407};
// Recall with edited CHORUSING. Signed initial positions (1/32),
// direction clock and remaining controller run in native frames.
static constexpr RecallChorus recall={-15,234,102058,{-8156,6112,-7984,-7996,-8152,-5940},true};
static constexpr Model movement={"70-2-07",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{},chorus,std::size(chorus),
    nullptr,nullptr,nullptr,nullptr,nullptr,
    58602,1,40,-9,&firstSelection,nullptr,&recall}; // period × 1000, divider, ticks left, epoch, launch

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,545,"FX ADJ - 6 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    {dial(3,462,561,524,"CHORUSING 62"), Graph, Depth, {}},
    {dial(4,506,518,518,"CHORUS 6 VC T"), Controller, Normal, {}},
    {dial(5,497,527,527,"HC 15.0 KHZ"), Graph, HighCut70, {}},
    {dial(6,462,561,552,"DIFFUSION 90"), Graph, VoiceDiffusion, {}},
    {dial(10,477,547,512,"LVL MST     0"), Graph, VoiceLevel, {}},
    {dial(11,495,530,530,"V1 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(12,495,530,530,"V2 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(13,495,530,530,"V3 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(14,495,530,530,"V4 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(15,495,530,530,"V5 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(16,495,530,530,"V6 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(20,260,764,512,"DLY MST     0"), Graph, VoiceTime, {}},
    {dial(21,386,638,635,"V1 DLY 408 MS"), Graph, VoiceTime, {}},
    {dial(22,386,638,632,"V2 DLY 392 MS"), Graph, VoiceTime, {}},
    {dial(23,386,638,635,"V3 DLY 408 MS"), Graph, VoiceTime, {}},
    {dial(24,386,638,636,"V4 DLY 416 MS"), Graph, VoiceTime, {}},
    {dial(25,386,638,636,"V5 DLY 416 MS"), Graph, VoiceTime, {}},
    {dial(26,386,638,638,"V6 DLY 432 MS"), Graph, VoiceTime, {}},
    {dial(30,318,706,512,"FDBK MST    0"), Graph, VoiceFeedback, {}},
    {dial(31,415,609,418,"V1 FDBK -94 %"), Graph, VoiceFeedback, {}},
    {dial(32,415,609,512,"V2 FDBK   0 %"), Graph, VoiceFeedback, {}},
    {dial(33,415,609,527,"V3 FDBK +15 %"), Graph, VoiceFeedback, {}},
    {dial(34,415,609,424,"V4 FDBK -88 %"), Graph, VoiceFeedback, {}},
    {dial(35,415,609,512,"V5 FDBK   0 %"), Graph, VoiceFeedback, {}},
    {dial(36,415,609,530,"V6 FDBK +18 %"), Graph, VoiceFeedback, {}},
    {dial(40,412,612,512,"PAN MST     0"), Graph, SixPan70, {}},
    {dial(41,462,562,485,"V1 PAN 27 LT"), Graph, SixPan70, {}},
    {dial(42,462,562,545,"V2 PAN 33 RT"), Graph, SixPan70, {}},
    {dial(43,462,562,462,"V3 PAN 50 LT"), Graph, SixPan70, {}},
    {dial(44,462,562,562,"V4 PAN 50 RT"), Graph, SixPan70, {}},
    {dial(45,462,562,512,"V5 PAN CENTER"), Graph, SixPan70, {}},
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
static constexpr PanelSpec panel={"70-2-07",35,fields,voices,std::size(voices),629,2537};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-07","2-07 PSYCHO ECHOES",70,33854,1,1065,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_six_voice, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
