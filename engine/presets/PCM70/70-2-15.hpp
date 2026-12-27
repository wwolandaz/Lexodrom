#pragma once
// PCM70 · 70-2-15 · 2-15 QUATRO DELAYS
// Один пресет. Общая арифметика в algorithms/PCM70/delay.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_delay(Dsp &,uint32_t,int,int);
namespace p70_2_15 {

static constexpr Patch dsp{kernel_PCM70_delay, "PCM70/delay", R"DSP(PCM70 · 2-15 QUATRO DELAYS
33854 Гц · входов 1 · выходов 2 · 1057 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Отдельный генератор модуляции не задан

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      554   FX ADJ + 3 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     462 … 561      477   DIFFUSION 15            Graph · DelayGain
   4     462 … 561      484   V1 FDBK 22 %            Graph · DelayGain
   5     462 … 561      469   V2 FDBK  7 %            Graph · DelayGain
  10     477 … 547      512   LVL MST     0           Graph · VoiceLevel
  11     495 … 530      514   V1 LVL -8.0 DB          Graph · VoiceLevel
  12     495 … 530      514   V2 LVL -8.0 DB          Graph · VoiceLevel
  13     495 … 530      530   V3 LVL FULL             Graph · VoiceLevel
  14     495 … 530      530   V4 LVL FULL             Graph · VoiceLevel
  15     495 … 530      495   V5 LVL OFF              Graph · VoiceLevel
  16     495 … 530      495   V6 LVL OFF              Graph · VoiceLevel
  20     197 … 827      512   DLY MST     0           Graph · DelayTime
  21     355 … 670      658   V1 DLY 840 MS           Graph · DelayTime
  22     355 … 670      656   V2 DLY 824 MS           Graph · DelayTime
  23     355 … 670      606   V3 DLY 424 MS           Graph · DelayTime
  24     355 … 670      605   V4 DLY 416 MS           Graph · DelayTime
  25     355 … 670      355   V5 DLY 0.00 MS          Graph · DelayTime
  26     355 … 670      355   V6 DLY 0.00 MS          Graph · DelayTime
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
  50     412 … 612      512   PAN MST     0           Graph · DelayPan70
  51     462 … 562      462   V1 PAN 50 LT            Graph · DelayPan70
  52     462 … 562      562   V2 PAN 50 RT            Graph · DelayPan70
  53     462 … 562      500   V3 PAN 12 LT            Graph · DelayPan70
  54     462 … 562      524   V4 PAN 12 RT            Graph · DelayPan70
  55     462 … 562      512   V5 PAN CENTER           Graph · DelayPan70
  56     462 … 562      512   V6 PAN CENTER           Graph · DelayPan70

Дерево сигнала при заводских настройках · от выхода к источникам
Шесть голосов задержки с раздельной панорамой. Общий сдвиг уровня применяется до квантования каждого голоса.
Память · записей A = 37, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[470] · 0 ← A13 · p[317]
│  └─ отвод p[245] · 1 ← A11 · p[268]
│     └─ отвод p[166] · 1 ← A9 · p[229] · сумма
│        ├─ отвод p[166] · 1 ← ↩ A9
│        └─ отвод p[149] · 28438 ← A7 · p[156] · сумма
│           ├─ отвод p[115] · 503 ← A6 · p[139] · сумма
│           │  ├─ отвод p[122] · 2 ← см. A5
│           │  └─ отвод p[115] · 503 ← ↩ A6
│           └─ отвод p[122] · 2 ← A5 · p[132] · сумма
│              ├─ отвод p[81] · 188 ← см. A4
│              └─ отвод p[88] · 2 ← см. A3
├─ отвод p[495] · 1 ← A24 · p[693]
│  └─ отвод p[627] · 1 ← A22 · p[650]
│     └─ отвод p[548] · 1 ← A20 · p[611] · сумма
│        ├─ отвод p[548] · 1 ← ↩ A20
│        └─ отвод p[531] · 14355 ← см. A7
├─ отвод p[504] · 1 ← A29 · p[810]
│  └─ отвод p[758] · 1 ← A27 · p[774]
│     └─ отвод p[733] · 1 ← A26 · p[766]
│        └─ отвод p[709] · 1 ← A25 · p[741]
│           └─ отвод p[676] · 14084 ← см. A7
├─ отвод p[513] · 1 ← A34 · p[927]
│  └─ отвод p[875] · 1 ← A32 · p[891]
│     └─ отвод p[850] · 1 ← A31 · p[883]
│        └─ отвод p[826] · 1 ← A30 · p[858]
│           └─ 0
└─ отвод p[522] · 1 ← A37 · p[994]
   └─ 0
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1002] · 0 ← A18 · p[477]
   │  └─ отвод p[406] · 3 ← A16 · p[422] · сумма
   │     ├─ отвод p[358] · 1 ← ↩ A16
   │     └─ отвод p[327] · 1 ← A15 · p[390] · сумма
   │        ├─ отвод p[327] · 1 ← ↩ A15
   │        └─ отвод p[310] · 27897 ← см. A7
   ├─ отвод p[1011] · 0 ← см. A24
   ├─ отвод p[1020] · 1 ← см. A29
   ├─ отвод p[1029] · 1 ← см. A34
   └─ отвод p[1038] · 1 ← см. A37
Ветвь A4 · p[105]
├─ отвод p[88] · 2 ← A3 · p[98] · сумма
│  ├─ отвод p[47] · 59 ← A2 · p[71] · сумма
│  │  ├─ отвод p[54] · 1 ← A1 · p[64] · сумма
│  │  │  ├─ вход L
│  │  │  ├─ отвод p[14] · 2 ← см. A9
│  │  │  └─ отвод p[31] · 2 ← см. A15
│  │  └─ отвод p[47] · 59 ← ↩ A2
│  └─ отвод p[54] · 1 ← см. A1
└─ отвод p[81] · 188 ← ↩ A4
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-15",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,554,"FX ADJ + 3 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    {dial(3,462,561,477,"DIFFUSION 15"), Graph, DelayGain, {}},
    {dial(4,462,561,484,"V1 FDBK 22 %"), Graph, DelayGain, {}},
    {dial(5,462,561,469,"V2 FDBK  7 %"), Graph, DelayGain, {}},
    {dial(10,477,547,512,"LVL MST     0"), Graph, VoiceLevel, {}},
    {dial(11,495,530,514,"V1 LVL -8.0 DB"), Graph, VoiceLevel, {}},
    {dial(12,495,530,514,"V2 LVL -8.0 DB"), Graph, VoiceLevel, {}},
    {dial(13,495,530,530,"V3 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(14,495,530,530,"V4 LVL FULL"), Graph, VoiceLevel, {}},
    {dial(15,495,530,495,"V5 LVL OFF"), Graph, VoiceLevel, {}},
    {dial(16,495,530,495,"V6 LVL OFF"), Graph, VoiceLevel, {}},
    {dial(20,197,827,512,"DLY MST     0"), Graph, DelayTime, {}},
    {dial(21,355,670,658,"V1 DLY 840 MS"), Graph, DelayTime, {}},
    {dial(22,355,670,656,"V2 DLY 824 MS"), Graph, DelayTime, {}},
    {dial(23,355,670,606,"V3 DLY 424 MS"), Graph, DelayTime, {}},
    {dial(24,355,670,605,"V4 DLY 416 MS"), Graph, DelayTime, {}},
    {dial(25,355,670,355,"V5 DLY 0.00 MS"), Graph, DelayTime, {}},
    {dial(26,355,670,355,"V6 DLY 0.00 MS"), Graph, DelayTime, {}},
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
    {dial(50,412,612,512,"PAN MST     0"), Graph, DelayPan70, {}},
    {dial(51,462,562,462,"V1 PAN 50 LT"), Graph, DelayPan70, {}},
    {dial(52,462,562,562,"V2 PAN 50 RT"), Graph, DelayPan70, {}},
    {dial(53,462,562,500,"V3 PAN 12 LT"), Graph, DelayPan70, {}},
    {dial(54,462,562,524,"V4 PAN 12 RT"), Graph, DelayPan70, {}},
    {dial(55,462,562,512,"V5 PAN CENTER"), Graph, DelayPan70, {}},
    {dial(56,462,562,512,"V6 PAN CENTER"), Graph, DelayPan70, {}},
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
static constexpr PanelSpec panel={"70-2-15",41,fields,voices,std::size(voices),504,2447};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-15","2-15 QUATRO DELAYS",70,33854,1,1057,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_delay, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
