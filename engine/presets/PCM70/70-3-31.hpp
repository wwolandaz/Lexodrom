#pragma once
// PCM70 · 70-3-31 · 3-31 CONCERT WAVE
// Один пресет. Общая арифметика в algorithms/PCM70/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_hall(Dsp &,uint32_t,int,int);
namespace p70_3_31 {

static constexpr Patch dsp{kernel_PCM70_hall, "PCM70/hall", R"DSP(PCM70 · 3-31 CONCERT WAVE
33854 Гц · входов 1 · выходов 2 · 2079 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
├─ Детектор пиков → огибающая → усиления обратной связи
└─ CHORUSING → интервал и скорость двух головок Hall
Hall · глубина 5, интервал 1. Головки (база, фаза, скорость, рост) · (34,0,4,0) и (174,5,5,1).

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      556   FX ADJ + 5 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     488 … 537      537   SIZE 38.3 M             Graph · HallSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 583      397   PDELAY  24 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · HighCut70
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
   8     462 … 561      526   CHORUSING 64            Graph · HallDepth
  10     496 … 527      517   RT LOW   5.0 S          Controller
  11     496 … 527      496   RT MID   .48 S          Controller
  12     497 … 527      527   XOVER 15.0 KHZ          Controller
  13     496 … 527      518   RT HC 6.27 KHZ          Controller
  14     496 … 527      496   RTL STOP .48 S          Controller
  15     496 … 527      496   RTM STOP .48 S          Controller
  20     462 … 561      510   DIFFUSION 48            Controller
  21     462 … 561      539   ATTACK 77               Controller
  22     462 … 561      515   DEFINITION 53           Controller
  30     477 … 547      469   LVL MST <- 35           Controller
  31     495 … 530      481   L1 RFL<OFF              Graph · ReflectLevel70
  32     495 … 530      463   L2 RFL<OFF              Graph · ReflectLevel70
  33     495 … 530      464   R1 RFL<OFF              Graph · ReflectLevel70
  34     495 … 530      481   R2 RFL<OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 647      564   L1 RFL 132 MS           Graph · ReflectTime70
  42     400 … 647      614   L2 RFL 264 MS           Graph · ReflectTime70
  43     400 … 647      647   R1 RFL 396 MS           Graph · ReflectTime70
  44     400 … 647      548   R2 RFL 100 MS           Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Зал. Две пары отводов смешиваются по фазе 0…32. Огибающая меняет усиление в обратных связях.
Память · записей A = 36, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[924] · 97 ← A8 · p[331]
│  └─ отвод p[217] · 1354 ← A10 · p[405] · сумма
│     ├─ отвод p[291] · 925 ← A12 · p[481] · сумма
│     │  ├─ отвод p[365] · 1376 ← A13 · p[590] · сумма
│     │  │  ├─ отвод p[439] · 35 ← A11 · p[420] · сумма
│     │  │  │  ├─ отвод p[384] · 10 ← см. A9
│     │  │  │  └─ отвод p[365] · 1376 ← ↩ A13
│     │  │  └─ отвод p[458] · 34 ← см. A11
│     │  └─ отвод p[384] · 10 ← A9 · p[346] · сумма
│     │     ├─ отвод p[310] · 11 ← A7 · p[272]
│     │     │  └─ отвод p[236] · 333 ← см. A6
│     │     └─ отвод p[291] · 925 ← ↩ A12
│     └─ отвод p[310] · 11 ← см. A7
├─ отвод p[973] · 10 ← A17 · p[715] · сумма
│  ├─ отвод p[624] · 371 ← A16 · p[679] · сумма
│  │  ├─ отвод p[643] · 3 ← A15 · p[664] · сумма
│  │  │  ├─ отвод p[550] · 225 ← A14 · p[605] · сумма
│  │  │  │  ├─ отвод p[569] · 2 ← A36 · p[1865] · сумма
│  │  │  │  │  ├─ отвод p[1765] · 817 ← см. A4
│  │  │  │  │  ├─ отвод p[1685] · 1 ← см. A35
│  │  │  │  │  ├─ отвод p[1721] · 0 ← см. A26
│  │  │  │  │  └─ отвод p[1839] · 1 ← ↩ A36
│  │  │  │  └─ отвод p[550] · 225 ← ↩ A14
│  │  │  └─ отвод p[569] · 2 ← см. A36
│  │  └─ отвод p[624] · 371 ← ↩ A16
│  └─ отвод p[643] · 3 ← см. A15
├─ отвод p[984] · 10 ← A6 · p[257]
│  └─ отвод p[143] · 11 ← A3 · p[87] · сумма
│     ├─ отвод p[14] · 1838 ← A2 · p[63] · сумма
│     │  ├─ отвод p[28] · 742 ← A5 · p[198]
│     │  │  └─ отвод p[162] · 1279 ← см. A17
│     │  └─ отвод p[14] · 1838 ← ↩ A2
│     └─ отвод p[28] · 742 ← см. A5
└─ отвод p[995] · 10 ← A23 · p[1246]
   └─ отвод p[1130] · 11 ← A21 · p[1170] · сумма
      ├─ отвод p[1061] · 1914 ← A20 · p[1111] · сумма
      │  ├─ отвод p[1076] · 505 ← A22 · p[1185]
      │  │  └─ отвод p[1149] · 1526 ← A34 · p[1701] · сумма
      │  │     ├─ отвод p[1611] · 311 ← см. A33
      │  │     └─ отвод p[1630] · 3 ← см. A32
      │  └─ отвод p[1061] · 1914 ← ↩ A20
      └─ отвод p[1076] · 505 ← см. A22
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1852] · 0 ← A26 · p[1429]
   │  └─ отвод p[1315] · 1430 ← A28 · p[1503] · сумма
   │     ├─ отвод p[1389] · 817 ← A30 · p[1577] · сумма
   │     │  ├─ отвод p[1463] · 1591 ← A24 · p[1355] · сумма
   │     │  │  ├─ отвод p[1204] · 46 ← см. A29
   │     │  │  └─ отвод p[1223] · 47 ← см. A29
   │     │  └─ отвод p[1482] · 11 ← A27 · p[1444] · сумма
   │     │     ├─ отвод p[1408] · 10 ← см. A25
   │     │     └─ отвод p[1389] · 817 ← ↩ A30
   │     └─ отвод p[1408] · 10 ← A25 · p[1370]
   │        └─ отвод p[1334] · 344 ← см. A23
   ├─ отвод p[1885] · 129 ← см. A34
   ├─ отвод p[1898] · 333 ← см. A23
   └─ отвод p[1908] · 322 ← см. A6
Ветвь A4 · p[183]
├─ отвод p[74] · 0 ← A1 · p[50]
│  └─ вход L
└─ отвод p[106] · 1 ← ↩ A4
Ветвь A35 · p[1778]
├─ отвод p[1685] · 1 ← ↩ A35
└─ отвод p[1721] · 0 ← см. A26
Ветвь A33 · p[1666]
├─ отвод p[1630] · 3 ← A32 · p[1651] · сумма
│  ├─ отвод p[1537] · 193 ← A31 · p[1592] · сумма
│  │  ├─ отвод p[1556] · 1 ← A19 · p[941] · сумма
│  │  │  ├─ отвод p[808] · 817 ← см. A4
│  │  │  ├─ отвод p[698] · 1 ← A18 · p[822] · сумма
│  │  │  │  ├─ отвод p[698] · 1 ← ↩ A18
│  │  │  │  └─ отвод p[734] · 1344 ← см. A8
│  │  │  └─ отвод p[734] · 1344 ← см. A8
│  │  └─ отвод p[1537] · 193 ← ↩ A31
│  └─ отвод p[1556] · 1 ← см. A19
└─ отвод p[1611] · 311 ← ↩ A33
Ветвь A29 · p[1518]
├─ отвод p[1482] · 11 ← см. A27
└─ отвод p[1463] · 1591 ← см. A24
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-31",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={320,547911,{14,21,29,36,43,50,58,65,73,80,88,95},{{304,13,555099,551051},{496,13,556364,549867}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-31",
        {{{34,0,4,0},{174,5,5,1}},3,5,1,1,14,4,1,0,1,0},
        {1,14,8192,5888,9,14},
        {0,0,0,0,0,0,0,0},8,1,28195,hallGains,&service};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,556,"FX ADJ + 5 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,488,537,537,"SIZE 38.3 M"), Graph, HallSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,583,397,"PDELAY  24 MS"), Graph, Normal, {
        {808, Predelay70, {{397,45756}}},
        {1765, Predelay70, {{397,45756}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, HighCut70, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(8,462,561,526,"CHORUSING 64"), Graph, HallDepth, {}},
    {dial(10,496,527,517,"RT LOW   5.0 S"), Controller, Normal, {}},
    {dial(11,496,527,496,"RT MID   .48 S"), Controller, Normal, {}},
    {dial(12,497,527,527,"XOVER 15.0 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,518,"RT HC 6.27 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .48 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .48 S"), Controller, Normal, {}},
    {dial(20,462,561,510,"DIFFUSION 48"), Controller, Normal, {}},
    {dial(21,462,561,539,"ATTACK 77"), Controller, Normal, {}},
    {dial(22,462,561,515,"DEFINITION 53"), Controller, Normal, {}},
    {dial(30,477,547,469,"LVL MST <- 35"), Controller, Normal, {}},
    {dial(31,495,530,481,"L1 RFL<OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,463,"L2 RFL<OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,464,"R1 RFL<OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,481,"R2 RFL<OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,647,564,"L1 RFL 132 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,647,614,"L2 RFL 264 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,647,647,"R1 RFL 396 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,647,548,"R2 RFL 100 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-31",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-31","3-31 CONCERT WAVE",70,33854,1,2079,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layoutPCM70_hall, factory::layoutPCM70_hallDefaults, {
    {527, 1}, {534, 1}, {540, 1},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
