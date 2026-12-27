#pragma once
// PCM70 · 70-3-12 · 3-12 FILTER 4 EFX
// Один пресет. Общая арифметика в algorithms/PCM70/mod_delay.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_mod_delay(Dsp &,uint32_t,int,int);
namespace p70_3_12 {

static constexpr Patch dsp{kernel_PCM70_mod_delay, "PCM70/mod_delay", R"DSP(PCM70 · 3-12 FILTER 4 EFX
33854 Гц · входов 1 · выходов 2 · 1062 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Отдельный генератор модуляции не задан

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     462 … 561      510   DIFFUSION 48            Graph · DelayGain
   4     462 … 561      462   V1 FDBK  0 %            Graph · DelayGain
   5     462 … 561      462   V2 FDBK  0 %            Graph · DelayGain
  10     477 … 547      512   LVL MST     0           Graph · VoiceLevel
  11     495 … 530      530   V1 LVL FULL             Graph · VoiceLevel
  12     495 … 530      530   V2 LVL FULL             Graph · VoiceLevel
  13     495 … 530      530   V3 LVL FULL             Graph · VoiceLevel
  14     495 … 530      530   V4 LVL FULL             Graph · VoiceLevel
  15     495 … 530      530   V5 LVL FULL             Graph · VoiceLevel
  16     495 … 530      530   V6 LVL FULL             Graph · VoiceLevel
  20     197 … 827      502   DLY MST  - 10           Graph · ModTime
  21     355 … 670      504   V1 DLY 102 MS           Graph · ModTime
  22     355 … 670      461   V2 DLY  58 MS           Graph · ModTime
  23     355 … 670      473   V3 DLY  70 MS           Graph · ModTime
  24     355 … 670      485   V4 DLY  82 MS           Graph · ModTime
  25     355 … 670      494   V5 DLY  91 MS           Graph · ModTime
  26     355 … 670      448   V6 DLY 45.0 MS          Graph · ModTime
  30     482 … 542      512   LC MST      0           Graph · DelayCut70
  31     497 … 527      497   V1 LC   0 HZ            Graph · DelayCut70
  32     497 … 527      497   V2 LC   0 HZ            Graph · DelayCut70
  33     497 … 527      497   V3 LC   0 HZ            Graph · DelayCut70
  34     497 … 527      497   V4 LC   0 HZ            Graph · DelayCut70
  35     497 … 527      497   V5 LC   0 HZ            Graph · DelayCut70
  36     497 … 527      497   V6 LC   0 HZ            Graph · DelayCut70
  40     482 … 542      512   HC MST      0           Graph · DelayCut70
  41     497 … 527      527   V1 HC 15.0 KHZ          Graph · DelayCut70
  42     497 … 527      501   V2 HC 920 HZ            Graph · DelayCut70
  43     497 … 527      506   V3 HC 2.02 KHZ          Graph · DelayCut70
  44     497 … 527      515   V4 HC 4.85 KHZ          Graph · DelayCut70
  45     497 … 527      520   V5 HC 7.47 KHZ          Graph · DelayCut70
  46     497 … 527      498   V6 HC 350 HZ            Graph · DelayCut70
  50     412 … 612      512   PAN MST     0           Graph · ModPan70
  51     462 … 562      512   V1 PAN CENTER           Graph · ModPan70
  52     462 … 562      486   V2 PAN 26 LT            Graph · ModPan70
  53     462 … 562      541   V3 PAN 29 RT            Graph · ModPan70
  54     462 … 562      462   V4 PAN 50 LT            Graph · ModPan70
  55     462 … 562      562   V5 PAN 50 RT            Graph · ModPan70
  56     462 … 562      512   V6 PAN CENTER           Graph · ModPan70

Дерево сигнала при заводских настройках · от выхода к источникам
Задержка с парными выходами первых голосов. Время фиксации второго множителя смещено относительно первого.
Память · записей A = 35, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[443] · 0 ← A12 · p[303] · сумма
│  ├─ отвод p[205] · 1 ← A9 · p[221]
│  │  └─ отвод p[181] · 1 ← A8 · p[213]
│  │     └─ отвод p[149] · 3454 ← A7 · p[156] · сумма
│  │        ├─ отвод p[115] · 503 ← A6 · p[139] · сумма
│  │        │  ├─ отвод p[122] · 2 ← см. A5
│  │        │  └─ отвод p[115] · 503 ← ↩ A6
│  │        └─ отвод p[122] · 2 ← A5 · p[132] · сумма
│  │           ├─ отвод p[81] · 188 ← см. A4
│  │           └─ отвод p[88] · 2 ← см. A3
│  └─ отвод p[256] · 1 ← A11 · p[286]
│     └─ отвод p[256] · 1 ← ↩ A11
├─ отвод p[460] · 0 ← A17 · p[450] · сумма
│  ├─ отвод p[352] · 1 ← A14 · p[368] · сумма
│  │  ├─ отвод p[328] · 1 ← A13 · p[360] · сумма
│  │  │  ├─ отвод p[296] · 1964 ← см. A7
│  │  │  └─ отвод p[328] · 1 ← ↩ A13
│  │  └─ отвод p[352] · 1 ← ↩ A14
│  └─ отвод p[403] · 1 ← A16 · p[433]
│     └─ отвод p[403] · 1 ← ↩ A16
├─ отвод p[468] · 1 ← A22 · p[652] · сумма
│  ├─ отвод p[611] · 1 ← A21 · p[626]
│  │  └─ отвод p[611] · 1 ← ↩ A21
│  └─ отвод p[560] · 1 ← A19 · p[576] · сумма
│     ├─ отвод p[536] · 1 ← A18 · p[568] · сумма
│     │  ├─ отвод p[504] · 2371 ← см. A7
│     │  └─ отвод p[536] · 1 ← ↩ A18
│     └─ отвод p[560] · 1 ← ↩ A19
├─ отвод p[477] · 1 ← A27 · p[784] · сумма
│  ├─ отвод p[743] · 1 ← A26 · p[758]
│  │  └─ отвод p[743] · 1 ← ↩ A26
│  └─ отвод p[692] · 1 ← A24 · p[708] · сумма
│     ├─ отвод p[668] · 1 ← A23 · p[700] · сумма
│     │  ├─ отвод p[636] · 2777 ← см. A7
│     │  └─ отвод p[668] · 1 ← ↩ A23
│     └─ отвод p[692] · 1 ← ↩ A24
└─ отвод p[495] · 1 ← A35 · p[990] · сумма
   ├─ отвод p[957] · 1 ← A34 · p[973]
   │  └─ отвод p[957] · 1 ← ↩ A34
   └─ отвод p[965] · 1 ← A33 · p[947] · сумма
      ├─ отвод p[900] · 1528 ← см. A7
      └─ отвод p[932] · 1 ← ↩ A33
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[983] · 0 ← см. A12
   ├─ отвод p[1000] · 0 ← см. A17
   ├─ отвод p[1008] · 0 ← см. A22
   ├─ отвод p[1026] · 1 ← A32 · p[916] · сумма
   │  ├─ отвод p[875] · 1 ← A31 · p[890]
   │  │  └─ отвод p[875] · 1 ← ↩ A31
   │  └─ отвод p[824] · 1 ← A29 · p[840] · сумма
   │     ├─ отвод p[800] · 1 ← A28 · p[832] · сумма
   │     │  ├─ отвод p[768] · 3082 ← см. A7
   │     │  └─ отвод p[800] · 1 ← ↩ A28
   │     └─ отвод p[824] · 1 ← ↩ A29
   └─ отвод p[1035] · 1 ← см. A35
Ветвь A4 · p[105]
├─ отвод p[88] · 2 ← A3 · p[98] · сумма
│  ├─ отвод p[47] · 59 ← A2 · p[71] · сумма
│  │  ├─ отвод p[54] · 1 ← A1 · p[64]
│  │  │  └─ вход L
│  │  └─ отвод p[47] · 59 ← ↩ A2
│  └─ отвод p[54] · 1 ← см. A1
└─ отвод p[81] · 188 ← ↩ A4
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-12",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    {dial(3,462,561,510,"DIFFUSION 48"), Graph, DelayGain, {}},
    {dial(4,462,561,462,"V1 FDBK  0 %"), Graph, DelayGain, {}},
    {dial(5,462,561,462,"V2 FDBK  0 %"), Graph, DelayGain, {}},
    {dial(10,477,547,512,"LVL MST     0"), Graph, VoiceLevel, {}},
    {dial(11,495,530,530,"V1 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(12,495,530,530,"V2 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(13,495,530,530,"V3 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(14,495,530,530,"V4 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(15,495,530,530,"V5 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(16,495,530,530,"V6 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(20,197,827,502,"DLY MST  - 10"), Graph, ModTime, {}},
    {dial(21,355,670,504,"V1 DLY 102 MS"), Graph, ModTime, {}},
    {dial(22,355,670,461,"V2 DLY  58 MS"), Graph, ModTime, {}},
    {dial(23,355,670,473,"V3 DLY  70 MS"), Graph, ModTime, {}},
    {dial(24,355,670,485,"V4 DLY  82 MS"), Graph, ModTime, {}},
    {dial(25,355,670,494,"V5 DLY  91 MS"), Graph, ModTime, {}},
    {dial(26,355,670,448,"V6 DLY 45.0 MS"), Graph, ModTime, {}},
    {dial(30,482,542,512,"LC MST      0"), Graph, DelayCut70, {}},
    {dial(31,497,527,497,"V1 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(32,497,527,497,"V2 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(33,497,527,497,"V3 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(34,497,527,497,"V4 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(35,497,527,497,"V5 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(36,497,527,497,"V6 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(40,482,542,512,"HC MST      0"), Graph, DelayCut70, {}},
    {dial(41,497,527,527,"V1 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(42,497,527,501,"V2 HC 920 HZ"), Graph, DelayCut70, {}},
    {dial(43,497,527,506,"V3 HC 2.02 KHZ"), Graph, DelayCut70, {}},
    {dial(44,497,527,515,"V4 HC 4.85 KHZ"), Graph, DelayCut70, {}},
    {dial(45,497,527,520,"V5 HC 7.47 KHZ"), Graph, DelayCut70, {}},
    {dial(46,497,527,498,"V6 HC 350 HZ"), Graph, DelayCut70, {}},
    {dial(50,412,612,512,"PAN MST     0"), Graph, ModPan70, {}},
    {dial(51,462,562,512,"V1 PAN CENTER"), Graph, ModPan70, {}},
    {dial(52,462,562,486,"V2 PAN 26 LT"), Graph, ModPan70, {}},
    {dial(53,462,562,541,"V3 PAN 29 RT"), Graph, ModPan70, {}},
    {dial(54,462,562,462,"V4 PAN 50 LT"), Graph, ModPan70, {}},
    {dial(55,462,562,562,"V5 PAN 50 RT"), Graph, ModPan70, {}},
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
static constexpr PanelSpec panel={"70-3-12",41,fields,voices,std::size(voices),607,2552};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-12","3-12 FILTER 4 EFX",70,33854,1,1062,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_mod_delay, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
