#pragma once
// PCM70 · 70-2-50 · 2-50 RICH PLATE
// Один пресет. Общая арифметика в algorithms/PCM70/plate.cpp.
#include "factory_defaults.hpp"
#include "bindings.hpp"

namespace rg {
Stereo kernel_PCM70_plate(Dsp &,uint32_t,int,int);
namespace p70_2_50 {

static constexpr Patch dsp{kernel_PCM70_plate, "PCM70/plate", R"DSP(PCM70 · 2-50 RICH PLATE
33854 Гц · входов 1 · выходов 2 · 1947 коэффициентов и адресов
Моно → обработка → MIX с прямым сигналом → L/R

Модуляция и контроллеры
└─ Детектор пиков → огибающая → усиления обратной связи

Ключ   Диапазон      Старт    Обозначение на панели   Обработчик
   0     462 … 562      562   MIX 100 % WET           Graph · Wet
   1     461 … 563      551   FX ADJ + 0 DB           Graph · Trim
   2     448 … 575      448   SOFT KNOB   0           Controller
   3     491 … 532      508   SIZE 17.7 M             Graph · PlateSize70
   4     384 … 639      639   GATE OFF                Graph
   5     385 … 638      385   PDELAY   0 MS           Graph
   6     497 … 527      525   HC 12.3 KHZ             Graph · RoomFilter
   7     512 … 513      513   DECAY OPT ON            Graph · EnvelopeSwitch
  10     496 … 527      523   RT LOW   3.6 S          Graph · RoomRT
  11     496 … 527      520   RT MID   2.3 S          Graph · RoomRT
  12     497 … 527      500   XOVER 720 HZ            Controller
  13     496 … 527      524   RT HC 11.1 KHZ          Controller
  14     496 … 527      496   RTL STOP .15 S          Controller
  15     496 … 527      496   RTM STOP .15 S          Controller
  20     462 … 561      551   DIFFUSION 89            Graph · RoomFilter
  21     462 … 561      540   ATTACK 78               Controller
  22     462 … 561      462   DEFINITION  0           Controller
  30     477 … 547      512   LVL MST     0           Controller
  31     495 … 530      495   L1 RFL OFF              Graph · ReflectLevel70
  32     495 … 530      495   L2 RFL OFF              Graph · ReflectLevel70
  33     495 … 530      495   L3 RFL OFF              Graph · ReflectLevel70
  34     495 … 530      495   R1 RFL OFF              Graph · ReflectLevel70
  35     495 … 530      495   R2 RFL OFF              Graph · ReflectLevel70
  36     495 … 530      495   R3 RFL OFF              Graph · ReflectLevel70
  40     206 … 818      512   DLY MST     0           Graph
  41     400 … 662      400   L1 RFL 0.00 MS          Graph · ReflectTime70
  42     400 … 662      400   L2 RFL 0.00 MS          Graph · ReflectTime70
  43     400 … 662      400   L3 RFL 0.00 MS          Graph · ReflectTime70
  44     400 … 662      400   R1 RFL 0.00 MS          Graph · ReflectTime70
  45     400 … 662      400   R2 RFL 0.00 MS          Graph · ReflectTime70
  46     400 … 662      400   R3 RFL 0.00 MS          Graph · ReflectTime70

Дерево сигнала при заводских настройках · от выхода к источникам
Пластина. Амплитуда входа управляет аттенюаторами обратной связи через детектор пиков.
Память · записей A = 27, B = 0. Задержки указаны в отсчётах.
Выход L
├─ отвод p[872] · 1 ← A14 · p[960] · сумма
│  ├─ отвод p[872] · 1 ← ↩ A14
│  ├─ отвод p[635] · 147 ← A9 · p[436] · сумма
│  │  ├─ отвод p[346] · 346 ← A8 · p[398] · сумма
│  │  │  ├─ отвод p[174] · 172 ← A7 · p[228] · сумма
│  │  │  │  ├─ отвод p[102] · 68 ← A5 · p[155] · сумма
│  │  │  │  │  ├─ отвод p[48] · 21 ← см. A3
│  │  │  │  │  ├─ отвод p[14] · 1 ← см. A1
│  │  │  │  │  └─ отвод p[102] · 68 ← ↩ A5
│  │  │  │  ├─ отвод p[48] · 21 ← A3 · p[83] · сумма
│  │  │  │  │  ├─ отвод p[14] · 1 ← см. A1
│  │  │  │  │  └─ отвод p[48] · 21 ← ↩ A3
│  │  │  │  ├─ отвод p[14] · 1 ← A1 · p[26]
│  │  │  │  │  └─ вход L
│  │  │  │  └─ отвод p[174] · 172 ← ↩ A7
│  │  │  ├─ отвод p[102] · 68 ← см. A5
│  │  │  ├─ отвод p[48] · 21 ← см. A3
│  │  │  ├─ отвод p[14] · 1 ← см. A1
│  │  │  ├─ отвод p[247] · 1244 ← A24 · p[1535] · сумма
│  │  │  │  ├─ отвод p[1446] · 1378 ← A23 · p[1497] · сумма
│  │  │  │  │  ├─ отвод p[1358] · 2657 ← см. A21
│  │  │  │  │  ├─ отвод p[1432] · 1 ← см. A22
│  │  │  │  │  └─ отвод p[1446] · 1378 ← ↩ A23
│  │  │  │  ├─ отвод p[1358] · 2657 ← A21 · p[1377] · сумма
│  │  │  │  │  ├─ отвод p[1287] · 381 ← см. A20
│  │  │  │  │  ├─ отвод p[1234] · 1059 ← см. A26
│  │  │  │  │  ├─ отвод p[1161] · 144 ← см. A19
│  │  │  │  │  ├─ отвод p[1088] · 85 ← см. A17
│  │  │  │  │  ├─ отвод p[1014] · 25 ← см. A15
│  │  │  │  │  └─ отвод p[980] · 1 ← см. A1
│  │  │  │  └─ отвод p[1432] · 1 ← A22 · p[1462] · сумма
│  │  │  │     ├─ отвод p[1358] · 2657 ← см. A21
│  │  │  │     └─ отвод p[1432] · 1 ← ↩ A22
│  │  │  └─ отвод p[346] · 346 ← ↩ A8
│  │  ├─ отвод p[174] · 172 ← см. A7
│  │  ├─ отвод p[102] · 68 ← см. A5
│  │  ├─ отвод p[48] · 21 ← см. A3
│  │  ├─ отвод p[14] · 1 ← см. A1
│  │  └─ отвод p[247] · 1244 ← см. A24
│  ├─ отвод p[671] · 997 ← см. A9
│  ├─ отвод p[685] · 1850 ← см. A9
│  ├─ отвод p[696] · 365 ← A12 · p[616] · сумма
│  │  ├─ отвод p[455] · 1 ← A10 · p[484] · сумма
│  │  │  ├─ отвод p[417] · 2310 ← см. A9
│  │  │  └─ отвод p[455] · 1 ← ↩ A10
│  │  ├─ отвод p[503] · 1 ← A11 · p[552] · сумма
│  │  │  ├─ отвод p[455] · 1 ← см. A10
│  │  │  └─ отвод p[503] · 1 ← ↩ A11
│  │  └─ отвод p[564] · 725 ← ↩ A12
│  ├─ отвод p[707] · 550 ← A13 · p[652] · сумма
│  │  ├─ отвод p[564] · 725 ← см. A12
│  │  ├─ отвод p[455] · 1 ← см. A10
│  │  └─ отвод p[503] · 1 ← см. A11
│  ├─ отвод p[718] · 1515 ← см. A13
│  ├─ отвод p[729] · 369 ← A25 · p[1605] · сумма
│  │  ├─ отвод p[1516] · 1931 ← см. A13
│  │  └─ отвод p[1555] · 1216 ← ↩ A25
│  ├─ отвод p[740] · 115 ← A26 · p[1641] · сумма
│  │  ├─ отвод p[1555] · 1216 ← см. A25
│  │  └─ отвод p[1516] · 1931 ← см. A13
│  ├─ отвод p[751] · 1015 ← см. A26
│  ├─ отвод p[762] · 516 ← см. A21
│  ├─ отвод p[773] · 1282 ← см. A21
│  ├─ отвод p[784] · 2144 ← см. A21
│  ├─ отвод p[795] · 512 ← см. A23
│  ├─ отвод p[806] · 1318 ← см. A23
│  ├─ отвод p[817] · 806 ← см. A24
│  ├─ отвод p[174] · 172 ← см. A7
│  ├─ отвод p[102] · 68 ← см. A5
│  ├─ отвод p[48] · 21 ← см. A3
│  └─ отвод p[14] · 1 ← см. A1
├─ отвод p[635] · 147 ← см. A9
├─ отвод p[671] · 997 ← см. A9
├─ отвод p[685] · 1850 ← см. A9
├─ отвод p[696] · 365 ← см. A12
├─ отвод p[707] · 550 ← см. A13
├─ отвод p[718] · 1515 ← см. A13
├─ отвод p[729] · 369 ← см. A25
├─ отвод p[740] · 115 ← см. A26
├─ отвод p[751] · 1015 ← см. A26
├─ отвод p[762] · 516 ← см. A21
├─ отвод p[773] · 1282 ← см. A21
├─ отвод p[784] · 2144 ← см. A21
├─ отвод p[795] · 512 ← см. A23
├─ отвод p[806] · 1318 ← см. A23
├─ отвод p[817] · 806 ← см. A24
├─ отвод p[174] · 172 ← см. A7
├─ отвод p[102] · 68 ← см. A5
├─ отвод p[48] · 21 ← см. A3
└─ отвод p[14] · 1 ← см. A1
Выход R
└─ кадр −1 ← Z8 · сумма
   ├─ отвод p[1843] · 1 ← A27 · p[1931] · сумма
   │  ├─ отвод p[1843] · 1 ← ↩ A27
   │  ├─ отвод p[1625] · 604 ← см. A9
   │  ├─ отвод p[1661] · 1354 ← см. A9
   │  ├─ отвод p[1674] · 2254 ← см. A9
   │  ├─ отвод p[1684] · 94 ← см. A13
   │  ├─ отвод p[1694] · 1047 ← см. A13
   │  ├─ отвод p[1704] · 1900 ← см. A13
   │  ├─ отвод p[1714] · 922 ← см. A25
   │  ├─ отвод p[1724] · 597 ← см. A26
   │  ├─ отвод p[1734] · 313 ← A20 · p[1339] · сумма
   │  │  ├─ отвод p[1234] · 1059 ← см. A26
   │  │  ├─ отвод p[1161] · 144 ← A19 · p[1215] · сумма
   │  │  │  ├─ отвод p[1088] · 85 ← A17 · p[1142] · сумма
   │  │  │  │  ├─ отвод p[1014] · 25 ← см. A15
   │  │  │  │  ├─ отвод p[980] · 1 ← см. A1
   │  │  │  │  └─ отвод p[1088] · 85 ← ↩ A17
   │  │  │  ├─ отвод p[1014] · 25 ← A15 · p[1069] · сумма
   │  │  │  │  ├─ отвод p[980] · 1 ← см. A1
   │  │  │  │  └─ отвод p[1014] · 25 ← ↩ A15
   │  │  │  ├─ отвод p[980] · 1 ← см. A1
   │  │  │  └─ отвод p[1161] · 144 ← ↩ A19
   │  │  ├─ отвод p[1088] · 85 ← см. A17
   │  │  ├─ отвод p[1014] · 25 ← см. A15
   │  │  ├─ отвод p[980] · 1 ← см. A1
   │  │  └─ отвод p[1287] · 381 ← ↩ A20
   │  ├─ отвод p[1744] · 960 ← см. A21
   │  ├─ отвод p[1754] · 1825 ← см. A21
   │  ├─ отвод p[1764] · 2628 ← см. A21
   │  ├─ отвод p[1774] · 862 ← см. A23
   │  ├─ отвод p[1784] · 328 ← см. A24
   │  ├─ отвод p[1794] · 1228 ← см. A24
   │  ├─ отвод p[1161] · 144 ← см. A19
   │  ├─ отвод p[1088] · 85 ← см. A17
   │  ├─ отвод p[1014] · 25 ← см. A15
   │  └─ отвод p[980] · 1 ← см. A1
   ├─ отвод p[1625] · 604 ← см. A9
   ├─ отвод p[1661] · 1354 ← см. A9
   ├─ отвод p[1674] · 2254 ← см. A9
   ├─ отвод p[1684] · 94 ← см. A13
   ├─ отвод p[1694] · 1047 ← см. A13
   ├─ отвод p[1704] · 1900 ← см. A13
   ├─ отвод p[1714] · 922 ← см. A25
   ├─ отвод p[1724] · 597 ← см. A26
   ├─ отвод p[1734] · 313 ← см. A20
   ├─ отвод p[1744] · 960 ← см. A21
   ├─ отвод p[1754] · 1825 ← см. A21
   ├─ отвод p[1764] · 2628 ← см. A21
   ├─ отвод p[1774] · 862 ← см. A23
   ├─ отвод p[1784] · 328 ← см. A24
   ├─ отвод p[1794] · 1228 ← см. A24
   ├─ отвод p[1161] · 144 ← см. A19
   ├─ отвод p[1088] · 85 ← см. A17
   ├─ отвод p[1014] · 25 ← см. A15
   └─ отвод p[980] · 1 ← см. A1
)DSP"};

// Источники движения и их начальное состояние.
// Motion parameters in audio graph coordinates.

static constexpr Model movement={"70-2-50",nullptr,0,nullptr,0,nullptr,0,nullptr,0,0,{}};

// Initial slow poll in frames, period in 0.001 frames, gain write offsets.
static constexpr Service service={364,558084,{14,21,29,36,43,50,58,65,73,80,88,95},{{128,4,562036,557793},{144,4,562036,558621}}};

// Wave head states and direction, peak detector, feedback gains,
// first service frame and average service interval in 0.001 frames.
static constexpr Profile envelope={"70-2-50",
        {},
        {5,12,2114,5888,1,12},
        {16,16,16,16,16,16,16,16,16,16},10,0,0,plateGains,&service,nullptr,
        // RT MID scale Q8, short decay period and two feedback limits.
        {74364,12,16,16},
        // Initial polling time, divider phase, mailbox and fast service flags.
        {664,21,false,false},
        // Factory duration calculation in controller cycles.
        1843};

static constexpr Options options{};

// Управление: ключ, диапазон, старт, название, маршрут, роль, кривые.
static constexpr Field fields[]={
    {dial(0,462,562,562,"MIX 100 % WET"), Graph, Wet, {}},
    {dial(1,461,563,551,"FX ADJ + 0 DB"), Graph, Trim, {}},
    {dial(2,448,575,448,"SOFT KNOB   0"), Controller, Normal, {}},
    // SIZE uses the shared delay geometry in src/size70.hpp.
    {dial(3,491,532,508,"SIZE 17.7 M"), Graph, PlateSize70, {}},
    {dial(4,384,639,639,"GATE OFF"), Graph, Normal, {}},
    {dial(5,385,638,385,"PDELAY   0 MS"), Graph, Normal, {
        {14, Predelay70, {{385,50407}}},
        {980, Predelay70, {{385,50407}}},
    }},
    {dial(6,497,527,525,"HC 12.3 KHZ"), Graph, RoomFilter, {}},
    {dial(7,512,513,513,"DECAY OPT ON"), Graph, EnvelopeSwitch, {}},
    {dial(10,496,527,523,"RT LOW   3.6 S"), Graph, RoomRT, {}},
    {dial(11,496,527,520,"RT MID   2.3 S"), Graph, RoomRT, {}},
    {dial(12,497,527,500,"XOVER 720 HZ"), Controller, Normal, {}},
    {dial(13,496,527,524,"RT HC 11.1 KHZ"), Controller, Normal, {}},
    {dial(14,496,527,496,"RTL STOP .15 S"), Controller, Normal, {}},
    {dial(15,496,527,496,"RTM STOP .15 S"), Controller, Normal, {}},
    {dial(20,462,561,551,"DIFFUSION 89"), Graph, RoomFilter, {}},
    {dial(21,462,561,540,"ATTACK 78"), Controller, Normal, {}},
    {dial(22,462,561,462,"DEFINITION  0"), Controller, Normal, {}},
    {dial(30,477,547,512,"LVL MST     0"), Controller, Normal, {}},
    {dial(31,495,530,495,"L1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(32,495,530,495,"L2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(33,495,530,495,"L3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(34,495,530,495,"R1 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(35,495,530,495,"R2 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(36,495,530,495,"R3 RFL OFF"), Graph, ReflectLevel70, {}},
    {dial(40,206,818,512,"DLY MST     0"), Graph, Normal, {}},
    {dial(41,400,662,400,"L1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(42,400,662,400,"L2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(43,400,662,400,"L3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(44,400,662,400,"R1 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(45,400,662,400,"R2 RFL 0.00 MS"), Graph, ReflectTime70, {}},
    {dial(46,400,662,400,"R3 RFL 0.00 MS"), Graph, ReflectTime70, {}},
};

static constexpr PanelSpec panel={"70-2-50",31,fields};

static_assert(std::size(fields)<=64);

static constexpr Preset description{
    {"70-2-50","2-50 RICH PLATE",70,33854,1,1947,2},
    dsp,nullptr,&panel,&movement,&envelope,nullptr,nullptr,0,nullptr,options
};
static const auto initial = factory::recall(description, factory::layoutPCM70_plate, {});
static constexpr Preset preset = factory::bind(description, initial);
}
}
