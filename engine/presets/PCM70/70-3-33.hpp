#pragma once
// PCM70 · 70-3-33 · 3-33 5 OCLOCK HALL
// Один пресет. Общая арифметика в algorithms/PCM70/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_hall(Dsp &,uint32_t,int,int);
namespace p70_3_33 {

static constexpr Patch dsp{kernel_PCM70_hall, "PCM70/hall", R"DSP(PCM70 · 3-33 5 OCLOCK HALL
33854 Гц · входов 1 · выходов 2 · 2079 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
├─ Детектор пиков → огибающая → усиления обратной связи
└─ CHORUSING → интервал и скорость двух головок Hall
Hall · глубина 1, интервал 1. Головки (база, фаза, скорость, рост) · (14,19,1,0) и (136,20,1,0).

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      557   FX ADJ + 6 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     488 … 537      523   SIZE 28.4 M             Graph · HallSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 638      402   PDELAY  34 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · HighCut70
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
   8     462 … 561      512   CHORUSING 50            Graph · HallDepth
  10     496 … 527      524   RT LOW   12 S           Controller
  11     496 … 527      496   RT MID   .36 S          Controller
  12     497 … 527      499   XOVER 530 HZ            Controller
  13     496 … 527      520   RT HC 7.47 KHZ          Controller
  14     496 … 527      496   RTL STOP .36 S          Controller
  15     496 … 527      496   RTM STOP .36 S          Controller
  20     462 … 561      530   DIFFUSION 68            Controller
  21     462 … 561      493   ATTACK 31               Controller
  22     462 … 561      545   DEFINITION 83           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 664      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 664      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 664      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 664      400   R2 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Зал. Две пары отводов смешиваются по фазе 0…32. Огибающая меняет усиление в обратных связях.
Память · записей A = 36, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[924] · 72 ← A8 · p[331]
│  └─ отвод p[217] · 1008 ← A10 · p[405] · сумма
│     ├─ отвод p[291] · 688 ← A12 · p[481] · сумма
│     │  ├─ отвод p[365] · 1024 ← A13 · p[590] · сумма
│     │  │  ├─ отвод p[439] · 15 ← A11 · p[420] · сумма
│     │  │  │  ├─ отвод p[384] · 8 ← см. A9
│     │  │  │  └─ отвод p[365] · 1024 ← ↩ A13
│     │  │  └─ отвод p[458] · 14 ← см. A11
│     │  └─ отвод p[384] · 8 ← A9 · p[346] · сумма
│     │     ├─ отвод p[310] · 8 ← A7 · p[272]
│     │     │  └─ отвод p[236] · 248 ← см. A6
│     │     └─ отвод p[291] · 688 ← ↩ A12
│     └─ отвод p[310] · 8 ← см. A7
├─ отвод p[973] · 8 ← A17 · p[715] · сумма
│  ├─ отвод p[624] · 371 ← A16 · p[679] · сумма
│  │  ├─ отвод p[643] · 3 ← A15 · p[664] · сумма
│  │  │  ├─ отвод p[550] · 225 ← A14 · p[605] · сумма
│  │  │  │  ├─ отвод p[569] · 2 ← A36 · p[1865] · сумма
│  │  │  │  │  ├─ отвод p[1765] · 1157 ← см. A4
│  │  │  │  │  ├─ отвод p[1685] · 1 ← см. A35
│  │  │  │  │  └─ отвод p[1839] · 1 ← ↩ A36
│  │  │  │  └─ отвод p[550] · 225 ← ↩ A14
│  │  │  └─ отвод p[569] · 2 ← см. A36
│  │  └─ отвод p[624] · 371 ← ↩ A16
│  └─ отвод p[643] · 3 ← см. A15
├─ отвод p[984] · 8 ← A6 · p[257]
│  └─ отвод p[143] · 8 ← A3 · p[87] · сумма
│     ├─ отвод p[14] · 1368 ← A2 · p[63] · сумма
│     │  ├─ отвод p[28] · 552 ← A5 · p[198]
│     │  │  └─ отвод p[162] · 952 ← см. A17
│     │  └─ отвод p[14] · 1368 ← ↩ A2
│     └─ отвод p[28] · 552 ← см. A5
└─ отвод p[995] · 8 ← A23 · p[1246]
   └─ отвод p[1130] · 8 ← A21 · p[1170] · сумма
      ├─ отвод p[1061] · 1424 ← A20 · p[1111] · сумма
      │  ├─ отвод p[1076] · 376 ← A22 · p[1185]
      │  │  └─ отвод p[1149] · 1136 ← A34 · p[1701] · сумма
      │  │     ├─ отвод p[1611] · 311 ← см. A33
      │  │     └─ отвод p[1630] · 3 ← см. A32
      │  └─ отвод p[1061] · 1424 ← ↩ A20
      └─ отвод p[1076] · 376 ← см. A22
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1852] · 0 ← A26 · p[1429]
   │  └─ отвод p[1315] · 1064 ← A28 · p[1503] · сумма
   │     ├─ отвод p[1389] · 608 ← A30 · p[1577] · сумма
   │     │  ├─ отвод p[1463] · 1184 ← A24 · p[1355] · сумма
   │     │  │  ├─ отвод p[1204] · 10 ← см. A29
   │     │  │  └─ отвод p[1223] · 9 ← см. A29
   │     │  └─ отвод p[1482] · 8 ← A27 · p[1444] · сумма
   │     │     ├─ отвод p[1408] · 8 ← см. A25
   │     │     └─ отвод p[1389] · 608 ← ↩ A30
   │     └─ отвод p[1408] · 8 ← A25 · p[1370]
   │        └─ отвод p[1334] · 256 ← см. A23
   ├─ отвод p[1885] · 96 ← см. A34
   ├─ отвод p[1898] · 248 ← см. A23
   └─ отвод p[1908] · 240 ← см. A6
Ветвь A4 · p[183]
├─ отвод p[74] · 0 ← A1 · p[50]
│  └─ вход L
└─ отвод p[106] · 1 ← ↩ A4
Ветвь A35 · p[1778]
└─ отвод p[1685] · 1 ← ↩ A35
Ветвь A33 · p[1666]
├─ отвод p[1630] · 3 ← A32 · p[1651] · сумма
│  ├─ отвод p[1537] · 193 ← A31 · p[1592] · сумма
│  │  ├─ отвод p[1556] · 1 ← A19 · p[941] · сумма
│  │  │  ├─ отвод p[808] · 1157 ← см. A4
│  │  │  ├─ отвод p[698] · 1 ← A18 · p[822] · сумма
│  │  │  │  ├─ отвод p[698] · 1 ← ↩ A18
│  │  │  │  └─ отвод p[734] · 1000 ← см. A8
│  │  │  └─ отвод p[734] · 1000 ← см. A8
│  │  └─ отвод p[1537] · 193 ← ↩ A31
│  └─ отвод p[1556] · 1 ← см. A19
└─ отвод p[1611] · 311 ← ↩ A33
Ветвь A29 · p[1518]
├─ отвод p[1482] · 8 ← см. A27
└─ отвод p[1463] · 1184 ← см. A24
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-33",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={239,547349,{14,21,29,36,43,50,58,65,73,80,88,95},{{48,1,555820,551864},{352,11,554667,549424}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-33",
        {{{14,19,1,0},{136,20,1,0}},3,1,1,1,20,3,2,1,1,0},
        {1,11,10922,5888,5,11},
        {0,0,0,0,0,0,0,0},8,0,26806,hallGains,&service};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,557,"FX ADJ + 6 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,488,537,523,"SIZE 28.4 M"), Graph, HallSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,638,402,"PDELAY  34 MS"), Graph, Normal, {
        {808, Predelay70, {{402,49906}}},
        {1765, Predelay70, {{402,49906}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, HighCut70, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(8,462,561,512,"CHORUSING 50"), Graph, HallDepth, {}},
    {dial(10,496,527,524,"RT LOW   12 S"), Controller, Normal, {}},
    {dial(11,496,527,496,"RT MID   .36 S"), Controller, Normal, {}},
    {dial(12,497,527,499,"XOVER 530 HZ"), Controller, Normal, {}},
    {dial(13,496,527,520,"RT HC 7.47 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .36 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .36 S"), Controller, Normal, {}},
    {dial(20,462,561,530,"DIFFUSION 68"), Controller, Normal, {}},
    {dial(21,462,561,493,"ATTACK 31"), Controller, Normal, {}},
    {dial(22,462,561,545,"DEFINITION 83"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,664,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,664,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,664,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,664,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-33",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-33","3-33 5 OCLOCK HALL",70,33854,1,2079,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layoutPCM70_hall, factory::layoutPCM70_hallDefaults, {
    {1289, 1}, {1293, 1},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
