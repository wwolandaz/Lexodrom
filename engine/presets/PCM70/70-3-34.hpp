#pragma once
// PCM70 · 70-3-34 · 3-34 SOFT ECHOES
// Один пресет. Общая арифметика в algorithms/PCM70/hall.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_hall(Dsp &,uint32_t,int,int);
namespace p70_3_34 {

static constexpr Patch dsp{kernel_PCM70_hall, "PCM70/hall", R"DSP(PCM70 · 3-34 SOFT ECHOES
33854 Гц · входов 1 · выходов 2 · 2079 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
├─ Детектор пиков → огибающая → усиления обратной связи
└─ CHORUSING → интервал и скорость двух головок Hall
Hall · глубина 3, интервал 1. Головки (база, фаза, скорость, рост) · (16,16,2,1) и (144,3,3,0).

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      555   FX ADJ + 4 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Graph · SoftKnob70
   3     488 … 537      534   SIZE 36.2 M             Graph · HallSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 598      461   PDELAY 152 MS           Graph
   6     497 … 527      519   HC 6.83 KHZ             Graph · HighCut70
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
   8     462 … 561      520   CHORUSING 58            Graph · HallDepth
  10     496 … 527      506   RT LOW   1.6 S          Controller
  11     496 … 527      498   RT MID   .72 S          Controller
  12     497 … 527      504   XOVER 1.55 KHZ          Controller
  13     496 … 527      508   RT HC 2.53 KHZ          Controller
  14     496 … 527      496   RTL STOP .45 S          Controller
  15     496 … 527      496   RTM STOP .45 S          Controller
  20     462 … 561      536   DIFFUSION 74            Controller
  21     462 … 561      485   ATTACK 23               Controller
  22     462 … 561      483   DEFINITION 21           Controller
  30     477 … 547      512   LVL MST     0           Graph
  31     495 … 530      520   L1 RFL -5.0 DB          Graph · ReflectLevel70
  32     495 … 530      513   L2 RFL -8.5 DB          Graph · ReflectLevel70
  33     495 … 530      520   R1 RFL -5.0 DB          Graph · ReflectLevel70
  34     495 … 530      512   R2 RFL -9.0 DB          Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 651      480   L1 RFL 33.4 MS          Graph · ReflectTime70
  42     400 … 651      545   L2 RFL  97 MS           Graph · ReflectTime70
  43     400 … 651      474   R1 RFL 28.7 MS          Graph · ReflectTime70
  44     400 … 651      559   R2 RFL 122 MS           Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Зал. Две пары отводов смешиваются по фазе 0…32. Огибающая меняет усиление в обратных связях.
Память · записей A = 36, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[924] · 92 ← A8 · p[331] · сумма
│  ├─ отвод p[217] · 1283 ← A10 · p[405] · сумма
│  │  ├─ отвод p[291] · 877 ← A12 · p[481] · сумма
│  │  │  ├─ отвод p[365] · 1304 ← A13 · p[590] · сумма
│  │  │  │  ├─ отвод p[439] · 15 ← A11 · p[420] · сумма
│  │  │  │  │  ├─ отвод p[384] · 10 ← см. A9
│  │  │  │  │  └─ отвод p[365] · 1304 ← ↩ A13
│  │  │  │  └─ отвод p[458] · 16 ← см. A11
│  │  │  └─ отвод p[384] · 10 ← A9 · p[346] · сумма
│  │  │     ├─ отвод p[310] · 10 ← A7 · p[272] · сумма
│  │  │     │  ├─ отвод p[236] · 316 ← см. A6
│  │  │     │  └─ отвод p[217] · 1283 ← ↩ A10
│  │  │     └─ отвод p[291] · 877 ← ↩ A12
│  │  └─ отвод p[310] · 10 ← см. A7
│  └─ отвод p[236] · 316 ← A6 · p[257] · сумма
│     ├─ отвод p[143] · 10 ← A3 · p[87] · сумма
│     │  ├─ отвод p[14] · 1742 ← A2 · p[63] · сумма
│     │  │  ├─ отвод p[28] · 703 ← A5 · p[198] · сумма
│     │  │  │  ├─ отвод p[162] · 1212 ← см. A17
│     │  │  │  └─ отвод p[143] · 10 ← ↩ A3
│     │  │  └─ отвод p[14] · 1742 ← ↩ A2
│     │  └─ отвод p[28] · 703 ← см. A5
│     └─ отвод p[162] · 1212 ← A17 · p[715] · сумма
│        ├─ отвод p[624] · 371 ← A16 · p[679] · сумма
│        │  ├─ отвод p[643] · 3 ← A15 · p[664] · сумма
│        │  │  ├─ отвод p[550] · 225 ← см. A14
│        │  │  └─ отвод p[569] · 2 ← см. A36
│        │  └─ отвод p[624] · 371 ← ↩ A16
│        └─ отвод p[643] · 3 ← см. A15
├─ отвод p[973] · 10 ← см. A17
├─ отвод p[984] · 10 ← см. A6
├─ отвод p[995] · 10 ← A23 · p[1246] · сумма
│  ├─ отвод p[1130] · 10 ← A21 · p[1170] · сумма
│  │  ├─ отвод p[1061] · 1814 ← A20 · p[1111] · сумма
│  │  │  ├─ отвод p[1076] · 478 ← A22 · p[1185] · сумма
│  │  │  │  ├─ отвод p[1149] · 1447 ← A34 · p[1701] · сумма
│  │  │  │  │  ├─ отвод p[1611] · 311 ← см. A33
│  │  │  │  │  └─ отвод p[1630] · 3 ← см. A32
│  │  │  │  └─ отвод p[1130] · 10 ← ↩ A21
│  │  │  └─ отвод p[1061] · 1814 ← ↩ A20
│  │  └─ отвод p[1076] · 478 ← см. A22
│  └─ отвод p[1149] · 1447 ← см. A34
├─ отвод p[1006] · 1139 ← A4 · p[183] · сумма
│  ├─ отвод p[74] · 0 ← A1 · p[50]
│  │  └─ вход L
│  └─ отвод p[106] · 1 ← ↩ A4
└─ отвод p[1017] · 3285 ← см. A4
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1852] · 0 ← A26 · p[1429] · сумма
   │  ├─ отвод p[1315] · 1355 ← A28 · p[1503] · сумма
   │  │  ├─ отвод p[1389] · 775 ← A30 · p[1577] · сумма
   │  │  │  ├─ отвод p[1463] · 1507 ← A24 · p[1355] · сумма
   │  │  │  │  ├─ отвод p[1204] · 18 ← см. A29
   │  │  │  │  └─ отвод p[1223] · 17 ← см. A29
   │  │  │  └─ отвод p[1482] · 10 ← A27 · p[1444] · сумма
   │  │  │     ├─ отвод p[1408] · 10 ← см. A25
   │  │  │     └─ отвод p[1389] · 775 ← ↩ A30
   │  │  └─ отвод p[1408] · 10 ← A25 · p[1370] · сумма
   │  │     ├─ отвод p[1334] · 326 ← см. A23
   │  │     └─ отвод p[1315] · 1355 ← ↩ A28
   │  └─ отвод p[1334] · 326 ← см. A23
   ├─ отвод p[1885] · 122 ← см. A34
   ├─ отвод p[1898] · 316 ← см. A23
   ├─ отвод p[1908] · 306 ← см. A6
   ├─ отвод p[1938] · 978 ← см. A4
   └─ отвод p[1951] · 4097 ← см. A4
Ветвь A14 · p[605]
├─ отвод p[569] · 2 ← A36 · p[1865] · сумма
│  ├─ отвод p[1721] · 0 ← см. A26
│  ├─ отвод p[1765] · 5169 ← см. A4
│  ├─ отвод p[1685] · 1 ← A35 · p[1778] · сумма
│  │  ├─ отвод p[1685] · 1 ← ↩ A35
│  │  └─ отвод p[1721] · 0 ← см. A26
│  └─ отвод p[1839] · 1 ← ↩ A36
└─ отвод p[550] · 225 ← ↩ A14
Ветвь A33 · p[1666]
├─ отвод p[1630] · 3 ← A32 · p[1651] · сумма
│  ├─ отвод p[1537] · 193 ← A31 · p[1592] · сумма
│  │  ├─ отвод p[1556] · 1 ← A19 · p[941] · сумма
│  │  │  ├─ отвод p[734] · 1274 ← см. A8
│  │  │  ├─ отвод p[808] · 5169 ← см. A4
│  │  │  └─ отвод p[698] · 1 ← A18 · p[822] · сумма
│  │  │     ├─ отвод p[698] · 1 ← ↩ A18
│  │  │     └─ отвод p[734] · 1274 ← см. A8
│  │  └─ отвод p[1537] · 193 ← ↩ A31
│  └─ отвод p[1556] · 1 ← см. A19
└─ отвод p[1611] · 311 ← ↩ A33
Ветвь A29 · p[1518]
├─ отвод p[1482] · 10 ← см. A27
└─ отвод p[1463] · 1507 ← см. A24
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-34",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={23,549101,{14,21,29,36,43,50,58,65,73,80,88,95},{{336,5,555636,552533},{272,5,554378,550237}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-34",
        {{{16,16,2,1},{144,3,3,0}},3,3,1,1,57,1,-1,-1,1,2047},
        {7,14,6553,5888,1,14},
        {2,2,2,2,2,2,2,2},8,7,27620,hallGains,&service};

// SOFT KNOB → RT LOW, RT MID, RT HC, DIFFUSION, ATTACK, DEFINITION (signed Q8).
static constexpr SoftRoute70 soft[]={{10,128},{11,128},{13,16},{20,-256},{21,128},{22,256}};
static constexpr Options options=[]{
    Options o{};
    o.soft=soft;
    o.softCount=std::size(soft);
    return o;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,555,"FX ADJ + 4 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Graph, SoftKnob70, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,488,537,534,"SIZE 36.2 M"), Graph, HallSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,598,461,"PDELAY 152 MS"), Graph, Normal, {
        {808, Predelay70, {{461,42322}}},
        {1765, Predelay70, {{461,42322}}},
    }},
    {dial(6,497,527,519,"HC 6.83 KHZ"), Graph, HighCut70, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(8,462,561,520,"CHORUSING 58"), Graph, HallDepth, {}},
    {dial(10,496,527,506,"RT LOW   1.6 S"), Controller, Normal, {}},
    {dial(11,496,527,498,"RT MID   .72 S"), Controller, Normal, {}},
    {dial(12,497,527,504,"XOVER 1.55 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,508,"RT HC 2.53 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .45 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .45 S"), Controller, Normal, {}},
    {dial(20,462,561,536,"DIFFUSION 74"), Controller, Normal, {}},
    {dial(21,462,561,485,"ATTACK 23"), Controller, Normal, {}},
    {dial(22,462,561,483,"DEFINITION 21"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Graph, Normal, {}},
    {dial(31,495,530,520,"L1 RFL -5.0 DB"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,513,"L2 RFL -8.5 DB"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,520,"R1 RFL -5.0 DB"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,512,"R2 RFL -9.0 DB"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,651,480,"L1 RFL 33.4 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,651,545,"L2 RFL  97 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,651,474,"R1 RFL 28.7 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,651,559,"R2 RFL 122 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-34",28,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-34","3-34 SOFT ECHOES",70,33854,1,2079,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_hall, factory::layoutPCM70_hallDefaults);
static constexpr Preset preset = factory::bind(description, initial);
}
}
