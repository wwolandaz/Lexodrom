#pragma once
// PCM70 · 70-2-16 · 2-16 FILTERED DLYS
// Один пресет. Общая арифметика в algorithms/PCM70/delay.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_delay(Dsp &,uint32_t,int,int);
namespace p70_2_16 {

static constexpr Patch dsp{kernel_PCM70_delay, "PCM70/delay", R"DSP(PCM70 · 2-16 FILTERED DLYS
33854 Гц · входов 1 · выходов 2 · 1057 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Отдельный генератор модуляции не задан

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      563   FX ADJ +12 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     462 … 561      482   DIFFUSION 20            Graph · DelayGain
   4     462 … 561      462   V1 FDBK  0 %            Graph · DelayGain
   5     462 … 561      462   V2 FDBK  0 %            Graph · DelayGain
  10     477 … 547      512   LVL MST     0           Graph · VoiceLevel
  11     495 … 530      521   V1 LVL -4.5 DB          Graph · VoiceLevel
  12     495 … 530      524   V2 LVL -3.0 DB          Graph · VoiceLevel
  13     495 … 530      527   V3 LVL -1.5 DB          Graph · VoiceLevel
  14     495 … 530      530   V4 LVL FULL             Graph · VoiceLevel
  15     495 … 530      530   V5 LVL FULL             Graph · VoiceLevel
  16     495 … 530      530   V6 LVL FULL             Graph · VoiceLevel
  20     197 … 827      512   DLY MST     0           Graph · DelayTime
  21     355 … 670      565   V1 DLY 248 MS           Graph · DelayTime
  22     355 … 670      595   V2 DLY 368 MS           Graph · DelayTime
  23     355 … 670      615   V3 DLY 496 MS           Graph · DelayTime
  24     355 … 670      631   V4 DLY 624 MS           Graph · DelayTime
  25     355 … 670      647   V5 DLY 752 MS           Graph · DelayTime
  26     355 … 670      663   V6 DLY 880 MS           Graph · DelayTime
  30     482 … 542      512   LC MST      0           Graph · DelayCut70
  31     497 … 527      497   V1 LC   0 HZ            Graph · DelayCut70
  32     497 … 527      500   V2 LC 530 HZ            Graph · DelayCut70
  33     497 … 527      504   V3 LC 1.33 KHZ          Graph · DelayCut70
  34     497 … 527      511   V4 LC 3.10 KHZ          Graph · DelayCut70
  35     497 … 527      517   V5 LC 5.28 KHZ          Graph · DelayCut70
  36     497 … 527      527   V6 LC 13.6 KHZ          Graph · DelayCut70
  40     482 … 542      512   HC MST      0           Graph · DelayCut70
  41     497 … 527      498   V1 HC 350 HZ            Graph · DelayCut70
  42     497 … 527      500   V2 HC 720 HZ            Graph · DelayCut70
  43     497 … 527      505   V3 HC 1.78 KHZ          Graph · DelayCut70
  44     497 … 527      511   V4 HC 3.41 KHZ          Graph · DelayCut70
  45     497 … 527      518   V5 HC 6.27 KHZ          Graph · DelayCut70
  46     497 … 527      527   V6 HC 15.0 KHZ          Graph · DelayCut70
  50     412 … 612      512   PAN MST     0           Graph · DelayPan70
  51     462 … 562      462   V1 PAN 50 LT            Graph · DelayPan70
  52     462 … 562      482   V2 PAN 30 LT            Graph · DelayPan70
  53     462 … 562      505   V3 PAN  7 LT            Graph · DelayPan70
  54     462 … 562      519   V4 PAN  7 RT            Graph · DelayPan70
  55     462 … 562      542   V5 PAN 30 RT            Graph · DelayPan70
  56     462 … 562      562   V6 PAN 50 RT            Graph · DelayPan70

Дерево сигнала при заводских настройках · от выхода к источникам
Шесть голосов задержки с раздельной панорамой. Общий сдвиг уровня применяется до квантования каждого голоса.
Память · записей A = 37, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[470] · 0 ← A13 · p[317]
│  └─ отвод p[245] · 1 ← A11 · p[268]
│     └─ отвод p[166] · 1 ← A9 · p[229] · сумма
│        ├─ отвод p[166] · 1 ← ↩ A9
│        └─ отвод p[149] · 8397 ← A7 · p[156] · сумма
│           ├─ отвод p[115] · 503 ← A6 · p[139] · сумма
│           │  ├─ отвод p[122] · 2 ← см. A5
│           │  └─ отвод p[115] · 503 ← ↩ A6
│           └─ отвод p[122] · 2 ← A5 · p[132] · сумма
│              ├─ отвод p[81] · 188 ← см. A4
│              └─ отвод p[88] · 2 ← см. A3
├─ отвод p[487] · 0 ← A18 · p[477] · сумма
│  ├─ отвод p[406] · 3 ← A16 · p[422] · сумма
│  │  ├─ отвод p[358] · 1 ← ↩ A16
│  │  └─ отвод p[327] · 1 ← A15 · p[390] · сумма
│  │     ├─ отвод p[327] · 1 ← ↩ A15
│  │     └─ отвод p[310] · 12459 ← см. A7
│  └─ отвод p[438] · 1 ← A17 · p[460] · сумма
│     ├─ отвод p[406] · 3 ← см. A16
│     └─ отвод p[438] · 1 ← ↩ A17
├─ отвод p[495] · 1 ← A24 · p[693] · сумма
│  ├─ отвод p[627] · 1 ← A22 · p[650] · сумма
│  │  ├─ отвод p[548] · 1 ← A20 · p[611] · сумма
│  │  │  ├─ отвод p[548] · 1 ← ↩ A20
│  │  │  └─ отвод p[531] · 16793 ← см. A7
│  │  └─ отвод p[627] · 1 ← ↩ A22
│  └─ отвод p[660] · 1 ← A23 · p[683] · сумма
│     ├─ отвод p[627] · 1 ← см. A22
│     └─ отвод p[660] · 1 ← ↩ A23
├─ отвод p[504] · 1 ← A29 · p[810] · сумма
│  ├─ отвод p[758] · 1 ← A27 · p[774] · сумма
│  │  ├─ отвод p[733] · 1 ← A26 · p[766] · сумма
│  │  │  ├─ отвод p[709] · 1 ← A25 · p[741] · сумма
│  │  │  │  ├─ отвод p[676] · 21126 ← см. A7
│  │  │  │  └─ отвод p[709] · 1 ← ↩ A25
│  │  │  └─ отвод p[733] · 1 ← ↩ A26
│  │  └─ отвод p[758] · 1 ← ↩ A27
│  └─ отвод p[784] · 1 ← A28 · p[800] · сумма
│     ├─ отвод p[758] · 1 ← см. A27
│     └─ отвод p[784] · 1 ← ↩ A28
└─ отвод p[513] · 1 ← A34 · p[927] · сумма
   ├─ отвод p[875] · 1 ← A32 · p[891] · сумма
   │  ├─ отвод p[850] · 1 ← A31 · p[883] · сумма
   │  │  ├─ отвод p[826] · 1 ← A30 · p[858] · сумма
   │  │  │  ├─ отвод p[792] · 25459 ← см. A7
   │  │  │  └─ отвод p[826] · 1 ← ↩ A30
   │  │  └─ отвод p[850] · 1 ← ↩ A31
   │  └─ отвод p[875] · 1 ← ↩ A32
   └─ отвод p[901] · 1 ← A33 · p[917] · сумма
      ├─ отвод p[875] · 1 ← см. A32
      └─ отвод p[901] · 1 ← ↩ A33
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1002] · 0 ← см. A18
   ├─ отвод p[1011] · 0 ← см. A24
   ├─ отвод p[1020] · 1 ← см. A29
   ├─ отвод p[1029] · 1 ← см. A34
   └─ отвод p[1038] · 1 ← A37 · p[994] · сумма
      ├─ отвод p[943] · 1 ← A35 · p[958]
      │  └─ отвод p[909] · 29793 ← см. A7
      └─ отвод p[968] · 1 ← A36 · p[984] · сумма
         ├─ отвод p[943] · 1 ← см. A35
         └─ отвод p[968] · 1 ← ↩ A36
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

static constexpr Model movement={"70-2-16",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,563,"FX ADJ +12 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    {dial(3,462,561,482,"DIFFUSION 20"), Graph, DelayGain, {}},
    {dial(4,462,561,462,"V1 FDBK  0 %"), Graph, DelayGain, {}},
    {dial(5,462,561,462,"V2 FDBK  0 %"), Graph, DelayGain, {}},
    {dial(10,477,547,512,"LVL MST     0"), Graph, VoiceLevel, {}},
    {dial(11,495,530,521,"V1 LVL -4.5 DB"), Graph, VoiceLevel, {}},
    {dial(12,495,530,524,"V2 LVL -3.0 DB"), Graph, VoiceLevel, {}},
    {dial(13,495,530,527,"V3 LVL -1.5 DB"), Graph, VoiceLevel, {}},
    {dial(14,495,530,530,"V4 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(15,495,530,530,"V5 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(16,495,530,530,"V6 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(20,197,827,512,"DLY MST     0"), Graph, DelayTime, {}},
    {dial(21,355,670,565,"V1 DLY 248 MS"), Graph, DelayTime, {}},
    {dial(22,355,670,595,"V2 DLY 368 MS"), Graph, DelayTime, {}},
    {dial(23,355,670,615,"V3 DLY 496 MS"), Graph, DelayTime, {}},
    {dial(24,355,670,631,"V4 DLY 624 MS"), Graph, DelayTime, {}},
    {dial(25,355,670,647,"V5 DLY 752 MS"), Graph, DelayTime, {}},
    {dial(26,355,670,663,"V6 DLY 880 MS"), Graph, DelayTime, {}},
    {dial(30,482,542,512,"LC MST      0"), Graph, DelayCut70, {}},
    {dial(31,497,527,497,"V1 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(32,497,527,500,"V2 LC 530 HZ"), Graph, DelayCut70, {}},
    {dial(33,497,527,504,"V3 LC 1.33 KHZ"), Graph, DelayCut70, {}},
    {dial(34,497,527,511,"V4 LC 3.10 KHZ"), Graph, DelayCut70, {}},
    {dial(35,497,527,517,"V5 LC 5.28 KHZ"), Graph, DelayCut70, {}},
    {dial(36,497,527,527,"V6 LC 13.6 KHZ"), Graph, DelayCut70, {}},
    {dial(40,482,542,512,"HC MST      0"), Graph, DelayCut70, {}},
    {dial(41,497,527,498,"V1 HC 350 HZ"), Graph, DelayCut70, {}},
    {dial(42,497,527,500,"V2 HC 720 HZ"), Graph, DelayCut70, {}},
    {dial(43,497,527,505,"V3 HC 1.78 KHZ"), Graph, DelayCut70, {}},
    {dial(44,497,527,511,"V4 HC 3.41 KHZ"), Graph, DelayCut70, {}},
    {dial(45,497,527,518,"V5 HC 6.27 KHZ"), Graph, DelayCut70, {}},
    {dial(46,497,527,527,"V6 HC 15.0 KHZ"), Graph, DelayCut70, {}},
    {dial(50,412,612,512,"PAN MST     0"), Graph, DelayPan70, {}},
    {dial(51,462,562,462,"V1 PAN 50 LT"), Graph, DelayPan70, {}},
    {dial(52,462,562,482,"V2 PAN 30 LT"), Graph, DelayPan70, {}},
    {dial(53,462,562,505,"V3 PAN  7 LT"), Graph, DelayPan70, {}},
    {dial(54,462,562,519,"V4 PAN  7 RT"), Graph, DelayPan70, {}},
    {dial(55,462,562,542,"V5 PAN 30 RT"), Graph, DelayPan70, {}},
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
static constexpr PanelSpec panel={"70-2-16",41,fields,voices,std::size(voices),584,2455};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-16","2-16 FILTERED DLYS",70,33854,1,1057,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_delay, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
