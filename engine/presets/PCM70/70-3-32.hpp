#pragma once
// PCM70 · 70-3-32 · 3-32 SOFT SPACE
// Один пресет. Общая арифметика в algorithms/PCM70/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_hall(Dsp &,uint32_t,int,int);
namespace p70_3_32 {

static constexpr Patch dsp{kernel_PCM70_hall, "PCM70/hall", R"DSP(PCM70 · 3-32 SOFT SPACE
33854 Гц · входов 1 · выходов 2 · 2079 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
├─ Детектор пиков → огибающая → усиления обратной связи
└─ CHORUSING → интервал и скорость двух головок Hall
Hall · глубина 1, интервал 2. Головки (база, фаза, скорость, рост) · (10,28,1,0) и (132,29,1,0).

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      556   FX ADJ + 5 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Graph · SoftKnob70
   3     488 … 537      532   SIZE 34.7 M             Graph · HallSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 607      394   PDELAY  18 MS           Graph
   6     497 … 527      516   HC 5.28 KHZ             Graph · HighCut70
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
   8     462 … 561      511   CHORUSING 49            Graph · HallDepth
  10     496 … 527      500   RT LOW   .97 S          Controller
  11     496 … 527      499   RT MID   .79 S          Controller
  12     497 … 527      512   XOVER 3.73 KHZ          Controller
  13     496 … 527      509   RT HC 2.81 KHZ          Controller
  14     496 … 527      511   RTL STOP 2.5 S          Controller
  15     496 … 527      511   RTM STOP 2.5 S          Controller
  20     462 … 561      487   DIFFUSION 25            Controller
  21     462 … 561      529   ATTACK 67               Controller
  22     462 … 561      535   DEFINITION 73           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      516   L1 RFL -7.0 DB          Graph · ReflectLevel70
  32     495 … 530      507   L2 RFL -13 DB           Graph · ReflectLevel70
  33     495 … 530      518   R1 RFL -6.0 DB          Graph · ReflectLevel70
  34     495 … 530      501   R2 RFL -19 DB           Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 653      479   L1 RFL 32.9 MS          Graph · ReflectTime70
  42     400 … 653      574   L2 RFL 152 MS           Graph · ReflectTime70
  43     400 … 653      491   R1 RFL 43.2 MS          Graph · ReflectTime70
  44     400 … 653      609   R2 RFL 244 MS           Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Зал. Две пары отводов смешиваются по фазе 0…32. Огибающая меняет усиление в обратных связях.
Память · записей A = 36, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[924] · 88 ← A8 · p[331] · сумма
│  ├─ отвод p[217] · 1228 ← A10 · p[405] · сумма
│  │  ├─ отвод p[291] · 839 ← A12 · p[481] · сумма
│  │  │  ├─ отвод p[365] · 1248 ← A13 · p[590] · сумма
│  │  │  │  ├─ отвод p[439] · 11 ← A11 · p[420] · сумма
│  │  │  │  │  ├─ отвод p[384] · 9 ← см. A9
│  │  │  │  │  └─ отвод p[365] · 1248 ← ↩ A13
│  │  │  │  └─ отвод p[458] · 10 ← см. A11
│  │  │  └─ отвод p[384] · 9 ← A9 · p[346] · сумма
│  │  │     ├─ отвод p[310] · 10 ← A7 · p[272] · сумма
│  │  │     │  ├─ отвод p[236] · 302 ← см. A6
│  │  │     │  └─ отвод p[217] · 1228 ← ↩ A10
│  │  │     └─ отвод p[291] · 839 ← ↩ A12
│  │  └─ отвод p[310] · 10 ← см. A7
│  └─ отвод p[236] · 302 ← A6 · p[257] · сумма
│     ├─ отвод p[143] · 10 ← A3 · p[87] · сумма
│     │  ├─ отвод p[14] · 1667 ← A2 · p[63] · сумма
│     │  │  ├─ отвод p[28] · 673 ← A5 · p[198] · сумма
│     │  │  │  ├─ отвод p[162] · 1160 ← см. A17
│     │  │  │  └─ отвод p[143] · 10 ← ↩ A3
│     │  │  └─ отвод p[14] · 1667 ← ↩ A2
│     │  └─ отвод p[28] · 673 ← см. A5
│     └─ отвод p[162] · 1160 ← A17 · p[715] · сумма
│        ├─ отвод p[624] · 371 ← A16 · p[679] · сумма
│        │  ├─ отвод p[643] · 3 ← A15 · p[664] · сумма
│        │  │  ├─ отвод p[550] · 225 ← см. A14
│        │  │  └─ отвод p[569] · 2 ← см. A36
│        │  └─ отвод p[624] · 371 ← ↩ A16
│        └─ отвод p[643] · 3 ← см. A15
├─ отвод p[973] · 9 ← см. A17
├─ отвод p[984] · 9 ← см. A6
├─ отвод p[995] · 9 ← A23 · p[1246] · сумма
│  ├─ отвод p[1130] · 10 ← A21 · p[1170] · сумма
│  │  ├─ отвод p[1061] · 1736 ← A20 · p[1111] · сумма
│  │  │  ├─ отвод p[1076] · 458 ← A22 · p[1185] · сумма
│  │  │  │  ├─ отвод p[1149] · 1384 ← A34 · p[1701] · сумма
│  │  │  │  │  ├─ отвод p[1611] · 311 ← см. A33
│  │  │  │  │  └─ отвод p[1630] · 3 ← см. A32
│  │  │  │  └─ отвод p[1130] · 10 ← ↩ A21
│  │  │  └─ отвод p[1061] · 1736 ← ↩ A20
│  │  └─ отвод p[1076] · 458 ← см. A22
│  └─ отвод p[1149] · 1384 ← см. A34
├─ отвод p[1006] · 1111 ← A4 · p[183] · сумма
│  ├─ отвод p[74] · 0 ← A1 · p[50]
│  │  └─ вход L
│  └─ отвод p[106] · 1 ← ↩ A4
└─ отвод p[1017] · 5147 ← см. A4
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1852] · 0 ← A26 · p[1429] · сумма
   │  ├─ отвод p[1315] · 1297 ← A28 · p[1503] · сумма
   │  │  ├─ отвод p[1389] · 741 ← A30 · p[1577] · сумма
   │  │  │  ├─ отвод p[1463] · 1443 ← A24 · p[1355] · сумма
   │  │  │  │  ├─ отвод p[1204] · 6 ← см. A29
   │  │  │  │  └─ отвод p[1223] · 5 ← см. A29
   │  │  │  └─ отвод p[1482] · 10 ← A27 · p[1444] · сумма
   │  │  │     ├─ отвод p[1408] · 9 ← см. A25
   │  │  │     └─ отвод p[1389] · 741 ← ↩ A30
   │  │  └─ отвод p[1408] · 9 ← A25 · p[1370] · сумма
   │  │     ├─ отвод p[1334] · 312 ← см. A23
   │  │     └─ отвод p[1315] · 1297 ← ↩ A28
   │  └─ отвод p[1334] · 312 ← см. A23
   ├─ отвод p[1885] · 117 ← см. A34
   ├─ отвод p[1898] · 302 ← см. A23
   ├─ отвод p[1908] · 292 ← см. A6
   └─ отвод p[1938] · 1464 ← см. A4
Ветвь A14 · p[605]
├─ отвод p[569] · 2 ← A36 · p[1865] · сумма
│  ├─ отвод p[1721] · 0 ← см. A26
│  ├─ отвод p[1765] · 613 ← см. A4
│  ├─ отвод p[1685] · 1 ← A35 · p[1778] · сумма
│  │  ├─ отвод p[1685] · 1 ← ↩ A35
│  │  └─ отвод p[1721] · 0 ← см. A26
│  └─ отвод p[1839] · 1 ← ↩ A36
└─ отвод p[550] · 225 ← ↩ A14
Ветвь A33 · p[1666]
├─ отвод p[1630] · 3 ← A32 · p[1651] · сумма
│  ├─ отвод p[1537] · 193 ← A31 · p[1592] · сумма
│  │  ├─ отвод p[1556] · 1 ← A19 · p[941] · сумма
│  │  │  ├─ отвод p[734] · 1219 ← см. A8
│  │  │  ├─ отвод p[808] · 613 ← см. A4
│  │  │  └─ отвод p[698] · 1 ← A18 · p[822] · сумма
│  │  │     ├─ отвод p[698] · 1 ← ↩ A18
│  │  │     └─ отвод p[734] · 1219 ← см. A8
│  │  └─ отвод p[1537] · 193 ← ↩ A31
│  └─ отвод p[1556] · 1 ← см. A19
└─ отвод p[1611] · 311 ← ↩ A33
Ветвь A29 · p[1518]
├─ отвод p[1482] · 10 ← см. A27
└─ отвод p[1463] · 1443 ← см. A24
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-32",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={438,549683,{14,21,29,36,43,50,58,65,73,80,88,95},{{96,12,555243,550400},{96,12,554523,548267}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-32",
        {{{10,28,1,0},{132,29,1,0}},3,1,2,1,56,1,-1,-1,1,0},
        {6,13,5957,5888,9,13},
        {3,3,3,3,3,3,3,3},8,13,22986,hallGains,&service};

// SOFT KNOB → RT LOW, RT MID (signed Q8).
static constexpr SoftRoute70 soft[]={{10,256},{11,128}};
static constexpr Options options=[]{
    Options o{};
    o.soft=soft;
    o.softCount=std::size(soft);
    return o;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,556,"FX ADJ + 5 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Graph, SoftKnob70, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,488,537,532,"SIZE 34.7 M"), Graph, HallSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,607,394,"PDELAY  18 MS"), Graph, Normal, {
        {808, Predelay70, {{394,47593}}},
        {1765, Predelay70, {{394,47593}}},
    }},
    {dial(6,497,527,516,"HC 5.28 KHZ"), Graph, HighCut70, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(8,462,561,511,"CHORUSING 49"), Graph, HallDepth, {}},
    {dial(10,496,527,500,"RT LOW   .97 S"), Controller, Normal, {}},
    {dial(11,496,527,499,"RT MID   .79 S"), Controller, Normal, {}},
    {dial(12,497,527,512,"XOVER 3.73 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,509,"RT HC 2.81 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,511,"RTL STOP 2.5 S"), Controller, Normal, {}},
    {dial(15,496,527,511,"RTM STOP 2.5 S"), Controller, Normal, {}},
    {dial(20,462,561,487,"DIFFUSION 25"), Controller, Normal, {}},
    {dial(21,462,561,529,"ATTACK 67"), Controller, Normal, {}},
    {dial(22,462,561,535,"DEFINITION 73"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,516,"L1 RFL -7.0 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,507,"L2 RFL -13 DB"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,518,"R1 RFL -6.0 DB"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,501,"R2 RFL -19 DB"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,653,479,"L1 RFL 32.9 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,653,574,"L2 RFL 152 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,653,491,"R1 RFL 43.2 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,653,609,"R2 RFL 244 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-32",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-32","3-32 SOFT SPACE",70,33854,1,2079,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_hall, factory::layoutPCM70_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
