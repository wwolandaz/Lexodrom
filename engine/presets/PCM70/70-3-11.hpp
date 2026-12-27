#pragma once
// PCM70 · 70-3-11 · 3-11 SIX ACROSS
// Один пресет. Общая арифметика в algorithms/PCM70/mod_delay.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_mod_delay(Dsp &,uint32_t,int,int);
namespace p70_3_11 {

static constexpr Patch dsp{kernel_PCM70_mod_delay, "PCM70/mod_delay", R"DSP(PCM70 · 3-11 SIX ACROSS
33854 Гц · входов 1 · выходов 2 · 1062 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Отдельный генератор модуляции не задан

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      554   FX ADJ + 3 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     462 … 561      482   DIFFUSION 20            Graph · DelayGain
   4     462 … 561      462   V1 FDBK  0 %            Graph · DelayGain
   5     462 … 561      462   V2 FDBK  0 %            Graph · DelayGain
  10     477 … 547      512   LVL MST     0           Graph · VoiceLevel
  11     495 … 530      520   V1 LVL -5.0 DB          Graph · VoiceLevel
  12     495 … 530      528   V2 LVL -1.0 DB          Graph · VoiceLevel
  13     495 … 530      529   V3 LVL - .5 DB          Graph · VoiceLevel
  14     495 … 530      529   V4 LVL - .5 DB          Graph · VoiceLevel
  15     495 … 530      528   V5 LVL -1.0 DB          Graph · VoiceLevel
  16     495 … 530      526   V6 LVL -2.0 DB          Graph · VoiceLevel
  20     197 … 827      512   DLY MST     0           Graph · ModTime
  21     355 … 670      643   V1 DLY 720 MS           Graph · ModTime
  22     355 … 670      628   V2 DLY 600 MS           Graph · ModTime
  23     355 … 670      613   V3 DLY 480 MS           Graph · ModTime
  24     355 … 670      593   V4 DLY 360 MS           Graph · ModTime
  25     355 … 670      563   V5 DLY 240 MS           Graph · ModTime
  26     355 … 670      513   V6 DLY 120 MS           Graph · ModTime
  30     482 … 542      512   LC MST      0           Graph · DelayCut70
  31     497 … 527      523   V1 LC 9.02 KHZ          Graph · DelayCut70
  32     497 … 527      518   V2 LC 5.75 KHZ          Graph · DelayCut70
  33     497 … 527      513   V3 LC 3.73 KHZ          Graph · DelayCut70
  34     497 … 527      508   V4 LC 2.27 KHZ          Graph · DelayCut70
  35     497 … 527      502   V5 LC 920 HZ            Graph · DelayCut70
  36     497 … 527      497   V6 LC   0 HZ            Graph · DelayCut70
  40     482 … 542      512   HC MST      0           Graph · DelayCut70
  41     497 … 527      526   V1 HC 13.6 KHZ          Graph · DelayCut70
  42     497 … 527      519   V2 HC 6.83 KHZ          Graph · DelayCut70
  43     497 … 527      514   V3 HC 4.45 KHZ          Graph · DelayCut70
  44     497 … 527      508   V4 HC 2.53 KHZ          Graph · DelayCut70
  45     497 … 527      504   V5 HC 1.55 KHZ          Graph · DelayCut70
  46     497 … 527      498   V6 HC 350 HZ            Graph · DelayCut70
  50     412 … 612      512   PAN MST     0           Graph · ModPan70
  51     462 … 562      562   V1 PAN 50 RT            Graph · ModPan70
  52     462 … 562      537   V2 PAN 25 RT            Graph · ModPan70
  53     462 … 562      522   V3 PAN 10 RT            Graph · ModPan70
  54     462 … 562      502   V4 PAN 10 LT            Graph · ModPan70
  55     462 … 562      487   V5 PAN 25 LT            Graph · ModPan70
  56     462 … 562      462   V6 PAN 50 LT            Graph · ModPan70

Дерево сигнала при заводских настройках · от выхода к источникам
Задержка с парными выходами первых голосов. Время фиксации второго множителя смещено относительно первого.
Память · записей A = 35, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[443] · 0 ← A12 · p[303] · сумма
│  ├─ отвод p[205] · 1 ← A9 · p[221]
│  │  └─ отвод p[181] · 1 ← A8 · p[213]
│  │     └─ отвод p[149] · 24376 ← A7 · p[156] · сумма
│  │        ├─ отвод p[115] · 503 ← A6 · p[139] · сумма
│  │        │  ├─ отвод p[122] · 2 ← см. A5
│  │        │  └─ отвод p[115] · 503 ← ↩ A6
│  │        └─ отвод p[122] · 2 ← A5 · p[132] · сумма
│  │           ├─ отвод p[81] · 188 ← см. A4
│  │           └─ отвод p[88] · 2 ← см. A3
│  ├─ отвод p[231] · 1 ← A10 · p[246] · сумма
│  │  ├─ отвод p[205] · 1 ← см. A9
│  │  └─ отвод p[231] · 1 ← ↩ A10
│  └─ отвод p[256] · 1 ← A11 · p[286] · сумма
│     ├─ отвод p[231] · 1 ← см. A10
│     └─ отвод p[256] · 1 ← ↩ A11
├─ отвод p[460] · 0 ← A17 · p[450] · сумма
│  ├─ отвод p[352] · 1 ← A14 · p[368] · сумма
│  │  ├─ отвод p[328] · 1 ← A13 · p[360] · сумма
│  │  │  ├─ отвод p[296] · 20313 ← см. A7
│  │  │  └─ отвод p[328] · 1 ← ↩ A13
│  │  └─ отвод p[352] · 1 ← ↩ A14
│  ├─ отвод p[378] · 1 ← A15 · p[393] · сумма
│  │  ├─ отвод p[352] · 1 ← см. A14
│  │  └─ отвод p[378] · 1 ← ↩ A15
│  └─ отвод p[403] · 1 ← A16 · p[433] · сумма
│     ├─ отвод p[378] · 1 ← см. A15
│     └─ отвод p[403] · 1 ← ↩ A16
├─ отвод p[468] · 1 ← A22 · p[652] · сумма
│  ├─ отвод p[586] · 1 ← A20 · p[601] · сумма
│  │  ├─ отвод p[560] · 1 ← A19 · p[576] · сумма
│  │  │  ├─ отвод p[536] · 1 ← A18 · p[568] · сумма
│  │  │  │  ├─ отвод p[504] · 16251 ← см. A7
│  │  │  │  └─ отвод p[536] · 1 ← ↩ A18
│  │  │  └─ отвод p[560] · 1 ← ↩ A19
│  │  └─ отвод p[586] · 1 ← ↩ A20
│  ├─ отвод p[611] · 1 ← A21 · p[626] · сумма
│  │  ├─ отвод p[586] · 1 ← см. A20
│  │  └─ отвод p[611] · 1 ← ↩ A21
│  └─ отвод p[560] · 1 ← см. A19
├─ отвод p[477] · 1 ← A27 · p[784] · сумма
│  ├─ отвод p[718] · 1 ← A25 · p[733] · сумма
│  │  ├─ отвод p[692] · 1 ← A24 · p[708] · сумма
│  │  │  ├─ отвод p[668] · 1 ← A23 · p[700] · сумма
│  │  │  │  ├─ отвод p[636] · 12188 ← см. A7
│  │  │  │  └─ отвод p[668] · 1 ← ↩ A23
│  │  │  └─ отвод p[692] · 1 ← ↩ A24
│  │  └─ отвод p[718] · 1 ← ↩ A25
│  ├─ отвод p[743] · 1 ← A26 · p[758] · сумма
│  │  ├─ отвод p[718] · 1 ← см. A25
│  │  └─ отвод p[743] · 1 ← ↩ A26
│  └─ отвод p[692] · 1 ← см. A24
├─ отвод p[486] · 1 ← A32 · p[916] · сумма
│  ├─ отвод p[850] · 1 ← A30 · p[865] · сумма
│  │  ├─ отвод p[824] · 1 ← A29 · p[840] · сумма
│  │  │  ├─ отвод p[800] · 1 ← A28 · p[832] · сумма
│  │  │  │  ├─ отвод p[768] · 8126 ← см. A7
│  │  │  │  └─ отвод p[800] · 1 ← ↩ A28
│  │  │  └─ отвод p[824] · 1 ← ↩ A29
│  │  └─ отвод p[850] · 1 ← ↩ A30
│  ├─ отвод p[875] · 1 ← A31 · p[890] · сумма
│  │  ├─ отвод p[850] · 1 ← см. A30
│  │  └─ отвод p[875] · 1 ← ↩ A31
│  └─ отвод p[824] · 1 ← см. A29
└─ отвод p[495] · 1 ← A35 · p[990] · сумма
   ├─ отвод p[957] · 1 ← A34 · p[973]
   │  └─ отвод p[957] · 1 ← ↩ A34
   └─ отвод p[965] · 1 ← A33 · p[947] · сумма
      ├─ отвод p[900] · 4063 ← см. A7
      └─ отвод p[932] · 1 ← ↩ A33
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[983] · 0 ← см. A12
   ├─ отвод p[1000] · 0 ← см. A17
   ├─ отвод p[1008] · 0 ← см. A22
   ├─ отвод p[1017] · 1 ← см. A27
   └─ отвод p[1026] · 1 ← см. A32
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

static constexpr Model movement={"70-3-11",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,554,"FX ADJ + 3 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    {dial(3,462,561,482,"DIFFUSION 20"), Graph, DelayGain, {}},
    {dial(4,462,561,462,"V1 FDBK  0 %"), Graph, DelayGain, {}},
    {dial(5,462,561,462,"V2 FDBK  0 %"), Graph, DelayGain, {}},
    {dial(10,477,547,512,"LVL MST     0"), Graph, VoiceLevel, {}},
    {dial(11,495,530,520,"V1 LVL -5.0 DB"), Graph, VoiceLevel, {}},
    {dial(12,495,530,528,"V2 LVL -1.0 DB"), Graph, VoiceLevel, {}},
    {dial(13,495,530,529,"V3 LVL - .5 DB"), Graph, VoiceLevel, {}},
    {dial(14,495,530,529,"V4 LVL - .5 DB"), Graph, VoiceLevel, {}},
    {dial(15,495,530,528,"V5 LVL -1.0 DB"), Graph, VoiceLevel, {}},
    {dial(16,495,530,526,"V6 LVL -2.0 DB"), Graph, VoiceLevel, {}},
    {dial(20,197,827,512,"DLY MST     0"), Graph, ModTime, {}},
    {dial(21,355,670,643,"V1 DLY 720 MS"), Graph, ModTime, {}},
    {dial(22,355,670,628,"V2 DLY 600 MS"), Graph, ModTime, {}},
    {dial(23,355,670,613,"V3 DLY 480 MS"), Graph, ModTime, {}},
    {dial(24,355,670,593,"V4 DLY 360 MS"), Graph, ModTime, {}},
    {dial(25,355,670,563,"V5 DLY 240 MS"), Graph, ModTime, {}},
    {dial(26,355,670,513,"V6 DLY 120 MS"), Graph, ModTime, {}},
    {dial(30,482,542,512,"LC MST      0"), Graph, DelayCut70, {}},
    {dial(31,497,527,523,"V1 LC 9.02 KHZ"), Graph, DelayCut70, {}},
    {dial(32,497,527,518,"V2 LC 5.75 KHZ"), Graph, DelayCut70, {}},
    {dial(33,497,527,513,"V3 LC 3.73 KHZ"), Graph, DelayCut70, {}},
    {dial(34,497,527,508,"V4 LC 2.27 KHZ"), Graph, DelayCut70, {}},
    {dial(35,497,527,502,"V5 LC 920 HZ"), Graph, DelayCut70, {}},
    {dial(36,497,527,497,"V6 LC   0 HZ"), Graph, DelayCut70, {}},
    {dial(40,482,542,512,"HC MST      0"), Graph, DelayCut70, {}},
    {dial(41,497,527,526,"V1 HC 13.6 KHZ"), Graph, DelayCut70, {}},
    {dial(42,497,527,519,"V2 HC 6.83 KHZ"), Graph, DelayCut70, {}},
    {dial(43,497,527,514,"V3 HC 4.45 KHZ"), Graph, DelayCut70, {}},
    {dial(44,497,527,508,"V4 HC 2.53 KHZ"), Graph, DelayCut70, {}},
    {dial(45,497,527,504,"V5 HC 1.55 KHZ"), Graph, DelayCut70, {}},
    {dial(46,497,527,498,"V6 HC 350 HZ"), Graph, DelayCut70, {}},
    {dial(50,412,612,512,"PAN MST     0"), Graph, ModPan70, {}},
    {dial(51,462,562,562,"V1 PAN 50 RT"), Graph, ModPan70, {}},
    {dial(52,462,562,537,"V2 PAN 25 RT"), Graph, ModPan70, {}},
    {dial(53,462,562,522,"V3 PAN 10 RT"), Graph, ModPan70, {}},
    {dial(54,462,562,502,"V4 PAN 10 LT"), Graph, ModPan70, {}},
    {dial(55,462,562,487,"V5 PAN 25 LT"), Graph, ModPan70, {}},
    {dial(56,462,562,462,"V6 PAN 50 LT"), Graph, ModPan70, {}},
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
static constexpr PanelSpec panel={"70-3-11",41,fields,voices,std::size(voices),579,2496};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-11","3-11 SIX ACROSS",70,33854,1,1062,2},
    dsp,nullptr,&panel,&movement,nullptr,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_mod_delay, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
