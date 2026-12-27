#pragma once
// PCM70 · 70-3-52 · 3-52 BRASS PLATE
// Один пресет. Общая арифметика в algorithms/PCM70/plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_plate(Dsp &,uint32_t,int,int);
namespace p70_3_52 {

static constexpr Patch dsp{kernel_PCM70_plate, "PCM70/plate", R"DSP(PCM70 · 3-52 BRASS PLATE
33854 Гц · входов 1 · выходов 2 · 1947 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Детектор пиков → огибающая → усиления обратной связи

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      552   FX ADJ + 1 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Graph · SoftKnob70
   3     491 … 532      528   SIZE 31.9 M             Graph · PlateSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 488      393   PDELAY  16 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      517   RT LOW   2.7 S          Graph · RoomRT
  11     496 … 527      510   RT MID   1.4 S          Graph · RoomRT
  12     497 … 527      511   XOVER 3.41 KHZ          Controller
  13     496 … 527      520   RT HC 7.47 KHZ          Controller
  14     496 … 527      496   RTL STOP .26 S          Controller
  15     496 … 527      496   RTM STOP .26 S          Controller
  20     462 … 561      549   DIFFUSION 87            Graph · RoomFilter
  21     462 … 561      489   ATTACK 27               Controller
  22     462 … 561      498   DEFINITION 36           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 599      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 599      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 599      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 599      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 599      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 599      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Пластина. Амплитуда входа управляет аттенюаторами обратной связи через детектор пиков.
Память · записей A = 27, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[872] · 1 ← A14 · p[960] · сумма
│  ├─ отвод p[872] · 1 ← ↩ A14
│  ├─ отвод p[635] · 264 ← A9 · p[436] · сумма
│  │  ├─ отвод p[346] · 624 ← A8 · p[398] · сумма
│  │  │  ├─ отвод p[174] · 310 ← A7 · p[228] · сумма
│  │  │  │  ├─ отвод p[102] · 123 ← A5 · p[155] · сумма
│  │  │  │  │  ├─ отвод p[48] · 39 ← см. A3
│  │  │  │  │  ├─ отвод p[14] · 545 ← см. A1
│  │  │  │  │  └─ отвод p[102] · 123 ← ↩ A5
│  │  │  │  ├─ отвод p[48] · 39 ← A3 · p[83] · сумма
│  │  │  │  │  ├─ отвод p[14] · 545 ← см. A1
│  │  │  │  │  └─ отвод p[48] · 39 ← ↩ A3
│  │  │  │  ├─ отвод p[14] · 545 ← A1 · p[26]
│  │  │  │  │  └─ вход L
│  │  │  │  └─ отвод p[174] · 310 ← ↩ A7
│  │  │  ├─ отвод p[102] · 123 ← см. A5
│  │  │  ├─ отвод p[48] · 39 ← см. A3
│  │  │  ├─ отвод p[14] · 545 ← см. A1
│  │  │  ├─ отвод p[247] · 2226 ← A24 · p[1535] · сумма
│  │  │  │  ├─ отвод p[1446] · 2481 ← A23 · p[1497] · сумма
│  │  │  │  │  ├─ отвод p[1358] · 4782 ← см. A21
│  │  │  │  │  ├─ отвод p[1432] · 1 ← см. A22
│  │  │  │  │  └─ отвод p[1446] · 2481 ← ↩ A23
│  │  │  │  ├─ отвод p[1358] · 4782 ← A21 · p[1377] · сумма
│  │  │  │  │  ├─ отвод p[1287] · 686 ← см. A20
│  │  │  │  │  ├─ отвод p[1234] · 1907 ← см. A26
│  │  │  │  │  ├─ отвод p[1161] · 259 ← см. A19
│  │  │  │  │  ├─ отвод p[1088] · 152 ← см. A17
│  │  │  │  │  ├─ отвод p[1014] · 45 ← см. A15
│  │  │  │  │  └─ отвод p[980] · 545 ← см. A1
│  │  │  │  └─ отвод p[1432] · 1 ← A22 · p[1462] · сумма
│  │  │  │     ├─ отвод p[1358] · 4782 ← см. A21
│  │  │  │     └─ отвод p[1432] · 1 ← ↩ A22
│  │  │  └─ отвод p[346] · 624 ← ↩ A8
│  │  ├─ отвод p[174] · 310 ← см. A7
│  │  ├─ отвод p[102] · 123 ← см. A5
│  │  ├─ отвод p[48] · 39 ← см. A3
│  │  ├─ отвод p[14] · 545 ← см. A1
│  │  └─ отвод p[247] · 2226 ← см. A24
│  ├─ отвод p[671] · 1794 ← см. A9
│  ├─ отвод p[685] · 3330 ← см. A9
│  ├─ отвод p[696] · 658 ← A12 · p[616] · сумма
│  │  ├─ отвод p[455] · 1 ← A10 · p[484] · сумма
│  │  │  ├─ отвод p[417] · 4157 ← см. A9
│  │  │  └─ отвод p[455] · 1 ← ↩ A10
│  │  ├─ отвод p[503] · 1 ← A11 · p[552] · сумма
│  │  │  ├─ отвод p[455] · 1 ← см. A10
│  │  │  └─ отвод p[503] · 1 ← ↩ A11
│  │  └─ отвод p[564] · 1305 ← ↩ A12
│  ├─ отвод p[707] · 990 ← A13 · p[652] · сумма
│  │  ├─ отвод p[564] · 1305 ← см. A12
│  │  ├─ отвод p[455] · 1 ← см. A10
│  │  └─ отвод p[503] · 1 ← см. A11
│  ├─ отвод p[718] · 2728 ← см. A13
│  ├─ отвод p[729] · 664 ← A25 · p[1605] · сумма
│  │  ├─ отвод p[1516] · 3476 ← см. A13
│  │  └─ отвод p[1555] · 2188 ← ↩ A25
│  ├─ отвод p[740] · 208 ← A26 · p[1641] · сумма
│  │  ├─ отвод p[1555] · 2188 ← см. A25
│  │  └─ отвод p[1516] · 3476 ← см. A13
│  ├─ отвод p[751] · 1828 ← см. A26
│  ├─ отвод p[762] · 928 ← см. A21
│  ├─ отвод p[773] · 2307 ← см. A21
│  ├─ отвод p[784] · 3859 ← см. A21
│  ├─ отвод p[795] · 923 ← см. A23
│  ├─ отвод p[806] · 2374 ← см. A23
│  ├─ отвод p[817] · 1451 ← см. A24
│  ├─ отвод p[174] · 310 ← см. A7
│  ├─ отвод p[102] · 123 ← см. A5
│  ├─ отвод p[48] · 39 ← см. A3
│  └─ отвод p[14] · 545 ← см. A1
├─ отвод p[635] · 264 ← см. A9
├─ отвод p[671] · 1794 ← см. A9
├─ отвод p[685] · 3330 ← см. A9
├─ отвод p[696] · 658 ← см. A12
├─ отвод p[707] · 990 ← см. A13
├─ отвод p[718] · 2728 ← см. A13
├─ отвод p[729] · 664 ← см. A25
├─ отвод p[740] · 208 ← см. A26
├─ отвод p[751] · 1828 ← см. A26
├─ отвод p[762] · 928 ← см. A21
├─ отвод p[773] · 2307 ← см. A21
├─ отвод p[784] · 3859 ← см. A21
├─ отвод p[795] · 923 ← см. A23
├─ отвод p[806] · 2374 ← см. A23
├─ отвод p[817] · 1451 ← см. A24
├─ отвод p[174] · 310 ← см. A7
├─ отвод p[102] · 123 ← см. A5
├─ отвод p[48] · 39 ← см. A3
└─ отвод p[14] · 545 ← см. A1
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1843] · 1 ← A27 · p[1931] · сумма
   │  ├─ отвод p[1843] · 1 ← ↩ A27
   │  ├─ отвод p[1625] · 1086 ← см. A9
   │  ├─ отвод p[1661] · 2436 ← см. A9
   │  ├─ отвод p[1674] · 4056 ← см. A9
   │  ├─ отвод p[1684] · 169 ← см. A13
   │  ├─ отвод p[1694] · 1884 ← см. A13
   │  ├─ отвод p[1704] · 3420 ← см. A13
   │  ├─ отвод p[1714] · 1659 ← см. A25
   │  ├─ отвод p[1724] · 1075 ← см. A26
   │  ├─ отвод p[1734] · 563 ← A20 · p[1339] · сумма
   │  │  ├─ отвод p[1234] · 1907 ← см. A26
   │  │  ├─ отвод p[1161] · 259 ← A19 · p[1215] · сумма
   │  │  │  ├─ отвод p[1088] · 152 ← A17 · p[1142] · сумма
   │  │  │  │  ├─ отвод p[1014] · 45 ← см. A15
   │  │  │  │  ├─ отвод p[980] · 545 ← см. A1
   │  │  │  │  └─ отвод p[1088] · 152 ← ↩ A17
   │  │  │  ├─ отвод p[1014] · 45 ← A15 · p[1069] · сумма
   │  │  │  │  ├─ отвод p[980] · 545 ← см. A1
   │  │  │  │  └─ отвод p[1014] · 45 ← ↩ A15
   │  │  │  ├─ отвод p[980] · 545 ← см. A1
   │  │  │  └─ отвод p[1161] · 259 ← ↩ A19
   │  │  ├─ отвод p[1088] · 152 ← см. A17
   │  │  ├─ отвод p[1014] · 45 ← см. A15
   │  │  ├─ отвод p[980] · 545 ← см. A1
   │  │  └─ отвод p[1287] · 686 ← ↩ A20
   │  ├─ отвод p[1744] · 1727 ← см. A21
   │  ├─ отвод p[1754] · 3285 ← см. A21
   │  ├─ отвод p[1764] · 4731 ← см. A21
   │  ├─ отвод p[1774] · 1553 ← см. A23
   │  ├─ отвод p[1784] · 590 ← см. A24
   │  ├─ отвод p[1794] · 2210 ← см. A24
   │  ├─ отвод p[1161] · 259 ← см. A19
   │  ├─ отвод p[1088] · 152 ← см. A17
   │  ├─ отвод p[1014] · 45 ← см. A15
   │  └─ отвод p[980] · 545 ← см. A1
   ├─ отвод p[1625] · 1086 ← см. A9
   ├─ отвод p[1661] · 2436 ← см. A9
   ├─ отвод p[1674] · 4056 ← см. A9
   ├─ отвод p[1684] · 169 ← см. A13
   ├─ отвод p[1694] · 1884 ← см. A13
   ├─ отвод p[1704] · 3420 ← см. A13
   ├─ отвод p[1714] · 1659 ← см. A25
   ├─ отвод p[1724] · 1075 ← см. A26
   ├─ отвод p[1734] · 563 ← см. A20
   ├─ отвод p[1744] · 1727 ← см. A21
   ├─ отвод p[1754] · 3285 ← см. A21
   ├─ отвод p[1764] · 4731 ← см. A21
   ├─ отвод p[1774] · 1553 ← см. A23
   ├─ отвод p[1784] · 590 ← см. A24
   ├─ отвод p[1794] · 2210 ← см. A24
   ├─ отвод p[1161] · 259 ← см. A19
   ├─ отвод p[1088] · 152 ← см. A17
   ├─ отвод p[1014] · 45 ← см. A15
   └─ отвод p[980] · 545 ← см. A1
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-3-52",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={121,559312,{14,21,29,36,43,50,58,65,73,80,88,95},{{128,9,562036,559448},{352,9,562055,557831}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-3-52",
        {},
        {7,22,3449,5888,3,22},
        {16,16,16,16,16,16,16,16,16,16},10,0,0,plateGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {133244,22,16,16},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {80,49,true,false},
        // Factory duration calculation in controller cycles.
        1876};

// SOFT KNOB → RT LOW, RT MID (signed Q8).
static constexpr SoftRoute70 soft[]={{10,256},{11,256}};
static constexpr Options options=[]{
    Options o{};
    o.soft=soft;
    o.softCount=std::size(soft);
    return o;
}();

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,552,"FX ADJ + 1 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Graph, SoftKnob70, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,491,532,528,"SIZE 31.9 M"), Graph, PlateSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,488,393,"PDELAY  16 MS"), Graph, Normal, {
        {14, Predelay70, {{393,39276}}},
        {980, Predelay70, {{393,39276}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,517,"RT LOW   2.7 S"), Graph, RoomRT, {}},
    {dial(11,496,527,510,"RT MID   1.4 S"), Graph, RoomRT, {}},
    {dial(12,497,527,511,"XOVER 3.41 KHZ"), Controller, Normal, {}},
    {dial(13,496,527,520,"RT HC 7.47 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .26 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .26 S"), Controller, Normal, {}},
    {dial(20,462,561,549,"DIFFUSION 87"), Graph, RoomFilter, {}},
    {dial(21,462,561,489,"ATTACK 27"), Controller, Normal, {}},
    {dial(22,462,561,498,"DEFINITION 36"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,599,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,599,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,599,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,599,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,599,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,599,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-3-52",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-3-52","3-52 BRASS PLATE",70,33854,1,1947,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
