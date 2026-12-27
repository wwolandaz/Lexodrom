#pragma once
// PCM70 · 70-2-61 · 2-61 CASCADE BPM
// Один пресет. Общая арифметика в algorithms/PCM70/cascade.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_cascade(Dsp &,uint32_t,int,int);
namespace p70_2_61 {

static constexpr Patch dsp{kernel_PCM70_cascade, "PCM70/cascade", R"DSP(PCM70 · 2-61 CASCADE BPM
33854 Гц · входов 1 · выходов 2 · 1024 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
├─ PCH MST → шесть длин резонаторов по нотам равномерной темперации
├─ RESN MST → шесть знаковых коэффициентов резонанса
├─ V3 FDBK и V6 FDBK → отрицательный и положительный возвраты
└─ У мастеров уровня, высоты, резонанса и панорамы сохраняется сдвиг за границами шкалы

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      549   FX ADJ - 2 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     462 … 561      462   V3 FDBK - 0 %           Graph · CascadeFeedback70
   4     462 … 561      462   V6 FDBK + 0 %           Graph · CascadeFeedback70
   5     497 … 527      527   HC L 15.0 KHZ           Graph · HighCut70
   6     497 … 527      527   HC R 15.0 KHZ           Graph · HighCut70
  10     477 … 547      512   LVL MST     0           Graph · VoiceLevel
  11     495 … 530      530   V1 LVL FULL             Graph · VoiceLevel
  12     495 … 530      530   V2 LVL FULL             Graph · VoiceLevel
  13     495 … 530      530   V3 LVL FULL             Graph · VoiceLevel
  14     495 … 530      530   V4 LVL FULL             Graph · VoiceLevel
  15     495 … 530      530   V5 LVL FULL             Graph · VoiceLevel
  16     495 … 530      530   V6 LVL FULL             Graph · VoiceLevel
  20     438 … 586      512   PCH MST     0           Graph · CascadePitch70
  21     475 … 549      486   V1 PITCH C 2            Graph · CascadePitch70
  22     475 … 549      498   V2 PITCH C 3            Graph · CascadePitch70
  23     475 … 549      498   V3 PITCH C 3            Graph · CascadePitch70
  24     475 … 549      510   V4 PITCH C 4            Graph · CascadePitch70
  25     475 … 549      522   V5 PITCH C 5            Graph · CascadePitch70
  26     475 … 549      534   V6 PITCH C 6            Graph · CascadePitch70
  30     318 … 706      512   RESN MST    0           Graph · CascadeResonance70
  31     415 … 609      592   V1 RESN +80 %           Graph · CascadeResonance70
  32     415 … 609      592   V2 RESN +80 %           Graph · CascadeResonance70
  33     415 … 609      592   V3 RESN +80 %           Graph · CascadeResonance70
  34     415 … 609      592   V4 RESN +80 %           Graph · CascadeResonance70
  35     415 … 609      592   V5 RESN +80 %           Graph · CascadeResonance70
  36     415 … 609      592   V6 RESN +80 %           Graph · CascadeResonance70
  40     448 … 575      484   RATE 100 BPM            Graph · CascadeBeat
  41     500 … 524      504   V1 DLY  4/24            Graph · CascadeBeat
  42     500 … 524      508   V2 DLY  8/24            Graph · CascadeBeat
  43     500 … 524      512   V3 DLY 12/24            Graph · CascadeBeat
  44     500 … 524      516   V4 DLY 16/24            Graph · CascadeBeat
  45     500 … 524      520   V5 DLY 20/24            Graph · CascadeBeat
  46     500 … 524      524   V6 DLY 24/24            Graph · CascadeBeat
  50     412 … 612      512   PAN MST     0           Graph · CascadePan70
  51     462 … 562      462   V1 PAN 50 LT            Graph · CascadePan70
  52     462 … 562      482   V2 PAN 30 LT            Graph · CascadePan70
  53     462 … 562      502   V3 PAN 10 LT            Graph · CascadePan70
  54     462 … 562      522   V4 PAN 10 RT            Graph · CascadePan70
  55     462 … 562      542   V5 PAN 30 RT            Graph · CascadePan70
  56     462 … 562      562   V6 PAN 50 RT            Graph · CascadePan70

Дерево сигнала при заводских настройках · от выхода к источникам
Каскад задержек. Общий уровень и шесть локальных уровней задают веса отводов.
Память · записей A = 13, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[310] · 1 ← A3 · p[157] · сумма
│  ├─ отвод p[103] · 1 ← A2 · p[140] · сумма
│  │  ├─ отвод p[103] · 1 ← ↩ A2
│  │  ├─ отвод p[70] · 36097 ← A1 · p[77]
│  │  │  └─ вход L
│  │  └─ отвод p[87] · 518 ← ↩ A2
│  ├─ отвод p[70] · 36097 ← см. A1
│  └─ отвод p[87] · 518 ← см. A2
├─ отвод p[327] · 1 ← A5 · p[237] · сумма
│  ├─ отвод p[183] · 1 ← A4 · p[220] · сумма
│  │  ├─ отвод p[183] · 1 ← ↩ A4
│  │  ├─ отвод p[150] · 39425 ← см. A1
│  │  └─ отвод p[167] · 259 ← ↩ A4
│  ├─ отвод p[150] · 39425 ← см. A1
│  └─ отвод p[167] · 259 ← см. A4
├─ отвод p[343] · 1 ← A7 · p[317] · сумма
│  ├─ отвод p[263] · 1 ← A6 · p[300] · сумма
│  │  ├─ отвод p[263] · 1 ← ↩ A6
│  │  ├─ отвод p[230] · 43009 ← см. A1
│  │  └─ отвод p[247] · 259 ← ↩ A6
│  ├─ отвод p[230] · 43009 ← см. A1
│  └─ отвод p[247] · 259 ← см. A6
├─ отвод p[359] · 1 ← A9 · p[517] · сумма
│  ├─ отвод p[463] · 1 ← A8 · p[500] · сумма
│  │  ├─ отвод p[463] · 1 ← ↩ A8
│  │  ├─ отвод p[430] · 46337 ← см. A1
│  │  └─ отвод p[447] · 129 ← ↩ A8
│  ├─ отвод p[430] · 46337 ← см. A1
│  └─ отвод p[447] · 129 ← см. A8
├─ отвод p[375] · 1 ← A11 · p[597] · сумма
│  ├─ отвод p[543] · 1 ← A10 · p[580] · сумма
│  │  ├─ отвод p[543] · 1 ← ↩ A10
│  │  ├─ отвод p[510] · 49665 ← см. A1
│  │  └─ отвод p[527] · 65 ← ↩ A10
│  ├─ отвод p[510] · 49665 ← см. A1
│  └─ отвод p[527] · 65 ← см. A10
└─ отвод p[391] · 1 ← A13 · p[677] · сумма
   ├─ отвод p[623] · 1 ← A12 · p[660] · сумма
   │  ├─ отвод p[623] · 1 ← ↩ A12
   │  ├─ отвод p[590] · 52993 ← см. A1
   │  └─ отвод p[607] · 32 ← ↩ A12
   ├─ отвод p[590] · 52993 ← см. A1
   └─ отвод p[607] · 32 ← см. A12
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[687] · 1 ← см. A5
   ├─ отвод p[703] · 1 ← см. A7
   ├─ отвод p[719] · 1 ← см. A9
   ├─ отвод p[735] · 1 ← см. A11
   └─ отвод p[751] · 1 ← см. A13
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-61",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,549,"FX ADJ - 2 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    {dial(3,462,561,462,"V3 FDBK - 0 %"), Graph, CascadeFeedback70, {}},
    {dial(4,462,561,462,"V6 FDBK + 0 %"), Graph, CascadeFeedback70, {}},
    {dial(5,497,527,527,"HC L 15.0 KHZ"), Graph, HighCut70, {}},
    {dial(6,497,527,527,"HC R 15.0 KHZ"), Graph, HighCut70, {}},
    {dial(10,477,547,512,"LVL MST     0"), Graph, VoiceLevel, {}},
    {dial(11,495,530,530,"V1 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(12,495,530,530,"V2 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(13,495,530,530,"V3 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(14,495,530,530,"V4 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(15,495,530,530,"V5 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(16,495,530,530,"V6 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(20,438,586,512,"PCH MST     0"), Graph, CascadePitch70, {}},
    {dial(21,475,549,486,"V1 PITCH C 2"), Graph, CascadePitch70, {}},
    {dial(22,475,549,498,"V2 PITCH C 3"), Graph, CascadePitch70, {}},
    {dial(23,475,549,498,"V3 PITCH C 3"), Graph, CascadePitch70, {}},
    {dial(24,475,549,510,"V4 PITCH C 4"), Graph, CascadePitch70, {}},
    {dial(25,475,549,522,"V5 PITCH C 5"), Graph, CascadePitch70, {}},
    {dial(26,475,549,534,"V6 PITCH C 6"), Graph, CascadePitch70, {}},
    {dial(30,318,706,512,"RESN MST    0"), Graph, CascadeResonance70, {}},
    {dial(31,415,609,592,"V1 RESN +80 %"), Graph, CascadeResonance70, {}},
    {dial(32,415,609,592,"V2 RESN +80 %"), Graph, CascadeResonance70, {}},
    {dial(33,415,609,592,"V3 RESN +80 %"), Graph, CascadeResonance70, {}},
    {dial(34,415,609,592,"V4 RESN +80 %"), Graph, CascadeResonance70, {}},
    {dial(35,415,609,592,"V5 RESN +80 %"), Graph, CascadeResonance70, {}},
    {dial(36,415,609,592,"V6 RESN +80 %"), Graph, CascadeResonance70, {}},
    {dial(40,448,575,484,"RATE 100 BPM"), Graph, CascadeBeat, {}},
    {dial(41,500,524,504,"V1 DLY  4/24"), Graph, CascadeBeat, {}},
    {dial(42,500,524,508,"V2 DLY  8/24"), Graph, CascadeBeat, {}},
    {dial(43,500,524,512,"V3 DLY 12/24"), Graph, CascadeBeat, {}},
    {dial(44,500,524,516,"V4 DLY 16/24"), Graph, CascadeBeat, {}},
    {dial(45,500,524,520,"V5 DLY 20/24"), Graph, CascadeBeat, {}},
    {dial(46,500,524,524,"V6 DLY 24/24"), Graph, CascadeBeat, {}},
    {dial(50,412,612,512,"PAN MST     0"), Graph, CascadePan70, {}},
    {dial(51,462,562,462,"V1 PAN 50 LT"), Graph, CascadePan70, {}},
    {dial(52,462,562,482,"V2 PAN 30 LT"), Graph, CascadePan70, {}},
    {dial(53,462,562,502,"V3 PAN 10 LT"), Graph, CascadePan70, {}},
    {dial(54,462,562,522,"V4 PAN 10 RT"), Graph, CascadePan70, {}},
    {dial(55,462,562,542,"V5 PAN 30 RT"), Graph, CascadePan70, {}},
    {dial(56,462,562,562,"V6 PAN 50 RT"), Graph, CascadePan70, {}},
};

// Voice (zero based), extra serial latch delay, nine gain edges.
static constexpr VoiceRoute voices[]={
{0,0,{136,137,138,139,141,142,145,146,148}},
{1,0,{216,217,218,219,221,222,225,226,228}},
{2,0,{296,297,298,299,301,302,305,306,308}},
{3,0,{496,497,498,499,501,502,505,506,508}},
{4,0,{576,577,578,579,581,582,585,586,588}},
{5,0,{656,657,658,659,661,662,665,666,668}},
};
static constexpr PanelSpec panel={"70-2-61",42,fields,voices,std::size(voices),661,2600};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-61","2-61 CASCADE BPM",70,33854,1,1024,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_cascade, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
