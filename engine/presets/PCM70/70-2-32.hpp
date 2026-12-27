#pragma once
// PCM70 · 70-2-32 · 2-32 GYMNASIUM
// Один пресет. Общая арифметика в algorithms/PCM70/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_hall(Dsp &,uint32_t,int,int);
namespace p70_2_32 {

static constexpr Patch dsp{kernel_PCM70_hall, "PCM70/hall", R"DSP(PCM70 · 2-32 GYMNASIUM
33854 Гц · входов 1 · выходов 2 · 2079 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
├─ Детектор пиков → огибающая → усиления обратной связи
└─ CHORUSING → интервал и скорость двух головок Hall
Hall · глубина 2, интервал 1. Головки (база, фаза, скорость, рост) · (18,8,2,1) и (140,6,2,1).

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      557   FX ADJ + 6 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     488 … 537      515   SIZE 22.7 M             Graph · HallSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 638      427   PDELAY  84 MS           Graph
   6     497 … 527      511   HC 3.41 KHZ             Graph · HighCut70
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
   8     462 … 561      518   CHORUSING 56            Graph · HallDepth
  10     496 … 527      518   RT LOW   3.2 S          Controller
  11     496 … 527      524   RT MID   9.0 S          Controller
  12     497 … 527      502   XOVER 1.12 KHZ          Controller
  13     496 … 527      512   RT HC 3.73 KHZ          Controller
  14     496 … 527      511   RTL STOP 1.6 S          Controller
  15     496 … 527      511   RTM STOP 1.6 S          Controller
  20     462 … 561      510   DIFFUSION 48            Controller
  21     462 … 561      520   ATTACK 58               Controller
  22     462 … 561      551   DEFINITION 89           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      519   L1 RFL -5.5 DB          Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      519   R1 RFL -5.5 DB          Graph · ReflectLevel70
  34     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 674      482   L1 RFL 35.2 MS          Graph · ReflectTime70
  42     400 … 674      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 674      489   R1 RFL 41.4 MS          Graph · ReflectTime70
  44     400 … 674      400   R2 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Зал. Две пары отводов смешиваются по фазе 0…32. Огибающая меняет усиление в обратных связях.
Память · записей A = 36, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[924] · 57 ← A8 · p[331] · сумма
│  ├─ отвод p[217] · 803 ← A10 · p[405] · сумма
│  │  ├─ отвод p[291] · 549 ← A12 · p[481] · сумма
│  │  │  ├─ отвод p[365] · 816 ← A13 · p[590] · сумма
│  │  │  │  ├─ отвод p[439] · 17 ← A11 · p[420] · сумма
│  │  │  │  │  ├─ отвод p[384] · 6 ← см. A9
│  │  │  │  │  └─ отвод p[365] · 816 ← ↩ A13
│  │  │  │  └─ отвод p[458] · 18 ← см. A11
│  │  │  └─ отвод p[384] · 6 ← A9 · p[346] · сумма
│  │  │     ├─ отвод p[310] · 7 ← A7 · p[272] · сумма
│  │  │     │  ├─ отвод p[236] · 197 ← см. A6
│  │  │     │  └─ отвод p[217] · 803 ← ↩ A10
│  │  │     └─ отвод p[291] · 549 ← ↩ A12
│  │  └─ отвод p[310] · 7 ← см. A7
│  └─ отвод p[236] · 197 ← A6 · p[257] · сумма
│     ├─ отвод p[143] · 7 ← A3 · p[87] · сумма
│     │  ├─ отвод p[14] · 1090 ← A2 · p[63] · сумма
│     │  │  ├─ отвод p[28] · 440 ← A5 · p[198] · сумма
│     │  │  │  ├─ отвод p[162] · 758 ← см. A17
│     │  │  │  └─ отвод p[143] · 7 ← ↩ A3
│     │  │  └─ отвод p[14] · 1090 ← ↩ A2
│     │  └─ отвод p[28] · 440 ← см. A5
│     └─ отвод p[162] · 758 ← A17 · p[715] · сумма
│        ├─ отвод p[624] · 371 ← A16 · p[679] · сумма
│        │  ├─ отвод p[643] · 3 ← A15 · p[664] · сумма
│        │  │  ├─ отвод p[550] · 225 ← см. A14
│        │  │  └─ отвод p[569] · 2 ← см. A36
│        │  └─ отвод p[624] · 371 ← ↩ A16
│        └─ отвод p[643] · 3 ← см. A15
├─ отвод p[973] · 6 ← см. A17
├─ отвод p[984] · 6 ← см. A6
├─ отвод p[995] · 6 ← A23 · p[1246] · сумма
│  ├─ отвод p[1130] · 7 ← A21 · p[1170] · сумма
│  │  ├─ отвод p[1061] · 1135 ← A20 · p[1111] · сумма
│  │  │  ├─ отвод p[1076] · 299 ← A22 · p[1185] · сумма
│  │  │  │  ├─ отвод p[1149] · 905 ← A34 · p[1701] · сумма
│  │  │  │  │  ├─ отвод p[1611] · 311 ← см. A33
│  │  │  │  │  └─ отвод p[1630] · 3 ← см. A32
│  │  │  │  └─ отвод p[1130] · 7 ← ↩ A21
│  │  │  └─ отвод p[1061] · 1135 ← ↩ A20
│  │  └─ отвод p[1076] · 299 ← см. A22
│  └─ отвод p[1149] · 905 ← см. A34
└─ отвод p[1006] · 1195 ← A4 · p[183] · сумма
   ├─ отвод p[74] · 0 ← A1 · p[50]
   │  └─ вход L
   └─ отвод p[106] · 1 ← ↩ A4
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1852] · 0 ← A26 · p[1429] · сумма
   │  ├─ отвод p[1315] · 848 ← A28 · p[1503] · сумма
   │  │  ├─ отвод p[1389] · 485 ← A30 · p[1577] · сумма
   │  │  │  ├─ отвод p[1463] · 943 ← A24 · p[1355] · сумма
   │  │  │  │  ├─ отвод p[1204] · 12 ← см. A29
   │  │  │  │  └─ отвод p[1223] · 13 ← см. A29
   │  │  │  └─ отвод p[1482] · 6 ← A27 · p[1444] · сумма
   │  │  │     ├─ отвод p[1408] · 6 ← см. A25
   │  │  │     └─ отвод p[1389] · 485 ← ↩ A30
   │  │  └─ отвод p[1408] · 6 ← A25 · p[1370] · сумма
   │  │     ├─ отвод p[1334] · 204 ← см. A23
   │  │     └─ отвод p[1315] · 848 ← ↩ A28
   │  └─ отвод p[1334] · 204 ← см. A23
   ├─ отвод p[1885] · 76 ← см. A34
   ├─ отвод p[1898] · 197 ← см. A23
   ├─ отвод p[1908] · 191 ← см. A6
   └─ отвод p[1938] · 1402 ← см. A4
Ветвь A14 · p[605]
├─ отвод p[569] · 2 ← A36 · p[1865] · сумма
│  ├─ отвод p[1721] · 0 ← см. A26
│  ├─ отвод p[1765] · 2857 ← см. A4
│  ├─ отвод p[1685] · 1 ← A35 · p[1778] · сумма
│  │  ├─ отвод p[1685] · 1 ← ↩ A35
│  │  └─ отвод p[1721] · 0 ← см. A26
│  └─ отвод p[1839] · 1 ← ↩ A36
└─ отвод p[550] · 225 ← ↩ A14
Ветвь A33 · p[1666]
├─ отвод p[1630] · 3 ← A32 · p[1651] · сумма
│  ├─ отвод p[1537] · 193 ← A31 · p[1592] · сумма
│  │  ├─ отвод p[1556] · 1 ← A19 · p[941] · сумма
│  │  │  ├─ отвод p[734] · 797 ← см. A8
│  │  │  ├─ отвод p[808] · 2857 ← см. A4
│  │  │  └─ отвод p[698] · 1 ← A18 · p[822] · сумма
│  │  │     ├─ отвод p[698] · 1 ← ↩ A18
│  │  │     └─ отвод p[734] · 797 ← см. A8
│  │  └─ отвод p[1537] · 193 ← ↩ A31
│  └─ отвод p[1556] · 1 ← см. A19
└─ отвод p[1611] · 311 ← ↩ A33
Ветвь A29 · p[1518]
├─ отвод p[1482] · 6 ← см. A27
└─ отвод p[1463] · 943 ← см. A24
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-32",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={259,554341,{14,21,29,36,43,50,58,65,73,80,88,95},{{192,8,552216,548000},{112,8,553081,550133}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-32",
        {{{18,8,2,1},{140,6,2,1}},3,2,1,1,29,1,-1,-1,0,2047},
        {8,20,512,5376,20,20},
        {3,3,3,3,3,3,3,3},8,15,27426,hallGains,&service};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,557,"FX ADJ + 6 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,488,537,515,"SIZE 22.7 M"), Graph, HallSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,638,427,"PDELAY  84 MS"), Graph, Normal, {
        {808, Predelay70, {{427,50860}}},
        {1765, Predelay70, {{427,50860}}},
    }},
    {dial(6,497,527,511,"HC 3.41 KHZ"), Graph, HighCut70, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(8,462,561,518,"CHORUSING 56"), Graph, HallDepth, {}},
    {dial(10,496,527,518,"RT LOW   3.2 S"), Controller, Normal, {}},
    {dial(11,496,527,524,"RT MID   9.0 S"), Controller, Normal, {}},
    {dial(12,497,527,502,"XOVER 1.12 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,512,"RT HC 3.73 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,511,"RTL STOP 1.6 S"), Controller, Normal, {}},
    {dial(15,496,527,511,"RTM STOP 1.6 S"), Controller, Normal, {}},
    {dial(20,462,561,510,"DIFFUSION 48"), Controller, Normal, {}},
    {dial(21,462,561,520,"ATTACK 58"), Controller, Normal, {}},
    {dial(22,462,561,551,"DEFINITION 89"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,519,"L1 RFL -5.5 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,519,"R1 RFL -5.5 DB"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,674,482,"L1 RFL 35.2 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,674,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,674,489,"R1 RFL 41.4 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,674,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-32",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-32","2-32 GYMNASIUM",70,33854,1,2079,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};

// Остаточные стартовые значения по индексам графа.
static const auto initial = factory::recall(description, factory::layoutPCM70_hall, factory::layoutPCM70_hallDefaults, {
    {1288, 0}, {1293, 0},
});
static constexpr Preset preset = factory::bind(description, initial);
}
}
